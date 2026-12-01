#pragma once
// Storm's exports that the other modules call; included only by the units that use it.

struct BigBuffer;
struct BigStack;
struct D2SMemHeapStrc;
struct D2Storm416A90Strc;
struct D2StormBigStrc;
struct D2StormHashBufferStrc;
struct D2StormLinkStrc;
struct D2StormListStrc;

void __cdecl sub_00413740_Nop(); // 0x00413740
unsigned short __stdcall SFileGetLocale(); // 0x004166F0
void __stdcall sub_00416750_Nop(); // 0x00416750
void __stdcall sub_00416760_Nop(); // 0x00416760
char* __fastcall sub_004167A0_LinkNext(D2StormLinkStrc* pLink); // 0x004167A0
char* __fastcall sub_004167F0_LinkNext(D2StormLinkStrc* pLink); // 0x004167F0
char* __fastcall sub_00416820_LinkNext(D2StormLinkStrc* pLink); // 0x00416820
char* __fastcall sub_00416830_LinkNext(D2StormLinkStrc* pLink); // 0x00416830
char* __fastcall sub_00416840_LinkRawNext(D2StormLinkStrc* pLink); // 0x00416840
char* __fastcall sub_00416850_LinkNext(D2StormLinkStrc* pLink); // 0x00416850
char* __fastcall sub_00416860_LinkPrev(D2StormLinkStrc* pLink); // 0x00416860
char* __fastcall sub_00416880_LinkRawNext(D2StormLinkStrc* pLink); // 0x00416880
void __fastcall sub_004169F0_InitTerminator(D2StormListStrc* pList); // 0x004169F0
void __fastcall sub_00416A00_InitTerminator(D2StormListStrc* pList); // 0x00416A00
void __fastcall sub_00416A10_InitTerminator(D2StormListStrc* pList); // 0x00416A10
void __fastcall sub_00416A20_InitTerminator(D2StormListStrc* pList); // 0x00416A20
void __fastcall sub_00416A30_InitTerminator(D2StormListStrc* pList); // 0x00416A30
int __fastcall sub_00416A90_TestField150(D2Storm416A90Strc* pRecord); // 0x00416A90
int __fastcall sub_00416AB0_TestField14C(D2Storm416A90Strc* pRecord); // 0x00416AB0
int __stdcall SFileDdaGetPos(void* hFile, unsigned int* pnPlayed, unsigned int* pnSize); // 0x00418140
void* __fastcall StormGetInstance(); // 0x0041BEF0
void __stdcall SErrSuppressErrors(int bSuppress); // 0x0041C360
void __stdcall SErrReportNamedResourceLeak(const char* szName, const char* szDetail); // 0x0041D010
void __stdcall SErrReportResourceLeak(const char* szName); // 0x0041D1E0
int __stdcall SMemCmp(void* pLocation1, void* pLocation2, unsigned int nSize); // 0x0041D200
void __stdcall SMemMove(void* pDest, const void* pSource, unsigned int nSize); // 0x0041D2E0
void __fastcall SSignatureVerifyStream_Begin(D2StormHashBufferStrc** ppBuffer, unsigned int nSignSize, int nModulusSize); // 0x0041D3B0
unsigned int __fastcall GetHashWindowSize(D2StormHashBufferStrc* pBuffer); // 0x0041D410
void __fastcall HashBufferedData(D2StormHashBufferStrc* pBuffer, const char* pData, int nSize); // 0x0041D420
int __fastcall SSignatureVerifyStream_Finish(D2StormHashBufferStrc* pBuffer, const void* pExponent, const void* pModulus); // 0x0041D6D0
void __fastcall CrcBuffer(const unsigned char* pData, unsigned int nSize, unsigned int* pCrc, unsigned char nFlags); // 0x0041D810
int __stdcall SCompDecompress(void* pDest, unsigned int* pdwDestSize, unsigned char* pSrc, unsigned int dwSrcSize, int nExtra); // 0x0041E720
void __cdecl SLogFlushAll(); // 0x0041FFF0
int __stdcall SLogSetIndent(void* hLog, int nDelta); // 0x00420120
void* __cdecl SMsgGetDefaultWindow(); // 0x00420310
int __stdcall Compare(const BigBuffer* pLeft, const BigBuffer* pRight); // 0x004212F0
unsigned int __stdcall BigHighBitIndex(BigBuffer* pQueue); // 0x004213B0
unsigned int __stdcall FindLowestSetBit(BigBuffer* pQueue); // 0x00421470
void __stdcall SBigFromBinary(D2StormBigStrc* pBig, const void* pData, unsigned int nSize); // 0x00423850
void __stdcall SBigNew(D2StormBigStrc** ppBig); // 0x00423950
void __stdcall SBigToBinaryBuffer(D2StormBigStrc* pBig, void* pBuffer, unsigned int nSize, unsigned int* pRead); // 0x00423B30
void __stdcall Mul(BigBuffer* pResult, const BigBuffer* pB, const BigBuffer* pC, BigStack* pStack); // 0x004242C0
void __stdcall Square(BigBuffer* pResult, BigBuffer* pA, BigStack* pStack); // 0x00424B00
void __stdcall SBigDel(D2StormBigStrc* pBig); // 0x00424E40
void __stdcall SBigInvMod(D2StormBigStrc* pResult, D2StormBigStrc* pA, D2StormBigStrc* pB); // 0x00425310
void __stdcall SBigPowMod(D2StormBigStrc* pResult, D2StormBigStrc* pBase, D2StormBigStrc* pExponent, D2StormBigStrc* pModulus); // 0x00425330
void __stdcall SBigFindPrime(D2StormBigStrc* pResult, unsigned int nBits, D2StormBigStrc* pRandom, D2StormBigStrc* pExponent); // 0x00425700
int __stdcall SEvtPushState(unsigned int nType, unsigned int nSubType); // 0x00426370
int __stdcall SEvtUnregisterHandler(unsigned int nType, unsigned int nSubType, unsigned int nId, void* pfnHandler); // 0x00426720
int __stdcall SEvtUnregisterType(unsigned int nType, unsigned int nSubType); // 0x00426810
int __stdcall SEvtBreakHandlerChain(void* pData); // 0x00426E80
int __stdcall SEvtDispatch(unsigned int nType, unsigned int nSubType, unsigned int nId, void* pData); // 0x00426F90
extern "C" unsigned long __fastcall adler32(unsigned long adler, const unsigned char* buf, unsigned int len); // 0x0042B660
extern "C" unsigned long __fastcall crc32(unsigned long crc, const unsigned char* buf, unsigned int len); // 0x0042DC00
extern "C" void* __fastcall zcalloc(void* opaque, unsigned int items, unsigned int size); // 0x0042DC70
extern "C" void __fastcall zcfree(void* opaque, void* ptr); // 0x0042DC90
extern "C" int __fastcall uncompress(unsigned char* dest, unsigned long* destLen, const unsigned char* source, unsigned long sourceLen); // 0x006C79C0
extern "C" extern const unsigned int gadwSStrHashTable[16]; // 0x006CEE30
extern "C" extern const unsigned __int64 gqwSStrHash64Table[16]; // 0x006CEE70
extern "C" extern const unsigned char _dist_code[512]; // 0x006D13D8
extern "C" extern const unsigned char _length_code[256]; // 0x006D15D8
extern D2SMemHeapStrc* gapFreeBlocks_007768B8[0x100]; // 0x007768B8
extern int gnLeakReportMode; // 0x00779098
extern int gnErrorOutputMode_0077909C; // 0x0077909C
extern unsigned int gnBlock_007790A0; // 0x007790A0
extern int gbSLogDebugOutput; // 0x007790AC
