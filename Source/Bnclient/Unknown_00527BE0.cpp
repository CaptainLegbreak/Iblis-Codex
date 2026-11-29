#include "Bnclient.h"
#include "StormApi.h"

struct D2SrpSeedRecordStrc;
struct D2BigLoginRecordStrc;

extern "C" unsigned int __cdecl strlen(const char* szString);
extern "C" long __cdecl _time32(long* pTime);
extern "C" int __cdecl tolower(int nChar);
// build: symbol ?gacCDKeyMap@* 0x006DF238
extern const char gacCDKeyMap[];

struct D2SrpSeedRecordStrc
{
    long nTime;
    unsigned int nSeed;
    int nRandom;
};

extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, unsigned int nSize);
extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize);

void __fastcall BIGNUM_PowMod(D2StormBigStrc* hResult, D2StormBigStrc* hArg1, D2StormBigStrc* hArg2, D2StormBigStrc* hArg3); // 0x0052A590
extern const char* gpszSrpSeparator; // 0x00730ADC
int __fastcall BIGNUM_Compare(D2StormBigStrc* hLeft, D2StormBigStrc* hRight); // 0x0052A2E0
void __fastcall BIGNUM_Add(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight); // 0x0052A350
void __fastcall BIGNUM_Sub(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight); // 0x0052A3B0
void __fastcall BIGNUM_MulUnsigned(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, unsigned int nValue); // 0x0052A430

// 0x00527DB0
// build: symbol ?BNDOWNLOAD_GetTime@* 0x00521B40
static long BNDOWNLOAD_GetTime(long* pTime)
{
    return _time32(pTime);
}

// build: symbol ?BNSEND_NibbleToHex@* 0x0051DD10
static unsigned int BNSEND_NibbleToHex(unsigned int nValue)
{
    nValue &= 0xF;
    if (nValue >= 10)
        return nValue + 0x37;
    return nValue + 0x30;
}

// build: symbol ?BNSEND_HexToNibble@* 0x0051DD20
static int BNSEND_HexToNibble(char cChar)
{
    char cLower = (char)tolower(cChar);
    if (cLower >= 'a')
        return cLower - 0x57;
    return cLower - 0x30;
}

// build: symbol ?BNSEND_MapKeyChar@* 0x0051DD40
static int BNSEND_MapKeyChar(unsigned char cChar)
{
    return gacCDKeyMap[cChar];
}

long __stdcall sub_M106_Emit_0051DC70(long* pTime)
{
    return BNDOWNLOAD_GetTime(pTime);
}

// 0x00527DC0
D2BigPowModStrc::D2BigPowModStrc() : bValid(0), nRandomBytesLeft(0)
{
}

// 0x00527DD0
void D2BigPowModStrc::sub_00527DD0_InitRandom(unsigned int nSeed)
{
    D2SrpSeedRecordStrc tRecord;
    D2SrpSha1ContextStrc tContext;
    _time32(&tRecord.nTime);
    tRecord.nSeed = nSeed;
    srand(nSeed);
    tRecord.nRandom = rand();
// build: symbol ?SHA_Init@* 0x00529F50
    SHA_Init(&tContext);
// build: symbol ?SHA_Update@* 0x00529F80
    SHA_Update(&tContext, (const unsigned char*)&tRecord, sizeof(tRecord));
// build: symbol ?SHA_Final@* 0x0052A040
    SHA_Final(tDigest.ab, &tContext);
    memcpy(&tSavedDigest, &tDigest, sizeof(tSavedDigest));
    memset(aClear, 0, sizeof(aClear));
}

// 0x00527E70
void D2BigPairStrc::sub_00527E70_RandomBytes(unsigned char* pBuffer, unsigned int nSize)
{
    D2SrpSha1ContextStrc tContext;

    if (!nSize)
        return;

    unsigned int nAvail = pState->nRandomBytesLeft;
    while (nSize > nAvail)
    {
        memcpy(pBuffer, &pState->abOutput[sizeof(pState->abOutput) - nAvail], nAvail);
        pBuffer += pState->nRandomBytesLeft;
        nSize -= pState->nRandomBytesLeft;
        SHA_Init(&tContext);
        SHA_Update(&tContext, pState->tDigest.ab, 0x14);
        SHA_Update(&tContext, pState->abOutput, 0x14);
        SHA_Update(&tContext, pState->tSavedDigest.ab, 0x14);
        SHA_Final(pState->abOutput, &tContext);
        pState->nRandomBytesLeft = 0x14;
        nAvail = pState->nRandomBytesLeft;
    }

    if (nSize > 0)
    {
        memcpy(pBuffer, &pState->abOutput[sizeof(pState->abOutput) - pState->nRandomBytesLeft], nSize);
        pState->nRandomBytesLeft -= nSize;
    }
}

