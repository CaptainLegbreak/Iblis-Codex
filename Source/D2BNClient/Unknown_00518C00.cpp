#include "D2BNClient.h"
#include "D2BnCache.h"
#include "FogApi.h"
#include "FogApi2.h"
#include "BnclientApi.h"
#include "D2GlideApi.h"

#define D2_ASSERT(expr, line) if (!(expr)) { FOG_DisplayHalt(&gszEmptyAssertText, sub_00408090(), line); exit(-1); }

struct BnClientInterface;

struct D2CacheHeaderStrc;

struct D2CacheHashEntryStrc;

struct D2CacheBlockEntryStrc;

extern "C" __declspec(dllimport) long __stdcall InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand); // 0x006CC3A0

void __cdecl CACHE_FreeCache(); // 0x00519300

void __cdecl BNSEND_FreeChannelList(); // 0x0051AC20

void __cdecl BNSEND_FreeGamesList(); // 0x0051B210

void __cdecl BNDOWNLOAD_StopDownloads(); // 0x0051E5D0

extern "C" int __cdecl BNDOWNLOAD_HasPendingDownloads(); // 0x0051E5E0

void __cdecl BNMESSQUEUE_InitMessageQueue(); // 0x005201E0

int __cdecl BNMESSQUEUE_FreeAllMessages(); // 0x00520440

extern "C" int __cdecl BNDOWNLOAD_SetDisconnected(); // 0x00520AD0

extern BnClientInterface gtBnClientInterface; // 0x0072FAA0

extern int gdwServerToken; // 0x008818BC

extern long gnConnected; // 0x00881BF0

extern long gnReceiveThreads; // 0x00881BF4

extern long gnDnsDone; // 0x00881BFC

extern long gnSendBusy; // 0x00881C00


extern "C" __declspec(noreturn) void __cdecl exit(int nCode); // 0x00681E09



extern D2CacheHeaderStrc* gpCacheHeader; // 0x00881880

extern D2CacheBlockEntryStrc* gpCacheBlockTable; // 0x00881884

extern unsigned int* gpCacheCryptTable; // 0x00881888

extern D2CacheHashEntryStrc* gpCacheHashTable; // 0x0088188C

extern const char gszH08EmitKey[];

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(); // 0x006CC260

extern "C" __declspec(dllimport) int __stdcall SystemTimeToFileTime(const D2SystemTimeStrc* pSystemTime, void* pFileTime); // 0x006CC26C

int __cdecl sub_0051C470_CloseBNetConnection(); // 0x0051C470

int gnLogonType; // 0x008818C0

// 0x00518C00
BnClientInterface* __cdecl sub_00518C00_GetInterface()
{
    BNMESSQUEUE_InitMessageQueue();
    return &gtBnClientInterface;
}

// 0x0051A480
void __cdecl sub_0051A480_DebugLog(const char* szFormat, ...)
{
}

// 0x0051A550
int __cdecl BNCLIENT_GetServerToken()
{
    return gdwServerToken;
}

// 0x0051BEC0
int __cdecl sub_0051BEC0_IsExpansion()
{
// build: symbol ?FOG_IsExpansion@* 0x00408F20
    return FOG_IsExpansion();
}

