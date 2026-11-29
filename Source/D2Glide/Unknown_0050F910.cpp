#include "D2Glide.h"
#include "D2GfxTypes.h"
#include "D2GlideTypes.h"
#include "D2Win32Types.h"
#include "FogApi.h"
#include "D2SoundApi.h"
#include "StormApi2.h"
#include "D2DDrawApi.h"
#include "D2DrlgMaps.h"

extern int gbRenderPaused; // 0x007C9144
extern int gnRenderWidth; // 0x007C9138

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject); // 0x006CC134
extern "C" __declspec(dllimport) long __stdcall DispatchMessageA(const tagMSG* pMsg); // 0x006CC478
extern "C" __declspec(dllimport) int __stdcall PeekMessageA(tagMSG* pMsg, void* hWnd, unsigned int uMsgFilterMin, unsigned int uMsgFilterMax, unsigned int wRemoveMsg); // 0x006CC480
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds); // 0x006CC258
extern "C" __declspec(dllimport) int __stdcall TranslateMessage(const tagMSG* pMsg); // 0x006CC47C
extern void (__stdcall* gpfnGrTexDownloadMipMap)(int nTmu, int nStartAddress, int nEvenOdd, D2GrTexInfoStrc* pInfo); // 0x0087EAB8
extern void (__stdcall* gpfnGrTexSource)(int nTmu, int nStartAddress, int nEvenOdd, D2GrTexInfoStrc* pInfo); // 0x0087EB98

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", sub_00408090(), line); exit(-1); }

struct D2DDrawSurfaceStrc;

extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize); // 0x00681EF0

extern D2GrTexInfoStrc gtGlideTileTexInfo; // 0x0072F6A8

extern D2GlideTileCacheStrc gtGlideTileCache; // 0x0087EB48

extern int gnGlideTileTmu; // 0x00880BF8

extern unsigned char* gpGlideTileDecodeBuffer; // 0x00880BFC

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(); // 0x006CC260

extern "C" __declspec(dllimport) D2BinkStrc* __stdcall BinkOpen(void* hFile, unsigned int nFlags); // 0x006CC5B8

extern "C" __declspec(dllimport) int __stdcall BinkWait(D2BinkStrc* pBink); // 0x006CC5C8

extern "C" __declspec(dllimport) void __stdcall BinkClose(D2BinkStrc* pBink); // 0x006CC5CC

extern "C" __declspec(dllimport) unsigned int __stdcall BinkDDSurfaceType(D2DDrawSurfaceStrc* pSurface); // 0x006CC5D0

extern "C" __declspec(dllimport) int __stdcall BinkSetSoundSystem(void* pfOpen, unsigned long nParam); // 0x006CC5D4

extern "C" __declspec(dllimport) void* __stdcall BinkOpenDirectSound(unsigned long nParam); // 0x006CC5D8

void __cdecl GLIDE_DrawVideoFrame(); struct D2CriticalSectionStrc;
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(D2CriticalSectionStrc* pCriticalSection); // 0x006CC214
extern "C" __declspec(dllimport) void __stdcall BinkNextFrame(D2BinkStrc* pBink); // 0x006CC5BC
extern "C" __declspec(dllimport) int __stdcall BinkCopyToBuffer(D2BinkStrc* pBink, void* pDest, int nDestPitch, unsigned int nDestHeight, unsigned int nDestX, unsigned int nDestY, unsigned int nFlags); // 0x006CC5C0
extern "C" __declspec(dllimport) int __stdcall BinkDoFrame(D2BinkStrc* pBink); // 0x006CC5C4
extern D2CriticalSectionStrc* gpRenderCriticalSection; // 0x007C9134
extern int gbSurfaceActive_007C9140; // 0x007C9140

extern int gnRenderHeight; // 0x007C913C

extern D2DDrawSurfaceStrc* gpDDrawPrimarySurface; // 0x00881278

extern tagPALETTEENTRY gaDDrawSavedPalette[256]; // 0x00880D40

