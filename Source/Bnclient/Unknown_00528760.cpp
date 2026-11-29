#include "Bnclient.h"
#include "D2BnCryptTypes.h"

extern "C" int __cdecl memcmp(const void* pBuffer1, const void* pBuffer2, unsigned int nSize);
unsigned char* __fastcall SHA_Interleave(unsigned char* pDest, const unsigned char* pData, unsigned int nSize); // 0x0052A120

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

// 0x00528890
int D2BigPairStrc::BNSEND_CompareServerProof(const D2BigLoginRecordStrc* pRecord, const unsigned char* pServerProof)
{
    unsigned char abProof[0x14];
    pState->sub_00528480_HashThreeBlocks(pRecord->abPublic, pRecord->abProof, pRecord->abKey, abProof);
    return memcmp(abProof, pServerProof, sizeof(abProof)) == 0;
}

