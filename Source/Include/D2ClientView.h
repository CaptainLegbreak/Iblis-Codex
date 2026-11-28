#pragma once
// The client's map view (VIEW_CreateView): the view and clip rectangles, the scroll position, the lerp tables and
// the cell grid the wall, floor and light passes fill.

#include "D2Check.h"
#include "D2Win32Base.h"

struct D2TileLightNodeStrc;
struct D2UnitLightNodeStrc;
struct D2LightNodeStrc;

struct D2ViewCellStrc
{
    int unk0x00[2]; // 0x00
    int nX; // 0x08
    int nY; // 0x0C
    int unk0x10; // 0x10
    D2TileLightNodeStrc* pFadeList; // 0x14
    D2UnitLightNodeStrc* pUnitList; // 0x18
    D2LightNodeStrc* pLightList; // 0x1C
    D2TileLightNodeStrc* pList; // 0x20
};

struct D2ViewStrc
{
    unsigned int dwFlags; // 0x00
    tagRECT tViewRect; // 0x04
    tagRECT tClipRect; // 0x14
    int nPosX; // 0x24
    int nPosY; // 0x28
    void* pLerpRows; // 0x2C
    void* pLerpTable16; // 0x30
    void* pLerpTable32; // 0x34
    unsigned int dwDrawFlags; // 0x38
    char unk0x3C[0xEA9C - 0x3C]; // 0x3C
    int nUnk0xEA9C; // 0xEA9C
    int nOriginX; // 0xEAA0
    int nOriginY; // 0xEAA4
    D2ViewCellStrc* pCells; // 0xEAA8
    int nCellCount; // 0xEAAC
    unsigned int nSize; // 0xEAB0
    int nWidth; // 0xEAB4
    int nHeight; // 0xEAB8
};

D2_CHECK_SIZE(D2ViewCellStrc, 0x24);
D2_CHECK_SIZE(D2ViewStrc, 0xEABC);