extern D2GrTexInfoStrc gtGlideFloorTexInfo; // 0x0072F6BC
extern unsigned char* gpGlideFloorDecodeBuffer; // 0x00880C00

// Kept noinline: a static whose callers here pass its arguments in registers (the #368 case).

extern D2GlideFloorCacheStrc gtGlideFloorCache; // 0x0087EB68

extern "C" __declspec(noreturn) void __cdecl exit(int nCode);
extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize);

void __fastcall GLFLOORCACHE_FloorCacheRemove(D2GlideFloorCacheStrc* pCache, int nIndex); // 0x0050F750

// build: symbol ?GLSUBTILECACHE_FloorCacheAppendFree@* 0x0050F4F0

// build: symbol ?GLSUBTILECACHE_FloorCachePopFree@* 0x0050F540

// 0x0050F910
static void GLIDE_DecodeTileRuns(const unsigned char* pData, unsigned char* pDst)
{
    int nRows = 0x20;
    unsigned char* pRow = pDst;
    unsigned char* p = pDst;
    const unsigned char* pSrc = pData;
    memset(pDst, 0, 0x400);

    do
    {
        const unsigned char nGap = *pSrc++;
        unsigned char nCount = *pSrc++;
        if (!nGap && !nCount)
        {
            --nRows;
            pRow += 0x20;
            p = pRow;
        }
        else
        {
            p += nGap;
            while (nCount--)
            {
                *p++ = *pSrc++;
            }
        }
    }
    while (nRows);
}
// 0x0050F980
void __stdcall GLVERTEX_DecodeTileBlocks(D2TileLibraryEntryStrc* pTile, unsigned char* pDst)
{
    memset(pDst, 0, 0x8000);

    for (int i = 0; i < pTile->nBlocks; ++i)
    {
        const D2GlideTileStrc* pBlock = &pTile->pBlocks[i];
        unsigned char* p = pBlock->nPosX + ((pBlock->nPosY << 8) + pDst);
        const unsigned short nFormat = pBlock->nFormat;
        if (!(nFormat & 1))
        {
            continue;
        }

        if (nFormat & 4)
        {
            const unsigned char* pSrc = pBlock->pData;
            int nRows = 15;
            unsigned char* pRow = p;
            do
            {
                const unsigned char nGap = *pSrc++;
                unsigned char nCount = *pSrc++;
                if (!nGap && !nCount)
                {
                    --nRows;
                    pRow += 0x100;
                    p = pRow;
                }
                else
                {
                    p += nGap;
                    while (nCount--)
                    {
                        *p++ = *pSrc++;
                    }
                }
            }
            while (nRows);
        }
        else
        {
            const unsigned char* pSrc = pBlock->pData;
            p += 0x0E;
            int nLength = 4;
            D2_ASSERT(pSrc, 0xA8);
            D2_ASSERT(pDst, 0xA9);
            for (int nRow = 0; nRow < 15; ++nRow)
            {
                memcpy(p, pSrc, nLength);
                pSrc += nLength;
                if (nRow < 7)
                {
                    p += 0xFE;
                    nLength += 4;
                }
                else
                {
                    p += 0x102;
                    nLength -= 4;
                }
            }
        }
    }
}

