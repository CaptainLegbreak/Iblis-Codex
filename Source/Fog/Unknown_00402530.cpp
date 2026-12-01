#include "D2CrashTypes.h"
#include "D2SysTypes.h"
#include "FogApi2.h"
#include "FogDecls.h"
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(D2CriticalSectionStrc* pLock);       // 0x006CC214
typedef int (__stdcall* SymUnloadModule64Fn)(void* hProcess, unsigned __int64 qwBaseOfDll);
extern void* ghProcess;                                                                            // 0x0074C6F0
extern SymUnloadModule64Fn gpfnSymUnloadModule64;                                                  // 0x0098A694
// 0x00401A60
void __cdecl ERRORMANAGER_UnlockSymbols()
{
    LeaveCriticalSection(&gtSymbolLock);
}

// build: ltcg-noroot D2SymbolLockGuardStrc::D2SymbolLockGuardStrc
// build: ltcg-noroot D2SymbolLockGuardStrc::~D2SymbolLockGuardStrc

// 0x00402530
int __stdcall ERRORMANAGER_UnloadModule(unsigned __int64 qwBaseOfDll)
{
    D2SymbolLockGuardStrc tGuard;
    if ((ghDbgHelp || ERRORMANAGER_LoadDbgHelp())
        && (gbSymInitialized || ERRORMANAGER_InitSymbols())
        && gpfnSymUnloadModule64)
        return gpfnSymUnloadModule64(ghProcess, qwBaseOfDll) != 0;
    return 0;
}
