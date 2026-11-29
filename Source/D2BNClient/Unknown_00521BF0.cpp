#include "D2BNClient.h"

#include "D2BnCryptTypes.h"

#include "D2BnMessages.h"
#include "FogApi.h"
#include "StormApi.h"
#include "D2CommonApi.h"
#include "D2LangApi.h"
#include "FogApi.h"
#include "StormApi.h"
#include "FogApi2.h"
#include "StormApi2.h"
#include "D2WinApi.h"
#include "D2NetApi.h"
#include "D2CommonApi3.h"
#include "D2ClientApi.h"
#include "D2NetApi2.h"
#include "BnclientApi.h"
#include "D2DDrawApi.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void); // 0x006CC260

extern "C" __declspec(dllimport) int __stdcall SystemTimeToFileTime(const D2SystemTimeStrc* pSystemTime, D2FileTimeStrc* pFileTime); // 0x006CC26C

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize);

extern "C" long __cdecl _time32(long* pTime); // 0x006850E6

int __cdecl sub_0051BEC0_IsExpansion(); // 0x0051BEC0

int __fastcall BNSEND_SendPacket(unsigned char nId, const void* pData, unsigned int nSize); // 0x0051C5C0

int __cdecl BNDOWNLOAD_HasArchiveName(); // 0x0051EAA0

int __fastcall BNMESSQUEUE_SetError(int nError); // 0x005204A0

struct D2Storm408ElemStrc
{
    char unk0x00[0x408];
};

struct D2BnChangeProofStrc
{
    unsigned char abProof[0x14];
    unsigned char abVerifier[0x40];
};

extern "C" int __cdecl memcmp(const void* pBuffer1, const void* pBuffer2, unsigned int nSize);

unsigned char gabNewVerifier[0x40];                                                                // 0x00882640

D2BigLoginRecordStrc gtLoginRecord;                                                                // 0x00882680

struct D2CDKeyInfoStrc
{
    unsigned int nKeyLength;
    int nProduct;
    int nValue1;
    int f_C;
    unsigned char abDigest[20];
};
struct D2AuthCheckPacketStrc;
struct D2AuthCheckPacketStrc
{
    unsigned int dwClientToken;
    unsigned int nVersion;
    unsigned int nChecksum;
    unsigned int nKeys;
    unsigned int bSpawn;
    D2CDKeyInfoStrc pKeys[2];
    char szData[0x200];
};
int __fastcall BNDOWNLOAD_RunCheckRevision(unsigned int* pExeVersion, unsigned int* pExeHash, char* szText); // 0x0051E6D0
unsigned int __fastcall BNDOWNLOAD_GetAlignedData(unsigned int nSize); // 0x00523020
extern unsigned int gdwBnClientToken; // 0x00882530

// build: symbol ??__EgtBigPair@@YAXXZ 0x006CAEF0
// build: symbol ??__FgtBigPair@@YAXXZ 0x006CB480
D2BigPairStrc gtBigPair;                                                                           // 0x0088273C

class BNGatewayAccess
{
public:
    const char* __stdcall DNS(int nGateway);                                                                 // 0x00518040
    void __stdcall Load();                                                                                   // 0x005186D0
    int unk0x00;
    int unk0x04;
    int m_nNumGateways;
    int m_nCurGateway;
};

struct D2BnAuthInfoPacketStrc
{
    unsigned int nProtocol;
    unsigned int nPlatform;
    unsigned int nProduct;
    unsigned int nVersion;
    unsigned int nLanguage;
    unsigned int nLocalIp;
    int nTimeZoneBias;
    unsigned int nLcid;
    unsigned int nLangId;
    unsigned int nCountryAbbrev;
    char szCountry[0x100];
};

struct D2BnLogonPacketStrc
{
    unsigned char abPublic[0x20];
    char szName[0x100];
};