// 0x0050FAD0
int __fastcall GLTEXTURECACHE_BindFloorTexture(D2TileLibraryEntryStrc* pTile)
{
    int bResult = 0;
    if (D2CMPTileValidate(pTile, 1, 0))
    {
        D2_ASSERT(pTile->nCacheIndex >= 0, 0xD8);
        int nTexAddress;
        if (pTile->nCacheIndex == 0)
        {
            GLVERTEX_DecodeTileBlocks(pTile, gpGlideFloorDecodeBuffer);
            pTile->nCacheIndex = GLFLOORCACHE_FloorCacheAdd(&gtGlideFloorCache);
            const int nEntry = pTile->nCacheIndex - 1;
            D2_ASSERT(nEntry >= 0, 0xE5);
            D2_ASSERT(nEntry < gtGlideFloorCache.nCount, 0xE6);
            gtGlideFloorCache.pEntries[pTile->nCacheIndex - 1].pTile = pTile;
            nTexAddress = gtGlideFloorCache.pEntries[pTile->nCacheIndex - 1].nAddress;
            gpfnGrTexDownloadMipMap(gnGlideTileTmu, nTexAddress, 3, &gtGlideFloorTexInfo);
        }
        else
        {
            GLFLOORCACHE_FloorCacheTouch(&gtGlideFloorCache, pTile->nCacheIndex);
            nTexAddress = gtGlideFloorCache.pEntries[pTile->nCacheIndex - 1].nAddress;
        }
        gpfnGrTexSource(gnGlideTileTmu, nTexAddress, 3, &gtGlideFloorTexInfo);
        GLCORE_SetTextureCombineMode(gnGlideTileTmu);
        bResult = 1;
    }
    return bResult;
}

D2GlideTileCacheStrc gtGlideTileCache; // 0x0087EB48

int gnGlideTileTmu; // 0x00880BF8

// 0x0050FBD0
void __fastcall GLIDE_BindTileTexture(D2GlideTileStrc* pTile)
{
    D2_ASSERT(pTile->nCacheIndex >= 0, 0x105);

    int nTexAddress;
    if (pTile->nCacheIndex == 0)
    {
        GLIDE_DecodeTileRuns(pTile->pData, gpGlideTileDecodeBuffer);
        pTile->nCacheIndex = GLSUBTILECACHE_TileCacheAdd(&gtGlideTileCache);
        const int nEntry = pTile->nCacheIndex - 1;
        D2_ASSERT(nEntry >= 0, 0x112);
        D2_ASSERT(nEntry < gtGlideTileCache.nCount, 0x113);
        gtGlideTileCache.pEntries[pTile->nCacheIndex - 1].pTile = pTile;
        nTexAddress = gtGlideTileCache.pEntries[pTile->nCacheIndex - 1].nAddress;
// build: symbol ?gpfnGrTexDownloadMipMap@* 0x0087EAB8
        gpfnGrTexDownloadMipMap(gnGlideTileTmu, nTexAddress, 3, &gtGlideTileTexInfo);
    }
    else
    {
        GLSUBTILECACHE_TileCacheTouch(&gtGlideTileCache, pTile->nCacheIndex);
        nTexAddress = gtGlideTileCache.pEntries[pTile->nCacheIndex - 1].nAddress;
    }

// build: symbol ?gpfnGrTexSource@* 0x0087EB98
    gpfnGrTexSource(gnGlideTileTmu, nTexAddress, 3, &gtGlideTileTexInfo);
    GLCORE_SetTextureCombineMode(gnGlideTileTmu);
}

// 0x0050FCB0
void __fastcall GLFLOORCACHE_ReleaseTileCache(D2TileLibraryEntryStrc* pTile)
{
    if (pTile->nCacheIndex > 0)
    {
        GLFLOORCACHE_FloorCacheRemove(&gtGlideFloorCache, (short)(pTile->nCacheIndex - 1));
    }

    for (int i = 0; i < pTile->nBlocks; ++i)
    {
        if (pTile->pBlocks[i].nCacheIndex > 0)
        {
            GLSUBTILECACHE_TileCacheRelease(&gtGlideTileCache, (short)(pTile->pBlocks[i].nCacheIndex - 1));
        }
    }
}

D2GrTexInfoStrc gtGlideTileTexInfo = { 5, 5, 0, 5 }; // 0x0072F6A8

unsigned int gnGlideBinkX; // 0x00880C08

D2BinkStrc* gpGlideBink; // 0x00880C0C

int gbGlideBinkDone; // 0x00880C18

unsigned long gdwGlideBinkAbortTick; // 0x00880C1C