void __fastcall sub_00518BC0_Field00(void* pArg); // 0x00518BC0
extern "C" void __cdecl BNDOWNLOAD_ConfigureLog(); // 0x00518C70
void __cdecl BNDOWNLOAD_LogPrintf(const char* szFormat, ...); // 0x00518D40
int __fastcall CACHE_FreeCachedFile(void* pData, unsigned int nSize); // 0x005193C0
int __fastcall CACHE_LoadCachedFile(const char* szName,D2FileTimeStrc* time,void** data,unsigned int* size); // 0x00519920
extern "C" void __cdecl sub_00519DB0_HandOnDownload(); // 0x00519DB0
char* __fastcall BNSEND_QueryAdUrl(int nAdId); // 0x0051ABB0
void* __cdecl BNSEND_QueryRealms(); // 0x0051ABF0
int __fastcall BNSEND_GetChannelList(int bNoExpansion); // 0x0051AC50
int __fastcall BNSEND_JoinChannel(const char* szChannel, int bFlag, int bNoExpansion); // 0x0051ACA0
int __fastcall BNSEND_ChatCommand(const char* szText); // 0x0051AF40
int __cdecl BNSEND_CheckAd(); // 0x0051B010
int __fastcall BNSEND_SendStartAdvex(const char* szGameName, const char* szPassword, const char* szStatstring, int nGameType); // 0x0051B0E0
int __cdecl BNSEND_SendStopAdv(); // 0x0051B1B0
int __cdecl BNSEND_LeaveGame(); // 0x0051B1D0
int __fastcall BNSEND_GetStartAdvResult(int* pValue); // 0x0051B1F0
void* __fastcall BNSEND_GetGamesList(const char* szGameName, const char* szGamePassword, int nUnused1, int nUnused2); // 0x0051B240
int __fastcall BNSEND_SendNotifyJoin(const char* szGameName, const char* szPassword); // 0x0051B320
D2BnSizedReplyStrc* __fastcall BNSEND_LogonRealm(const char* szRealmName, const char* szRealmPassword); // 0x0051B460
int __fastcall BNSEND_SendAdClick(int nAdId, int bFlag); // 0x0051B6C0
int __fastcall BNSEND_SendWriteUserData(const char* szName, unsigned int nCount, const char** ppKeys, const char** ppValues); // 0x0051B6F0
int __fastcall BNSEND_SendReadUserData(const char* szAccount, unsigned int nKeys, unsigned int nCookie, const char* const* ppKeys); // 0x0051B870
int __fastcall BNSEND_GetReadUserDataReply(unsigned int nKeys, unsigned int nCookie, char** ppValues, const unsigned int* pSizes); // 0x0051B960
int __fastcall BNSEND_SetEmail(const char* szEmail); // 0x0051BA00
int __fastcall BNSEND_ResetPassword(const char* szAccountName, const char* szEmail); // 0x0051BAA0
int __fastcall BNSEND_ChangeEmail(const char* first,const char* second,const char* third); // 0x0051BB90
extern "C" void __cdecl BNSEND_GetGatewayAccess(); // 0x0051C180
void __fastcall BNSEND_GetDnsPending(int* pState); // 0x0051C210
int __fastcall BNSEND_Logon(const char* szName, const char* szPassword); // 0x0051C240
int __cdecl BNSEND_GetLogonResult(); // 0x0051C290
int __fastcall BNSEND_CreateAccount(const char* szName, const char* szPassword); // 0x0051C2D0
int __fastcall BNSEND_GetCreateAccountResult(int* pResult); // 0x0051C320
int __fastcall BNSEND_ChangePassword(const char* szAccountName, const char* szOldPassword, const char* szNewPassword); // 0x0051C350
int __fastcall BNSEND_GetChangePasswordResult(int* pResult); // 0x0051C3B0
int __fastcall BNDOWNLOAD_EnterChat(const char* szArg1, const char* szArg2, int nArg3, const char* szText, int nFlags); // 0x0051C3E0
int __cdecl BNSEND_LeaveChat(); // 0x0051C460
char __cdecl BNSEND_GetGatewayLetter(); // 0x0051CA20
int __cdecl BNDOWNLOAD_IsReady(); // 0x0051CA30
void* __cdecl BNSEND_OpenBNetConnection(); // 0x0051D1C0
int __cdecl BNNEWS_UnloadBNetNews(); // 0x0051D750
extern "C" int __fastcall BNSEND_LoadBNetNews(int (__fastcall* pfnMessage)(unsigned int nStamp, const char* szText), int (__cdecl* pfnRefresh)()); // 0x0051DBF0
int __stdcall BNSEND_CheckCDKeys(); // 0x0051E270
int __fastcall BNDOWNLOAD_SendGetFileTime(const char* szText, int nValue); // 0x0051E3D0
int __cdecl BNCLIENT_GetDownloadPercent(); // 0x0051EA70
int __fastcall BNSEND_GetPatchResult(int* pResult); // 0x0051F2D0
int __fastcall BNDOWNLOAD_RequestNamedFile(const char* szText, int nLen); // 0x00520020
unsigned int __fastcall BNMESSQUEUE_TakeMessage(int* pId, void* pBuffer); // 0x005203B0
int __fastcall BNMESSQUEUE_TakeState(D2BnStateStrc* pState); // 0x00520580
void* __cdecl sub_00520650_GetInfoText(); // 0x00520650