struct D2BnAuthAccountCreatePacketStrc
{
    unsigned char abSalt[0x20];
    unsigned char abVerifier[0x20];
    char szName[0x100];
};

struct D2BnUpgradeInputStrc
{
    unsigned int nTick;
    unsigned int nServerToken;
    unsigned char abDigest[0x14];
};

struct D2BnUpgradePacketStrc
{
    unsigned int nTick;
    unsigned char abProof[0x14];
    unsigned char abVerifier[0x40];
};

extern "C" __declspec(dllimport) unsigned short __stdcall GetSystemDefaultLangID(void);                    // 0x006CC354

int __fastcall BNSEND_GetSockName(void* pAddress, int* pnLength); // 0x0051C9E0

void __cdecl GRID_LockCDKeys();                                                                     // 0x005234D0

void __cdecl GRID_UnlockCDKeys();                                                                   // 0x005239C0

extern "C" const char gszKernel32[];                                                               // 0x006CD6E4

extern int gnLoginRetryCount;                                                                              // 0x00882538

extern char gszAccountName[0x100];                                                                 // 0x00882540

typedef int (__fastcall* D2BnPacketHandler)(const void* pData, int nSize);

int __fastcall BNSEND_BuildCDKeyInfoForSlot(D2CDKeyInfoStrc* pInfo, unsigned int dwClientToken, int nSlot); // 0x0051E340
const char* __cdecl GAME_GetExeInfo(); // 0x00523AA0

static unsigned int GetUILanguageId()
{
    void* hKernel = LoadLibraryA(gszKernel32);
    if (hKernel)
    {
        unsigned short (__stdcall* pfnGetUILanguage)() = (unsigned short (__stdcall*)())GetProcAddress(hKernel, "GetSystemDefaultUILanguage");
        if (pfnGetUILanguage)
        {
            unsigned short nLangId = pfnGetUILanguage();
            FreeLibrary(hKernel);
            return nLangId;
        }
        FreeLibrary(hKernel);
    }
    return GetSystemDefaultLangID();
}

// 0x00521BF0
int __stdcall BNSEND_SendAuthInfo()
{
    D2BnAuthInfoPacketStrc tPacket;
    memset(&tPacket, 0, sizeof(tPacket));
    tPacket.nProtocol = 0;
    tPacket.nPlatform = 0x49583836;
    tPacket.nProduct = sub_0051BEC0_IsExpansion() ? 0x44325850 : 0x44324456;
    tPacket.nVersion = 0xE;
    STRTABLE_GetLanguageInfoField(&tPacket.nLanguage, 3);

    D2SockAddrInStrc tAddress;
    int nLength = 0x10;
    tPacket.nLocalIp = BNSEND_GetSockName(&tAddress, &nLength) ? tAddress.sin_addr.s_addr : 0;

    D2FileTimeStrc tLocalFileTime;
    D2FileTimeStrc tSystemFileTime;
    D2SystemTimeStrc tSystemTime;
    D2SystemTimeStrc tLocalTime;
    GetSystemTime(&tSystemTime);
    GetLocalTime(&tLocalTime);
    SystemTimeToFileTime(&tSystemTime, &tSystemFileTime);
    SystemTimeToFileTime(&tLocalTime, &tLocalFileTime);
    tPacket.nTimeZoneBias = (int)((*(__int64*)&tSystemFileTime - *(__int64*)&tLocalFileTime) / 600000000);
    tPacket.nLcid = GetUserDefaultLCID();
    tPacket.nLangId = GetUILanguageId();

    char szAbbrev[0x40];
    GetLocaleInfoA(0x400, 7, szAbbrev, sizeof(szAbbrev));
    szAbbrev[3] = 0;
    tPacket.nCountryAbbrev = *(unsigned int*)szAbbrev;
    GetLocaleInfoA(0x400, 0x1002, tPacket.szCountry, sizeof(tPacket.szCountry));
    BNSEND_SendPacket(0x50, &tPacket, SStrLen(tPacket.szCountry) + 0x29);
    return 1;
}

