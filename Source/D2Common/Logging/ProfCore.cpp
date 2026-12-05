#include "D2Common.h"
#include "D2ProfileCounter.h"
#include "FogApi.h"
#include "D2LanguageNames.h"
// build: symbol _gaszLanguageNames 0x007437C0

struct D2GameStrc;
struct D2ProfileCounterStrc;

typedef int (__cdecl* PROFHOOK0096BC24FN)();

extern D2ProfileCounterStrc gaProfEntries[23]; // 0x00743800
void __cdecl LOGGING_CloseLog(); // 0x00624B20

extern PROFHOOK0096BC24FN gpfnProfSecondaryHook; // 0x0096BC24

typedef void(__stdcall* PROFHOOKFN)(int nA, char* pBuffer, int nC);
extern PROFHOOKFN gpfnProfHook; // 0x0096BC28
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64* pnCount); // 0x006CC25C
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(__int64* pnFrequency); // 0x006CC254
PROFHOOK0096BC24FN gpfnProfSecondaryHook; // 0x0096BC24

// 0x006115F0
void __cdecl sub_006115F0_Empty()
{
}

// 0x00611600
void __cdecl PROFCORE_CloseLog()
{
    LOGGING_CloseLog();
}

// 0x00611610
void __stdcall sub_00611610(int nUnused1)
{
}

// 0x00611620
void __fastcall PROFCORE_CallProfHook(int nA, char* pBuffer, int nC)
{
    PROFHOOKFN pfnHook = gpfnProfHook;
    *pBuffer = 0;
    if (pfnHook)
        pfnHook(nA, pBuffer, nC);
}

// 0x00611640
void __stdcall sub_00611640(int nUnused1)
{
}

// 0x00611650
int __cdecl PROFCORE_CallSecondaryHook()
{
    if (gpfnProfSecondaryHook)
    {
        return gpfnProfSecondaryHook();
    }
    return 0;
}

// 0x00611660
void __fastcall PROFCORE_AddSample(int nIndex, __int64 nStart)
{
    __int64 nNow;
    QueryPerformanceCounter(&nNow);
    gaProfEntries[nIndex].nTotal += nNow - nStart;
    gaProfEntries[nIndex].nCount++;
}

// 0x006116B0
void __cdecl PROFCORE_WriteProfileCounters()
{
    __int64 nFrequency;
    QueryPerformanceFrequency(&nFrequency);
    LOG_11100(1, 2, 1, 0x80000, ".\\Logging\\ProfCore.cpp", 0x4E, "PROFILING DUMP FREQUENCY %d:\n", nFrequency);
    for (int i = 0; i < 23; i++)
        LOG_11100(1, 2, 1, 0x80000, ".\\Logging\\ProfCore.cpp", 0x54, "FUNCTION: %30s, TIME %12d, COUNT %5d", gaProfEntries[i].szName,
            (int)gaProfEntries[i].nTotal, gaProfEntries[i].nCount);
}

// 0x00611730
void __cdecl PROFCORE_DumpAndResetProfile()
{
    PROFCORE_WriteProfileCounters();
    for (int i = 0; i < 23; i++)
    {
        gaProfEntries[i].nTotal = 0;
        gaProfEntries[i].nCount = 0;
    }
}

D2ProfileCounterStrc gaProfEntries[23] = { // 0x00743800
    { "Sample", 0, 0, 0 },
    { "Server Loop", 0, 0, 0 },
    { "Server Display", 0, 0, 0 },
    { "Srv Process All Games", 0, 0, 0 },
    { "-Srv Process Game", 0, 0, 0 },
    { "-Srv Update Clients", 0, 0, 0 },
    { "--Srv Process Units", 0, 0, 0 },
    { "---Srv Player Do Mode", 0, 0, 0 },
    { "---Srv Monster Do Mode", 0, 0, 0 },
    { "----Srv Monster Awake", 0, 0, 0 },
    { "----Srv Monster Run AI", 0, 0, 0 },
    { "---Com Stats Calc All Outer", 0, 0, 0 },
    { "----Com Stats Calc All Inner", 0, 0, 0 },
    { "----Com Stats Calc All Test", 0, 0, 0 },
    { "Srv Send All Msgs", 0, 0, 0 },
    { "-Srv Send Client Packets", 0, 0, 0 },
    { "Srv Process Msgs", 0, 0, 0 },
    { "-Process Sys Message", 0, 0, 0 },
    { "--Srv Join Game", 0, 0, 0 },
    { "-Process Client Message", 0, 0, 0 },
    { "--Srv Player Process Msg", 0, 0, 0 },
    { "Com Find Path", 0, 0, 0 },
    { "Com Path Step", 0, 0, 0 }
};
#include "D2CommonApi.h"