#pragma pack(push, 1)
struct d2data_0072FAA0_t
{
    void (__fastcall* p0)(void* pArg);
    void* (__cdecl* p1)(void);
    int (__fastcall* p2)(const char* szName, const char* szPassword);
    int (__cdecl* p3)(void);
    int (__cdecl* p4)(void);
    int (__fastcall* p5)(const char* szText);
    void* (__cdecl* p6)(void);
    int (__fastcall* p7)(const char* szChannel, int bFlag, int bNoExpansion);
    int (__fastcall* p8)(int bNoExpansion);
    unsigned int (__fastcall* p9)(int* pId, void* pBuffer);
    int (__fastcall* p10)(D2BnStateStrc* pState);
    int (__fastcall* p11)(const char* szText, int nValue);
    int (__cdecl* p12)(void);
    int (__fastcall* p13)(const char* szGameName, const char* szPassword, const char* szStatstring, int nGameType);
    void* (__fastcall* p14)(const char* szGameName, const char* szGamePassword, int nUnused1, int nUnused2);
    int (__fastcall* p15)(const char* szGameName, const char* szPassword);
    void* (__cdecl* p16)(void);
    D2BnSizedReplyStrc* (__fastcall* p17)(const char* szRealmName, const char* szRealmPassword);
    int (__fastcall* p18)(int* pResult);
    int (__cdecl* p19)(void);
    int (__fastcall* p20)(const char* szText, int nLen);
    int (__fastcall* p21)(const char* szArg1, const char* szArg2, int nArg3, const char* szText, int nFlags);
    int (__cdecl* p22)(void);
    int (__cdecl* p23)(void);
    int (__fastcall* p24)(const char* szName, const char* szPassword);
    int (__fastcall* p25)(int* pResult);
    int (__cdecl* p26)(void);
    int (__fastcall* p27)(int nAdId, int bFlag);
    void (__cdecl* p28)(void);
    int (__fastcall* p29)(const char* szName, unsigned int nCount, const char** ppKeys, const char** ppValues);
    int (__fastcall* p30)(const char* szAccount, unsigned int nKeys, unsigned int nCookie, const char* const* ppKeys);
    int (__fastcall* p31)(unsigned int nKeys, unsigned int nCookie, char** ppValues, const unsigned int* pSizes);
    void (__fastcall* p32)(int* pState);
    void (__cdecl* p33)(const char* szFormat, ...);
    void (__cdecl* p34)(void);
    int (__fastcall* p35)(int* pValue);
    int (__cdecl* p36)(void);
    int (__stdcall* p37)(void);
    void (__cdecl* p38)(void);
    int (__fastcall* p39)(const char* szAccountName, const char* szOldPassword, const char* szNewPassword);
    int (__fastcall* p40)(int* pResult);
    char* (__fastcall* p41)(int nAdId);
    int (__fastcall* p42)(int (__fastcall* pfnMessage)(unsigned int nStamp, const char* szText), int (__cdecl* pfnRefresh)());
    int (__cdecl* p43)(void);
    char (__cdecl* p44)(void);
    int (__cdecl* p45)(void);
    int (__fastcall* p46)(const char* szEmail);
    int (__fastcall* p47)(const char* szAccountName, const char* szEmail);
    int (__fastcall* p48)(const char* first,const char* second,const char* third);
    int (__cdecl* p49)(void);
    int (__fastcall* p50)(void* pData, unsigned int nSize);
    int (__fastcall* p51)(const char* szName,D2FileTimeStrc* time,void** data,unsigned int* size);
    void (__cdecl* p52)(void);
    unsigned char b53[4];
};
#pragma pack(pop)

extern "C" struct d2data_0072FAA0_t gData_0072FAA0 = { // 0x0072FAA0
    &sub_00518BC0_Field00,
    &BNSEND_OpenBNetConnection,
    &BNSEND_Logon,
    &BNSEND_GetLogonResult,
    &sub_0051C470_CloseBNetConnection,
    &BNSEND_ChatCommand,
    &sub_00520650_GetInfoText,
    &BNSEND_JoinChannel,
    &BNSEND_GetChannelList,
    &BNMESSQUEUE_TakeMessage,
    &BNMESSQUEUE_TakeState,
    &BNDOWNLOAD_SendGetFileTime,
    &BNSEND_CheckAd,
    &BNSEND_SendStartAdvex,
    &BNSEND_GetGamesList,
    &BNSEND_SendNotifyJoin,
    &BNSEND_QueryRealms,
    &BNSEND_LogonRealm,
    &BNSEND_GetPatchResult,
    &BNCLIENT_GetDownloadPercent,
    &BNDOWNLOAD_RequestNamedFile,
    &BNDOWNLOAD_EnterChat,
    &BNSEND_LeaveChat,
    &sub_0051CA10_Return14,
    &BNSEND_CreateAccount,
    &BNSEND_GetCreateAccountResult,
    &BNDOWNLOAD_IsReady,
    &BNSEND_SendAdClick,
    &BNDOWNLOAD_StopDownloads,
    &BNSEND_SendWriteUserData,
    &BNSEND_SendReadUserData,
    &BNSEND_GetReadUserDataReply,
    &BNSEND_GetDnsPending,
    &BNDOWNLOAD_LogPrintf,
    &BNDOWNLOAD_ConfigureLog,
    &BNSEND_GetStartAdvResult,
    &BNSEND_SendStopAdv,
    &BNSEND_CheckCDKeys,
    &BNSEND_GetGatewayAccess,
    &BNSEND_ChangePassword,
    &BNSEND_GetChangePasswordResult,
    &BNSEND_QueryAdUrl,
    &BNSEND_LoadBNetNews,
    &BNNEWS_UnloadBNetNews,
    &BNSEND_GetGatewayLetter,
    &BNCLIENT_IsSetEmailRequested,
    &BNSEND_SetEmail,
    &BNSEND_ResetPassword,
    &BNSEND_ChangeEmail,
    &BNSEND_LeaveGame,
    &CACHE_FreeCachedFile,
    &CACHE_LoadCachedFile,
    &sub_00519DB0_HandOnDownload,
    { 0 }
};
#pragma comment(linker, "/alternatename:?gtBnClientInterface@@3UBnClientInterface@@A=_gData_0072FAA0")