// 0x00521DC0
int __cdecl sub_00521DC0_SendAuthCheck()
{
    D2AuthCheckPacketStrc tPacket;
    memset(&tPacket, 0, sizeof(tPacket));

    const long nTime = _time32(0);
    gdwBnClientToken += GetTickCount() + nTime;
    tPacket.dwClientToken = gdwBnClientToken;

    if (!BNDOWNLOAD_HasArchiveName())
    {
        do
        {
            if (GAME_GetAbortFlag())
            {
                return 0;
            }

            Sleep(10);
        }
        while (!BNDOWNLOAD_HasArchiveName());
    }

    char szText[0x100];
    if (!BNDOWNLOAD_RunCheckRevision(&tPacket.nVersion, &tPacket.nChecksum, szText))
    {
        BNMESSQUEUE_SetError(1);
        return 0;
    }

    tPacket.bSpawn = 0;
    GRID_LockCDKeys();

    char* pString;
    if (sub_0051BEC0_IsExpansion())
    {
        pString = &tPacket.szData[SStrCopy(tPacket.szData, szText, 0x200) + 1];
        tPacket.nKeys = 2;
        BNSEND_BuildCDKeyInfoForSlot(&tPacket.pKeys[0], gdwBnClientToken, 0);
        BNSEND_BuildCDKeyInfoForSlot(&tPacket.pKeys[1], gdwBnClientToken, 1);
        SStrCopy(pString, GAME_GetExeInfo(), &tPacket.szData[0x200] - pString);
    }
    else
    {
        char* pData = (char*)&tPacket.pKeys[1];
        pString = &pData[SStrCopy(pData, szText, 0x200) + 1];
        tPacket.nKeys = 1;
        BNSEND_BuildCDKeyInfoForSlot(&tPacket.pKeys[0], gdwBnClientToken, 0);
        SStrCopy(pString, GAME_GetExeInfo(), &pData[0x200] - pString);
    }

    GRID_UnlockCDKeys();
// build: symbol ?BNSEND_SendPacket@* 0x0051C5C0
    BNSEND_SendPacket(0x51, &tPacket, (pString - (char*)&tPacket) + SStrLen(pString) + 1);
    return 1;
}

// 0x00521F60
int __fastcall BNSEND_SendAccountLogon(const char* szName, const char* szPassword)
{
    D2BnLogonPacketStrc tPacket;
    char szPasswordUpper[0x100];
    char szNameUpper[0x100];
    gnLoginRetryCount = 0;
    SStrCopy(gszAccountName, szName, 0x100);
// build: symbol ?SMemZero@* 0x0041D300
    SMemZero(&gtLoginRecord, sizeof(gtLoginRecord));
    SStrCopy(szNameUpper, szName, 0x100);
    SStrUpper(szNameUpper);
    SStrCopy(szPasswordUpper, szPassword, 0x100);
    SStrUpper(szPasswordUpper);
    gtBigPair.sub_005286D0_InitLogin(&gtLoginRecord, szNameUpper, szPasswordUpper);
    SMemCopy(tPacket.abPublic, gtLoginRecord.abPublic, sizeof(tPacket.abPublic));
    unsigned int nLength = SStrCopy(tPacket.szName, szName, 0x100);
    BNSEND_SendPacket(0x53, &tPacket, nLength + 0x21);
    return 1;
}

// 0x005220B0
int __fastcall BNSEND_SendAccountLogonProof(const unsigned char* pSalt, const unsigned char* pServerPublic)
{
    unsigned char abProof[0x14];
    const int bResult = gtBigPair.sub_00528760_ComputeLoginProof(&gtLoginRecord, pSalt, pServerPublic);
    SMemZero(gtLoginRecord.szPassword, sizeof(gtLoginRecord.szPassword));
    if (bResult)
    {
        SMemCopy(abProof, gtLoginRecord.abProof, sizeof(abProof));
        BNSEND_SendPacket(0x54, abProof, sizeof(abProof));
        return 1;
    }
    return 0;
}

