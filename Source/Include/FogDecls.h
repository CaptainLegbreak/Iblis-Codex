#pragma once
// Fog's exports that the other modules call; included only by the units that use it.

struct AsyncData;
struct AsyncDataLoadFileCallback;
struct D2CrashSubmitInfoStrc;
struct D2DataArrayStrc;
struct D2MiniDumpRequestStrc;
struct D2ModeIfaceStrc;
struct D2PoolSystemStrc;
struct D2QSQueueStrc;
struct D2QueueServerStrc;
struct D2ThreadRecord006BC5A0Strc;

int __cdecl ERRORMANAGER_IsDebuggerAttached(); // 0x004013A0
bool __fastcall ERRORMANAGER_SubmitReport(const char* szText, D2CrashSubmitInfoStrc* pInfo); // 0x00401790
bool __cdecl ERRORMANAGER_LoadDbgHelp(); // 0x00401B00
bool __cdecl ERRORMANAGER_InitSymbols(); // 0x00401CB0
bool __fastcall ERRORMANAGER_WriteMiniDump(const char* szPath, const char* szComment, void* pExceptionPointers, unsigned long dwThreadId); // 0x00402820
void __cdecl ERRORMANAGER_StartDbgHelpWorker(); // 0x00402980
long __stdcall ERRORMANAGER_UnhandledExceptionFilter(void* pExceptionPointers); // 0x00403E90
void __cdecl sub_00403F50_Nop(); // 0x00403F50
void __cdecl AUTOMAP_CaptureSystemInfo(); // 0x00407DE0
void __cdecl sub_004095D0_Nop(); // 0x004095D0
void __cdecl sub_00409C70_Nop(); // 0x00409C70
int __cdecl FOG_CreateNewPoolSystem(D2PoolSystemStrc** ppPoolSystem, const char* szName, int nSize, int nUnused); // 0x00409DD0
void* __fastcall ERRORMANAGER_PoolAlloc(D2PoolSystemStrc* pSystem, int nSize, const char* szFile, int nLine); // 0x0040A080
AsyncData* __fastcall FOG_AsyncDataLoadFileEx(D2PoolSystemStrc* pMemPool, const char* szFileName, int bAllowAsync, long nFileOffset, int nFileSize, void* pBuffer, AsyncDataLoadFileCallback* pAsyncOpDesc, int nPriority, const char* szFile, int nLine); // 0x0040A620
void* __fastcall FOG_AllocPool(D2PoolSystemStrc* pMemPool, int nSize, const char* szFile, int nLine, int n0); // 0x0040B430
int __fastcall FOG_FreePool(D2PoolSystemStrc* pMemPool, void* pFree, const char* szFile, int nLine, int n0); // 0x0040B480
int __cdecl EXCEPTIONS_UnloadImageHlp(); // 0x0040B500
int __fastcall EXCEPTIONS_GetAppPath(char* szPath, unsigned int nSize); // 0x0040C220
int __cdecl EXCEPTIONS_ReleaseAllSymbols(); // 0x0040D530
int __cdecl EXCEPTIONS_LoadImageHlp(); // 0x0040D5B0
int __cdecl sub_0040EB10(); // 0x0040EB10
unsigned int __fastcall LOGMANAGER_GetLogFilePaths(char** apszFiles, unsigned int nCount); // 0x0040EB90
void __fastcall LOGMANAGER_SetLogPrefix(const char* szName); // 0x0040F5A0
void __cdecl LOGMANAGER_CloseLogFilesNow(); // 0x0040F8A0
void __cdecl LOGMANAGER_ShutdownLogSystem(); // 0x0040FFD0
void __cdecl LOGMANAGER_InitLogSystem(); // 0x00410540
void __cdecl SYSTEM_DeleteTimeLock(); // 0x004107A0
void __cdecl SYSTEM_InitTimeBase(); // 0x004109D0
void __cdecl SYSTEM_InitTimer(); // 0x00411210
int __stdcall D2QSSOCKET_SendPacket(D2ThreadRecord006BC5A0Strc* pRecord, const unsigned char* pData, int nSize); // 0x006BC8A0
void __fastcall DATAARRAYS_Reset(D2DataArrayStrc* array); // 0x006BCAC0
void __fastcall DATAARRAYS_FreeEntry(D2DataArrayStrc* pTable, int nHandle); // 0x006BCCD0
int __stdcall FOG_AddLinkCode(void* pLinker, unsigned nCode); // 0x006BD230
int __fastcall QSERVER_CheckRecordThreshold(D2QueueServerStrc* table, const unsigned int* keyPointer); // 0x006BE9F0
int __fastcall QSERVER_BanAddress(D2QueueServerStrc* pServer, unsigned int* pAddress, const char* szFile, int nLine); // 0x006C0800
void __fastcall D2QSQUEUE_InitQueue(D2QSQueueStrc* pQueue); // 0x006C1F60
void __fastcall D2QSQUEUE_Destroy(D2QSQueueStrc* pQueue); // 0x006C1F80
void __fastcall D2QSQUEUE_Push(D2QSQueueStrc* pQueue, const void* pSource, unsigned short nLength); // 0x006C1FF0
int __fastcall D2QSQUEUE_Pop(D2QSQueueStrc* pQueue, void* pDest, unsigned short nMaxLength); // 0x006C2090
extern int gbCallerFirst; // 0x00708340
extern D2ModeIfaceStrc* gpModeIface; // 0x0074C700
extern void* ghD2ServerServiceStatus; // 0x0074C714
extern int gnStormDirectFlags; // 0x0074C82C
extern char gszVersion[4096]; // 0x0074C848
extern int gbSystemInfoCaptured; // 0x0074D88C
extern int gnOsKind; // 0x0074D890
extern float gfOsVersion; // 0x0074D894
extern unsigned long gdwTotalPhys; // 0x0074D898
extern char gszInspectorVersion[4096]; // 0x0074D8C8
extern int gbIsPlatformNT; // 0x0074F0CC
extern int gnSourcePrefixLength; // 0x0074F0D4
extern unsigned long gdwRegValue; // 0x0074F0E0
extern int sgfAsyncDataEnabled; // 0x0075AF94
extern const unsigned char* gapHuffmanDecode[256]; // 0x0075AFA0
extern unsigned char gabHuffmanCode[256]; // 0x0075B6A0
extern unsigned long gadwLogWriteTick[20]; // 0x0075D2F0
extern unsigned long gadwLogOpenTick[20]; // 0x0075E7E0
extern char gszTextBuffer[0x400]; // 0x0098A280
extern void* gpfnSymGetModuleInfo64; // 0x0098A684
extern void* gpfnSymGetSymFromAddr64; // 0x0098A68C
extern void* gpfnSymSetSearchPath; // 0x0098A690
extern void* gpfnSymUnloadModule64; // 0x0098A694
extern void* gpfnSymFunctionTableAccess64; // 0x0098A698
extern void* gpfnSymGetModuleBase64; // 0x0098A69C
extern void* gpfnStackWalk64; // 0x0098A6A0
extern void* gpfnEnumerateLoadedModules64; // 0x0098A6A4
extern void* gpfnSymCleanup; // 0x0098A6B8
extern void* ghDbgHelpDoneEvent; // 0x0098A6BC
extern void* ghDbgHelpWorkEvent; // 0x0098A6C0
extern void* gpfnSymLoadModule64; // 0x0098A6DC
extern void* gpfnMiniDumpWriteDump; // 0x0098A6E0
extern D2MiniDumpRequestStrc* gpMiniDumpRequest; // 0x0098A6E4
extern void* gpfnSymGetLineFromAddr64; // 0x0098A6E8
extern void* gpfnSymFindFileInPath; // 0x0098A6EC
extern char gszSymSearchPath[32768]; // 0x0098A708
extern void* gpCrashContext; // 0x00992B14
extern int gdwMainThreadId; // 0x00992B1C
