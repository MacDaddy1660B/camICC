/*++

Module Name:

    public.h

Abstract:

    This module contains the common declarations shared by driver
    and user mode API.

Environment:

    User and Kernel

--*/


#ifndef _JXI2_PUBLIC_H
#define _JXI2_PUBLIC_H


#include "Jxi2Status.h"
#ifndef _WIN32 // Linux
#include "LinuxBaseTypes.h"
#endif

#ifdef _WIN32
// Define an Interface Guid so that app can find the device and talk to it.
// {1fc8181d-6e7e-4a03-acbc-6f409679c286}
DEFINE_GUID(GUID_DEVINTERFACE_PCIeDriver,
    0x1fc8181d,0x6e7e,0x4a03,0xac,0xbc,0x6f,0x40,0x96,0x79,0xc2,0x86);

#define GEN_IOCTL(idx) \
    (CTL_CODE(FILE_DEVICE_UNKNOWN, (0x800 + idx), METHOD_BUFFERED, FILE_ANY_ACCESS))
#else // Linux
#define GEN_IOCTL(idx) \
    (_IOWR('J', idx, JXI2_IOCTL_PARAMS)) // 0xc0304a00
#endif

#define JXI2_IOCTL_REGISTER_NOTIFICATION   (GEN_IOCTL(0))
#define JXI2_IOCTL_UNREGISTER_NOTIFICATION (GEN_IOCTL(1))
#define JXI2_IOCTL_NOTIFICATION_STATUS     (GEN_IOCTL(2))
#ifdef _WIN32
#define JXI2_IOCTL_BAR_MAP                 (GEN_IOCTL(3))
#define JXI2_IOCTL_BAR_UNMAP               (GEN_IOCTL(4))
#else // Linux
#define JXI2_IOCTL_WAIT_FOR_NOTIFICATION   (GEN_IOCTL(3))
#define JXI2_IOCTL_BAR_PROPERTIES          (GEN_IOCTL(4))
#endif
#define JXI2_IOCTL_ENABLE_INTERRUPTS       (GEN_IOCTL(5))

typedef struct JXI2_NOTIFICATION_HANDLE {
    HANDLE EventHandle;
    PVOID KernelContext;
} JXI2_NOTIFICATION_HANDLE, *PJXI2_NOTIFICATION_HANDLE;

#ifndef _WIN32
typedef struct _BAR_PROPERTIES {
    ULONG PhysicalAddress;
    ULONG Size;
    unsigned int Flags;
} BAR_PROPERTIES, *PBAR_PROPERTIES;
#endif

typedef struct JXI2_IOCTL_PARAMS {
    unsigned int IntegerValues[4];
    JXI2_STATUS Status;
    unsigned int Reserved; // padding
    union {
        long long Padding;
        PVOID BarVa;
        PJXI2_NOTIFICATION_HANDLE NotificationHandle;
#ifndef _WIN32 // Linux
        BAR_PROPERTIES BarProperties;
#endif
    } Value;
} JXI2_IOCTL_PARAMS, *PJXI2_IOCTL_PARAMS;


#endif // _JXI2_PUBLIC_H