// 0x0050FD10
void __cdecl GLIDE_DrawVideoFrame()
{
    if (!gbSurfaceActive_007C9140)
        return;
    BinkDoFrame(gpGlideBink);
    D2_ASSERT(gpRenderCriticalSection, 0x39);
    EnterCriticalSection(gpRenderCriticalSection);
    D2GrLfbInfoStrc info = { sizeof(D2GrLfbInfoStrc) };
    if (gpfnGrLfbLock(1, 0, 5, 0, 0, &info))
    {
        BinkCopyToBuffer(gpGlideBink, info.lfbPtr, info.strideInBytes, gpGlideBink->nHeight, gnGlideBinkX, gnGlideBinkY, gnGlideBinkFlags);
        gpfnGrLfbUnlock(1, 0);
    }
    LeaveCriticalSection(gpRenderCriticalSection);
    if (gpGlideBink->nFrameNum == gpGlideBink->nFrames)
    {
        gbGlideBinkDone = 1;
        return;
    }
    BinkNextFrame(gpGlideBink);
}

// 0x0050FDF0
void __fastcall GLIDE_PlayVideoFile(const char* szFile, int nMode, void (__cdecl* pfCallback)())
{
    int bAbort = 0;
    gbGlideBinkDone = 0;
    if (gpGlideBink)
    {
        return;
    }
// build: symbol ?gbRenderPaused@* 0x007C9144
    if (gbRenderPaused)
    {
        return;
    }

    gnGlideBinkFlags = 2;
    BinkSetSoundSystem(BinkOpenDirectSound, 0);
    int nScope = 4;
// build: symbol ?FOG_UseDirect@* 0x00406D20
    if (FOG_UseDirect())
    {
        nScope = 5;
    }

    void* hFile;
    SFileOpenFileEx(0, szFile, nScope, &hFile);
    if (!hFile)
    {
        goto OpenFailed;
    }

    unsigned int nFlags;
    nFlags = 0x800000;
    switch (nMode)
    {
    case 1:
        nFlags = 0x30800000;
        break;
    case 2:
        nFlags = 0x10800000;
        break;
    case 3:
        nFlags = 0x40800000;
        break;
    }
    gpGlideBink = BinkOpen(hFile, nFlags);
    if (!gpGlideBink)
    {
        CloseHandle(hFile);
OpenFailed:
        if (gpGlideBink)
        {
            BinkClose(gpGlideBink);
            gpGlideBink = 0;
        }
        return;
    }

// build: symbol ?gnRenderWidth@* 0x007C9138
    gnGlideBinkX = (gnRenderWidth - gpGlideBink->nWidth) >> 1;
    if (gnGlideBinkX & 3)
    {
        gnGlideBinkX = (gnGlideBinkX | 3) + 1;
    }
    gnGlideBinkY = (gnRenderHeight - gpGlideBink->nHeight) >> 1;
    {
        const unsigned long dwEnd = GetTickCount() + 500;
        for (;;)
        {
            if (gbGlideBinkDone && GetTickCount() >= dwEnd)
            {
                break;
            }
            if (gbRenderPaused)
            {
                break;
            }
            if (pfCallback)
            {
                pfCallback();
            }
            if (bAbort)
            {
                break;
            }

            tagMSG tMsg;
            if (PeekMessageA(&tMsg, 0, 0, 0, 1))
            {
                switch (tMsg.message)
                {
                case 0x12:
                    gbGlideBinkDone = 1;
                    break;
                case 0x102:
                case 0x201:
                case 0x204:
                case 0x207:
                    bAbort = 1;
                    gdwGlideBinkAbortTick = GetTickCount();
                    break;
                }
                TranslateMessage(&tMsg);
                DispatchMessageA(&tMsg);
            }
            else if (!BinkWait(gpGlideBink))
            {
                GLIDE_DrawVideoFrame();
            }
            else
            {
                Sleep(1);
            }
        }
    }

    if (gpGlideBink)
    {
        D2SOUNDSMP_SetMasterVolume(0);
        BinkClose(gpGlideBink);
        CloseHandle(hFile);
        D2SOUNDSMP_SetMasterVolume(0xFF);
        gpGlideBink = 0;
    }
}

