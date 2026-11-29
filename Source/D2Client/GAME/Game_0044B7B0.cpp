// These five functions (the Lng module functions 0x00451260-0x00451330 and 0x00452130 GAME_InitColors) stay out
// of Game.cpp. (0x0044E200 GAME_InitGameState was here too; it writes one of Game.cpp's statics and names Game.cpp
// in its allocation, so it is Game.cpp's.) This object's data starts with its own copy of the
// language-name table (0x0070F728, the marker below), past the end of Game.cpp's data (0x0070F564), so the two are
// separate objects. Joined into Game.cpp, the copy goes and its bytes have no source, and GAME_LoadAct (0x0044E100)
// expands GAME_InitColors, which the image calls out of line.
#include "D2LanguageNames.h"
// build: symbol _gaszLanguageNames 0x0070F728

#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2Structs.h"
#include "D2Drlg.h"
#include "D2DataTbls.h"
#include "D2Txt.h"
#include "D2Unicode.h"
#include "D2StormTypes.h"
#include "D2GameTypes.h"
#include "D2MultiTypes.h"
#include "D2MsgRecord.h"
#include "D2ClientTimer.h"
#include "D2ClientRange.h"
#include "D2ClientUiRecords.h"
#include "FogApi.h"
#include "StormApi.h"
#include "D2CommonApi.h"
#include "StormApi.h"
#include "FogApi2.h"
#include "D2GfxApi.h"
#include "D2CMPApi.h"
#include "D2NetApi.h"
#include "D2HellApi.h"
#include "D2MCPClientApi.h"
#include "D2WinApi2.h"
#include "D2GameApi.h"

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt("", sub_00408090(), line); exit(-1); }

struct D2ClientNotifyStrc;

struct D2RangeStrc;

extern "C" const char gszEmptyAssertText; // 0x006CC837



extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09

extern "C" unsigned int __cdecl strlen(const char* pString);





void __cdecl UI_ToggleListDialog(); // 0x004549B0








extern D2McpPacketHandler gpfnMcpPacketHandlers[]; // 0x0070ED00


extern int gnSavedScreenWidth; // 0x00711474

extern void (__fastcall* gpfnMcpMotdCallback)(void* pArg); // 0x00799308

int gaStateStack[4]; // 0x007A0424

int gnStateStackCount; // 0x007A044C



extern int gnBeltUiRecordRow; // 0x007A5218





D2ConfigStrc* gpClientConfig; // 0x007A0438

int gbRunKeyHeld; // 0x007A065C

int gbAlwaysRun; // 0x007A0660

struct D2AutomapRecordStrc;

struct D2PoolSystemStrc;

typedef void (__stdcall* D2RecordHandlerFn)(int nArg1, int nArg2, int nArg3);

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);                                // 0x006CC260

extern "C" __declspec(dllimport) void* __stdcall LoadLibraryExA(const char* szFileName, void* hFile, unsigned long dwFlags); // 0x006CC348

extern "C" __declspec(dllimport) void* __stdcall LoadAcceleratorsA(void* hInstance, const char* szTableName); // 0x006CC4A0

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize);                                // 0x00681EF0

int __cdecl FOG_CreateNewPoolSystem(D2PoolSystemStrc** ppPoolSystem, const char* szName, int nSize, int nUnused); // 0x00409DD0







void __fastcall GAME_DrawGameView(void* pArg);                                                                   // 0x0044C990









void __fastcall CUNIT_SetPlayerUnit(D2UnitStrc* pUnit); // 0x00463D90



















D2RecordHandlerFn __fastcall sub_005173D3_SetRecordHandler(D2RecordHandlerFn pfnHandler);                  // 0x005173D3

Unicode* __fastcall sub_005267E0(Unicode* pDest, const Unicode* pSource);                                 // 0x005267E0

int __fastcall UNICODE_StrLen(const Unicode* pString); // 0x00526800

extern "C" const char gszLngFileName[];                                                            // 0x006D5EE0

extern int gbInitHandlersResult;                                                                              // 0x0070F414


int gdwFpsWindowStart;                                                                                     // 0x007A04B8

int gbLadder;                                                                                     // 0x007A04F8

unsigned char gnClientDifficulty;                                                                        // 0x007A060C

extern D2LoadingTimerStrc gtLoadingTimer;                                                                                     // 0x007A0684

extern void* ghAccelerators;                                                                             // 0x007A0708

void* ghLngModule;                                                                                 // 0x007A070C

char gszLngPath[0x104];                                                                            // 0x007A0710

extern D2RecordHandlerFn gpfnPrevHandler;                                                          // 0x007A2764

extern Unicode gwszPopUpText[80]; // 0x007A2C80

extern Unicode gwszHoverLine[];                                                                    // 0x007A2D30



#define OFFSET(T,m) ((unsigned int)&(((T*)0)->m))

struct D2DrlgStrc;

struct Context;

struct Auxiliary;

struct Allocation;














extern unsigned long gdwTickCount_007A048C; // 0x007A048C

extern unsigned int gnTickCounter_007A0498; // 0x007A0498





extern "C" Auxiliary* __cdecl sub_004646A0_GetAuxiliary();

