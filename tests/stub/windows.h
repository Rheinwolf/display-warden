/*
 * A small stand-in for <windows.h>, so the pure logic in src/topology.c can also be tested with a
 * normal compiler on Linux or macOS (tests/run.sh). It copies only what topology.c uses, with the same
 * names and fields as the Windows SDK. On Windows the tests use the real header.
 */
#ifndef DW_STUB_WINDOWS_H
#define DW_STUB_WINDOWS_H

#include <stdint.h>
#include <stdio.h>
#include <wchar.h>

typedef uint32_t UINT32;
typedef int32_t  LONG;
typedef uint32_t DWORD;
typedef int      BOOL;
#define TRUE  1
#define FALSE 0

typedef struct { DWORD LowPart; LONG HighPart; } LUID;
typedef struct { LONG x, y; } POINTL;
typedef struct { LONG left, top, right, bottom; } RECT;

#define _snwprintf swprintf

#define DISPLAYCONFIG_PATH_ACTIVE           0x00000001
#define DISPLAYCONFIG_PATH_MODE_IDX_INVALID 0xffffffff

typedef enum {
    DISPLAYCONFIG_MODE_INFO_TYPE_SOURCE = 1,
    DISPLAYCONFIG_MODE_INFO_TYPE_TARGET = 2,
    DISPLAYCONFIG_MODE_INFO_TYPE_DESKTOP_IMAGE = 3
} DISPLAYCONFIG_MODE_INFO_TYPE;

typedef enum {
    DISPLAYCONFIG_ROTATION_IDENTITY = 1, DISPLAYCONFIG_ROTATION_ROTATE90 = 2,
    DISPLAYCONFIG_ROTATION_ROTATE180 = 3, DISPLAYCONFIG_ROTATION_ROTATE270 = 4
} DISPLAYCONFIG_ROTATION;

typedef struct { UINT32 Numerator, Denominator; } DISPLAYCONFIG_RATIONAL;

typedef struct {
    LUID adapterId;
    UINT32 id;
    UINT32 modeInfoIdx;
    UINT32 statusFlags;
} DISPLAYCONFIG_PATH_SOURCE_INFO;

typedef struct {
    LUID adapterId;
    UINT32 id;
    UINT32 modeInfoIdx;
    int outputTechnology;
    DISPLAYCONFIG_ROTATION rotation;
    int scaling;
    DISPLAYCONFIG_RATIONAL refreshRate;
    int scanLineOrdering;
    BOOL targetAvailable;
    UINT32 statusFlags;
} DISPLAYCONFIG_PATH_TARGET_INFO;

typedef struct {
    DISPLAYCONFIG_PATH_SOURCE_INFO sourceInfo;
    DISPLAYCONFIG_PATH_TARGET_INFO targetInfo;
    UINT32 flags;
} DISPLAYCONFIG_PATH_INFO;

typedef struct {
    UINT32 width, height;
    int pixelFormat;
    POINTL position;
} DISPLAYCONFIG_SOURCE_MODE;

typedef struct { unsigned char data[48]; } DISPLAYCONFIG_TARGET_MODE;

typedef struct {
    DISPLAYCONFIG_MODE_INFO_TYPE infoType;
    UINT32 id;
    LUID adapterId;
    union {
        DISPLAYCONFIG_TARGET_MODE targetMode;
        DISPLAYCONFIG_SOURCE_MODE sourceMode;
    };
} DISPLAYCONFIG_MODE_INFO;

#endif
