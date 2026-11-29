#include "SRP.h"
#include "D2BnCryptTypes.h"
#include "StormApi.h"
#include "StormApi2.h"
#include "BnclientApi.h"

#define rol(value, bits) _rotl(value, bits)

#define blk0(i) (block->l[i] = (rol(block->l[i],24)&0xFF00FF00)|(rol(block->l[i],8)&0x00FF00FF))

#define blk(i) (block->l[i&15] = rol(block->l[(i+13)&15]^block->l[(i+8)&15]^block->l[(i+2)&15]^block->l[i&15],1))

#define blkF(i) (block->l[i&15] = rol(block->l[(i+13)&15]^block2->l[(i+8)&15]^block2->l[(i+2)&15]^block->l[i&15],1))

#define R0(v,w,x,y,z,i) z+=((w&(x^y))^y)+blk0(i)+0x5A827999+rol(v,5);w=rol(w,30);

#define R1(v,w,x,y,z,i) z+=((w&(x^y))^y)+blk(i)+0x5A827999+rol(v,5);w=rol(w,30);

#define R4F(v,w,x,y,z,i) z+=(w^x^y)+blkF(i)+0xCA62C1D6+rol(v,5);w=rol(w,30);

#define R2(v,w,x,y,z,i) z+=(w^x^y)+blk(i)+0x6ED9EBA1+rol(v,5);w=rol(w,30);

#define R3(v,w,x,y,z,i) z+=(((w|x)&y)|(w&x))+blk(i)+0x8F1BBCDC+rol(v,5);w=rol(w,30);

#define R4(v,w,x,y,z,i) z+=(w^x^y)+blk(i)+0xCA62C1D6+rol(v,5);w=rol(w,30);

struct D2BigServerRecordStrc;

struct D2BigServerHandlesStrc;


struct D2BigServerRecordStrc
{
    unsigned char abSalt[0x20];
    unsigned char abVerifier[0x20];
    char szName[0x20];
    unsigned char abClientPublic[0x20];
    unsigned char abPrivate[0x20];
    unsigned char abServerPublic[0x20];
    unsigned char abKey[0x28];
    unsigned char abClientProof[0x14];
    unsigned char abServerProof[0x14];
};

extern "C" int __cdecl memcmp(const void* pBuffer1, const void* pBuffer2, unsigned int nSize);

struct D2BigServerHandlesStrc
{
    D2StormBigStrc* hClientPublic;
    D2StormBigStrc* hVerifier;
    D2StormBigStrc* hServerPublic;
    D2StormBigStrc* hPrivate;
};

unsigned char* __fastcall SHA_Interleave(unsigned char* pDest, const unsigned char* pData, unsigned int nSize); // 0x0052A120

extern "C" unsigned int __cdecl _rotl(unsigned int nValue, int nShift);

struct D2Blob32Strc
{
    unsigned char abData[0x20];
};

struct D2BigRecordStrc
{
    D2Blob32Strc tFirst;
    D2Blob32Strc tSecond;
    char szName[0x20];
    D2Blob32Strc tThird;
};

inline void* operator new(unsigned int nSize, void* pWhere) throw()
{
    return pWhere;
}

// 0x00528010
void D2BigPowModStrc::sub_00528010_PowMod(D2StormBigStrc* const& hExp, D2StormBigStrc* const& hResult)
{
// build: symbol ?BIGNUM_PowMod@* 0x0052A590
    BIGNUM_PowMod(hResult, hBase, hExp, hModulus);
}

