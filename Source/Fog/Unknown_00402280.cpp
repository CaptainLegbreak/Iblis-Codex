#include "D2CrashTypes.h"
#include "D2SysTypes.h"
#include "FogApi2.h"
#include "FogDecls.h"
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(D2CriticalSectionStrc* pLock);       // 0x006CC214
extern "C" int __cdecl strncpy_s(char* szDest, unsigned int nDestSize, const char* szSource, unsigned int nCount); // 0x006859D2
typedef int (__stdcall* SymSetSearchPathFn)(void* hProcess, const char* szSearchPath);
extern void* ghProcess;                                                                            // 0x0074C6F0
extern SymSetSearchPathFn gpfnSymSetSearchPath;                                                    // 0x0098A690
// 0x00401A60
void __cdecl ERRORMANAGER_UnlockSymbols()
{
    LeaveCriticalSection(&gtSymbolLock);
}

// build: ltcg-noroot D2SymbolLockGuardStrc::D2SymbolLockGuardStrc
// build: ltcg-noroot D2SymbolLockGuardStrc::~D2SymbolLockGuardStrc

// 0x00402280
int __fastcall ERRORMANAGER_SetSearchPath(const char* szSearchPath)
{
    D2SymbolLockGuardStrc tGuard;
    strncpy_s(gszSymSearchPath, 0x8000, szSearchPath, (unsigned int)-1);
    if (!gbSymInitialized)
        return 1;
    if ((ghDbgHelp || ERRORMANAGER_LoadDbgHelp())
        && (gbSymInitialized || ERRORMANAGER_InitSymbols())
        && gpfnSymSetSearchPath)
        return gpfnSymSetSearchPath(ghProcess, szSearchPath);
    return 0;
}