// 0x00522130
int __fastcall BNSEND_SendAccountCreate(const char* szName, const char* szPassword)
{
    D2BnAuthAccountCreatePacketStrc tPacket;
    char szPasswordUpper[0x100];
    char szNameUpper[0x100];
    SStrCopy(szNameUpper, szName, 0x100);
    SStrUpper(szNameUpper);
    SStrCopy(szPasswordUpper, szPassword, 0x100);
    SStrUpper(szPasswordUpper);
// build: symbol ?MakeVerifier@* 0x00528660
    gtBigPair.MakeVerifier(szNameUpper, szPasswordUpper, tPacket.abSalt, tPacket.abVerifier);
    unsigned int nLength = SStrCopy(tPacket.szName, szName, 0x7FFFFFFF);
    BNSEND_SendPacket(0x52, &tPacket, nLength + 0x41);
    return 1;
}

// 0x005221F0
int __fastcall BNSEND_SendAccountChange(const char* szAccountName, const char* szOldPassword, const char* szNewPassword)
{
    D2BnLogonPacketStrc tPacket;
    char szOldUpper[0x100];
    char szNewUpper[0x100];
    char szAccountUpper[0x100];
    gnLoginRetryCount = 0;
    SMemZero(&gtLoginRecord, sizeof(gtLoginRecord));
    SStrCopy(szAccountUpper, szAccountName, 0x100);
    SStrUpper(szAccountUpper);
    SStrCopy(szOldUpper, szOldPassword, 0x100);
    SStrUpper(szOldUpper);
    SStrCopy(szNewUpper, szNewPassword, 0x100);
    SStrUpper(szNewUpper);
    gtBigPair.MakeVerifier(szAccountUpper, szNewUpper, gabNewVerifier, &gabNewVerifier[0x20]);
    gtBigPair.sub_005286D0_InitLogin(&gtLoginRecord, szAccountUpper, szOldUpper);
    SMemCopy(tPacket.abPublic, gtLoginRecord.abPublic, sizeof(tPacket.abPublic));
    unsigned int nLength = SStrCopy(tPacket.szName, szAccountName, 0x100);
    BNSEND_SendPacket(0x55, &tPacket, nLength + 0x21);
    return 0;
}

// 0x00522310
int __fastcall BNSEND_SendAccountChangeProof(const unsigned char* pSalt, const unsigned char* pServerPublic)
{
    D2BnChangeProofStrc tPacket;
    const int bResult = gtBigPair.sub_00528760_ComputeLoginProof(&gtLoginRecord, pSalt, pServerPublic);
    SMemZero(gtLoginRecord.szPassword, sizeof(gtLoginRecord.szPassword));
    if (bResult)
    {
        SMemCopy(tPacket.abProof, gtLoginRecord.abProof, sizeof(tPacket.abProof));
        SMemCopy(tPacket.abVerifier, gabNewVerifier, sizeof(tPacket.abVerifier));
        SMemZero(gabNewVerifier, sizeof(gabNewVerifier));
        BNSEND_SendPacket(0x56, &tPacket, sizeof(tPacket));
        return 1;
    }
    return 0;
}

// 0x005223F0
int __fastcall BNSEND_SendAccountUpgradeProof(unsigned int nServerToken)
{
    D2BnUpgradePacketStrc tPacket;
    D2BnUpgradeInputStrc tInput;
    char szPassword[0x100];
    tInput.nTick = GetTickCount();
    tInput.nServerToken = nServerToken;
    CharLowerBuffA(szPassword, SStrCopy(szPassword, gtLoginRecord.szPassword, 0x100));
    BNDOWNLOAD_HashBuffer(tInput.abDigest, szPassword, SStrLen(szPassword));
    tPacket.nTick = tInput.nTick;
    BNDOWNLOAD_HashBuffer(tPacket.abProof, &tInput, sizeof(tInput));
    SMemCopy(tPacket.abVerifier, gabNewVerifier, sizeof(tPacket.abVerifier));
    SMemZero(gabNewVerifier, sizeof(gabNewVerifier));
    BNSEND_SendPacket(0x58, &tPacket, sizeof(tPacket));
    return 0;
}