extern "C" void __stdcall TEXT_FreeTextHeader(Allocation* allocation); // 0x006612A0


extern "C" Context* gContext; // 0x007A0634

extern "C" unsigned int gCleanupState;

extern "C" Allocation* gAllocation;

extern "C" int gCoordinateBase;

extern "C" int gCoordinateOffset;

void __fastcall GAME_SetMcpCallbackA(D2McpCallbackFn pfnCallback); // 0x0044B1F0

void __fastcall GAME_SetMcpCallbackB(D2McpCallbackFn pfnCallback); // 0x0044B200

extern "C" { unsigned int gSlotFirst; } // 0x00799300

extern "C" { unsigned int gSlotSecond; } // 0x00799304








void* ghAccelerators;                                                                                    // 0x007A0708

struct OptionInfoStrc;
int __stdcall SCmdRegisterArgument(unsigned int dwFlags, unsigned int dwId, const char* szName, void* pVariable, unsigned int nBytes, int nSetValue, int nSetMask, int (__stdcall * pfnCallback)(OptionInfoStrc* pInfo, const char* szString)); // 0x006C4580



struct Unicode;















int __cdecl GAME_GetLadderFlag(); // 0x0044DCA0










D2MonStatsTxt* __fastcall DATATBLS_GetMonStatsTxtRecord(int nMonsterId); // 0x00451F80

#include "gen/data/Source/D2Client/GAME/Game_0044B7B0.inc"
// 0x00451260
int __cdecl RECORD_RegisterLngArgument()
{
    SCmdRegisterArgument(0x20000, -1, "lng", gszLngPath, sizeof(gszLngPath), 0, 0, 0);
    return 1;
}

// 0x00451290
void __cdecl GAME_FreeLngModule()
{
    if (ghLngModule)
        FreeLibrary(ghLngModule);
    ghLngModule = 0;
    ghAccelerators = 0;
}

// 0x004512C0
int __stdcall COMCALLBACK_LoadLngString(int nId, char* szBuffer, unsigned int nSize)
{
    D2_ASSERT(ghLngModule, 0x81);
    if (!SErrGetErrorStr(nId, szBuffer, nSize))
    {
        SStrCopy(szBuffer, "Stupid Lng.cpp error.", nSize);
        return 0;
    }
    return 1;
}

// 0x00451330
int __cdecl GAME_LoadLngModule()
{
    if (gszLngPath[0])
    {
        ghLngModule = LoadLibraryExA(gszLngPath, 0, 2);
        SRegSaveString("Diablo II", "LNG File", 0, gszLngPath);
    }
    if (!ghLngModule)
    {
        if (SRegLoadString("Diablo II", "LNG File", 0, gszLngPath, sizeof(gszLngPath)))
            ghLngModule = LoadLibraryExA(gszLngPath, 0, 2);
        if (!ghLngModule)
        {
            ghLngModule = LoadLibraryExA(gszLngFileName, 0, 2);
            if (!ghLngModule)
            {
                sub_0051740B_ErrorBox("Unable to start LNG manager.");
                return 0;
            }
        }
    }
    ghAccelerators = LoadAcceleratorsA(ghLngModule, (const char*)0x64);
    SErrRegisterMessageSource(0xFFF, ghLngModule, 0);
    sub_005177B2_SetLoadStringFn(COMCALLBACK_LoadLngString);
    return 1;
}

// 0x00452130
void __cdecl GAME_InitColors()
{
    INV_InitColorTable();
// build: symbol ?PANEL_SetRedColour@* 0x00499E10
    PANEL_SetRedColour();
    PANEL_SetBlackColour();
    sub_004AB2F0();
    VIEW_InitTextColorRed();
// build: symbol ?HIREABLES_InitTextColorA@* 0x00497270
    HIREABLES_InitTextColorA();
    VIEW_InitBeltColors();
// build: symbol ?HIREABLES_InitTextColorB@* 0x00497290
    HIREABLES_InitTextColorB();
}

Unicode* __fastcall sub_00452170_ReturnText(Unicode* pText); // 0x00452170

void __fastcall GAME_StrToUpper(Unicode* pText); // 0x00452180

void __fastcall GAME_SetHoverLine(const Unicode* pText, int nColor); // 0x00452520




inline void* __cdecl operator new(unsigned int nSize, void* pWhere) throw()
{
    return pWhere;
}



void __cdecl GAME_FreeLngModule(); // 0x00451290







void __cdecl GAME_ResetMouseState(); // 0x0044DA40






struct D2UnitStrc;

// build: symbol _CUNIT_ClearTextPanel 0x004A1730
extern "C" void __cdecl TEXT_ClearTextPanel()
{
    TEXT_ResetTextBox();
    Allocation* allocation=gAllocation;
    gCleanupState=0;
    if(allocation) {
        TEXT_FreeTextHeader(allocation);
        gAllocation=(Allocation*)0;
    }
}

// build: symbol _INV_GetPanelY 0x00486B00
extern "C" int __cdecl INV_GetPanelY()
{
    if(!GAME_IsExpansion())
        return gCoordinateOffset+gCoordinateBase-65;
    return gCoordinateOffset+gCoordinateBase-64;
}