// 0x00527F40
void D2BigPowModStrc::sub_00527F40_ComputePrivateKey(const unsigned char* pSalt, const char* szName, const char* szPassword, D2StormBigStrc** phResult)
{
    D2SrpSha1ContextStrc tContext;
    unsigned char abDigest[0x14];
    SHA_Init(&tContext);
    SHA_Update(&tContext, (const unsigned char*)szName, SStrLen(szName));
    SHA_Update(&tContext, (const unsigned char*)gpszSrpSeparator, SStrLen(gpszSrpSeparator));
    SHA_Update(&tContext, (const unsigned char*)szPassword, SStrLen(szPassword));
    SHA_Final(abDigest, &tContext);
    SHA_Init(&tContext);
    SHA_Update(&tContext, pSalt, 0x20);
    SHA_Update(&tContext, abDigest, 0x14);
    SHA_Final(abDigest, &tContext);
// build: symbol ?BIGNUM_FromBinary@* 0x0052A270
    *phResult = BIGNUM_FromBinary(abDigest, 0x14);
}

// 0x005282A0
void D2BigPowModStrc::sub_005282A0_ComputeProof(const char* szName, const unsigned char* pSalt, const unsigned char* pClientPublic, const unsigned char* pServerPublic, const unsigned char* pKey, unsigned char* pProof)
{
    D2SrpSha1ContextStrc tContext;
    unsigned char abHashBase[0x14];
    unsigned char abBuffer[0x20];
    unsigned char abHash[0x14];

// build: symbol ?BIGNUM_ToBinary@* 0x0052A2A0
    unsigned int nLength = BIGNUM_ToBinary(hModulus, abBuffer, 0x20);
    SHA_Init(&tContext);
    SHA_Update(&tContext, abBuffer, nLength);
    SHA_Final(abHash, &tContext);

    nLength = BIGNUM_ToBinary(hBase, abBuffer, 0x20);
    SHA_Init(&tContext);
    SHA_Update(&tContext, abBuffer, nLength);
    SHA_Final(abHashBase, &tContext);

    for (int i = 0; i < 0x14; ++i)
        abBuffer[i] = abHashBase[i] ^ abHash[i];

    SHA_Init(&tContext);
    SHA_Update(&tContext, (const unsigned char*)szName, SStrLen(szName));
    SHA_Final(abHash, &tContext);

    SHA_Init(&tContext);
    SHA_Update(&tContext, abBuffer, 0x14);
    SHA_Update(&tContext, abHash, 0x14);
    SHA_Update(&tContext, pSalt, 0x20);
    SHA_Update(&tContext, pClientPublic, 0x20);
    SHA_Update(&tContext, pServerPublic, 0x20);
    SHA_Update(&tContext, pKey, 0x28);
    SHA_Final(pProof, &tContext);
}

// 0x005286D0
void D2BigPairStrc::sub_005286D0_InitLogin(D2BigLoginRecordStrc* pRecord, const char* szName, const char* szPassword)
{
    SStrCopy(pRecord->szName, szName, 0x7FFFFFFF);
    SStrCopy(pRecord->szPassword, szPassword, 0x7FFFFFFF);
    sub_00527E70_RandomBytes(pRecord->abPrivate, 0x20);
    D2StormBigStrc* hPrivate = BIGNUM_FromBinary(pRecord->abPrivate, 0x20);
// build: symbol ?BIGNUM_FromUnsigned@* 0x0052A240
    D2StormBigStrc* hPublic = BIGNUM_FromUnsigned(0);
    BIGNUM_PowMod(hPublic, pState->hBase, hPrivate, pState->hModulus);
    GAME_DeleteBigNum(hPrivate);
    BIGNUM_ToBinary(hPublic, pRecord->abPublic, 0x20);
    GAME_DeleteBigNum(hPublic);
}

#include "gen/data/Source/Bnclient/Unknown_00527BE0.inc"

// 0x005280C0
int D2BigPowModStrc::sub_005280C0_ComputeSessionKey(D2StormBigStrc* const& hSecret, D2StormBigStrc* const& hPublic, D2StormBigStrc* const& hExp, D2StormBigStrc* const& hKey)
{
    if (BIGNUM_Compare(hPublic, hModulus) < 0)
    {
// build: symbol ?BIGNUM_CompareUnsigned@* 0x0052A2F0
        if (BIGNUM_CompareUnsigned(hPublic, 0))
        {
            unsigned int nScrambler;
            sub_00528030_HashToUInt(hPublic, &nScrambler);
            if (nScrambler)
            {
                D2StormBigStrc* hPower = BIGNUM_FromUnsigned(0);
                D2StormBigStrc* hResult = hPower;
                sub_00528010_PowMod(hExp, hResult);
                D2StormBigStrc* hBase = BIGNUM_FromUnsigned(0);
                D2StormBigStrc* hTemp = BIGNUM_FromUnsigned(0);
                if (BIGNUM_Compare(hPublic, hPower) < 0)
                {
                    BIGNUM_Add(hTemp, hPublic, hModulus);
                    BIGNUM_Sub(hBase, hTemp, hPower);
                }
                else
                {
                    BIGNUM_Sub(hBase, hPublic, hPower);
                }
                BIGNUM_MulUnsigned(hTemp, hExp, nScrambler);
                BIGNUM_Add(hTemp, hTemp, hSecret);
                BIGNUM_PowMod(hKey, hBase, hTemp, hModulus);
                GAME_DeleteBigNum(hTemp);
                GAME_DeleteBigNum(hBase);
                GAME_DeleteBigNum(hPower);
                return 1;
            }
        }
    }
    return 0;
}
