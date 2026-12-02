/** @file

  Copyright 2006 - 2016 Unified EFI, Inc.<BR>
  Copyright (c) 2010 - 2016, Intel Corporation. All rights reserved.<BR>
  Copyright (c) 2024 - 2025 HP Development Company, L.P. <BR>

  This program and the accompanying materials
  are licensed and made available under the terms and conditions of the BSD License
  which accompanies this distribution.  The full text of the license may be found at 
  http://opensource.org/licenses/bsd-license.php
 
  THE PROGRAM IS DISTRIBUTED UNDER THE BSD LICENSE ON AN "AS IS" BASIS,
  WITHOUT WARRANTIES OR REPRESENTATIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED.
 
**/
/*++

Module Name:

  EfiCompliantBbTestRequired.c

Abstract:

  Check the required elements in EFI Spec.

--*/

//
// Includes
//

#include "SctLib.h"
#include <Library/UefiLib.h>
#include <Guid/RtPropertiesTable.h>
#include "EfiCompliantBbTestMain_uefi.h"
#include <Guid/ConformanceProfiles.h>
#include EFI_PROTOCOL_DEFINITION (LoadedImage)
#include EFI_PROTOCOL_DEFINITION (DevicePath)
#include EFI_PROTOCOL_DEFINITION (Decompress)
#include EFI_PROTOCOL_DEFINITION (DevicePathUtilities)

EFI_GUID gGlobalVariableGuid = EFI_GLOBAL_VARIABLE;

#define  GlobalVariableNum    40
#define  MAX_BUFFER_SIZE      1024

typedef struct _RUNTIME_SERVICE_CHECK {
  VOID      *Function;
  UINT32    Flag;
} RUNTIME_SERVICE_CHECK;

typedef struct _VARIABLE_PAIR {
  CHAR16    Name[30];
  UINT32    Attributes;
} VARIABLE_PAIR;

