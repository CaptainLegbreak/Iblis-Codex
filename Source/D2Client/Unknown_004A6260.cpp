#include "D2Client.h"
#include "D2ClientFuncs.h"
#include "D2ClientTypes.h"
#include "D2StormTypes.h"
#include "StormApi.h"
#include "D2GfxApi.h"

#include "D2ClientKeyConfig.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();                                    // 0x006CC260
void __fastcall AUTOMAP_UnregisterHandlerTable(void* hWnd, D2MsgHandlerEntryStrc* pTable, unsigned int nCount);     // 0x00451E10
int __fastcall CMDTBL_QueryKey(int nId, int nMode, int nCommand, int* pKey);                          // 0x00469C20
extern D2MsgHandlerEntryStrc gaKeyCaptureMButtonHandlers[];                                                      // 0x0072472C
extern D2MsgHandlerEntryStrc gaKeyCaptureHandlers[];                                                      // 0x00724738
extern D2MsgHandlerEntryStrc gaKeyCaptureXButtonHandlers[];                                                      // 0x00724780
extern D2MsgHandlerEntryStrc gaKeyCaptureWheelHandlers[];                                                      // 0x0072478C
extern int gnKeyConfigSelected;                                                                               // 0x007C02B0
extern unsigned long gdwMessageTick;                                                                     // 0x007C02C8


// 0x004A5D70
static inline void __stdcall TEXT_UnregisterKeyConfigHandlers(int bReset)
{
    AUTOMAP_UnregisterHandlerTable(WINDOW_GetWindow(), gaKeyCaptureHandlers, 6);
    AUTOMAP_UnregisterHandlerTable(WINDOW_GetWindow(), gaKeyCaptureWheelHandlers, 1);
    AUTOMAP_UnregisterHandlerTable(WINDOW_GetWindow(), gaKeyCaptureXButtonHandlers, 1);
    AUTOMAP_UnregisterHandlerTable(WINDOW_GetWindow(), gaKeyCaptureMButtonHandlers, 1);
    if (bReset)
    {
        UI_RegisterKeyConfigHandlers();
        gbKeyCaptureActive = 0;
    }
}

static void TEXT_UpdateKeyState(int nCommand);

// 0x004A6260
static void TEXT_UpdateKeyState(int nCommand)
{
    int nKey = 0;
// build: symbol ?gpListEntries@* 0x00724264
// build: symbol ?gnKeyConfigColumn@* 0x007246D4
    if (CMDTBL_QueryKey(gpListEntries[gnKeyConfigSelected].nId, gnKeyConfigColumn, nCommand, &nKey))
    {
        TEXT_UnregisterKeyConfigHandlers(1);
    }
    else if ((unsigned short)nKey)
    {
        gwGlobal_007C02C4 = nKey;
        gdwMessageTick = GetTickCount();
    }
}

// 0x004A6310
void __stdcall TEXT_WheelCaptureMsg(SMSGHANDLER_PARAMS* pMsg)
{
    if (GAME_IsExitPending())
    {
        pMsg->bReturn = 0;
        return;
    }

    TEXT_UpdateKeyState(0x100);
    pMsg->bReturn = 1;
    pMsg->lResult = 0;
// build: symbol ?SMsgBreakHandlerChain@* 0x00420290
    SMsgBreakHandlerChain(pMsg);
}

// 0x004A6350
void __stdcall TEXT_ButtonCaptureMsg(SMSGHANDLER_PARAMS* pMsg)
{
    if (GAME_IsExitPending())
    {
        pMsg->bReturn = 0;
        return;
    }

    switch (pMsg->wParamHigh)
    {
    case 1:
        TEXT_UpdateKeyState(0x101);
        break;
    case 2:
        TEXT_UpdateKeyState(0x102);
        break;
    }

    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
}

// 0x004A63B0
void __stdcall TEXT_WheelMsgHandler(SMSGHANDLER_PARAMS* pMsg)
{
    if (GAME_IsExitPending())
    {
        pMsg->bReturn = 0;
        return;
    }

    int nSteps = (short)pMsg->wParamHigh / 120;
    if (nSteps)
    {
        int nKey = 0;
// build: symbol ?gpListEntries@* 0x00724264
// build: symbol ?gnKeyConfigColumn@* 0x007246D4
        if (CMDTBL_QueryKey(gpListEntries[gnKeyConfigSelected].nId, gnKeyConfigColumn, (nSteps < 0) + 0x103, &nKey))
        {
            TEXT_UnregisterKeyConfigHandlers(1);
        }
        else if ((unsigned short)nKey)
        {
            gwGlobal_007C02C4 = nKey;
            gdwMessageTick = GetTickCount();
        }
    }

    pMsg->bReturn = 1;
    pMsg->lResult = 0;
    SMsgBreakHandlerChain(pMsg);
}





extern "C" const char* gData_00724798[16] = { // 0x00724798
    "English",
    "Spanish",
    "German",
    "French",
    "Portuguese",
    "Italian",
    "Japanese",
    "Korean",
    "Simplified Chinese",
    "Traditional Chinese",
    "Polish",
    "Russian",
    "English with Korean Chat",
    "Unknown",
    "14",
    0
};
