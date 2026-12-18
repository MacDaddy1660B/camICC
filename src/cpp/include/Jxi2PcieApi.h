/*++
 
File Name:
    Jxi2PcieApi.h
 
 Abstract:
    The file contains the public definitions for interfacign with the JXI2 PCI
    SYNCCLOCK device.

Environment:
    User-mode

 --*/


#ifndef _JXI2_PCI_API_H
#define _JXI2_PCI_API_H


#include "Jxi2Status.h"
#ifdef _WIN32
#include <Windows.h>
#include <stdio.h>
#include <tchar.h>
#else // Linux
#if !defined(HANDLE)
typedef void* HANDLE;
#endif
#define _In_
#define _Out_
#define _Inout_
#endif


// For apps, do not define JXI2PCIEAPI_EXPORTS, so that the below functions 
// are imported.
#ifdef _WIN32
    #ifdef JXI2PCIEAPI_EXPORTS
    #define JXI2DIR __declspec(dllexport)
    #else
    #define JXI2DIR __declspec(dllimport)
    #endif
#else // Linux
#define JXI2DIR
#endif


#ifdef __cplusplus
extern "C" {
#endif

typedef struct JXI2_NOTIFICATION_HANDLE *PJXI2_NOTIFICATION_HANDLE;
typedef struct JXI2_IOCTL_PARAMS *PJXI2_IOCTL_PARAMS;

JXI2_STATUS
JXI2DIR
Jxi2OpenSyncclock(
    _Out_ HANDLE *Handle,
    _Out_ void **UserVa);
/*++

Routine Description:

    Initializes the given handle to open the SYNCCLOCK device and maps the 
    BAR0 region to the given parameter, which allows users access to the
    hardware registers. Jxi2CloseSyncclock must be called during cleanup 
    after a successful Jxi2OpenSyncclock invocation.

Arguments:

    Handle - Receives the opaque handle to be initialized and associated with
    the JXI2 PCI device.

    UserVa - Receives the virtual address of the mapped BAR0 region.

Return Value:

    JXI2_STATUS - JXI2_STATUS_OK indicates that device has been opened and that
    the mapped BAR0 region.  On failure, all state built up by this function 
    will be cleaned up on failure.

--*/

void
JXI2DIR
Jxi2CloseSyncclock(
    _Inout_ HANDLE Handle);
/*++

Routine Description:

    Cleans up all state set up by a successful Jxi2OpenSyncclock invocation 
    for the given device, including unregistering any outstanding 
    notifications and destroying the handle.

Arguments:

    Handle - Supplies the handle associated with the device to be cleaned up
    and destroyed.

--*/

JXI2_STATUS
JXI2DIR
Jxi2RegisterForNotification(
    _In_ HANDLE Handle,
    _Out_ PJXI2_NOTIFICATION_HANDLE *NotificationHandle);
/*++

Routine Description:

    Registers a "one-shot" notification for an interrupt.  Apps can wait for
    registered notifications by calling the corresponding wait function below.
    Notifications can be unregistered and cleaned up by calling the unregister 
    function or by closing the device. 

Arguments:

    Handle - Supplies the handle associated with the device.

    NotificationHandle - Receives the opaque handle of the notification to
    register.

Return Value:

    JXI2_STATUS - JXI2_STATUS_OK indicates that notification registration was
    successful.

--*/

JXI2_STATUS
JXI2DIR
Jxi2UnregisterNotification(
    _In_ HANDLE Handle,
    _Inout_ PJXI2_NOTIFICATION_HANDLE NotificationHandle);
/*++

Routine Description:

    Unregisters a notification.  All fired and unfired notifications are
    cleaned up when the device has been closed, so this calling this function
    may not be necessary.  If the app is registering multiple notifications,
    then the app should call this function every once in a while for
    performance reasons.

Arguments:

    Handle - Supplies the handle associated with the device.

    NotificationHandle - Supplies the handle of the notification to unregister.

Return Value:

    JXI2_STATUS - JXI2_STATUS_OK indicates that notification unregistration was
    successful.

--*/

JXI2_STATUS
JXI2DIR
Jxi2WaitForNotification(
    _In_ HANDLE Handle,
    _In_ PJXI2_NOTIFICATION_HANDLE NotificationHandle,
    _In_ unsigned int Timeout,
    _In_ BOOLEAN EnableMasterIntr);
/*++

Routine Description:

    Waits for the given notification to fire until a given time out, with the
    potential to enable interrupts as well.

Arguments:

    Handle - Supplies the handle associated with the device.

    NotificationHandle - Supplies the handle of the notification to wait on.

    Timeout - The time in milliseconds to wait for the notification to fire
    before giving up.  A value of 0 returns immediately, and a value of 
    INFINITE will return only when the notification has fired.

    EnableMasterIntr - Enables interrupts.  For single-threaded/process 
    scenarios, this should always be true.  For multi-threaded/process
    scenarios, users can treat one app as the master that is responsible for
    enabling interrupts (ie, pass EnableMasterIntr as True) and treat all 
    others as slaves (pass EnableMasterIntr as False).

Return Value:

    JXI2_STATUS - JXI2_STATUS_OK indicates that the notification fired,
    JXI2_STATUS_TIMEOUT indicates that the notification timed out, and
    JXI2_STATUS_CANCELED indicates that the wait was interrupted by a signal
    or error, and JXI2_STATUS_FAILED indicates a general failure on Windows and
    should be followed up with a call to GetLastError().

--*/

JXI2_STATUS
JXI2DIR
Jxi2SendIoMsg(
    _In_ HANDLE Handle,
    _In_ unsigned long IoControlCode,
    _Inout_ PJXI2_IOCTL_PARAMS IoctlParams);
/*++

Routine Description:

    Sends an IOCTL to the device's driver.  IOCTL codes are currently not 
    exposed.

Arguments:

    Handle - Supplies the handle associated with the device.

    IoControlCode - Supplies the message to send to the driver.

    IoctlParams - Supplies the input/output parameters to the driver.

Return Value:

    JXI2_STATUS - JXI2_STATUS_OK indicates that the IO message was successful.

--*/

#ifdef __cplusplus
};
#endif

#endif // _JXI2_PCI_API_H