VARIABLE_PAIR  VariableArray[GlobalVariableNum] = {
  {L"AuditMode",                                        EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"Boot",                 EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"BootCurrent",                                      EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS}, 
  {L"BootNext",             EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"BootOrder",            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"BootOptionSupport",                                EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"ConIn",                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"ConInDev",                                         EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"ConOut",               EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"ConOutDev",                                        EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"dbDefault",                                        EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"dbrDefault",                                       EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},  
  {L"dbtDefault",                                       EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"dbxDefault",                                       EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"DeployedMode",                                     EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"Driver",               EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"DriverOrder",          EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"ErrOut",               EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"ErrOutDev",                                        EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"HwErrRecSupport",      EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"KEK",                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_TIME_BASED_AUTHENTICATED_WRITE_ACCESS},
  {L"KEKDefault",                                       EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"Key",                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"Lang",                 EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},  
  {L"LangCodes",                                        EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"OsIndications",        EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"OsIndicationsSupported",                           EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"OsRecoveryOrder",      EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_TIME_BASED_AUTHENTICATED_WRITE_ACCESS},
  {L"PK",                   EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_TIME_BASED_AUTHENTICATED_WRITE_ACCESS},
  {L"PKDefault",                                        EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},  
  {L"PlatformLang",         EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"PlatformLangCodes",                                EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"PlatformRecovery",                                 EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"SignatureSupport",                                 EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"SecureBoot",                                       EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"SetupMode",                                        EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"SysPrep",              EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"SysPrepOrder",         EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"Timeout",              EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
  {L"VendorKeys",                                       EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS},
};

//
// Internal functions declaration
//

EFI_STATUS
CheckSystemTable (
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  );

EFI_STATUS
CheckBootServices (
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  );

EFI_STATUS
CheckRuntimeServices (
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  );

EFI_STATUS
CheckRuntimePropertiesTable (
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  );

EFI_STATUS
CheckLoadedImageProtocol (
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  );

EFI_STATUS
CheckDevicePathProtocol (
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  );

EFI_STATUS
CheckDecompressProtocol (
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  );

EFI_STATUS
CheckDevicePathUtilityProtocol (
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  );

EFI_STATUS
CheckGloballyDefinedVariables(
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  );

//
// External functions implementation
//

EFI_STATUS
EFIAPI
RequiredElementsBbTest (
  IN EFI_BB_TEST_PROTOCOL         *This,
  IN VOID                         *ClientInterface,
  IN EFI_TEST_LEVEL               TestLevel,
  IN EFI_HANDLE                   SupportHandle
  )
/*++

Routine Description:

  Check the required elements, which defined in the EFI spec 1.10, section
  2.6.1.

--*/
{
  EFI_STATUS                          Status;
  EFI_STANDARD_TEST_LIBRARY_PROTOCOL  *StandardLib;

  //
  // Locate the standard test library protocol
  //
  Status = gtBS->HandleProtocol (
                   SupportHandle,
                   &gEfiStandardTestLibraryGuid,
                   (VOID **)&StandardLib
                   );
  if (EFI_ERROR (Status)) {
    return Status;
  }

  //
  // Check the EFI System Table
  //
  CheckSystemTable (StandardLib);

  //
  // Check the EFI Boot Services
  //
  CheckBootServices (StandardLib);

  //
  // Check the EFI Runtime Services
  //
  CheckRuntimeServices (StandardLib);

  //
  // Check the EFI Runtime Properties Table
  //
  CheckRuntimePropertiesTable (StandardLib);

  //
  // Check the LOADED_IMAGE Protocol
  //
  CheckLoadedImageProtocol (StandardLib);

  //
  // Check the DEVICE_PATH Protocol
  //
  CheckDevicePathProtocol (StandardLib);

  //
  // Check the DECOMPRESS Protocol
  //
  CheckDecompressProtocol (StandardLib);

  //
  // Check the Device Path Utility Protocol
  //
  CheckDevicePathUtilityProtocol (StandardLib);
  
  //
  // Check Globally Defined Variables
  //
  CheckGloballyDefinedVariables(StandardLib);

  //
  // Done
  //
  return EFI_SUCCESS;
}

//
// Internal functions implementation
//

EFI_STATUS
CheckSystemTable (
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  )
{
  EFI_TEST_ASSERTION  AssertionType;
  UINT32              CRC32;
  UINT32              LocalCRC32;
  EFI_STATUS          Status;

  //
  // Check the EFI System Table
  //
  CRC32 = gtST->Hdr.CRC32;
  gtST->Hdr.CRC32 = 0;

  LocalCRC32 = 0;
  Status = SctCalculateCrc32 ((UINT8 *)gtST, gtST->Hdr.HeaderSize, &LocalCRC32);
  if (EFI_ERROR (Status)) {
    AssertionType = EFI_TEST_ASSERTION_FAILED;
  } else {
    if ((gtST->Hdr.Signature       == EFI_SYSTEM_TABLE_SIGNATURE      ) &&
        (gtST->Hdr.Revision        >= EFI_2_00_SYSTEM_TABLE_REVISION  ) &&
        (gtST->Hdr.Reserved        == 0x00000000                      ) &&
        (gtST->RuntimeServices     != NULL                            ) &&
        (gtST->BootServices        != NULL                            ) &&
        (LocalCRC32                == CRC32)) {
      AssertionType = EFI_TEST_ASSERTION_PASSED;
    } else {
      AssertionType = EFI_TEST_ASSERTION_FAILED;
    }

    gtST->Hdr.CRC32 = CRC32;
  }

  StandardLib->RecordAssertion (
                 StandardLib,
                 AssertionType,
                 gEfiCompliantBbTestRequiredAssertionGuid001,
                 L"UEFI Compliant - EFI System Table must be implemented",
                 L"%a:%d:Signature - %lX, Expected - %lX",
                 __FILE__,
                 (UINTN)__LINE__,
                 gtST->Hdr.Signature,
                 EFI_SYSTEM_TABLE_SIGNATURE
                 );

  //
  // Record the entire EFI System Table
  //
  StandardLib->RecordMessage (
                 StandardLib,
                 EFI_VERBOSE_LEVEL_DEFAULT,
                 L"  Hdr.Signature        : %lX\n"
                 L"  Hdr.Revision         : %X\n"
                 L"  Hdr.HeaderSize       : %X\n"
                 L"  Hdr.CRC32            : %X\n"
                 L"  Hdr.Reserved         : %X\n",
                 gtST->Hdr.Signature,
                 gtST->Hdr.Revision,
                 gtST->Hdr.HeaderSize,
                 gtST->Hdr.CRC32,
                 gtST->Hdr.Reserved
                 );

  StandardLib->RecordMessage (
                 StandardLib,
                 EFI_VERBOSE_LEVEL_DEFAULT,
                 L"  FirmwareVendor       : %s\n"
                 L"  FirmwareRevision     : %X\n"
                 L"  ConsoleInHandle      : %X\n"
                 L"  ConIn                : %X\n"
                 L"  ConsoleOutHandle     : %X\n"
                 L"  ConOut               : %X\n"
                 L"  StandardErrorHandle  : %X\n"
                 L"  StdErr               : %X\n"
                 L"  RuntimeServices      : %X\n"
                 L"  BootServices         : %X\n"
                 L"  NumberOfTableEntries : %X\n"
                 L"  ConfigurationTable   : %X\n",
                 gtST->FirmwareVendor,
                 gtST->FirmwareRevision,
                 gtST->ConsoleInHandle,
                 gtST->ConIn,
                 gtST->ConsoleOutHandle,
                 gtST->ConOut,
                 gtST->StandardErrorHandle,
                 gtST->StdErr,
                 gtST->RuntimeServices,
                 gtST->BootServices,
                 gtST->NumberOfTableEntries,
                 gtST->ConfigurationTable
                 );

  //
  // Done
  //
  return EFI_SUCCESS;
}

EFI_STATUS
CheckBootServices (
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  )
{
  EFI_TEST_ASSERTION  AssertionType;
  UINT32              CRC32;
  UINT32              LocalCRC32;
  EFI_STATUS          Status;

  //
  // Check the EFI Boot Services Table
  //
  CRC32 = gtBS->Hdr.CRC32;
  gtBS->Hdr.CRC32 = 0;

  LocalCRC32 = 0;
  Status = SctCalculateCrc32 ((UINT8 *)gtBS, gtBS->Hdr.HeaderSize, &LocalCRC32);
  if (EFI_ERROR (Status)) {
    AssertionType = EFI_TEST_ASSERTION_FAILED;
  } else {
    if ((gtBS->Hdr.Signature                       == EFI_BOOT_SERVICES_SIGNATURE) &&
        (gtBS->Hdr.Revision                        >= EFI_2_00_SYSTEM_TABLE_REVISION) &&
        (gtBS->Hdr.Reserved                        == 0x00000000                 ) &&
        (gtBS->RaiseTPL                            != NULL                       ) &&
        (gtBS->RestoreTPL                          != NULL                       ) &&
        (gtBS->AllocatePages                       != NULL                       ) &&
        (gtBS->FreePages                           != NULL                       ) &&
        (gtBS->GetMemoryMap                        != NULL                       ) &&
        (gtBS->AllocatePool                        != NULL                       ) &&
        (gtBS->FreePool                            != NULL                       ) &&
        (gtBS->CreateEvent                         != NULL                       ) &&
        (gtBS->SetTimer                            != NULL                       ) &&
        (gtBS->WaitForEvent                        != NULL                       ) &&
        (gtBS->SignalEvent                         != NULL                       ) &&
        (gtBS->CloseEvent                          != NULL                       ) &&
        (gtBS->CheckEvent                          != NULL                       ) &&
        (gtBS->InstallProtocolInterface            != NULL                       ) &&
        (gtBS->ReinstallProtocolInterface          != NULL                       ) &&
        (gtBS->UninstallProtocolInterface          != NULL                       ) &&
        (gtBS->HandleProtocol                      != NULL                       ) &&
        (gtBS->RegisterProtocolNotify              != NULL                       ) &&
        (gtBS->LocateHandle                        != NULL                       ) &&
        (gtBS->LocateDevicePath                    != NULL                       ) &&
        (gtBS->InstallConfigurationTable           != NULL                       ) &&
        (gtBS->LoadImage                           != NULL                       ) &&
        (gtBS->StartImage                          != NULL                       ) &&
        (gtBS->Exit                                != NULL                       ) &&
        (gtBS->UnloadImage                         != NULL                       ) &&
        (gtBS->ExitBootServices                    != NULL                       ) &&
        (gtBS->GetNextMonotonicCount               != NULL                       ) &&
        (gtBS->Stall                               != NULL                       ) &&
        (gtBS->SetWatchdogTimer                    != NULL                       ) &&
        (gtBS->ConnectController                   != NULL                       ) &&
        (gtBS->DisconnectController                != NULL                       ) &&
        (gtBS->OpenProtocol                        != NULL                       ) &&
        (gtBS->CloseProtocol                       != NULL                       ) &&
        (gtBS->OpenProtocolInformation             != NULL                       ) &&
        (gtBS->ProtocolsPerHandle                  != NULL                       ) &&
        (gtBS->LocateHandleBuffer                  != NULL                       ) &&
        (gtBS->LocateProtocol                      != NULL                       ) &&
        (gtBS->InstallMultipleProtocolInterfaces   != NULL                       ) &&
        (gtBS->UninstallMultipleProtocolInterfaces != NULL                       ) &&
        (gtBS->CalculateCrc32                      != NULL                       ) &&
        (gtBS->CopyMem                             != NULL                       ) &&
        (gtBS->SetMem                              != NULL                       ) &&
        (gtBS->CreateEventEx                       != NULL                       ) &&
        (LocalCRC32                                == CRC32                      )) {
      AssertionType = EFI_TEST_ASSERTION_PASSED;
    } else {
      AssertionType = EFI_TEST_ASSERTION_FAILED;
    }

    gtBS->Hdr.CRC32 = CRC32;
  }

  StandardLib->RecordAssertion (
                 StandardLib,
                 AssertionType,
                 gEfiCompliantBbTestRequiredAssertionGuid002,
                 L"UEFI Compliant - EFI Boot Services Table must be implemented",
                 L"%a:%d:Signature - %lX, Expected - %lX",
                 __FILE__,
                 (UINTN)__LINE__,
                 gtBS->Hdr.Signature,
                 EFI_BOOT_SERVICES_SIGNATURE
                 );

  //
  // Record the entire EFI Boot Services Table
  //
  StandardLib->RecordMessage (
                 StandardLib,
                 EFI_VERBOSE_LEVEL_DEFAULT,
                 L"  Hdr.Signature                       : %lX\n"
                 L"  Hdr.Revision                        : %X\n"
                 L"  Hdr.HeaderSize                      : %X\n"
                 L"  Hdr.CRC32                           : %X\n"
                 L"  Hdr.Reserved                        : %X\n",
                 gtBS->Hdr.Signature,
                 gtBS->Hdr.Revision,
                 gtBS->Hdr.HeaderSize,
                 gtBS->Hdr.CRC32,
                 gtBS->Hdr.Reserved
                 );

  StandardLib->RecordMessage (
                 StandardLib,
                 EFI_VERBOSE_LEVEL_DEFAULT,
                 L"  RaiseTPL                            : %X\n"
                 L"  RestoreTPL                          : %X\n"
                 L"  AllocatePages                       : %X\n"
                 L"  FreePages                           : %X\n"
                 L"  GetMemoryMap                        : %X\n"
                 L"  AllocatePool                        : %X\n"
                 L"  FreePool                            : %X\n",
                 gtBS->RaiseTPL,
                 gtBS->RestoreTPL,
                 gtBS->AllocatePages,
                 gtBS->FreePages,
                 gtBS->GetMemoryMap,
                 gtBS->AllocatePool,
                 gtBS->FreePool
                 );

  StandardLib->RecordMessage (
                 StandardLib,
                 EFI_VERBOSE_LEVEL_DEFAULT,
                 L"  CreateEvent                         : %X\n"
                 L"  SetTimer                            : %X\n"
                 L"  WaitForEvent                        : %X\n"
                 L"  SignalEvent                         : %X\n"
                 L"  CloseEvent                          : %X\n"
                 L"  CheckEvent                          : %X\n",
                 gtBS->CreateEvent,
                 gtBS->SetTimer,
                 gtBS->WaitForEvent,
                 gtBS->SignalEvent,
                 gtBS->CloseEvent,
                 gtBS->CheckEvent
                 );
  
  StandardLib->RecordMessage (
                 StandardLib,
                 EFI_VERBOSE_LEVEL_DEFAULT,
                 L"  InstallProtocolInterface            : %X\n"
                 L"  ReinstallProtocolInterface          : %X\n"
                 L"  UninstallProtocolInterface          : %X\n"
                 L"  HandleProtocol                      : %X\n"
                 L"  Reserved                            : %X\n"
                 L"  RegisterProtocolNotify              : %X\n"
                 L"  LocateHandle                        : %X\n"
                 L"  LocateDevicePath                    : %X\n",
                 gtBS->InstallProtocolInterface,
                 gtBS->ReinstallProtocolInterface,
                 gtBS->UninstallProtocolInterface,
                 gtBS->HandleProtocol,
                 gtBS->Reserved,
                 gtBS->RegisterProtocolNotify,
                 gtBS->LocateHandle,
                 gtBS->LocateDevicePath
                 );

  StandardLib->RecordMessage (
                 StandardLib,
                 EFI_VERBOSE_LEVEL_DEFAULT,
                 L"  InstallConfigurationTable           : %X\n",
                 gtBS->InstallConfigurationTable
                 );

  StandardLib->RecordMessage (
                 StandardLib,
                 EFI_VERBOSE_LEVEL_DEFAULT,
                 L"  LoadImage                           : %X\n"
                 L"  StartImage                          : %X\n"
                 L"  Exit                                : %X\n"
                 L"  UnloadImage                         : %X\n"
                 L"  ExitBootServices                    : %X\n"
                 L"  GetNextMonotonicCount               : %X\n"
                 L"  Stall                               : %X\n"
                 L"  SetWatchdogTimer                    : %X\n",
                 gtBS->LoadImage,
                 gtBS->StartImage,
                 gtBS->Exit,
                 gtBS->UnloadImage,
                 gtBS->ExitBootServices,
                 gtBS->GetNextMonotonicCount,
                 gtBS->Stall,
                 gtBS->SetWatchdogTimer
                 );

  StandardLib->RecordMessage (
                 StandardLib,
                 EFI_VERBOSE_LEVEL_DEFAULT,
                 L"  ConnectController                   : %X\n"
                 L"  DisconnectController                : %X\n"
                 L"  OpenProtocol                        : %X\n"
                 L"  CloseProtocol                       : %X\n"
                 L"  OpenProtocolInformation             : %X\n"
                 L"  ProtocolsPerHandle                  : %X\n"
                 L"  LocateHandleBuffer                  : %X\n"
                 L"  LocateProtocol                      : %X\n",
                 gtBS->ConnectController,
                 gtBS->DisconnectController,
                 gtBS->OpenProtocol,
                 gtBS->CloseProtocol,
                 gtBS->OpenProtocolInformation,
                 gtBS->ProtocolsPerHandle,
                 gtBS->LocateHandleBuffer,
                 gtBS->LocateProtocol
                 );

  StandardLib->RecordMessage (
                 StandardLib,
                 EFI_VERBOSE_LEVEL_DEFAULT,
                 L"  InstallMultipleProtocolInterfaces   : %X\n"
                 L"  UninstallMultipleProtocolInterfaces : %X\n",
                 gtBS->InstallMultipleProtocolInterfaces,
                 gtBS->UninstallMultipleProtocolInterfaces
                 );

  StandardLib->RecordMessage (
                 StandardLib,
                 EFI_VERBOSE_LEVEL_DEFAULT,
                 L"  CalculateCrc32                      : %X\n"
                 L"  CopyMem                             : %X\n"
                 L"  SetMem                              : %X\n",
                 gtBS->CalculateCrc32,
                 gtBS->CopyMem,
                 gtBS->SetMem
                 );

  //
  // Check new boot service introduced by UEFI spec
  //
  if (gtBS->Hdr.Revision >= EFI_2_00_SYSTEM_TABLE_REVISION) {
    StandardLib->RecordMessage (
                   StandardLib,
                   EFI_VERBOSE_LEVEL_DEFAULT,
                   L"  CreateEventEx                       : %X\n", 
                   gtBS->CreateEventEx
                   );
  } else {
    StandardLib->RecordMessage (
                   StandardLib,
                   EFI_VERBOSE_LEVEL_DEFAULT,
                   L"  CreateEventEx                       : Not available\n"
                   );
  }


  //
  // Done
  //
  return EFI_SUCCESS;
}

EFI_STATUS
CheckRuntimeServices (
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  )
{
  EFI_TEST_ASSERTION  AssertionType;
  UINT32              CRC32;
  UINT32              LocalCRC32;
  EFI_STATUS          Status;

  //
  // Check the EFI Runtime Services Table
  //
  CRC32 = gtRT->Hdr.CRC32;
  gtRT->Hdr.CRC32 = 0;

  LocalCRC32 = 0;
  Status = SctCalculateCrc32 ((UINT8 *)gtRT, gtRT->Hdr.HeaderSize, &LocalCRC32);
  if (EFI_ERROR (Status)) {
    AssertionType = EFI_TEST_ASSERTION_FAILED;
  } else {
    if ((gtRT->Hdr.Signature             == EFI_RUNTIME_SERVICES_SIGNATURE) &&
        (gtRT->Hdr.Revision              >= EFI_2_00_SYSTEM_TABLE_REVISION ) &&
        (gtRT->Hdr.Reserved              == 0x00000000                    ) &&
        (gtRT->GetTime                   != NULL                          ) &&
        (gtRT->SetTime                   != NULL                          ) &&
        (gtRT->GetWakeupTime             != NULL                          ) &&
        (gtRT->SetWakeupTime             != NULL                          ) &&
        (gtRT->SetVirtualAddressMap      != NULL                          ) &&
        (gtRT->ConvertPointer            != NULL                          ) &&
        (gtRT->GetVariable               != NULL                          ) &&
        (gtRT->GetNextVariableName       != NULL                          ) &&
        (gtRT->SetVariable               != NULL                          ) &&
        (gtRT->GetNextHighMonotonicCount != NULL                          ) &&
        (gtRT->ResetSystem               != NULL                          ) &&
        (gtRT->QueryVariableInfo         != NULL                          ) &&
        (gtRT->QueryCapsuleCapabilities  != NULL                          ) &&
        (gtRT->UpdateCapsule             != NULL                          ) &&
        (LocalCRC32                      == CRC32                         )) {
      AssertionType = EFI_TEST_ASSERTION_PASSED;
    } else {
      AssertionType = EFI_TEST_ASSERTION_FAILED;
    }

    gtRT->Hdr.CRC32 = CRC32;
  }

  StandardLib->RecordAssertion (
                 StandardLib,
                 AssertionType,
                 gEfiCompliantBbTestRequiredAssertionGuid003,
                 L"UEFI Compliant - EFI Runtime Services Table must be implemented",
                 L"%a:%d:Signature - %lX, Expected - %lX",
                 __FILE__,
                 (UINTN)__LINE__,
                 gtRT->Hdr.Signature,
                 EFI_RUNTIME_SERVICES_SIGNATURE
                 );

  //
  // Record the entire EFI Runtime Services Table
  //
  StandardLib->RecordMessage (
                 StandardLib,
                 EFI_VERBOSE_LEVEL_DEFAULT,
                 L"  Hdr.Signature             : %lX\n"
                 L"  Hdr.Revision              : %X\n"
                 L"  Hdr.HeaderSize            : %X\n"
                 L"  Hdr.CRC32                 : %X\n"
                 L"  Hdr.Reserved              : %X\n",
                 gtRT->Hdr.Signature,
                 gtRT->Hdr.Revision,
                 gtRT->Hdr.HeaderSize,
                 gtRT->Hdr.CRC32,
                 gtRT->Hdr.Reserved
                 );

  StandardLib->RecordMessage (
                 StandardLib,
                 EFI_VERBOSE_LEVEL_DEFAULT,
                 L"  GetTime                   : %X\n"
                 L"  SetTime                   : %X\n"
                 L"  GetWakeupTime             : %X\n"
                 L"  SetWakeupTime             : %X\n"
                 L"  SetVirtualAddressMap      : %X\n"
                 L"  ConvertPointer            : %X\n"
                 L"  GetVariable               : %X\n"
                 L"  GetNextVariableName       : %X\n"
                 L"  SetVariable               : %X\n",
                 gtRT->GetTime,
                 gtRT->SetTime,
                 gtRT->GetWakeupTime,
                 gtRT->SetWakeupTime,
                 gtRT->SetVirtualAddressMap,
                 gtRT->ConvertPointer,
                 gtRT->GetVariable,
                 gtRT->GetNextVariableName,
                 gtRT->SetVariable
                 );

  StandardLib->RecordMessage (
                 StandardLib,
                 EFI_VERBOSE_LEVEL_DEFAULT,
                 L"  GetNextHighMonotonicCount : %X\n"
                 L"  ResetSystem               : %X\n",
                 gtRT->GetNextHighMonotonicCount,
                 gtRT->ResetSystem
                 );

  
  //
  // Check new runtime service introduced by UEFI spec
  //
  if (gtRT->Hdr.Revision >= EFI_2_00_SYSTEM_TABLE_REVISION) {
    StandardLib->RecordMessage (
                   StandardLib,
                   EFI_VERBOSE_LEVEL_DEFAULT,
                   L"  QueryVariableInfo         : %X\n"
                   L"  QueryCapsuleCapabilities  : %X\n"
                   L"  UpdateCapsule             : %X\n", 
                   gtRT->QueryVariableInfo,
                   gtRT->QueryCapsuleCapabilities,
                   gtRT->UpdateCapsule
                   );
  } else {
    StandardLib->RecordMessage (
                   StandardLib,
                   EFI_VERBOSE_LEVEL_DEFAULT,
                   L"  QueryVariableInfo         : Not available\n"
                   L"  QueryCapsuleCapabilities  : Not available\n"
                   L"  UpdateCapsule             : Not available\n"
                   );
  }
  //
  // Done
  //
  return EFI_SUCCESS;
}

STATIC
EFI_STATUS
CallRuntimeService (
  IN  UINT32   RTServiceType
  )
{
  EFI_STATUS            Status;
  EFI_TIME              Time;
  EFI_TIME              OldTime;
  EFI_TIME_CAPABILITIES Cap;
  BOOLEAN               RestoreTime;
  BOOLEAN               Enabled;
  BOOLEAN               Pending;
  CHAR16                VariableNameGetVar[] = L"DUMMY_RT_PROP_VAR";
  CHAR16                VariableNameSetVar[] = L"DUMMY_RT_PROP_TEST_VAR";
  CHAR16                VariableNameNextVar[1] = { L'\0' };
  EFI_GUID              VendorGuidRtProp = { 0x207448E4, 0x5594, 0x495D, {0xB3, 0x3F, 0x8D, 0x18, 0x70, 0x4A, 0x2C, 0xF2}};
  EFI_GUID              VendorGuidZero = {0};
  UINTN                 DataSize;
  UINTN                 VariableNameSize;
  UINT32                Attributes;
  UINT32                Count;
  UINT8                 VariableData[] = { 0xAA };
  UINT64                MaximumVariableStorageSize;
  UINT64                RemainingVariableStorageSize;
  UINT64                MaximumVariableSize;
  UINT64                MaxCapsuleSize;
  EFI_RESET_TYPE        ResetType;
  switch (RTServiceType) {
    case EFI_RT_SUPPORTED_GET_TIME:
      return gtRT->GetTime (&Time, &Cap);

    case EFI_RT_SUPPORTED_SET_TIME:
      RestoreTime = FALSE;

      if (!EFI_ERROR (gtRT->GetTime (&OldTime, &Cap))) {
        RestoreTime = TRUE;
      }

      SctSetMem (&Time, sizeof(Time), 0);
      Time.Year  = 2024;
      Time.Month = 1;
      Time.Day   = 1;
      Time.Hour  = 0;
      Time.Minute= 0;
      Time.Second= 0;
      Status = gtRT->SetTime (&Time);
      if (!EFI_ERROR (Status) && RestoreTime) {
        gtRT->SetTime (&OldTime);
      }
      return Status;


    case EFI_RT_SUPPORTED_GET_WAKEUP_TIME:
      return gtRT->GetWakeupTime (&Enabled, &Pending, &Time);

    case EFI_RT_SUPPORTED_SET_WAKEUP_TIME:
      RestoreTime = FALSE;

      if (!EFI_ERROR (gtRT->GetWakeupTime (&Enabled, &Pending, &OldTime))) {
        RestoreTime = TRUE;
      }

      SctSetMem (&Time, sizeof(Time), 0);
      Time.Year  = 2024;
      Time.Month = 1;
      Time.Day   = 2;
      Time.Hour  = 0;
      Time.Minute= 0;
      Time.Second= 0;
      Status = gtRT->SetWakeupTime (TRUE, &Time);
      if (!EFI_ERROR (Status) && RestoreTime) {
        gtRT->SetWakeupTime (Enabled, &OldTime);
      }
      return Status;


    case EFI_RT_SUPPORTED_GET_VARIABLE:
      DataSize   = 0;
      Attributes = 0;

      return gtRT->GetVariable (VariableNameGetVar, &VendorGuidRtProp, &Attributes, &DataSize, NULL);


    case EFI_RT_SUPPORTED_GET_NEXT_VARIABLE_NAME:
      VariableNameSize = sizeof(CHAR16);

      return gtRT->GetNextVariableName (&VariableNameSize, VariableNameNextVar, &VendorGuidZero);


    case EFI_RT_SUPPORTED_SET_VARIABLE:
      Attributes = EFI_VARIABLE_NON_VOLATILE |
                   EFI_VARIABLE_BOOTSERVICE_ACCESS |
                   EFI_VARIABLE_RUNTIME_ACCESS;

      Status = gtRT->SetVariable (VariableNameSetVar, &VendorGuidRtProp, Attributes, sizeof(VariableData), VariableData);
      if (!EFI_ERROR (Status)) {
        gtRT->SetVariable (VariableNameSetVar, &VendorGuidRtProp, 0, 0, NULL);
      }
      return Status;


    case EFI_RT_SUPPORTED_GET_NEXT_HIGH_MONOTONIC_COUNT:
      Count = 0;
      return gtRT->GetNextHighMonotonicCount (&Count);

    case EFI_RT_SUPPORTED_QUERY_VARIABLE_INFO:
      MaximumVariableStorageSize  = 0;
      RemainingVariableStorageSize = 0;
      MaximumVariableSize         = 0;
      Attributes                  = EFI_VARIABLE_NON_VOLATILE |
                                    EFI_VARIABLE_BOOTSERVICE_ACCESS |
                                    EFI_VARIABLE_RUNTIME_ACCESS;

      return gtRT->QueryVariableInfo (Attributes, &MaximumVariableStorageSize, &RemainingVariableStorageSize, &MaximumVariableSize);


    case EFI_RT_SUPPORTED_QUERY_CAPSULE_CAPABILITIES:
      MaxCapsuleSize = 0;
      ResetType      = EfiResetCold;

      return gtRT->QueryCapsuleCapabilities (NULL, 0, &MaxCapsuleSize, &ResetType);


    case EFI_RT_SUPPORTED_UPDATE_CAPSULE:
      //
      // UpdateCapsule requires a valid capsule header. Use NULL pointer
      // which should return appropriate error status.
      //
      return gtRT->UpdateCapsule (NULL, 0, (EFI_PHYSICAL_ADDRESS)0);

    default:
      //
      // Should not reach here; indicates an unexpected runtime service service.
      //
      return EFI_INVALID_PARAMETER;
  }
}

EFI_STATUS
CheckRuntimePropertiesTable (
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  )
{
  EFI_TEST_ASSERTION       AssertionType;
  EFI_RT_PROPERTIES_TABLE  *RtPropertiesTable               = NULL;
  UINT32                   ActualRuntimeServicesSupported   = 0u;
  UINT32                   Flag                             = 0u;
  VOID                     *Function                        = NULL;
  EFI_STATUS               Status                           = EFI_NOT_STARTED;
  BOOLEAN                  bRtPropertiesTableSupported      = FALSE;
  BOOLEAN                  bFuncNotImplementedFound         = FALSE;
  CHAR16                   *Message;

  RUNTIME_SERVICE_CHECK    RuntimeServices[] = {
    { (VOID *)gtRT->GetTime, EFI_RT_SUPPORTED_GET_TIME },
    { (VOID *)gtRT->SetTime, EFI_RT_SUPPORTED_SET_TIME },
    { (VOID *)gtRT->GetWakeupTime, EFI_RT_SUPPORTED_GET_WAKEUP_TIME },
    { (VOID *)gtRT->SetWakeupTime, EFI_RT_SUPPORTED_SET_WAKEUP_TIME },
    { (VOID *)gtRT->GetVariable, EFI_RT_SUPPORTED_GET_VARIABLE },
    { (VOID *)gtRT->GetNextVariableName, EFI_RT_SUPPORTED_GET_NEXT_VARIABLE_NAME },
    { (VOID *)gtRT->SetVariable, EFI_RT_SUPPORTED_SET_VARIABLE },
    { (VOID *)gtRT->SetVirtualAddressMap, EFI_RT_SUPPORTED_SET_VIRTUAL_ADDRESS_MAP },
    { (VOID *)gtRT->ConvertPointer, EFI_RT_SUPPORTED_CONVERT_POINTER },
    { (VOID *)gtRT->GetNextHighMonotonicCount, EFI_RT_SUPPORTED_GET_NEXT_HIGH_MONOTONIC_COUNT },
    { (VOID *)gtRT->ResetSystem, EFI_RT_SUPPORTED_RESET_SYSTEM },
    { (VOID *)gtRT->UpdateCapsule, EFI_RT_SUPPORTED_UPDATE_CAPSULE },
    { (VOID *)gtRT->QueryCapsuleCapabilities, EFI_RT_SUPPORTED_QUERY_CAPSULE_CAPABILITIES },
    { (VOID *)gtRT->QueryVariableInfo, EFI_RT_SUPPORTED_QUERY_VARIABLE_INFO }
  };

  //
  // Check if the EFI Runtime Services Table is implemented
  //
  Status = EfiGetSystemConfigurationTable (&gEfiRtPropertiesTableGuid, (VOID **)&RtPropertiesTable);
  if (EFI_ERROR (Status)) {
    AssertionType = EFI_TEST_ASSERTION_WARNING;
  } else {
    bRtPropertiesTableSupported = TRUE;
    AssertionType = EFI_TEST_ASSERTION_PASSED;
  }

  StandardLib->RecordAssertion (
                 StandardLib,
                 AssertionType,
                 gEfiCompliantBbTestRequiredAssertionGuid010,
                 (AssertionType == EFI_TEST_ASSERTION_PASSED) ? L"UEFI Compliant - EFI Runtime Properties Table is implemented" :
                 L"UEFI Compliant - EFI Runtime Properties Table is not implemented",
                 L"%a:%d:Status - %r, Expected - %r",
                 __FILE__,
                 (UINTN)__LINE__,
                 Status,
                 EFI_SUCCESS
                 );

  if (bRtPropertiesTableSupported)
  {
    //
    // Record the entire EFI Runtime Properties Table
    //
    StandardLib->RecordMessage (
                  StandardLib,
                  EFI_VERBOSE_LEVEL_DEFAULT,
                  L"  Version                  : %X\n"
                  L"  Length                   : %X\n"
                  L"  RuntimeServicesSupported : %X\n",
                  RtPropertiesTable->Version,
                  RtPropertiesTable->Length,
                  RtPropertiesTable->RuntimeServicesSupported
                  );

    //
    // Check if the EFI Runtime Properties Table is at version 0x1
    //
    if (RtPropertiesTable->Version == EFI_RT_PROPERTIES_TABLE_VERSION) {
      AssertionType = EFI_TEST_ASSERTION_PASSED;
    } else {
      AssertionType = EFI_TEST_ASSERTION_FAILED;
    }

    StandardLib->RecordAssertion (
                  StandardLib,
                  AssertionType,
                  gEfiCompliantBbTestRequiredAssertionGuid010,
                  L"UEFI Compliant - EFI Runtime Properties Table must be at version 0x1",
                  L"%a:%d:EFI_RT_PROPERTIES_TABLE Version - 0x%x, Expected - 0x%x",
                  __FILE__,
                  (UINTN)__LINE__,
                  RtPropertiesTable->Version,
                  EFI_RT_PROPERTIES_TABLE_VERSION
                  );
  }

  if (bRtPropertiesTableSupported)
  {
    //
    // Check RuntimeServicesSupported variable introduced by UEFI spec
    //
    // According to UEFI spec, if EFI RT Properties Table is present, its
    // RuntimeServicesSupported field indicates which runtime services are supported.
    // For services marked as unsupported, if the function pointer is non-NULL,
    // calling the service should return EFI_UNSUPPORTED.
    // For services marked as supported, we assume they are supported if the
    // function pointer is non-NULL.
    //
    ActualRuntimeServicesSupported = RtPropertiesTable->RuntimeServicesSupported;
    for (UINTN Index = 0; Index < sizeof(RuntimeServices) / sizeof(RuntimeServices[0]); Index++) {
      Flag = RuntimeServices[Index].Flag;
      Function = RuntimeServices[Index].Function;
      if (Function != NULL) {
        if ((RtPropertiesTable->RuntimeServicesSupported & Flag) == 0) { // marked as unsupported
          if ((Flag == EFI_RT_SUPPORTED_RESET_SYSTEM) ||
              (Flag == EFI_RT_SUPPORTED_SET_VIRTUAL_ADDRESS_MAP) ||
              (Flag == EFI_RT_SUPPORTED_CONVERT_POINTER)) {
            //
            // ResetSystem is platform-handled and would reset the system, and
            // SetVirtualAddressMap/ConvertPointer are only valid at or after
            // ExitBootServices. Do not invoke them during boot services.
            //
            StandardLib->RecordMessage (
              StandardLib,
              EFI_VERBOSE_LEVEL_DEFAULT,
              L"Runtime service 0x%x is marked as unsupported; not invoked during boot services",
              Flag
            );
          } else {
            Status = CallRuntimeService (Flag);
            if (Status != EFI_UNSUPPORTED) {
              // Unexpected status for unsupported service
              ActualRuntimeServicesSupported |= Flag;
              StandardLib->RecordMessage (
                StandardLib,
                EFI_VERBOSE_LEVEL_DEFAULT,
                L"Runtime service 0x%x is marked as unsupported but returned %r instead of EFI_UNSUPPORTED",
                Flag,
                Status
              );
            }
          }
        }
      }
    }

    //
    // The RuntimeServicesSupported field in EFI RT Properties Table should
    // correctly indicate the RunTime functions supported in the platform
    //
    if (RtPropertiesTable->RuntimeServicesSupported == ActualRuntimeServicesSupported) {
      AssertionType = EFI_TEST_ASSERTION_PASSED;
      Message = L"UEFI Compliant - EFI Runtime Properties Table RuntimeServicesSupported field matches the expected value";
    } else {
      AssertionType = EFI_TEST_ASSERTION_FAILED;
      Message = L"UEFI Compliant - EFI Runtime Properties Table has inconsistencies in runtime service support (mismatch in RuntimeServicesSupported or unexpected success from unsupported services)";
    }

    StandardLib->RecordAssertion (
                   StandardLib,
                   AssertionType,
                   gEfiCompliantBbTestRequiredAssertionGuid010,
                   Message,
                   L"%a:%d:Expected RuntimeServicesSupported - 0x%x, Actual RuntimeServicesSupported - 0x%x",
                   __FILE__,
                   (UINTN)__LINE__,
                   RtPropertiesTable->RuntimeServicesSupported,
                   ActualRuntimeServicesSupported
                  );
  }
  else
  {
    //
    // If the RT Properties Table is not supported, then all Runtime Function should be implemented.
    //
    for (UINTN Index = 0; Index < sizeof(RuntimeServices) / sizeof(RuntimeServices[0]); Index++) {
      Flag = RuntimeServices[Index].Flag;
      Function = RuntimeServices[Index].Function;
      if (Function == NULL) {
        bFuncNotImplementedFound = TRUE;
        StandardLib->RecordMessage (
          StandardLib,
          EFI_VERBOSE_LEVEL_DEFAULT,
          L"Runtime service 0x%x is NULL; expected implemented",
          Flag
        );
      }
    }

    AssertionType = EFI_TEST_ASSERTION_PASSED;
    if (bFuncNotImplementedFound) {
      AssertionType = EFI_TEST_ASSERTION_WARNING;
    }

    StandardLib->RecordAssertion (
                   StandardLib,
                   AssertionType,
                   gEfiCompliantBbTestRequiredAssertionGuid010,
                   L"UEFI Compliant - EFI Runtime functions should all be implemented if EFI Runtime Properties Table is not supported",
                   L"%a:%d:All Runtime Functions Supported - %s, Expected - %s",
                   __FILE__,
                   (UINTN)__LINE__,
                   bFuncNotImplementedFound ? L"FALSE" : L"TRUE",
                   L"TRUE"
                  );
  }
  //
  // Done
  //
  return EFI_SUCCESS;
}

EFI_STATUS
CheckLoadedImageProtocol (
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  )
{
  EFI_STATUS                  Status;
  EFI_LOADED_IMAGE_PROTOCOL   *LoadedImage;
  EFI_TEST_ASSERTION          AssertionType;

  //
  // Check the LOADED_IMAGE protocol
  //
  Status = gtBS->LocateProtocol (
                   &gEfiLoadedImageProtocolGuid,
                   NULL,
                   (VOID **)&LoadedImage
                   );

  if (!EFI_ERROR (Status)) {
    AssertionType = EFI_TEST_ASSERTION_PASSED;
  } else {
    AssertionType = EFI_TEST_ASSERTION_FAILED;
  }

  StandardLib->RecordAssertion (
                 StandardLib,
                 AssertionType,
                 gEfiCompliantBbTestRequiredAssertionGuid004,
                 L"UEFI Compliant - LOADED_IMAGE protocol must exist",
                 L"%a:%d:Status - %r, Expected - %r",
                 __FILE__,
                 (UINTN)__LINE__,
                 Status,
                 EFI_SUCCESS
                 );

  //
  // Done
  //
  return EFI_SUCCESS;
}

EFI_STATUS
CheckDevicePathProtocol (
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  )
{
  EFI_STATUS                Status;
  EFI_DEVICE_PATH_PROTOCOL  *DevicePath;
  EFI_TEST_ASSERTION        AssertionType;

  //
  // Originally the test is designed to disconnect all EFI 1.10 drivers and
  // make sure at least one device path exists. But it may change the test
  // environment. So here we didn't disconnect all EFI 1.10 drivers.
  //

  //
  // Check the DEVICE_PATH protocol
  //
  Status = gtBS->LocateProtocol (
                   &gEfiDevicePathProtocolGuid,
                   NULL,
                   (VOID **)&DevicePath
                   );

  if (!EFI_ERROR (Status)) {
    AssertionType = EFI_TEST_ASSERTION_PASSED;
  } else {
    AssertionType = EFI_TEST_ASSERTION_FAILED;
  }

  StandardLib->RecordAssertion (
                 StandardLib,
                 AssertionType,
                 gEfiCompliantBbTestRequiredAssertionGuid005,
                 L"UEFI Compliant - DEVICE_PATH protocol must exist",
                 L"%a:%d:Status - %r, Expected - %r",
                 __FILE__,
                 (UINTN)__LINE__,
                 Status,
                 EFI_SUCCESS
                 );

  //
  // Done
  //
  return EFI_SUCCESS;
}

EFI_STATUS
CheckDecompressProtocol (
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  )
{
  EFI_STATUS                Status;
  EFI_DECOMPRESS_PROTOCOL   *Decompress;
  EFI_TEST_ASSERTION        AssertionType;

  //
  // Check the DECOMPRESS protocol
  //
  Status = gtBS->LocateProtocol (
                   &gEfiDecompressProtocolGuid,
                   NULL,
                   (VOID **)&Decompress
                   );

  if ((Status                 == EFI_SUCCESS) &&
      (Decompress->GetInfo    != NULL       ) &&
      (Decompress->Decompress != NULL       )) {
    AssertionType = EFI_TEST_ASSERTION_PASSED;
  } else {
    AssertionType = EFI_TEST_ASSERTION_FAILED;
  }

  StandardLib->RecordAssertion (
                 StandardLib,
                 AssertionType,
                 gEfiCompliantBbTestRequiredAssertionGuid006,
                 L"UEFI Compliant - DECOMPRESS protocol must exist",
                 L"%a:%d:Status - %r, Expected - %r",
                 __FILE__,
                 (UINTN)__LINE__,
                 Status,
                 EFI_SUCCESS
                 );

  //
  // Record the entire DECOMPRESS protocol
  //
  if (!EFI_ERROR (Status)) {
    StandardLib->RecordMessage (
                   StandardLib,
                   EFI_VERBOSE_LEVEL_DEFAULT,
                   L"  GetInfo    : %X\n"
                   L"  Decompress : %X\n",
                   Decompress->GetInfo,
                   Decompress->Decompress
                   );
  }

  //
  // Done
  //
  return EFI_SUCCESS;
}


EFI_STATUS
CheckDevicePathUtilityProtocol (
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  )
{
  EFI_STATUS                           Status;
  EFI_DEVICE_PATH_UTILITIES_PROTOCOL  *DPathUtility;
  EFI_TEST_ASSERTION                  AssertionType;

  //
  // Check the Device Path Utility protocol
  //
  Status = gtBS->LocateProtocol (
                   &gEfiDevicePathUtilitiesProtocolGuid,
                   NULL,
                   (VOID **)&DPathUtility
                   );

  if ((Status                                   == EFI_SUCCESS) &&
      (DPathUtility->GetDevicePathSize          != NULL       ) &&
      (DPathUtility->DuplicateDevicePath        != NULL       ) &&
      (DPathUtility->AppendDevicePath           != NULL       ) &&
      (DPathUtility->AppendDeviceNode           != NULL       ) &&
      (DPathUtility->AppendDevicePathInstance   != NULL       ) &&
      (DPathUtility->GetNextDevicePathInstance  != NULL       ) &&
      (DPathUtility->IsDevicePathMultiInstance  != NULL       ) &&
      (DPathUtility->CreateDeviceNode           != NULL       ))  {
    AssertionType = EFI_TEST_ASSERTION_PASSED;
  } else {
    AssertionType = EFI_TEST_ASSERTION_FAILED;
  }

  StandardLib->RecordAssertion (
                 StandardLib,
                 AssertionType,
                 gEfiCompliantBbTestRequiredAssertionGuid008,
                 L"UEFI Compliant - DevicePathUtility",
                 L"%a:%d:Status - %r, Expected - %r",
                 __FILE__,
                 (UINTN)__LINE__,
                 Status,
                 EFI_SUCCESS
                 );

  //
  // Record the entire EBC Interpreter protocol
  //
  if (!EFI_ERROR (Status)) {
    StandardLib->RecordMessage (
                   StandardLib,
                   EFI_VERBOSE_LEVEL_DEFAULT,
                   L"  GetDevicePathSize         : %X\n"
                   L"  DuplicateDevicePath       : %X\n"
                   L"  AppendDevicePath          : %X\n"
                   L"  AppendDeviceNode          : %X\n",
                   L"  AppendDevicePathInstance  : %X\n"
                   L"  GetNextDevicePathInstance : %X\n"
                   L"  IsDevicePathMultiInstance : %X\n"
                   L"  CreateDeviceNode          : %X\n",
                   DPathUtility->GetDevicePathSize,
                   DPathUtility->DuplicateDevicePath,
                   DPathUtility->AppendDevicePath,
                   DPathUtility->AppendDeviceNode,
                   DPathUtility->AppendDevicePathInstance,
                   DPathUtility->GetNextDevicePathInstance,
                   DPathUtility->IsDevicePathMultiInstance,
                   DPathUtility->CreateDeviceNode
                   );
  }
  //
  // Done
  //
  return EFI_SUCCESS;
}


EFI_STATUS
CheckGloballyDefinedVariables(
  IN EFI_STANDARD_TEST_LIBRARY_PROTOCOL   *StandardLib
  )
{

  EFI_STATUS            Status;
  EFI_TEST_ASSERTION    AssertionType;

  UINTN                 VariableNameSize;
  CHAR16                VariableName[MAX_BUFFER_SIZE];
  CHAR16                *VariableNamePtr;
  CHAR16                C;
  EFI_GUID              VendorGuid;
  UINT32                Index;
  UINT32                CharIndex;
  UINT32                Attribute;
  UINTN                 DataSize;
  VOID                  *Data;

  BOOLEAN               Found;
  BOOLEAN               Pass;

  //
  // Walk through the entire variable list
  //
  VariableName[0] = L'\0';

  DataSize        = 0;
  Data            = NULL;
  Pass            = TRUE;

  while (TRUE) {
    VariableNameSize = MAX_BUFFER_SIZE * sizeof (CHAR16);
    AssertionType    = EFI_TEST_ASSERTION_PASSED;
    Status = gtRT->GetNextVariableName (
                     &VariableNameSize,         // VariableNameSize
                     VariableName,              // VariableName
                     &VendorGuid                // VendorGuid
                     );

    if (EFI_ERROR(Status)) {
      break;
    }

    VariableNamePtr = VariableName;

    if ( SctCompareGuid (&VendorGuid, &gGlobalVariableGuid) == 0 ) {
      
      Found = FALSE;
      
      for (Index = 0; Index < GlobalVariableNum; Index++) {
        if ((SctStrCmp (VariableNamePtr, VariableArray[Index].Name) == 0)) {
          Found  = TRUE;
          Status = gtRT->GetVariable (
                            VariableName,
                            &gGlobalVariableGuid,
                            &Attribute,
                            &DataSize,
                            Data
                            );

          if (Status == EFI_BUFFER_TOO_SMALL) {
            if (Data != NULL) {
              gtBS->FreePool (Data);
            }
            gtBS->AllocatePool (
                    EfiBootServicesData,
                    DataSize, 
                    (VOID **) &Data
                    );
          
            Status = gtRT->GetVariable (
                             VariableName,
                             &gGlobalVariableGuid,
                             &Attribute,
                             &DataSize,
                             Data
                             );
          }
          
          gtBS->FreePool (Data);
          Data     = NULL;
          DataSize = 0;
          
          if (Attribute != VariableArray[Index].Attributes) {
            AssertionType   = EFI_TEST_ASSERTION_FAILED;
            //
            // Record the info, include variable name / attributes
            //
            StandardLib->RecordMessage (
                           StandardLib,
                           EFI_VERBOSE_LEVEL_DEFAULT,
                           L"VariableName: %s, VariableAttribute: 0x%08x, Correct Attribute: 0x%08x\n",
                           VariableName,
                           Attribute,
                           VariableArray[Index].Attributes
                           );
            break;
          } else {
            break;
          }
        } else if (SctStrnCmp (VariableNamePtr, L"Boot", 4) == 0) {
          if ((SctStrnCmp (VariableNamePtr, L"BootOrder", 9) == 0) ||
            (SctStrnCmp (VariableNamePtr, L"BootNext", 8) == 0) ||
            (SctStrnCmp (VariableNamePtr, L"BootCurrent", 11) == 0) ||
            (SctStrnCmp (VariableNamePtr, L"BootOptionSupport", 17) == 0)) {
            continue;
            }

          Found = TRUE;
          
          VariableNamePtr += 4;
          for (CharIndex = 0; CharIndex < 4; CharIndex++) {
            C = *VariableNamePtr;
            if ((C >= '0'  &&  C <= '9')  ||  (C >= 'A'  &&  C <= 'F')) {
              AssertionType = EFI_TEST_ASSERTION_PASSED;
            } else {
              AssertionType = EFI_TEST_ASSERTION_FAILED;
              break;
            }
            VariableNamePtr++;
          }
          
          if (AssertionType == EFI_TEST_ASSERTION_PASSED && *VariableNamePtr != L'\0') {
            AssertionType = EFI_TEST_ASSERTION_FAILED;
          }
          
          if (AssertionType == EFI_TEST_ASSERTION_FAILED) {
            //
            // Record the info, include variable name
            //
            StandardLib->RecordMessage (
                           StandardLib,
                           EFI_VERBOSE_LEVEL_DEFAULT,
                           L"VariableName: %s\n",
                           VariableName
                           );
            break;
          }

          if (AssertionType == EFI_TEST_ASSERTION_PASSED) {
            Status = gtRT->GetVariable (
                             VariableName,
                             &gGlobalVariableGuid,
                             &Attribute,
                             &DataSize,
                             Data
                             );

            if (Status == EFI_BUFFER_TOO_SMALL) {
              if (Data != NULL) {
                gtBS->FreePool (Data);
              }
              gtBS->AllocatePool (
                      EfiBootServicesData, 
                      DataSize, 
                      (VOID **) &Data
                      );
          
              Status = gtRT->GetVariable (
                               VariableName,
                               &gGlobalVariableGuid,
                               &Attribute,
                               &DataSize,
                               Data
                               );
            }
            gtBS->FreePool (Data);
            Data     = NULL;
            DataSize = 0;
            
            if (Attribute != VariableArray[1].Attributes) {
              AssertionType   = EFI_TEST_ASSERTION_FAILED;
              //
              // Record the info, include variable name / attributes
              //
              StandardLib->RecordMessage (
                             StandardLib,
                             EFI_VERBOSE_LEVEL_DEFAULT,
                             L"VariableName: %s, VariableAttribute: 0x%08x, Correct Attribute: 0x%08x\n",
                             VariableName,
                             Attribute,
                             VariableArray[1].Attributes
                             );
              break;
            } else {
              break;
            }
          }
        } else if (SctStrnCmp (VariableNamePtr, L"Driver", 6) == 0) {
          if (SctStrnCmp (VariableNamePtr, L"DriverOrder", 11) == 0) {
            continue;
          } 

          Found = TRUE;

          VariableNamePtr += 6;
          for (CharIndex = 0; CharIndex < 4; CharIndex++) {
            C = *VariableNamePtr;
            if ((C >= '0'  &&  C <= '9')  ||  (C >= 'A'  &&  C <= 'F')) {
              AssertionType = EFI_TEST_ASSERTION_PASSED;
            } else {
              AssertionType = EFI_TEST_ASSERTION_FAILED;
              break;
            }
            VariableNamePtr++;
          }

          if (AssertionType == EFI_TEST_ASSERTION_PASSED && *VariableNamePtr != L'\0') {
            AssertionType = EFI_TEST_ASSERTION_FAILED;
          }
          
          if (AssertionType == EFI_TEST_ASSERTION_FAILED) {
            //
            // Record the info, include variable name
            //
            StandardLib->RecordMessage (
                           StandardLib,
                           EFI_VERBOSE_LEVEL_DEFAULT,
                           L"VariableName: %s\n",
                           VariableName
                           );
            break;
          }
          
          if (AssertionType == EFI_TEST_ASSERTION_PASSED) {
            Status = gtRT->GetVariable (
                             VariableName,
                             &gGlobalVariableGuid,
                             &Attribute,
                             &DataSize,
                             Data
                             );

            if (Status == EFI_BUFFER_TOO_SMALL) {
              if (Data != NULL) {
                gtBS->FreePool (Data);
              }
              gtBS->AllocatePool (
                      EfiBootServicesData, 
                      DataSize, 
                      (VOID **) &Data
                      );
          
              Status = gtRT->GetVariable (
                               VariableName,
                               &gGlobalVariableGuid,
                               &Attribute,
                               &DataSize,
                               Data
                               );
            }

            gtBS->FreePool (Data);
            Data     = NULL;
            DataSize = 0;
            
            if (Attribute != VariableArray[15].Attributes) {
              AssertionType   = EFI_TEST_ASSERTION_FAILED;
              //
              // Record the info, include variable name / attributes
              //
              StandardLib->RecordMessage (
                             StandardLib,
                             EFI_VERBOSE_LEVEL_DEFAULT,
                             L"VariableName: %s, VariableAttribute: 0x%08x, Correct Attribute: 0x%08x\n",
                             VariableName,
                             Attribute,
                             VariableArray[15].Attributes
                             );
              break;
            } else {
              break;
            }
          }
        } else if (SctStrnCmp (VariableNamePtr, L"Key", 3) == 0) {

          Found = TRUE;

          VariableNamePtr += 3;
          for (CharIndex = 0; CharIndex < 4; CharIndex++) {
            C = *VariableNamePtr;
            if ((C >= '0'  &&  C <= '9')  ||  (C >= 'A'  &&  C <= 'F')) {
              AssertionType = EFI_TEST_ASSERTION_PASSED;
            } else {
              AssertionType = EFI_TEST_ASSERTION_FAILED;
              break;
            }
            VariableNamePtr++;
          }

          if (AssertionType == EFI_TEST_ASSERTION_PASSED && *VariableNamePtr != L'\0') {
            AssertionType = EFI_TEST_ASSERTION_FAILED;
          }
          
          if (AssertionType == EFI_TEST_ASSERTION_FAILED) {
            //
            // Record the info, include variable name
            //
            StandardLib->RecordMessage (
                           StandardLib,
                           EFI_VERBOSE_LEVEL_DEFAULT,
                           L"VariableName: %s\n",
                           VariableName
                           );
            break;
          }
          
          if (AssertionType == EFI_TEST_ASSERTION_PASSED) {
            Status = gtRT->GetVariable (
                             VariableName,
                             &gGlobalVariableGuid,
                             &Attribute,
                             &DataSize,
                             Data
                             );

            if (Status == EFI_BUFFER_TOO_SMALL) {
              if (Data != NULL) {
                gtBS->FreePool (Data);
              }
              gtBS->AllocatePool (
                      EfiBootServicesData, 
                      DataSize, 
                      (VOID **) &Data
                      );
          
              Status = gtRT->GetVariable (
                               VariableName,
                               &gGlobalVariableGuid,
                               &Attribute,
                               &DataSize,
                               Data
                               );
            }
            gtBS->FreePool (Data);
            Data     = NULL;
            DataSize = 0;
            
            if (Attribute != VariableArray[22].Attributes) {
              AssertionType   = EFI_TEST_ASSERTION_FAILED;
              //
              // Record the info, include variable name / attributes
              //
              StandardLib->RecordMessage (
                             StandardLib,
                             EFI_VERBOSE_LEVEL_DEFAULT,
                             L"VariableName: %s, VariableAttribute: 0x%08x, Correct Attribute: 0x%08x\n",
                             VariableName,
                             Attribute,
                             VariableArray[22].Attributes
                             );
              break;
            } else {
              break;
            }
          }
        } else if (SctStrnCmp (VariableNamePtr, L"SysPrep", 7) == 0) {

          Found = TRUE;

          VariableNamePtr += 7;
          for (CharIndex = 0; CharIndex < 4; CharIndex++) {
            C = *VariableNamePtr;
            if ((C >= '0'  &&  C <= '9')  ||  (C >= 'A'  &&  C <= 'F')) {
              AssertionType = EFI_TEST_ASSERTION_PASSED;
            } else {
              AssertionType = EFI_TEST_ASSERTION_FAILED;
              break;
            }
            VariableNamePtr++;
          }

          if (AssertionType == EFI_TEST_ASSERTION_PASSED && *VariableNamePtr != L'\0') {
            AssertionType = EFI_TEST_ASSERTION_FAILED;
          }
          
          if (AssertionType == EFI_TEST_ASSERTION_FAILED) {
            //
            // Record the info, include variable name
            //
            StandardLib->RecordMessage (
                           StandardLib,
                           EFI_VERBOSE_LEVEL_DEFAULT,
                           L"VariableName: %s\n",
                           VariableName
                           );
            break;
          }
          
          if (AssertionType == EFI_TEST_ASSERTION_PASSED) {
            Status = gtRT->GetVariable (
                             VariableName,
                             &gGlobalVariableGuid,
                             &Attribute,
                             &DataSize,
                             Data
                             );

            if (Status == EFI_BUFFER_TOO_SMALL) {
              if (Data != NULL) {
                gtBS->FreePool (Data);
              }
              gtBS->AllocatePool (
                      EfiBootServicesData, 
                      DataSize, 
                      (VOID **) &Data
                      );
          
              Status = gtRT->GetVariable (
                               VariableName,
                               &gGlobalVariableGuid,
                               &Attribute,
                               &DataSize,
                               Data
                               );
            }
            gtBS->FreePool (Data);
            Data     = NULL;
            DataSize = 0;
            
            if (Attribute != VariableArray[36].Attributes) {
              AssertionType   = EFI_TEST_ASSERTION_FAILED;
              //
              // Record the info, include variable name / attributes
              //
              StandardLib->RecordMessage (
                             StandardLib,
                             EFI_VERBOSE_LEVEL_DEFAULT,
                             L"VariableName: %s, VariableAttribute: 0x%08x, Correct Attribute: 0x%08x\n",
                             VariableName,
                             Attribute,
                             VariableArray[36].Attributes
                             );
              break;
            } else {
              break;
            }
          }
        } else if (SctStrnCmp (VariableNamePtr, L"PlatformRecovery", 16) == 0){ 

          Found = TRUE;

          VariableNamePtr += 16;
          for (CharIndex = 0; CharIndex < 4; CharIndex++) {
            C = *VariableNamePtr;
            if ((C >= '0'  &&  C <= '9')  ||  (C >= 'A'  &&  C <= 'F')) {
              AssertionType = EFI_TEST_ASSERTION_PASSED;
            } else {
              AssertionType = EFI_TEST_ASSERTION_FAILED;
              break;
            }
            VariableNamePtr++;
          }

          if (AssertionType == EFI_TEST_ASSERTION_PASSED && *VariableNamePtr != L'\0') {
            AssertionType = EFI_TEST_ASSERTION_FAILED;
          }
          
          if (AssertionType == EFI_TEST_ASSERTION_FAILED) {
            //
            // Record the info, include variable name
            //
            StandardLib->RecordMessage (
                           StandardLib,
                           EFI_VERBOSE_LEVEL_DEFAULT,
                           L"VariableName: %s\n",
                           VariableName
                           );
            break;
          }
          
          if (AssertionType == EFI_TEST_ASSERTION_PASSED) {
            Status = gtRT->GetVariable (
                             VariableName,
                             &gGlobalVariableGuid,
                             &Attribute,
                             &DataSize,
                             Data
                             );

            if (Status == EFI_BUFFER_TOO_SMALL) {
              if (Data != NULL) {
                gtBS->FreePool (Data);
              }
              gtBS->AllocatePool (
                      EfiBootServicesData, 
                      DataSize, 
                      (VOID **) &Data
                      );
          
              Status = gtRT->GetVariable (
                               VariableName,
                               &gGlobalVariableGuid,
                               &Attribute,
                               &DataSize,
                               Data
                               );
            }
            gtBS->FreePool (Data);
            Data     = NULL;
            DataSize = 0;
            
            if (Attribute != VariableArray[32].Attributes) {
              AssertionType   = EFI_TEST_ASSERTION_FAILED;
              //
              // Record the info, include variable name / attributes
              //
              StandardLib->RecordMessage (
                             StandardLib,
                             EFI_VERBOSE_LEVEL_DEFAULT,
                             L"VariableName: %s, VariableAttribute: 0x%08x, Correct Attribute: 0x%08x\n",
                             VariableName,
                             Attribute,
                             VariableArray[32].Attributes
                             );
              break;
            } else {
              break;
            }
          }
        } else {
          continue;
        }
        
      }  // End for loop 

      //
      // The Golabl Variable is not defined in Spec
      //
      if (Found == FALSE && AssertionType == EFI_TEST_ASSERTION_PASSED) {
        AssertionType = EFI_TEST_ASSERTION_FAILED;
        StandardLib->RecordMessage (
                       StandardLib,
                       EFI_VERBOSE_LEVEL_DEFAULT,
                       L"VariableName: %s  is not defined in the Spec\n",
                       VariableName
                       );
      }
    }// End if loop compare guid
    
    if (AssertionType == EFI_TEST_ASSERTION_FAILED) {
      StandardLib->RecordAssertion (
                     StandardLib,
                     AssertionType,
                     gEfiCompliantBbTestRequiredAssertionGuid009,
                     L"UEFI Compliant - Globally Defined Variables",
                     L"%a:%d, Illegal Variable : %s",
                     __FILE__,
                     (UINTN)__LINE__,
                     VariableName
                     );
      Pass = FALSE;
    }

  }// End while loop
  
  if (AssertionType == EFI_TEST_ASSERTION_PASSED && Pass == TRUE) {
    StandardLib->RecordAssertion (
                   StandardLib,
                   AssertionType,
                   gEfiCompliantBbTestRequiredAssertionGuid009,
                   L"UEFI Compliant - Globally Defined Variables",
                   L"%a:%d",
                   __FILE__,
                   (UINTN)__LINE__
                   ); 
  }
  //
  // Done
  //
  return EFI_SUCCESS;
}


EFI_STATUS
EFIAPI
ConformanceProfilesTableBbTest (
  IN EFI_BB_TEST_PROTOCOL              *This,
  IN VOID                              *ClientInterface,
  IN EFI_TEST_LEVEL                    TestLevel,
  IN EFI_HANDLE                        SupportHandle
  )
{
  EFI_STANDARD_TEST_LIBRARY_PROTOCOL *StandardLib;
  EFI_STATUS                         Status;
  EFI_CONFIGURATION_TABLE            *ConfigTable;
  UINTN                              Index;
  BOOLEAN                            Found;

  EFI_GUID                           ConformanceProfilesTableGuid = EFI_CONFORMANCE_PROFILES_TABLE_GUID;
  EFI_GUID                           UefiSpecProfileGuid          = EFI_CONFORMANCE_PROFILES_UEFI_SPEC_GUID;

  EFI_CONFORMANCE_PROFILES_TABLE     *Table;
  UINTN                              Count = 0;
  EFI_GUID                           *Profiles;

  BOOLEAN                            HasUefiSpecProfile;
  UINTN                              i, j;

  //
  // Locate Standard Test Library (if your module already has StandardLib as a global, use it instead)
  //
  Status = gBS->LocateProtocol (
                  &gEfiStandardTestLibraryGuid,
                  NULL,
                  (VOID **)&StandardLib
                  );
  if (EFI_ERROR (Status) || (StandardLib == NULL)) {
    return EFI_ABORTED;
  }


  //
  // Find EFI_CONFORMANCE_PROFILES_TABLE in system configuration tables
  //
  Found = FALSE;
  ConfigTable = gST->ConfigurationTable;

  for (Index = 0; Index < gST->NumberOfTableEntries; Index++) {
    if (SctCompareGuid (&ConfigTable[Index].VendorGuid, &ConformanceProfilesTableGuid) == 0) {
      Found = TRUE;
      break;
    }
  }

  //
  // Spec: Absence of this table indicates UEFI-spec conformance (equivalent to publishing with UEFI_SPEC profile GUID)
  //
  if (!Found) {
    StandardLib->RecordAssertion (
                  StandardLib,
                  EFI_TEST_ASSERTION_PASSED,
                  gEfiCompliantBbTestRequiredAssertionGuid011,
                  L"UEFI-Compliant - Conformance Profiles Table Presence Check",
                  L"Conformance Profiles Table is absent as UEFI 2.11 Section 4.6.4, absence indicates UEFI-spec conformance. No more checks can be executed"
                  );
    return EFI_SUCCESS;
  }

  //
  // Validate VendorTable pointer
  //
  if (ConfigTable[Index].VendorTable == NULL) {
    StandardLib->RecordAssertion (
                  StandardLib,
                  EFI_TEST_ASSERTION_FAILED,
                  gEfiCompliantBbTestRequiredAssertionGuid011,
                  L"UEFI-Compliant - Conformance Profiles Table VendorTable Pointer Validation",
                  L"EFI_CONFORMANCE_PROFILES_TABLE_GUID is present but VendorTable is NULL."
                  );
    return EFI_SUCCESS;
  }

  Table = (EFI_CONFORMANCE_PROFILES_TABLE *)ConfigTable[Index].VendorTable;

  //
  // Version must be 0x1 (UEFI 2.11 §4.6.4)
  //
  if (Table->Version != EFI_CONFORMANCE_PROFILES_TABLE_VERSION) {
    StandardLib->RecordAssertion (
                  StandardLib,
                  EFI_TEST_ASSERTION_FAILED,
                  gEfiCompliantBbTestRequiredAssertionGuid011,
                  L"UEFI-Compliant - Conformance Profiles Table Version Validation",
                  L"Table->Version is 0x%04x, expected 0x%04x.",
                  Table->Version,
                  EFI_CONFORMANCE_PROFILES_TABLE_VERSION
                  );
    return EFI_SUCCESS;
  }

  Count = (UINTN)Table->NumberOfProfiles;

  //
  // Guardrails: avoid excessive reads if firmware reports nonsense
  //
  if (Count > 256) {
    StandardLib->RecordAssertion (
                  StandardLib,
                  EFI_TEST_ASSERTION_FAILED,
                  gEfiCompliantBbTestRequiredAssertionGuid011,
                  L"UEFI-Compliant - Conformance Profiles Table Profile Count Validation",
                  L"NumberOfProfiles=%u is unreasonably large or invalid, refusing to iterate to avoid invalid memory access.",
                  (UINT32)Count
                  );
    return EFI_SUCCESS;
  }

  if (Count == 0) {
    //
    // Table exists but no profiles; spec doesn’t explicitly forbid, but it defeats the intent of “advertise conformance”.
    //
    StandardLib->RecordAssertion (
                  StandardLib,
                  EFI_TEST_ASSERTION_WARNING,
                  gEfiCompliantBbTestRequiredAssertionGuid011,
                  L"UEFI-Compliant - Conformance Profiles Table Empty Profile List Check",
                  L"NumberOfProfiles is 0. Consider omitting the table (absence already implies UEFI-spec conformance) or publishing at least EFI_CONFORMANCE_PROFILES_UEFI_SPEC_GUID."
                  );
    StandardLib->RecordAssertion (
                  StandardLib,
                  EFI_TEST_ASSERTION_PASSED,
                  gEfiCompliantBbTestRequiredAssertionGuid011,
                  L"UEFI-Compliant - Conformance Profiles Table Empty List Structure Validation",
                  L"Table present and Version is valid."
                  );
    return EFI_SUCCESS;
  }

  Profiles = (EFI_GUID *)((UINT8 *)Table + sizeof (UINT16) + sizeof (UINT16));

  HasUefiSpecProfile = FALSE;

  for (i = 0; i < Count; i++) {
    //
    // Validate GUID array: non-zero GUID, no duplicates; also track UEFI-spec profile presence
    //
    if (SctCompareGuid (&Profiles[i], &gEfiNullGuid) == 0) {
        StandardLib->RecordAssertion (
                    StandardLib,
                    EFI_TEST_ASSERTION_FAILED,
                    gEfiCompliantBbTestRequiredAssertionGuid011,
                    L"UEFI-Compliant - Conformance Profiles Table Non-Zero GUID Validation",
                    L"ConformanceProfiles[%u] is all-zero GUID (invalid).",
                    (UINT32)i
                    );
      return EFI_SUCCESS;
    }

    if (SctCompareGuid (&Profiles[i], &UefiSpecProfileGuid) == 0) {
      HasUefiSpecProfile = TRUE;
    }

    for (j = i + 1; j < Count; j++) {
      if (SctCompareGuid (&Profiles[i], &Profiles[j]) == 0) {
        StandardLib->RecordAssertion (
                      StandardLib,
                      EFI_TEST_ASSERTION_FAILED,
                      gEfiCompliantBbTestRequiredAssertionGuid011,
                      L"UEFI-Compliant - Conformance Profiles Table Profile GUID Uniqueness Validation",
                      L"Duplicate profile GUID found at indices %u and %u.",
                      (UINT32)i,
                      (UINT32)j
                      );
        return EFI_SUCCESS;
      }
    }
  }

  //
  // Structural checks passed
  //
  StandardLib->RecordAssertion (
                StandardLib,
                EFI_TEST_ASSERTION_PASSED,
                gEfiCompliantBbTestRequiredAssertionGuid011,
                L"UEFI-Compliant - Conformance Profiles Table Structure Validation",
                L"Table present; Version=0x%04x; NumberOfProfiles=%d; GUID list is well-formed.",
                Table->Version,
                (UINT32)Count
                );

  //
  // Recommended informational check
  //
  if (!HasUefiSpecProfile) {
    StandardLib->RecordAssertion (
                  StandardLib,
                  EFI_TEST_ASSERTION_WARNING,
                  gEfiCompliantBbTestRequiredAssertionGuid011,
                  L"UEFI-Compliant - Conformance Profiles Table UEFI Specification Profile Check",
                  L"Table does not include EFI_CONFORMANCE_PROFILES_UEFI_SPEC_GUID. Absence of the table is equivalent to publishing that profile; consider including it for clarity."
                  );
  }

  return EFI_SUCCESS;
}
