#include "D2BnCryptTypes.h"

extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned int nSize);
extern D2BnHashCtxStrc gatBnHashCtx[];                                                              // 0x00882760
void __stdcall BSHA_Transform(D2BnHashCtxStrc* pCtx);                                           // 0x00523AF0

static void __stdcall BSHA_Update(D2BnHashCtxStrc* pCtx, const void* pData, int nLength);

// 0x00524140
static void __stdcall BSHA_Update(D2BnHashCtxStrc* pCtx, const void* pData, int nLength)
{
    const int nOld = pCtx->nBitCountLo;
    const int nNew = nOld + nLength * 8;
    if (nNew < nOld)
        ++pCtx->nBitCountHi;
    pCtx->nBitCountHi += nLength >> 29;
    pCtx->nBitCountLo = nNew;
    if (nLength >= 64)
    {
        unsigned int nBlocks = (unsigned int)nLength >> 6;
        do
        {
            memcpy(pCtx->aBlock, pData, sizeof(pCtx->aBlock));
            BSHA_Transform(pCtx);
            pData = (const char*)pData + 64;
        } while (--nBlocks);
    }
}

void __fastcall BSHA_HashBlock(int nIndex, const void* pBlock, unsigned int* pDigest)
{
    D2BnHashCtxStrc* pCtx = &gatBnHashCtx[(nIndex)];
    BSHA_Update(pCtx, pBlock, 64);
    if (pDigest)
    {
        for (int i = 0; i < 5; ++i)
            pDigest[i] = gatBnHashCtx[nIndex].aState[i];
    }
}
