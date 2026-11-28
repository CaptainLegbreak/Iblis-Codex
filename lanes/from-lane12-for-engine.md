# From lane 12, for the engine (Iblis-Engine, lane 14)

Kept by lane 12; the coordinator copies it to Iblis-Engine. The coordinator's 15:05 PT ruling asked for this list.

## Void functions whose callers read eax after the call

Each definition below is `void` (its bytes end without setting eax to anything meaningful), but in the original
at least one caller uses eax after the call as the function's result. Codex keeps the definition void and
writes those callers' calls through an int-returning function-pointer type (allowed in the audit by the same ruling).
**Under VS 2022 that eax holds something else**: the engine must make each of these return the value the
original's eax actually held at that point (read it from the callee's last instructions: usually the return
value of the callee's own last call, or a register it last loaded).

Read on main 1e3ab50eb (2026-11-28) from linkdebt's type_disagreement items where the definition's decorated
name returns void and the caller's declaration returns a value; "use" is the caller's line.

| Callee (address, file) | Caller and what it does with the value |
| --- | --- |
| `IMAGE_Destroy` (0x004FD0F0, D2Win/Src/D2WinImage.cpp) | D2WinMain.cpp:931 `nResult = IMAGE_Destroy(pControl);` (the control-destroy switch returns nResult) |
| `IMAGE2_Destroy` (0x004FD100, D2WinImage.cpp) | D2WinMain.cpp:936, the same switch |
| `ANIMIMAGE_Destroy` (0x00500300, D2Win/D2WinAnimImage.cpp) | D2WinMain.cpp:941, the same switch |
| `SCROLLBAR_Destroy` (0x00507EE0) | D2WinMain.cpp:946, the same switch |
| `TIMER_Destroy` (0x004FD820, D2Win/Src/D2WinTimer.cpp) | D2WinMain.cpp:961, the same switch |
| `PROGRESSBAR_Destroy` (0x00507DB0, D2Win/Src/D2WinProgressBar.cpp) | D2WinMain.cpp:971, the same switch. All six end in `CONTROL_RemoveFromList`, itself void: eax is what that call left |
| `WINDOW_PlayCutscene` (0x004F5D60, D2Gfx/SRC/Window.cpp) | D2WinMain.cpp:617 `return WINDOW_PlayCutscene();` (a tail call: the D2Win export returns the D2Gfx function's eax) |
| `CmpDoLensEffect` (0x00608C00, D2CMP/SRC/FastCmp.cpp) | D2Gdi gdiCore.cpp:894 `return CmpDoLensEffect(...)` (tail call) |
| `MSG_SendWardenPacket` (0x00478830, D2Client/GAME/Msg.cpp) | D2Client WARDEN/WardenClient.cpp:726 `return MSG_SendWardenPacket(pData, nSize);` (tail call) |
| `sub_006B77B0_Call` (0x006B77B0, D2Direct3D/Unknown_006B7250.cpp) | the same file, :658 `return sub_006B77B0_Call(...)` (tail call) |
| `Mul` (0x004242C0, Storm/SOURCE/SBig_004242C0.cpp) | Storm SBig.cpp:333 `return Mul(...)` (tail call) |
| `SBigAdd` (0x00423790), `SBigSub` (0x00423AC0), `SBigShl` (0x00423A80), `SBigMod` (0x00424ED0) (Storm/SOURCE/SBig.cpp) | Bnclient Unknown_0052A240.cpp:67, :83, :61, :125 `return SBigX(hResult, hLeft, hRight);` (tail calls through Bnclient's wrappers) |
| `SBigFromBinary` (0x00423850, SBig.cpp) | Storm Unknown_00425720.cpp:275 `return SBigFromBinary(...)` (tail call); also declared int in WardenClient.cpp and Unknown_0052A240.cpp |
| `SBigDel` (0x00424E40, SBig.cpp) | D2Client GAME/Game.cpp:910 `return SBigDel(pArg);` (tail call) |
| `SBigNew`, `SBigFromUnsigned`, `SBigDiv` (SBig.cpp) | declared int in Bnclient Unknown_0052A240.cpp; the uses are inside its wrappers (multi-line), same pattern as above |
| `BNDOWNLOAD_DecodeCDKey` (0x00522AE0, D2BNClient/BnDownload.cpp) | declared int in BnSend.cpp and BNNews.cpp (4 + 1 refs) |
| `TEXTURE_CelDraw` (0x004F6480, D2Gfx/SRC/Window.cpp) | declared int in D2Client ENGINE/Cursor.cpp (3 refs) |
| `INV_BuildItemDamageText` (0x00485410, D2Client/UI/inv.cpp) | declared int in inv_0048DD90.cpp |
| `DRLGOUTDOORS_AlterAdjacentPresetGridCells` (0x00674160), `DRLGOUTDOORS_SetBlankGridCell` (0x006741A0) (D2Common/Unknown_00674040.cpp) | declared int in D2Common OutSiege.cpp |
| `ACT3Q4_UnitIterate_UpdateCurrentQuestState` (0x005BA290, D2Game/Quests/a3q4.cpp) | called through a unit-iterator callback type that returns int (the iterator reads eax to decide whether to go on) |
| `CHARSEL_HandleCharList` (0x0043AAB0, D2Launch/Src/CharSel.cpp) | a message-handler table entry whose type returns int |

The tail calls matter most: `return f();` where `f` is void compiles in the original to `jmp f`, so the caller's
own return value is exactly the eax `f` leaves. A VS 2022 build of the engine must give `f` that return value.
