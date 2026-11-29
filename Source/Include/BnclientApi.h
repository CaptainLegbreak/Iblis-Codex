#pragma once
// Bnclient's exports that the other modules call; included only by the units that use it.

struct D2IdeaUserKeyStrc;
struct D2StormBigStrc;

void __cdecl sub_00521B50_ReseedLogin(); // 0x00521B50
void __cdecl sub_00521B90_ClearSrpState(); // 0x00521B90
void __cdecl sub_005241A0_ClearHashContexts(); // 0x005241A0
void __fastcall sub_005241C0_GetDigest(int nIndex, unsigned int* pDigest); // 0x005241C0
void __fastcall sub_00524200_HashBlock(int nIndex, const void* pBlock, unsigned int* pDigest); // 0x00524200
void __fastcall sub_00524280_InitHashContext(int nIndex); // 0x00524280
void __cdecl sub_00524740_ClearKeySchedules(); // 0x00524740
void __fastcall sub_00524760_CipherBlock(int nIndex, const unsigned short* pIn, unsigned short* pOut); // 0x00524760
void __fastcall sub_00524780_SetKey(int nIndex, int bEncrypt, const D2IdeaUserKeyStrc* pUserKey); // 0x00524780
D2StormBigStrc* __fastcall BIGNUM_FromUnsigned(unsigned int nValue); // 0x0052A240
D2StormBigStrc* __fastcall BIGNUM_FromBinary(const void* pData, unsigned int nSize); // 0x0052A270
unsigned int __fastcall BIGNUM_ToBinary(D2StormBigStrc* hBig, void* pBuffer, unsigned int nSize); // 0x0052A2A0
int __fastcall BIGNUM_Compare(D2StormBigStrc* hLeft, D2StormBigStrc* hRight); // 0x0052A2E0
int __fastcall BIGNUM_CompareUnsigned(D2StormBigStrc* hBig, unsigned int nValue); // 0x0052A2F0
void __fastcall BIGNUM_Add(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight); // 0x0052A350
void __fastcall BIGNUM_AddUnsigned(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, unsigned int nValue); // 0x0052A370
void __fastcall BIGNUM_Sub(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight); // 0x0052A3B0
void __fastcall BIGNUM_MulMod(D2StormBigStrc* hResult, D2StormBigStrc* hLeft, D2StormBigStrc* hRight, D2StormBigStrc* hSecond); // 0x0052A560
void __fastcall BIGNUM_PowMod(D2StormBigStrc* hResult, D2StormBigStrc* hArg1, D2StormBigStrc* hArg2, D2StormBigStrc* hArg3); // 0x0052A590
void __fastcall BIGNUM_PowModUnsigned(D2StormBigStrc* hResult, D2StormBigStrc* hArg1, unsigned int nValue, D2StormBigStrc* hArg3); // 0x0052A5B0