// 0x005224C0
int __fastcall BNSEND_CheckServerProof(const unsigned char* pServerProof)
{
    return gtBigPair.BNSEND_CompareServerProof(&gtLoginRecord, pServerProof);
}

// 0x005224E0
int __cdecl GAME_GetLoginRetryCount()
{
    return gnLoginRetryCount;
}

// 0x005224F0
void __cdecl BNSEND_ClearPassword()
{
    SMemZero(gtLoginRecord.szPassword, sizeof(gtLoginRecord.szPassword));
}

// 0x00528890
int D2BigPairStrc::BNSEND_CompareServerProof(const D2BigLoginRecordStrc* pRecord, const unsigned char* pServerProof)
{
    unsigned char abProof[0x14];
    pState->sub_00528480_HashThreeBlocks(pRecord->abPublic, pRecord->abProof, pRecord->abKey, abProof);
    return memcmp(abProof, pServerProof, sizeof(abProof)) == 0;
}

int __fastcall BNDOWNLOAD_HandleChatEvent(const void*, unsigned int); // 0x00520660
int __fastcall BNDOWNLOAD_HandleCreateAccount(const int*, unsigned int); // 0x00520C50
int __fastcall BNDOWNLOAD_HandleCreateAccountEx(const int*, unsigned int); // 0x00520C60
int __fastcall BNDOWNLOAD_HandleChangePassword(const int*, unsigned int); // 0x00520C80
int __fastcall BNDOWNLOAD_HandleClientId(const D2BnClientIdReplyStrc*, unsigned int); // 0x00520CB0
int __fastcall BNDOWNLOAD_HandleLogonChallenge(const int*, unsigned int); // 0x00520D50
int __fastcall BNDOWNLOAD_HandleStartAdvex(const int*, unsigned int); // 0x00520D60
int __fastcall BNDOWNLOAD_HandleLogonChallengeEx(const int*, unsigned int); // 0x00520D70
int __fastcall BNDOWNLOAD_HandleLogonResponse(const int*, unsigned int); // 0x00520DA0
extern "C" void __cdecl BNDOWNLOAD_HandleStatus(); // 0x00520DC0
extern "C" void __cdecl BNDOWNLOAD_HandleReportVersion(); // 0x00520E50
int __fastcall BNDOWNLOAD_HandleStartVersioning(const D2BnStartVersioningStrc*, unsigned int); // 0x00520F60
int __fastcall BNDOWNLOAD_HandlePing(const void*, unsigned int); // 0x00520FC0
extern "C" void __cdecl BNDOWNLOAD_HandleCdKeyReply(); // 0x00520FE0
int __fastcall BNDOWNLOAD_HandleServerList(const void*, unsigned int); // 0x005210A0
int __fastcall BNDOWNLOAD_HandleGetChannelList(const void*, unsigned int); // 0x005210C0
int __fastcall BNDOWNLOAD_HandleGetAdvListEx(const void*, unsigned int); // 0x005210D0
int __fastcall BNDOWNLOAD_HandleEnterChat(const void*, unsigned int); // 0x005210F0
int __fastcall BNDOWNLOAD_HandleGetFileTime(const void*, unsigned int); // 0x00521110
int __fastcall BNDOWNLOAD_HandleCheckAd(const D2BnCheckAdReplyStrc*, unsigned int); // 0x00521150
int __fastcall BNDOWNLOAD_HandleQueryRealms(const void*, unsigned int); // 0x005211D0
int __fastcall BNDOWNLOAD_HandleQueryAdUrl(const void*, unsigned int); // 0x005211E0
int __fastcall BNDOWNLOAD_HandleLogonRealmEx(const void*, unsigned int); // 0x005211F0
int __fastcall BNDOWNLOAD_HandleReadUserData(const void*, unsigned int); // 0x00521200
int __fastcall BNDOWNLOAD_HandleNewsInfo(const void*, unsigned int); // 0x00521210
int __fastcall BNDOWNLOAD_HandleAuthInfo(const unsigned char*, unsigned int); // 0x00521220
int __fastcall BNDOWNLOAD_HandleAuthCheck(const unsigned char*, unsigned int); // 0x005212D0
int __fastcall BNDOWNLOAD_HandleAuthAccountCreate(const void*, unsigned int); // 0x005215B0
int __fastcall BNDOWNLOAD_HandleAuthAccountLogon(const void*, unsigned int); // 0x005216B0
int __fastcall BNDOWNLOAD_HandleAuthAccountLogonProof(const void*, unsigned int); // 0x00521760
int __fastcall BNDOWNLOAD_HandleAuthAccountChange(const void*, unsigned int); // 0x00521800
int __fastcall BNDOWNLOAD_HandleAuthAccountChangeProof(const void*, unsigned int); // 0x005218A0
int __fastcall BNDOWNLOAD_HandleAuthAccountUpgrade(const void*, unsigned int); // 0x00521950
int __fastcall BNDOWNLOAD_HandleAuthAccountUpgradeProof(const void*, unsigned int); // 0x005219B0
int __fastcall BNDOWNLOAD_HandleSetEmail(const void*, unsigned int); // 0x00521AB0
int __fastcall BNDOWNLOAD_HandleOptionalWork(const void*, unsigned int); // 0x00521AC0
int __fastcall BNDOWNLOAD_HandleRequiredWork(const void*, unsigned int); // 0x00521AE0
int __cdecl sub_00520C40_AlwaysOne(void); // 0x00520C40
int __cdecl sub_005210E0_AlwaysOne(void); // 0x005210E0