// 0x005281D0
int D2BigPowModStrc::ComputeServerKey(D2StormBigStrc* const& hClientPublic, D2StormBigStrc* const& hServerPublic, D2StormBigStrc* const& hSecret, D2StormBigStrc* const& hVerifier, D2StormBigStrc* const& hKey)
{
    unsigned int nHash;
    sub_00528030_HashToUInt(hServerPublic, &nHash);
    const unsigned int nScrambler = nHash;
    if (!nScrambler)
        return 0;
// build: symbol ?BIGNUM_FromUnsigned@* 0x0052A240
    D2StormBigStrc* hTemp = BIGNUM_FromUnsigned(0);
// build: symbol ?BIGNUM_PowModUnsigned@* 0x0052A5B0
    BIGNUM_PowModUnsigned(hTemp, hVerifier, nScrambler, hModulus);
// build: symbol ?BIGNUM_MulMod@* 0x0052A560
    BIGNUM_MulMod(hTemp, hClientPublic, hTemp, hModulus);
// build: symbol ?BIGNUM_CompareUnsigned@* 0x0052A2F0
    if (BIGNUM_CompareUnsigned(hTemp, 1) <= 0)
    {
        GAME_DeleteBigNum(hTemp);
        return 0;
    }
    D2StormBigStrc* hCheck = BIGNUM_FromUnsigned(0);
// build: symbol ?BIGNUM_AddUnsigned@* 0x0052A370
    BIGNUM_AddUnsigned(hCheck, hTemp, 1);
// build: symbol ?BIGNUM_Compare@* 0x0052A2E0
    if (!BIGNUM_Compare(hCheck, hModulus))
    {
        GAME_DeleteBigNum(hCheck);
        GAME_DeleteBigNum(hTemp);
        return 0;
    }
    GAME_DeleteBigNum(hCheck);
    BIGNUM_PowMod(hKey, hTemp, hSecret, hModulus);
    GAME_DeleteBigNum(hTemp);
    return 1;
}

// 0x00528500
D2BigPairStrc::D2BigPairStrc()
{
    void* pMemory = SMemAlloc(sizeof(D2BigPowModStrc), ".\\SRP.cpp", 0x157, 0);
    pState = pMemory ? new (pMemory) D2BigPowModStrc : 0;
}

// 0x005284F0
int __fastcall SRP_IsStateValid(D2BigPowModStrc* pState)
{
    return pState->bValid != 0;
}

// 0x00528550
int D2BigPairStrc::ReadBoth(unsigned int* pnFirst, void* pFirst, unsigned int* pnSecond, void* pSecond)
{
    if (!pState->bValid)
        return 0;
// build: symbol ?BIGNUM_ToBinary@* 0x0052A2A0
    *pnFirst = BIGNUM_ToBinary(pState->hBase, pFirst, 0x20);
    *pnSecond = BIGNUM_ToBinary(pState->hModulus, pSecond, 0x20);
    return 1;
}

// 0x005285A0
int D2BigPairStrc::sub_005285A0_Init(int nSize1, const unsigned char* pData1, int nSize2, const unsigned char* pData2)
{
    if (pState->bValid)
    {
        GAME_DeleteBigNum(pState->hModulus);
        GAME_DeleteBigNum(pState->hBase);
    }
// build: symbol ?BIGNUM_FromBinary@* 0x0052A270
    pState->hBase = BIGNUM_FromBinary(pData1, nSize1);
    pState->hModulus = BIGNUM_FromBinary(pData2, nSize2);
    pState->bValid = 1;
    if (!SRP_IsStateValid(pState))
    {
        GAME_DeleteBigNum(pState->hModulus);
        GAME_DeleteBigNum(pState->hBase);
        pState->bValid = 0;
    }
    return pState->bValid;
}

// 0x00528660
void D2BigPairStrc::MakeVerifier(const char* szName, const char* szPassword, unsigned char* pSalt, unsigned char* pVerifier)
{
    sub_00527E70_RandomBytes(pSalt, 0x20);
    D2StormBigStrc* hExp;
    pState->sub_00527F40_ComputePrivateKey(pSalt, szName, szPassword, &hExp);
    D2StormBigStrc* hVerifier = BIGNUM_FromUnsigned(0);
    {
        D2StormBigStrc* hResult = hVerifier;
        pState->sub_00528010_PowMod(hExp, hResult);
    }
    BIGNUM_ToBinary(hVerifier, pVerifier, 0x20);
    GAME_DeleteBigNum(hExp);
    GAME_DeleteBigNum(hVerifier);
}

inline void D2BigPowModStrc::operator delete(void* pMemory)
{
    SMemFree(pMemory, "delete", -1, 0);
}

// 0x00528620
void D2BigPairStrc::sub_00528620_InitRandom(unsigned int nSeed)
{
    pState->sub_00527DD0_InitRandom(nSeed);
}

// 0x00528530
D2BigPairStrc::~D2BigPairStrc()
{
    if (pState)
    {
        delete pState;
    }
}

