/* stdafx.h : include file for standard system include files,
 * or project specific include files that are used frequently, but
 * are changed infrequently
 */

#pragma once

#ifdef _WIN32
// Including SDKDDKVer.h defines the highest available Windows platform.
// If you wish to build your application for a previous Windows platform, include WinSDKVer.h and
// set the _WIN32_WINNT macro to the platform you wish to support before including SDKDDKVer.h.
#include <SDKDDKVer.h>

#define WIN32_LEAN_AND_MEAN // Exclude rarely-used stuff from Windows headers
#include <windows.h>
#include <SetupAPI.h>
#include <stdio.h>
#include <malloc.h>
#include <initguid.h>
#include <winioctl.h>
#else // Linux
#include "LinuxBaseTypes.h"
#include <mm_malloc.h>
#include <wchar.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#endif

#include "Jxi2PcieApi.h"
#include "DriverApi.h"
#include "Jxi2Types.h"
