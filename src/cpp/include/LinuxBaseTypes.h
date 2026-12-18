#ifndef _JXI2_TYPES_H_
#define _JXI2_TYPES_H_


#ifdef __KERNEL__ // Driver
#include <linux/string.h>
#else // User mode
#include <string.h>
#include <unistd.h>
#include <linux/types.h>
#endif // __KERNEL__


#if !defined(VOID)
typedef void VOID;
typedef VOID *PVOID;
#endif

#if !defined(BOOLEAN)
typedef char BOOLEAN;
#endif

#if !defined(DWORD)
typedef unsigned int DWORD;
#endif

#if !defined(HANDLE)
typedef VOID* HANDLE;
typedef HANDLE* PHANDLE;
#endif

#ifndef NULL
#define NULL 0
#endif

#ifndef INVALID_HANDLE_VALUE
#define INVALID_HANDLE_VALUE ((HANDLE)(int *)-1)
#endif

#if !defined(TRUE)
#define TRUE 1
#define FALSE 0
#endif

#define _In_
#define _Out_
#define _Out_opt_
#define _Inout_

#ifdef __KERNEL__ // Driver
typedef s8  S8;
typedef u8  U8;
typedef s16 S16;
typedef u16 U16;
typedef s32 S32;
typedef u32 U32;
typedef s64 S64;
typedef u64 U64;
#else // User mode
typedef __s8  S8;
typedef __u8  U8;
typedef __s16 S16;
typedef __u16 U16;
typedef __s32 S32;
typedef __u32 U32;
typedef __s64 S64;
typedef __u64 U64;
#endif
typedef signed long   INT_PTR; // For 32/64-bit code compatability
typedef unsigned long UINT_PTR;
typedef int DRIVER_HANDLE; // Linux-specific driver handle

typedef unsigned long ULONG; // 4 bytes in 32-bit, 8 bytes in 64-bit
typedef signed long LONG;
typedef unsigned int UINT; // always 4 bytes
typedef signed int INT;
typedef unsigned char BYTE; // always 1 byte
typedef BYTE *PBYTE;

typedef struct list_head LIST_ENTRY;

typedef enum _BAR_FLAG {
    BAR_FLAG_MEM = (1 << 0),
    BAR_FLAG_IO = (1 << 1),
    BAR_FLAG_BELOW_1MB = (1 << 2),
    BAR_FLAG_32_BIT = (1 << 3),
    BAR_FLAG_64_BIT = (1 << 4),
    BAR_FLAG_PREFETCHABLE = (1 << 5),
    BAR_FLAG_UPPER_32 = (1 << 6),
    BAR_FLAG_PROBED = (1 << 7)
} BAR_FLAG;

#define RtlZeroMemory(dest, count) memset(dest, 0, count)
#define RtlCopyMemory(dest, src, count) memcpy(dest, src, count)
#define RtlFillMemory(dest, count, value) memset(dest, value, count)

#ifndef FIELD_OFFSET
#define FIELD_OFFSET(type, field) offsetof(type, field)
#endif

#ifndef __KERNEL__ // app code
#if !defined(PAGE_MASK)
#define PAGE_MASK (~(getpagesize() - 1))
#endif

#if !defined(PAGE_ALIGN)
#define PAGE_ALIGN(addr) (((addr) + getpagesize() - 1) & PAGE_MASK)
#endif
#endif // __KERNEL__

#define CloseHandle close


#endif //_JXI2_TYPES_H_