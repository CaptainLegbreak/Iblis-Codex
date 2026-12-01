#pragma once
// D2Launch's exports that the other modules call; included only by the units that use it.

struct D2CelFileStrc;
struct D2CharSelCacheStrc;
struct D2ConfigStrc;
struct D2LaunchCharEntryStrc;
struct D2LaunchSlotStrc;
struct D2StatusStrc;
struct D2WinControlStrc;
struct SMSGHANDLER_PARAMS;
struct Unicode;

void* __fastcall sub_0042E590_SetOwner(void* pOwner); // 0x0042E590
void __cdecl sub_0042E5A0_Nop(); // 0x0042E5A0
char* __cdecl CHARSEL_StrStr(char* szString, const char* szSubString); // 0x0042E5B0
void __cdecl MAINMENUS_SetGatewayFlag(); // 0x0042E6B0
int __fastcall MAINMENUS_ReadPaletteFiles(const char* szFile1, const char* szFile2); // 0x0042F2E0
void __cdecl MAINMENUS_DestroyStatusScreen(); // 0x0042F880
void __cdecl MAINMENUS_ShowProgressScreen(); // 0x0042F890
void __cdecl MAINMENUS_UpdateProgress(); // 0x0042F990
void __cdecl MAINMENUS_ClearStopMainLoop(); // 0x0042FA20
int __stdcall MAINMENUS_IsRestrictedChar(D2WinControlStrc* pControl, int nUnused, const char* pChar); // 0x0042FDE0
void __fastcall MAINMENUS_SetValue(int nValue); // 0x0042FF10
void __cdecl MAINMENUS_ShowLocalAddress(); // 0x0042FF20
int __stdcall sub_00430120_OnToggle(SMSGHANDLER_PARAMS* pMsg); // 0x00430120
int __stdcall sub_00430160_OnToggle(SMSGHANDLER_PARAMS* pMsg); // 0x00430160
int __fastcall MAINMENUS_ShowOptionDescription(unsigned int nArg, int nMode, int nStringId1, int nStringId2); // 0x004307A0
int __stdcall MAINMENUS_OnHoverSorceress(SMSGHANDLER_PARAMS* pMsg); // 0x00430840
int __stdcall MAINMENUS_OnHoverAmazon(SMSGHANDLER_PARAMS* pMsg); // 0x00430870
int __stdcall MAINMENUS_OnHoverNecromancer(SMSGHANDLER_PARAMS* pMsg); // 0x00430920
int __stdcall MAINMENUS_OnHoverBarbarian(SMSGHANDLER_PARAMS* pMsg); // 0x00430950
int __stdcall MAINMENUS_OnHoverPaladin(SMSGHANDLER_PARAMS* pMsg); // 0x00430980
int __stdcall MAINMENUS_AddToSlots(void* pEntry); // 0x004309C0
int __cdecl MAINMENUS_FreeSlots(); // 0x00430A20
int __cdecl MAINMENUS_CompareNames(const void* pEntry1, const void* pEntry2); // 0x00430B00
void __cdecl MAINMENUS_CreateLoginScreen(); // 0x00432100
extern "C" void __cdecl MAINMENUS_ConfigureLanguageLayout(); // 0x00432EF0
int __stdcall MAINMENUS_PollCharDelete(int nArg); // 0x00433020
int __stdcall MAINMENUS_PollCharUpgrade(int nArg); // 0x00433060
int __fastcall MAINMENUS_DeleteCharacter(D2LaunchCharEntryStrc* pEntry, const char* szName); // 0x00434960
int __fastcall MAINMENUS_UpgradeCharacter(D2LaunchCharEntryStrc* pEntry, const char* szName); // 0x004349B0
int __fastcall MAINMENUS_JoinGame(const char* szGameName, unsigned short wFlags, char nMode, const char* szPassword); // 0x00434A00
void __cdecl MAINMENUS_ShowLoginScreen(); // 0x00435330
int __fastcall MAINMENUS_RunFrontEnd(D2ConfigStrc* pRecord); // 0x004359D0
int __stdcall MAINMENUS_AskEmailRegistration(int nArg); // 0x00436C90
void __cdecl MAINMENUS_UpdateTwoEditOk(); // 0x00436CF0
int __stdcall MAINMENUS_OnTwoEditChange(int nArg); // 0x00436D40
void __cdecl CHARSEL_CreateConnectScreen(); // 0x00436D50
int __cdecl MAINMENUS_IsConnectCancelled(); // 0x00436EA0
int __stdcall MAINMENUS_OnResetPasswordDone(int unused); // 0x004370B0
int __stdcall MAINMENUS_UpdateConnectStatus(int nArg); // 0x004374F0
void __cdecl MAINMENUS_CreateStatusScreen(); // 0x00437550
int __stdcall MAINMENUS_ConfirmText(int nArg); // 0x00437620
int __fastcall CHARSEL_IsExpansionFlag(int nValue); // 0x004379D0
unsigned int __fastcall CHARSEL_GetProgression(unsigned int nValue); // 0x004379E0
void __cdecl CHARSEL_RefreshRealmList(); // 0x004379F0
int __cdecl CHARSEL_FreeSlots(); // 0x00437A60
void* __fastcall CHARSEL_CacheFind(const char* szKey); // 0x00437A70
void __fastcall CHARSEL_CacheStore(const char* szKey, const void* pData, unsigned int nSize); // 0x00437AB0
void __cdecl CHARSEL_FreeCache(); // 0x00437B90
void __cdecl CHARSEL_ScrollNameControl(); // 0x00437C90
void* __cdecl GAME_GetPreferredRealm(); // 0x00437D00
void __fastcall CHARSEL_CopyBaseName(const char* szName); // 0x00437F30
void __cdecl CHARSEL_FreeCharEntry(); // 0x00438060
void __cdecl CHARSEL_FreeCharList(); // 0x00438EA0
int __fastcall CHARSEL_IsValidCharName(const char* szName); // 0x00438F40
int __stdcall CHARSEL_OnCharSelectOk(int nArg); // 0x00439840
void __fastcall CHARSEL_JoinSelectedWithDifficulty(SMSGHANDLER_PARAMS* pMsg, int nMode); // 0x00439AF0
int __stdcall CHARSEL_OnNormalDifficulty(SMSGHANDLER_PARAMS* pMsg); // 0x00439B80
int __stdcall CHARSEL_OnNightmareDifficulty(SMSGHANDLER_PARAMS* pMsg); // 0x00439BA0
int __stdcall CHARSEL_OnHellDifficulty(SMSGHANDLER_PARAMS* pMsg); // 0x00439BC0
int __stdcall CHARSEL_OnScroll(SMSGHANDLER_PARAMS* pMsg); // 0x00439DF0
void __stdcall CHARSEL_AddToScrollValue(int nDelta); // 0x00439E60
int __stdcall CHARSEL_HandleListKey(SMSGHANDLER_PARAMS* pMsg); // 0x00439E90
int __stdcall CHARSEL_OnListKeyDown(SMSGHANDLER_PARAMS* pMsg); // 0x0043A0D0
int __cdecl CHARSEL_InitRealmScreen(); // 0x0043A2B0
extern "C" int __stdcall CHARSEL_CreateNotice(const Unicode* pTitle, const Unicode* pText, int nState, unsigned char nSel); // 0x0043A460
void __cdecl CHARSEL_ShowString(); // 0x0043A610
void __cdecl CHARSEL_RefreshCharEntry(); // 0x0043A650
int __stdcall CHARSEL_OnRealmChosen(SMSGHANDLER_PARAMS* pMsg); // 0x0043A950
int __stdcall CHARSEL_CopyName(int nArg); // 0x0043A9A0
int __stdcall CHARSEL_OnListClick(SMSGHANDLER_PARAMS* pMsg); // 0x0043A9D0
void __fastcall CHARSEL_UseName(char* szName); // 0x0043ADB0
void __cdecl CHARSEL_InitCharList(); // 0x0043AE30
int __stdcall CHARSEL_OnName(SMSGHANDLER_PARAMS* pMsg); // 0x0043B490
int __fastcall CHARSEL_InitFuncTable(D2ConfigStrc* pRecord); // 0x0043B7A0
int __cdecl CHARSEL_IsCancelled(); // 0x0043B830
int __cdecl CHARSEL_IsBattleNetConnected(); // 0x0043B840
int __stdcall CHARSEL_OnDownloadTick(int nArg); // 0x0043B850
int __stdcall CHARSEL_OnLogonTick(int nArg); // 0x0043B890
int __stdcall CHARSEL_OnCreateAccountTick(int nArg); // 0x0043B8E0
int __stdcall CHARSEL_OnChangePasswordTick(int nArg); // 0x0043B940
int __fastcall CHARSEL_HandleStatus(D2StatusStrc* pStatus); // 0x0043B9F0
int __cdecl CHARSEL_ConnectToBattleNet(); // 0x0043BF60
int __fastcall CHARSEL_Connect(D2ConfigStrc* pRecord, int bFlag, int nMode); // 0x0043C180
void __fastcall MAINMENUS_DeleteCharFiles(const char* szCharName, const char* szSubdirectory); // 0x0043C750
extern int gnLogonRetries; // 0x0070CC4C
extern D2WinControlStrc* gpControl_00779338; // 0x00779338
extern D2WinControlStrc* gpControl_00779344; // 0x00779344
extern char gszOldPassword[24]; // 0x00779550
extern D2WinControlStrc* gpControl_00779588; // 0x00779588
extern D2WinControlStrc* gpGatewayList; // 0x00779590
extern D2WinControlStrc* gpControl_007795A0; // 0x007795A0
extern D2WinControlStrc* gpControl_007795A4; // 0x007795A4
extern D2WinControlStrc* gpControl_007795E0; // 0x007795E0
extern D2WinControlStrc* gpControl_007795E4; // 0x007795E4
extern int gbConnectCancelled; // 0x007795F4
extern D2CelFileStrc* gpCellFile; // 0x00779700
extern D2CelFileStrc* gpCharacterCreateCelFile; // 0x00779724
extern D2CelFileStrc* gpFireCelFile; // 0x00779728
extern D2CelFileStrc* gpMediumSelButtonBlankCelFile; // 0x00779744
extern D2CelFileStrc* gpCharSelectBckgCelFile; // 0x00779768
extern D2CelFileStrc* gpPopUpWideCelFile; // 0x007797A0
extern D2CelFileStrc* gpPopUpLargestCelFile; // 0x007797A4
extern D2CelFileStrc* gpTileableDialogCelFile; // 0x007797A8
extern D2CelFileStrc* gpPopUpOk2CelFile; // 0x007797AC
extern D2CelFileStrc* gpOkCancelButtonBlankCelFile; // 0x007797B0
extern D2CelFileStrc* gpCancelButtonBlankCelFile; // 0x007797B4
extern D2CelFileStrc* gpPasswordCelFile; // 0x007797B8
extern D2CelFileStrc* gpTextBoxCelFile; // 0x007797BC
extern D2CelFileStrc* gpClickBoxCelFile; // 0x007797C0
extern D2CelFileStrc* gpJoinGameClickBoxGreyCelFile; // 0x007797C4
extern D2CelFileStrc* gpRealmBckgCelFile; // 0x007797C8
extern D2CelFileStrc* gpJoinGameScrollBarsCelFile; // 0x007797CC
extern D2CelFileStrc* gpTcpIpBckgCelFile; // 0x007797D0
extern D2CelFileStrc* gpIPAddressBoxCelFile; // 0x007797D4
extern D2CelFileStrc* gpDownloadPatchBckgCelFile; // 0x007797D8
extern D2CelFileStrc* gpDownloadPatchBall2CelFile; // 0x007797DC
extern D2CelFileStrc* gapAssassinCelFiles; // 0x007797E0
extern D2CelFileStrc* gapDruidCelFiles; // 0x007797F4
extern D2CelFileStrc* gapAmazonCelFiles; // 0x00779808
extern D2CelFileStrc* gapNecromancerCelFiles; // 0x0077981C
extern D2CelFileStrc* gapBarbarianCelFiles; // 0x00779830
extern D2CelFileStrc* gapSorceressCelFiles; // 0x00779844
extern D2CelFileStrc* gapPaladinCelFiles; // 0x00779858
extern D2CelFileStrc* gapNecromancerSCelFiles; // 0x00779888
extern D2CelFileStrc* gapSorceressSCelFiles; // 0x0077989C
extern D2CelFileStrc* gpBaFwSCelFile; // 0x007798B0
extern D2CelFileStrc* gpPaFwSCelFile; // 0x007798C4
extern int gnListPos; // 0x0077996C
extern D2WinControlStrc* gpProgressText; // 0x00779978
extern D2WinControlStrc* gpProgressBar; // 0x0077997C
extern D2LaunchSlotStrc** gppSlots; // 0x00779988
extern D2WinControlStrc* gpControl_007799D4; // 0x007799D4
extern D2WinControlStrc* gpButton; // 0x007799E4
extern D2WinControlStrc* gpCharDescriptionText; // 0x007799F0
extern D2WinControlStrc* gpControl_007799F8; // 0x007799F8
extern int ganRowValues_007799FC[8]; // 0x007799FC
extern D2WinControlStrc* gpScrollUpButton; // 0x00779A1C
extern D2WinControlStrc* gapRowControls[8]; // 0x00779A20
extern void* gapRowControlsX[8]; // 0x00779B40
extern D2WinControlStrc* gpScrollDownButton; // 0x00779B64
extern char gszCharName[256]; // 0x00779B68
extern D2WinControlStrc* gpControl_00779C70; // 0x00779C70
extern D2WinControlStrc* gpControl_00779C78; // 0x00779C78
extern char gszEnteredName[256]; // 0x00779C88
extern int gfHasCharEntries; // 0x00779DA4
extern int gnBusy; // 0x00779DAC
extern char* gpszName; // 0x00779DB0
extern D2CharSelCacheStrc* gpCharSelCache; // 0x00779DE8
extern unsigned long gdwLastClick; // 0x00779DEC
extern char gszLastAccount[16]; // 0x0077ABF4
extern int gfCharSelCancelled; // 0x0077AC04
