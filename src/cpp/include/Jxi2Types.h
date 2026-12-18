#ifndef _JXI2_TYPES_H
#define _JXI2_TYPES_H


#ifndef _WIN32 // Linux
#include "LinuxBaseTypes.h"
#endif


#ifdef _WIN32
typedef HANDLE JXI2_FILE_HANDLE;
#define INVALID_JXI2_FILE_HANDLE NULL
#else // Linux
typedef int JXI2_FILE_HANDLE;
#define INVALID_JXI2_FILE_HANDLE -1
#endif

typedef struct _DEVICE_PROPERTIES {
    JXI2_FILE_HANDLE FileHandle;
    PVOID Bar0Va;
#ifdef _WIN32
    TCHAR* DevicePath;
    TCHAR* DeviceName;
    TCHAR* DeviceLocation;
#else // Linux
    char *DevicePath;
    ULONG Bar0VaSize;
#endif
} DEVICE_PROPERTIES, *PDEVICE_PROPERTIES;

#define BAIL(_status, msg, ...) \
    status = _status; \
    wprintf(msg, ## __VA_ARGS__); \
    goto exit; \

#define BAIL_ON_STATUS(msg, ...) \
    if (status != JXI2_STATUS_OK) { \
        wprintf(msg, ## __VA_ARGS__); \
        goto exit; \
    } \

#define JXI2_FAILED(x) (x != JXI2_STATUS_OK)


#endif // _JXI2_TYPES_H