// 0x00528630
void D2BigPairStrc::sub_00528630_Release()
{
    if (pState->bValid)
    {
        GAME_DeleteBigNum(pState->hModulus);
        GAME_DeleteBigNum(pState->hBase);
    }
    pState->bValid = 0;
}

// 0x00528970
int __stdcall SRP_FillRecord(D2BigRecordStrc* pRecord, const char* szName, const D2Blob32Strc* pFirst, const D2Blob32Strc* pSecond, const D2Blob32Strc* pThird)
{
    SStrCopy(pRecord->szName, szName, 0x7FFFFFFF);
    pRecord->tFirst = *pFirst;
    pRecord->tSecond = *pSecond;
    pRecord->tThird = *pThird;
    D2StormBigStrc* hBig = BIGNUM_FromBinary(pThird, 0x20);
    const int nResult = BIGNUM_CompareUnsigned(hBig, 0);
    GAME_DeleteBigNum(hBig);
    return nResult == 1;
}

// 0x005289F0
void D2BigPairStrc::ComputeServerPublic(D2BigServerRecordStrc* pRecord)
{
    D2StormBigStrc* hVerifier = BIGNUM_FromBinary(pRecord->abVerifier, 0x20);
    sub_00527E70_RandomBytes(pRecord->abPrivate, 0x20);
    D2StormBigStrc* hPrivate = BIGNUM_FromBinary(pRecord->abPrivate, 0x20);
    D2StormBigStrc* hPublic = BIGNUM_FromUnsigned(0);
    BIGNUM_PowMod(hPublic, pState->hBase, hPrivate, pState->hModulus);
// build: symbol ?BIGNUM_Add@* 0x0052A350
    BIGNUM_Add(hPublic, hPublic, hVerifier);
    while (BIGNUM_Compare(hPublic, pState->hModulus) > 0)
// build: symbol ?BIGNUM_Sub@* 0x0052A3B0
        BIGNUM_Sub(hPublic, hPublic, pState->hModulus);
    GAME_DeleteBigNum(hPrivate);
    GAME_DeleteBigNum(hVerifier);
    BIGNUM_ToBinary(hPublic, pRecord->abServerPublic, 0x20);
    GAME_DeleteBigNum(hPublic);
}

// 0x00528C60
void D2BigPairStrc::ComputeServerProof(D2BigServerRecordStrc* pRecord)
{
    pState->sub_00528480_HashThreeBlocks(pRecord->abClientPublic, pRecord->abClientProof, pRecord->abKey, pRecord->abServerProof);
}

// 0x00528AC0
int D2BigPairStrc::VerifyClientProof(D2BigServerRecordStrc* pRecord, const unsigned char* pClientProof)
{
    unsigned char abKey[0x20];
    D2StormBigStrc* hKey = BIGNUM_FromUnsigned(0);
    D2BigServerHandlesStrc tHandles;
    tHandles.hVerifier = BIGNUM_FromBinary(pRecord->abVerifier, 0x20);
    tHandles.hPrivate = BIGNUM_FromBinary(pRecord->abPrivate, 0x20);
    tHandles.hServerPublic = BIGNUM_FromBinary(pRecord->abServerPublic, 0x20);
    tHandles.hClientPublic = BIGNUM_FromBinary(pRecord->abClientPublic, 0x20);
    pState->ComputeServerKey(tHandles.hClientPublic, tHandles.hServerPublic, tHandles.hPrivate, tHandles.hVerifier, hKey);
    GAME_DeleteBigNum(tHandles.hClientPublic);
    GAME_DeleteBigNum(tHandles.hServerPublic);
    GAME_DeleteBigNum(tHandles.hPrivate);
    GAME_DeleteBigNum(tHandles.hVerifier);
    const unsigned int nSize = BIGNUM_ToBinary(hKey, abKey, 0x20);
    GAME_DeleteBigNum(hKey);
    SHA_Interleave(pRecord->abKey, abKey, nSize);
    pState->sub_005282A0_ComputeProof(pRecord->szName, pRecord->abSalt, pRecord->abClientPublic, pRecord->abServerPublic, pRecord->abKey, pRecord->abClientProof);
    return memcmp(pRecord->abClientProof, pClientProof, sizeof(pRecord->abClientProof)) == 0;
}

#include "gen/data/Source/SRP/SRP.inc"
