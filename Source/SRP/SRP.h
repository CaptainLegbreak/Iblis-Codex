#pragma once


extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned int nSize); // 0x006829C0
int __fastcall BIGNUM_Compare(void* hLeft, void* hRight); // 0x0052A2E0
int __fastcall BIGNUM_CompareUnsigned(void* hBig, unsigned int nValue); // 0x0052A2F0
int __fastcall GAME_DeleteBigNum(void* pArg); // 0x0052A600
unsigned int __fastcall BIGNUM_ToBinary(void* hBig, void* pBuffer, unsigned int nSize); // 0x0052A2A0
void __fastcall BIGNUM_AddUnsigned(void* hResult, void* hLeft, unsigned int nValue); // 0x0052A370
void __fastcall BIGNUM_MulMod(void* hResult, void* hLeft, void* hRight, void* hSecond); // 0x0052A560
void __fastcall BIGNUM_PowMod(void* hResult, void* hArg1, void* hArg2, void* hArg3); // 0x0052A590
void __fastcall BIGNUM_PowModUnsigned(void* hResult, void* hArg1, unsigned int nValue, void* hArg3); // 0x0052A5B0
void* __fastcall BIGNUM_FromUnsigned(unsigned int nValue); // 0x0052A240
void* __fastcall BIGNUM_FromBinary(const void* pData, unsigned int nSize); // 0x0052A270