extern "C" const char gData_006DEF80[4] = ""; // 0x006DEF80
#pragma comment(linker, "/alternatename:_szEmpty_006DEF80=_gData_006DEF80")
#pragma comment(linker, "/alternatename:_gabSha1Pad00=_gData_006DEF80")

D2BnPacketHandler gapfnPacketHandlers[94] = { // 0x0072FFB0
    (D2BnPacketHandler)&sub_00520C40_AlwaysOne,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleServerList,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleClientId,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleStartVersioning,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleReportVersion,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleGetAdvListEx,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleEnterChat,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleGetChannelList,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleChatEvent,
    0,
    0,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleCheckAd,
    0,
    0,
    0,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleStartAdvex,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleLogonChallengeEx,
    0,
    0,
    (D2BnPacketHandler)&sub_005210E0_AlwaysOne,
    0,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandlePing,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleReadUserData,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleLogonChallenge,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleLogonResponse,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleCreateAccount,
    0,
    0,
    0,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleChangePassword,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleGetFileTime,
    0,
    0,
    0,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleStatus,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleCreateAccountEx,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleLogonRealmEx,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleQueryRealms,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleQueryAdUrl,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleCdKeyReply,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleNewsInfo,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleOptionalWork,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleRequiredWork,
    0,
    0,
    0,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthInfo,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthCheck,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthAccountCreate,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthAccountLogon,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthAccountLogonProof,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthAccountChange,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthAccountChangeProof,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthAccountUpgrade,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleAuthAccountUpgradeProof,
    (D2BnPacketHandler)&BNDOWNLOAD_HandleSetEmail,
    0,
    0,
    0,
    0
};

extern "C" const char* gData_00730128[15] = { // 0x00730128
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
    "14"
};
