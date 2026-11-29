#include "FogApi.h"
#include "D2GfxApi.h"
#include "D2DrlgMaps.h"
#include "D2ClientView.h"
#include "D2Client.h"
extern "C" const char gszEmptyAssertText;                                                                   // 0x006CC837
extern "C" __declspec(noreturn) void __cdecl exit(int nCode);                                               // 0x00681E09
#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", sub_00408090(), line); exit(-1); }

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);                               // 0x006CC260

int __cdecl UI_GetPanelSlideMode();                                                                         // 0x0045AE90
int __cdecl DLIGHTMAP_GetRenderMode();                                                                                 // 0x00477730
void __fastcall SCMD_ReadGridCell(int nX, int nY, unsigned char* pC0, unsigned char* pC1, unsigned char* pC2, unsigned char* pC3); // 0x00475AA0
int __stdcall TILE_TileDrawLit(D2TileLibraryEntryStrc* pTile, int nX, int nY, unsigned int* pLight, int nGamma);   // 0x004F6920
int __stdcall TILE_TileDrawTrans(D2TileLibraryEntryStrc* pTile, int nX, int nY, unsigned int* pLight, int nGamma, unsigned char nAlpha); // 0x004F6950

extern unsigned int gaLightSampleCounts[];                                                           // 0x006DB9D8
extern D2LightOffsetsStrc gaLightOffsetsB[];                                                         // 0x0072A9E8
extern D2LightOffsetsStrc gaLightOffsetsA[];                                                         // 0x0072ABC8

// build: symbol ?WALL2_GetLightOffsets@* 0x004DEDB0
static inline D2LightOffsetsStrc* __stdcall WALL2_GetLightOffsets(D2TileLibraryEntryStrc* pTile, unsigned int* pCount, int bAlternate)
{
    *pCount = gaLightSampleCounts[pTile->nLightDirection];
    if (bAlternate)
        return &gaLightOffsetsA[pTile->nLightDirection];
    return &gaLightOffsetsB[pTile->nLightDirection];
}

// 0x004DEF80
void __stdcall DWALL_DrawCellTiles(D2ViewCellStrc* pCell, int nPass, D2ViewStrc* pView)
{
    const int nGamma = UI_GetPanelSlideMode();
    const int bPerspective = D2GFX_CheckPerspective();
    const int nDetail = DLIGHTMAP_GetRenderMode();
    const unsigned int dwTick = GetTickCount();
    const int bFade = nDetail >= 4;
    D2_ASSERT(nPass == 0 || nPass == 1, 0xF3);

    for (D2ViewNodeStrc* pNode = pCell->pWallList; pNode; pNode = pNode->pNext)
    {
        D2DrlgTileDataStrc* ptTile = pNode->pTileData;
        D2_ASSERT(ptTile->nTileType != 0xF, 0xF9);

        const unsigned int dwFade = ptTile->dwPopFlags;
        if (dwFade & 2)
        {
            if (bFade)
            {
                if (dwTick < ptTile->nPopTick)
                {
                    ptTile->nRed = ptTile->nGreen + (ptTile->nBlue - ptTile->nGreen) * (int)(dwTick - ptTile->nPopTick + 500) / 500;
                }
                else
                {
                    unsigned char* pAlpha = &ptTile->nRed;
                    *pAlpha = ptTile->nBlue;
                    ptTile->dwPopFlags = dwFade & ~2;
                }
            }
            else
            {
                unsigned char* pAlpha = &ptTile->nRed;
                *pAlpha = ptTile->nBlue;
                ptTile->dwPopFlags = dwFade & ~2;
            }

            if (!ptTile->nRed)
                ptTile->dwFlags |= 0x400;
            else
                ptTile->dwFlags &= ~0x400;
        }

        if ((ptTile->dwPopFlags & 4) && dwTick >= ptTile->nPopTick)
        {
            ptTile->dwPopFlags &= ~4;
            ptTile->dwFlags |= 8;
        }

        if (!(ptTile->dwFlags & 0x408) && nPass != ((ptTile->dwFlags & 0x1C000) != 0))
        {
            unsigned int nCount;
            const D2LightOffsetsStrc* pOffsets = WALL2_GetLightOffsets(ptTile->pTile, &nCount, ptTile->dwPopFlags & 1);
            unsigned int aLight[8];
            for (unsigned int i = 0; i < nCount; ++i)
            {
                unsigned char nC0, nC1, nC2, nC3;
                SCMD_ReadGridCell(pNode->nX + 8 * pOffsets->aOffset[i].nX, pNode->nY + 8 * pOffsets->aOffset[i].nY, &nC0, &nC1, &nC2, &nC3);
                nC0 = nC0 > 0 ? nC0 : 0;
                aLight[i] = (((((nC3 << 8) | nC2) << 8) | nC1) << 8) | nC0;
            }

            const unsigned char nAlpha = ptTile->nRed;
            int nX;
            int nY;
            if (bPerspective)
            {
                nX = pNode->nX;
                nY = pNode->nY;
            }
            else
            {
                nX = pView->tViewRect.left - pView->nPosX + ptTile->nWidth;
                nY = ptTile->nHeight - pView->nPosY + pView->tViewRect.top;
            }

            int bDrawn;
            if (nAlpha != 0xFF)
                bDrawn = TILE_TileDrawTrans(ptTile->pTile, nX, nY, aLight, nGamma, nAlpha);
            else
                bDrawn = TILE_TileDrawLit(ptTile->pTile, nX, nY, aLight, nGamma);

            if (bDrawn)
                ptTile->dwFlags |= 0x20000;
        }
    }
}
