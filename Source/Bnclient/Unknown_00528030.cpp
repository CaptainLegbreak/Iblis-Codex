#include "Bnclient.h"
#include "D2BnCryptTypes.h"

unsigned char* __fastcall SHA_Interleave(unsigned char* pDest, const unsigned char* pData, unsigned int nSize); // 0x0052A120

// 0x00528030
void D2BigPowModStrc::sub_00528030_HashToUInt(D2StormBigStrc* const& hBig, unsigned int* pValue)
{
    unsigned char abBuffer[0x20];
    D2SrpSha1ContextStrc tContext;
    unsigned char abDigest[20];
// build: symbol ?BIGNUM_ToBinary@* 0x0052A2A0
    const unsigned int nSize = BIGNUM_ToBinary(hBig, abBuffer, 0x20);
// build: symbol ?SHA_Init@* 0x00529F50
    SHA_Init(&tContext);
// build: symbol ?SHA_Update@* 0x00529F80
    SHA_Update(&tContext, abBuffer, nSize);
// build: symbol ?SHA_Final@* 0x0052A040
    SHA_Final(abDigest, &tContext);
    *pValue = ((((abDigest[0] << 8) | abDigest[1]) << 8 | abDigest[2]) << 8) | abDigest[3];
}

// 0x00528480
void __stdcall sub_00528480_HashThreeBlocks(const unsigned char* pFirst, const unsigned char* pSecond, const unsigned char* pThird, unsigned char* pDigest)
{
    D2SrpSha1ContextStrc tContext;
    SHA_Init(&tContext);
    SHA_Update(&tContext, pFirst, 0x20);
    SHA_Update(&tContext, pSecond, 0x14);
    SHA_Update(&tContext, pThird, 0x28);
    SHA_Final(pDigest, &tContext);
}

// 0x00528760
int D2BigPairStrc::sub_00528760_ComputeLoginProof(D2BigLoginRecordStrc* pRecord, const unsigned char* pSalt, const unsigned char* pServerPublic)
{
    unsigned char abKey[0x20];
// build: symbol ?BIGNUM_FromBinary@* 0x0052A270
    D2StormBigStrc* hPublic = BIGNUM_FromBinary(pServerPublic, 0x20);
    D2StormBigStrc* hPublicRef = hPublic;
// build: symbol ?BIGNUM_CompareUnsigned@* 0x0052A2F0
    if (BIGNUM_CompareUnsigned(hPublic, 0) != 1)
    {
        GAME_DeleteBigNum(hPublic);
        return 0;
    }
    D2StormBigStrc* hExp;
    pState->sub_00527F40_ComputePrivateKey(pSalt, pRecord->szName, pRecord->szPassword, &hExp);
// build: symbol ?BIGNUM_FromUnsigned@* 0x0052A240
    D2StormBigStrc* hKey = BIGNUM_FromUnsigned(0);
    D2StormBigStrc* hKeyRef = hKey;
    D2StormBigStrc* hSecret = BIGNUM_FromBinary(pRecord->abPrivate, 0x20);
    const int nResult = pState->sub_005280C0_ComputeSessionKey(hSecret, hPublicRef, hExp, hKeyRef);
    GAME_DeleteBigNum(hSecret);
    GAME_DeleteBigNum(hPublicRef);
    GAME_DeleteBigNum(hExp);
    if (!nResult)
    {
        GAME_DeleteBigNum(hKey);
        return 0;
    }
    const unsigned int nSize = BIGNUM_ToBinary(hKey, abKey, 0x20);
    SHA_Interleave(pRecord->abKey, abKey, nSize);
    GAME_DeleteBigNum(hKeyRef);
    pState->sub_005282A0_ComputeProof(pRecord->szName, pSalt, pRecord->abPublic, pServerPublic, pRecord->abKey, pRecord->abProof);
    return 1;
}
