// D2Hell's fault object: the message sources and fault handler list, the assert and error boxes, the
// file-trust check. Its fallback message names the file: "D2Hell Fault.cpp error." (0x006DEBE8).
#include "D2Hell.h"
#include "D2Win32System.h"
#include "D2Win32StartupInfo.h"
#include "D2StormLink.h"
#include "D2SysTypes.h"
#include "D2Win32Base.h"
#include "D2Win32Guid.h"
#include "StormApi2.h"
#include "stpl.h"
#include "D2ClientApi.h"

extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize);                                // 0x00681EF0

extern const char* gpReference; // 0x0072F9F0

typedef void (__stdcall* B27RecordHandler)(int, int, int);
typedef int (__cdecl* B27UIAction)();
extern "C" unsigned int gnImbueMenuState;
extern "C" unsigned short gB27_00726CCB;
extern "C" unsigned int gB27_00726CDB;
extern "C" unsigned int gnHireMenuState;
extern "C" unsigned short gB27_00726E01;
extern "C" unsigned int gB27_00726E0F;
extern "C" unsigned int gnTravelLutGholeinState;
extern "C" unsigned short gB27_00726E4F;
extern "C" unsigned int gB27_00726E5D;
extern "C" unsigned int gnTravelKurastDocksState;
extern "C" unsigned short gB27_00726E9D;
extern "C" unsigned int gB27_00726EAB;
extern "C" unsigned int gnIdentifyMenu1State;
extern "C" unsigned short gwIdentifyMenu1StringId;
extern "C" B27UIAction gpfnIdentifyMenu1Handler;
extern "C" unsigned int gnIdentifyMenu2State;
extern "C" unsigned short gwIdentifyMenu2StringId;
extern "C" B27UIAction gpfnIdentifyMenu2Handler;
extern "C" unsigned int gnIdentifyMenu3State;
extern "C" unsigned short gwIdentifyMenu3StringId;
extern "C" B27UIAction gpfnIdentifyMenu3Handler;
extern "C" unsigned int gnIdentifyMenu4State;
extern "C" unsigned short gwIdentifyMenu4StringId;
extern "C" B27UIAction gpfnIdentifyMenu4Handler;
extern "C" unsigned int gnTravelHarrogathState;
extern "C" unsigned short gwTravelHarrogathStringId;
extern "C" unsigned short gB27_00726F87;
extern "C" unsigned int gpfnTravelHarrogathHandler;
extern "C" unsigned int gB27_00726F95;
extern "C" unsigned int gnIdentifyMenu5State;
extern "C" unsigned short gwIdentifyMenu5StringId;
extern "C" B27UIAction gpfnIdentifyMenu5Handler;
extern "C" unsigned int gnSocketMenuState;
extern "C" unsigned short gB27_00727247;
extern "C" unsigned int gB27_00727257;
extern "C" unsigned int gnPersonalizeMenuState;
extern "C" unsigned short gB27_00727297;
extern "C" unsigned int gB27_007272A9;
extern "C" unsigned int gnResurrectMenuState;
extern "C" unsigned short gB27_007272E1;
extern "C" B27UIAction gpfnResurrectMenuHandler;
extern "C" unsigned int gB27_007272EF;
extern "C" int gB27_007BCBF0;
extern "C" { B27RecordHandler gpfnRecordHandler; } // 0x00881834
extern "C" unsigned int gnVirtualPlayerCount;

// build: symbol _CUNIT_IsInvPanelTradeMode 0x00489840
extern "C" int __cdecl INV_IsInvPanelTradeMode()
{
    int mode = gB27_007BCBF0;
    if (mode == 1 || mode == 2 || mode == 3)
        return 1;
    return 0;
}

// build: symbol _NPCMENU_ResetHandlers 0x004B2250
extern "C" void __cdecl NPCMENU_ResetHandlers()
{
    bool oldAction = (gpfnResurrectMenuHandler == NPCMENU_ResurrectMercWait);
    gnHireMenuState = 2;
    gB27_00726E01 = 0;
    gB27_00726E0F = 0;
    gnTravelLutGholeinState = 2;
    gB27_00726E4F = 0;
    gB27_00726E5D = 0;
    gnTravelKurastDocksState = 2;
    gB27_00726E9D = 0;
    gB27_00726EAB = 0;
    gnImbueMenuState = 3;
    gB27_00726CCB = 0;
    gB27_00726CDB = 0;
    gnResurrectMenuState = 2;
    gB27_007272E1 = 0;
    gB27_007272EF = 0;
    if (oldAction)
        gnResurrectMenuState = 3;
    gB27_00727247 = 0;
    gB27_00727257 = 0;
    gB27_00727297 = 0;
    gB27_007272A9 = 0;
    gnTravelHarrogathState = 2;
    gB27_00726F87 = 0;
    gB27_00726F95 = 0;
    gwTravelHarrogathStringId = 0;
    gpfnTravelHarrogathHandler = 0;
    gnSocketMenuState = 3;
    gnPersonalizeMenuState = 4;
    gwIdentifyMenu1StringId = 0xfb4;
    gpfnIdentifyMenu1Handler = NPCMENU_IdentifyItemsWait;
    gnIdentifyMenu1State = 3;
    gwIdentifyMenu2StringId = 0xfb4;
    gpfnIdentifyMenu2Handler = NPCMENU_IdentifyItemsWait;
    gnIdentifyMenu2State = 3;
    gwIdentifyMenu3StringId = 0xfb4;
    gpfnIdentifyMenu3Handler = NPCMENU_IdentifyItemsWait;
    gnIdentifyMenu3State = 3;
    gwIdentifyMenu4StringId = 0xfb4;
    gpfnIdentifyMenu4Handler = NPCMENU_IdentifyItemsWait;
    gnIdentifyMenu4State = 3;
    gwIdentifyMenu5StringId = 0xfb4;
    gpfnIdentifyMenu5Handler = NPCMENU_IdentifyItemsWait;
    gnIdentifyMenu5State = 3;
}

// 0x005173D3
extern "C" B27RecordHandler __fastcall FAULT_ExchangeRecordHandler(B27RecordHandler handler)
{
    B27RecordHandler previous = gpfnRecordHandler;
    gpfnRecordHandler = handler;
    return previous;
}

// build: symbol @PLAYER_SetVirtualPlayerCount@* 0x00535780
extern "C" void __fastcall PLAYER_SetVirtualPlayerCount(unsigned int count)
{
    if (count <= 8)
        gnVirtualPlayerCount = count;
}

extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess(); // 0x006CC13C
extern "C" __declspec(dllimport) int __stdcall TerminateProcess(void* process, unsigned int exitCode); // 0x006CC274

// 0x005173DF
void __cdecl HELL_TerminateCurrentProcess()
{
    TerminateProcess(GetCurrentProcess(), (unsigned int)-1);
}

extern "C" __declspec(dllimport) int __stdcall MessageBoxA(void*,const char*,const char*,unsigned int); // 0x006CC464

#define D2_IMPORT __declspec(dllimport)

extern "C" D2_IMPORT int __stdcall MessageBoxA(void* window, const char* text, const char* caption, unsigned int flags);
extern "C" D2_IMPORT int __cdecl wsprintfA(char* buffer, const char* format, ...);

typedef void (__stdcall* FaultAssertHandler)(const char*, unsigned int, const char*);

extern FaultAssertHandler sgpfnAssertHandler; // 0x00881834
extern const char* const gpszModuleName; // 0x006CC848
extern const char sgszAssertFormatString[]; // 0x006DEBE8
void __cdecl HELL_TerminateCurrentProcess(); // 0x005173DF

struct CERT_CONTEXT;

struct TRUSTFILEINFO;

struct TRUSTDATA;

struct CRYPT_INTEGER_BLOB;

struct CRYPT_ALGORITHM_IDENTIFIER;

struct CRYPT_BIT_BLOB;

struct CERT_PUBLIC_KEY_INFO;

struct CERT_INFO;

struct CMSG_SIGNER_INFO;

void __fastcall FAULT_GetMessage(unsigned int, char*, unsigned int); // 0x00517804

extern "C" __declspec(dllimport) int __stdcall wvsprintfA(char*, const char*, char*); // 0x006CC4AC

extern "C" __declspec(dllimport) int __stdcall MessageBoxA(void*, const char*, const char*, unsigned int); // 0x006CC464

typedef unsigned long DWORD;

typedef long LONG;

typedef void* HANDLE;

typedef void* HWND;

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, DWORD dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar); // 0x006CC29C

extern "C" __declspec(dllimport) DWORD __stdcall GetLastError(void); // 0x006CC1B4

void* __cdecl operator new(unsigned int nSize); // 0x00405410

void __cdecl operator delete(void* pMemory); // 0x004053F0

struct TRUSTFILEINFO
{
    DWORD cbStruct;
    const wchar_t* pcwszFilePath;
    HANDLE hFile;
    D2GuidStrc* pgKnownSubject;
};

struct TRUSTDATA
{
    DWORD cbStruct;
    void* pPolicyCallbackData;
    void* pSIPClientData;
    DWORD dwUIChoice;
    DWORD fdwRevocationChecks;
    DWORD dwUnionChoice;
    TRUSTFILEINFO* pFile;
    DWORD dwStateAction;
    HANDLE hWVTStateData;
    wchar_t* pwszURLReference;
    DWORD dwProvFlags;
    DWORD dwUIContext;
};

extern "C" LONG __stdcall BNCLIENT_WinVerifyTrust(HWND hWnd, D2GuidStrc* pgActionID, void* pWVTData); // 0x006B00F6

typedef void* HCERTSTORE;

typedef void* HCRYPTMSG;

struct CRYPT_INTEGER_BLOB { DWORD cbData; unsigned char* pbData; };

struct CRYPT_ALGORITHM_IDENTIFIER { char* pszObjId; CRYPT_INTEGER_BLOB Parameters; };

struct CRYPT_BIT_BLOB { DWORD cbData; unsigned char* pbData; DWORD cUnusedBits; };

struct CERT_PUBLIC_KEY_INFO { CRYPT_ALGORITHM_IDENTIFIER Algorithm; CRYPT_BIT_BLOB PublicKey; };

struct CERT_INFO
{
    DWORD dwVersion;
    CRYPT_INTEGER_BLOB SerialNumber;
    CRYPT_ALGORITHM_IDENTIFIER SignatureAlgorithm;
    CRYPT_INTEGER_BLOB Issuer;
    D2FileTimeStrc NotBefore;
    D2FileTimeStrc NotAfter;
    CRYPT_INTEGER_BLOB Subject;
    CERT_PUBLIC_KEY_INFO SubjectPublicKeyInfo;
    CRYPT_BIT_BLOB IssuerUniqueId;
    CRYPT_BIT_BLOB SubjectUniqueId;
    DWORD cExtension;
    void* rgExtension;
};

struct CMSG_SIGNER_INFO
{
    DWORD dwVersion;
    CRYPT_INTEGER_BLOB Issuer;
    CRYPT_INTEGER_BLOB SerialNumber;
};

extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, DWORD dwFlags, const wchar_t* lpWideCharStr, int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar); // 0x006CC194

extern "C" __declspec(dllimport) void* __stdcall LocalAlloc(unsigned int uFlags, unsigned int uBytes); // 0x006CC380

extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem); // 0x006CC37C

extern "C" __declspec(dllimport) int __stdcall CryptQueryObject(DWORD dwObjectType, const void* pvObject, DWORD dwExpectedContentTypeFlags, DWORD dwExpectedFormatTypeFlags, DWORD dwFlags, DWORD* pdwMsgAndCertEncodingType, DWORD* pdwContentType, DWORD* pdwFormatType, HCERTSTORE* phCertStore, HCRYPTMSG* phMsg, const void** ppvContext); // 0x006CC064

extern "C" __declspec(dllimport) int __stdcall CryptMsgGetParam(HCRYPTMSG hCryptMsg, DWORD dwParamType, DWORD dwIndex, void* pvData, DWORD* pcbData); // 0x006CC060

extern "C" __declspec(dllimport) const CERT_CONTEXT* __stdcall CertFindCertificateInStore(HCERTSTORE hCertStore, DWORD dwCertEncodingType, DWORD dwFindFlags, DWORD dwFindType, const void* pvFindPara, const CERT_CONTEXT* pPrevCertContext); // 0x006CC05C

extern "C" __declspec(dllimport) DWORD __stdcall CertGetNameStringW(const CERT_CONTEXT* pCertContext, DWORD dwType, DWORD dwFlags, void* pvTypePara, wchar_t* pszNameString, DWORD cchNameString); // 0x006CC070

extern "C" __declspec(dllimport) int __stdcall CertFreeCertificateContext(const CERT_CONTEXT* pCertContext); // 0x006CC058

extern "C" __declspec(dllimport) int __stdcall CertCloseStore(HCERTSTORE hCertStore, DWORD dwFlags); // 0x006CC068

extern "C" __declspec(dllimport) int __stdcall CryptMsgClose(HCRYPTMSG hCryptMsg); // 0x006CC06C

// 0x005173EF
int __fastcall FAULT_FatalBox(const char* text) {
 MessageBoxA(0,text,gpszModuleName,0x2010);
 HELL_TerminateCurrentProcess();
 return 0;
}

// 0x0051740B
int __fastcall FAULT_ErrorBox(const char* text) {
 MessageBoxA(0,text,gpszModuleName,0x2010);
 return 1;
}
// 0x00517423
int __fastcall FaultDoAssert(const char* szFile, unsigned int nLine, const char* szExpression)
{
    char Text[512];

    if (sgpfnAssertHandler)
        sgpfnAssertHandler(szFile, nLine, szExpression);
    wsprintfA(Text, sgszAssertFormatString, szFile, nLine, szExpression);
    const int buttonID = MessageBoxA(0, Text, gpszModuleName, 0x52212);
    if (buttonID == 3) {
        HELL_TerminateCurrentProcess();
        return 1;
    }
    return buttonID == 4;
}

// 0x005174B8
void D2StormLinkStrc::sub_005174B8_Clear()
{
    m_prevlink = 0;
    m_next = 0;
}

// 0x00517874
int __cdecl FAULT_ShowError(unsigned int message, ...)
{
 char format[512];
 char text[512];
 FAULT_GetMessage(message, format, sizeof(format));
 wvsprintfA(text, format, (char*)(&message+1));
 int result;
 if(MessageBoxA(0,text,gpszModuleName,0x2215)==4) result=1;
 else {HELL_TerminateCurrentProcess();result=0;}
 return result;
}

// 0x005179B3
void __fastcall HELL_CopyRect(unsigned char* pDest, const unsigned char* pSource, int nDestPitch, int nSourcePitch, int nRows, int nWidth)
{
    int nSourceSkip = nSourcePitch - nWidth;
    int nDestSkip = nDestPitch - nWidth;
    __asm
    {
        mov edi, pDest
        mov esi, pSource
        mov ebx, nRows
    nextrow:
        mov edx, nWidth
        mov ecx, edx
        and edx, 3
        je dwords
        cmp edx, 1
        je one
        cmp edx, 2
        je two
        mov al, [esi]
        mov [edi], al
        mov al, [esi + 1]
        mov [edi + 1], al
        mov al, [esi + 2]
        mov [edi + 2], al
        add edi, 3
        add esi, 3
        jmp dwords
    two:
        mov al, [esi]
        mov [edi], al
        mov al, [esi + 1]
        mov [edi + 1], al
        add edi, 2
        add esi, 2
        jmp dwords
    one:
        mov al, [esi]
        mov [edi], al
        inc edi
        inc esi
    dwords:
        shr ecx, 2
        rep movsd
        add esi, nSourceSkip
        add edi, nDestSkip
        dec ebx
        jne nextrow
    }
}

// 0x00517A36
int __fastcall HELL_CompareMemory(const void* pFirst, const void* pSecond, unsigned int nSize)
{
    __asm
    {
        mov edi, pFirst
        mov esi, pSecond
        mov edx, nSize
        mov ecx, edx
        and edx, 3
        je dwords
        cmp edx, 1
        je one
        cmp edx, 2
        je two
        mov al, [esi]
        mov bl, [edi]
        cmp al, bl
        jne different
        mov al, [esi + 1]
        mov bl, [edi + 1]
        cmp al, bl
        jne different
        mov al, [esi + 2]
        mov bl, [edi + 2]
        cmp al, bl
        jne different
        add edi, 3
        add esi, 3
        jmp dwords
    two:
        mov al, [esi]
        mov bl, [edi]
        cmp al, bl
        jne different
        mov al, [esi + 1]
        mov bl, [edi + 1]
        cmp al, bl
        jne different
        add edi, 2
        add esi, 2
        jmp dwords
    one:
        mov al, [esi]
        mov bl, [edi]
        cmp al, bl
        jne different
        inc edi
        inc esi
    dwords:
        shr ecx, 2
        repe cmpsd
        jne different
    }
    return 1;
different:
    return 0;
}

// 0x00517ABB
int __cdecl HELL_FindLowestSetBit(unsigned int dwMask)
{
    int nIndex;
    if (!dwMask)
        return 0;
    __asm
    {
        bsf eax, dwMask
        inc eax
        mov nIndex, eax
    }
    return nIndex;
}

// 0x00517AD6
int __fastcall FAULT_VerifyFileTrust(const char* szPath)
{
    if (!szPath || !*szPath)
        return 4;

    int nLen = MultiByteToWideChar(0, 0, szPath, -1, 0, 0);
    if (nLen <= 0)
        return 4;

    wchar_t* wszPath = new wchar_t[nLen];
    MultiByteToWideChar(0, 0, szPath, -1, wszPath, nLen);

    TRUSTFILEINFO tFile;
    memset(&tFile, 0, sizeof(tFile));
    tFile.cbStruct = sizeof(tFile);
    tFile.pcwszFilePath = wszPath;
    tFile.hFile = 0;
    tFile.pgKnownSubject = 0;

    D2GuidStrc tAction = { 0x00AAC56B, 0xCD44, 0x11D0, { 0x8C, 0xC2, 0x00, 0xC0, 0x4F, 0xC2, 0x95, 0xEE } };

    TRUSTDATA tData;
    memset(&tData, 0, sizeof(tData));
    tData.cbStruct = sizeof(tData);
    tData.pPolicyCallbackData = 0;
    tData.pSIPClientData = 0;
    tData.dwUIChoice = 2;
    tData.fdwRevocationChecks = 0;
    tData.dwUnionChoice = 1;
    tData.pFile = &tFile;
    tData.dwStateAction = 0;
    tData.hWVTStateData = 0;
    tData.pwszURLReference = 0;
    tData.dwUIContext = 0;

    LONG nResult = BNCLIENT_WinVerifyTrust(0, &tAction, &tData);
    int nRet;
    switch (nResult)
    {
    case 0x80092026:
    case 0x800B0004:
    case 0x800B0111:
        nRet = 3;
        break;
    case 0x800B0100:
        nRet = (GetLastError() != 0x800B0100) + 1;
        break;
    default:
        nRet = nResult ? 4 : 0;
        break;
    }

    delete wszPath;
    return nRet;
}

// build: symbol __SEH_prolog4 0x00687FB0
// build: symbol __SEH_epilog4 0x00687FF5
// 0x00517C30
bool __fastcall FAULT_GetSignerOrganization(const char* szFilePath, char* szName, int nNameSize)
{
    bool bResult;
    int nLen;
    HCRYPTMSG hMsg;
    const CERT_CONTEXT* pCertContext;
    CMSG_SIGNER_INFO* pSignerInfo;
    HCERTSTORE hStore;
    wchar_t* wszFilePath;
    DWORD dwSignerInfo;

    if (!szFilePath || !*szFilePath)
        return false;

    nLen = MultiByteToWideChar(0xFDE9, 0, szFilePath, -1, 0, 0);
    if (nLen <= 0)
        return false;

    wszFilePath = new wchar_t[nLen];
    MultiByteToWideChar(0xFDE9, 0, szFilePath, -1, wszFilePath, nLen);

    bResult = false;
    hStore = 0;
    hMsg = 0;
    pCertContext = 0;
    pSignerInfo = 0;
    __try
    {
        int bOk = CryptQueryObject(1, wszFilePath, 0x400, 2, 0, 0, 0, 0, &hStore, &hMsg, 0);
        if (!bOk)
            __leave;

        bOk = CryptMsgGetParam(hMsg, 6, 0, 0, &dwSignerInfo);
        if (!bOk)
            __leave;

        pSignerInfo = (CMSG_SIGNER_INFO*)LocalAlloc(0x40, dwSignerInfo);
        if (!pSignerInfo)
            __leave;

        bOk = CryptMsgGetParam(hMsg, 6, 0, pSignerInfo, &dwSignerInfo);
        if (!bOk)
            __leave;

        CERT_INFO tCertInfo;
        tCertInfo.Issuer = pSignerInfo->Issuer;
        tCertInfo.SerialNumber = pSignerInfo->SerialNumber;
        pCertContext = CertFindCertificateInStore(hStore, 0x10001, 0, 0xB0000, &tCertInfo, 0);
        if (!pCertContext)
            __leave;

        DWORD dwNameLen = CertGetNameStringW(pCertContext, 3, 0, "2.5.4.10", 0, 0);
        if (!dwNameLen)
            __leave;

        wchar_t* wszName = new wchar_t[dwNameLen];
        if (CertGetNameStringW(pCertContext, 3, 0, "2.5.4.10", wszName, dwNameLen))
        {
            int nSize = WideCharToMultiByte(0xFDE9, 0, wszName, -1, 0, 0, 0, 0);
            if (nSize > 0)
            {
                WideCharToMultiByte(0xFDE9, 0, wszName, -1, szName, nNameSize, 0, 0);
                bResult = true;
            }
        }
        delete wszName;
    }
    __finally
    {
        if (pSignerInfo)
            LocalFree(pSignerInfo);
        if (pCertContext)
            CertFreeCertificateContext(pCertContext);
        if (hStore)
            CertCloseStore(hStore, 0);
        if (hMsg)
            CryptMsgClose(hMsg);
    }
    return bResult;
}

// The fault handler list: Storm's explicit-link list of message sources. Its members are explicitly
// instantiated, in the order the object has them (0x005174AA-0x00517757).
inline void* operator new(unsigned int, void* pPlace) throw()
{
    return pPlace;
}

struct TMESSAGESOURCE
{
    TSLink<TMESSAGESOURCE> m_link;                          // 0x00
    int (__stdcall* pfnLoadString)(unsigned int nId, char* szDest, unsigned int nSize); // 0x08
};

typedef TSList<TMESSAGESOURCE, TSGetExplicitLink<TMESSAGESOURCE> > TMESSAGESOURCELIST;

// build: symbol ?Next@?$TSLink@UTMESSAGESOURCE@@@@QAEPAUTMESSAGESOURCE@@XZ 0x005174AA
// build: symbol ?RawNext@?$TSLink@UTMESSAGESOURCE@@@@QAEPAUTMESSAGESOURCE@@XZ 0x005174B4
template TMESSAGESOURCE* TSLink<TMESSAGESOURCE>::Next();
template TMESSAGESOURCE* TSLink<TMESSAGESOURCE>::RawNext();
// build: symbol ?NextLink@?$TSLink@UTMESSAGESOURCE@@@@QAEPAU1@H@Z 0x005174C0
// build: symbol ?Unlink@?$TSLink@UTMESSAGESOURCE@@@@QAEXXZ 0x005174E2
// build: symbol ?InitializeTerminator@?$TSList@UTMESSAGESOURCE@@U?$TSGetExplicitLink@UTMESSAGESOURCE@@@@@@QAEXXZ 0x00517507
// build: symbol ?Link@?$TSGetExplicitLink@UTMESSAGESOURCE@@@@SIPAU?$TSLink@UTMESSAGESOURCE@@@@PBUTMESSAGESOURCE@@H@Z 0x00517512
// build: symbol ?Head@?$TSList@UTMESSAGESOURCE@@U?$TSGetExplicitLink@UTMESSAGESOURCE@@@@@@QAEPAUTMESSAGESOURCE@@XZ 0x00517516
// build: symbol ??0TMESSAGESOURCE@@QAE@XZ 0x00517520
// build: symbol ??1?$TSLink@UTMESSAGESOURCE@@@@QAE@XZ 0x0051752A
// build: symbol ?Link@?$TSList@UTMESSAGESOURCE@@U?$TSGetExplicitLink@UTMESSAGESOURCE@@@@@@QAEPAU?$TSLink@UTMESSAGESOURCE@@@@PBUTMESSAGESOURCE@@@Z 0x0051752F
// build: symbol ?SetLinkOffset@?$TSList@UTMESSAGESOURCE@@U?$TSGetExplicitLink@UTMESSAGESOURCE@@@@@@QAEXH@Z 0x00517546
// build: symbol ?LinkNode@?$TSList@UTMESSAGESOURCE@@U?$TSGetExplicitLink@UTMESSAGESOURCE@@@@@@QAEXPAUTMESSAGESOURCE@@I0@Z 0x0051755C
// build: symbol ?Next@?$TSList@UTMESSAGESOURCE@@U?$TSGetExplicitLink@UTMESSAGESOURCE@@@@@@QAEPAUTMESSAGESOURCE@@PBU2@@Z 0x005175CB
// build: symbol ??0?$TSList@UTMESSAGESOURCE@@U?$TSGetExplicitLink@UTMESSAGESOURCE@@@@@@QAE@XZ 0x005175E3
// build: symbol ?UnlinkNode@?$TSList@UTMESSAGESOURCE@@U?$TSGetExplicitLink@UTMESSAGESOURCE@@@@@@QAEXPAUTMESSAGESOURCE@@@Z 0x005175F1
// build: symbol ?RawNext@?$TSList@UTMESSAGESOURCE@@U?$TSGetExplicitLink@UTMESSAGESOURCE@@@@@@QAEPAUTMESSAGESOURCE@@PBU2@@Z 0x00517607
// build: symbol ??0?$TSLink@UTMESSAGESOURCE@@@@QAE@XZ 0x00517619
// build: symbol ?UnlinkAll@?$TSList@UTMESSAGESOURCE@@U?$TSGetExplicitLink@UTMESSAGESOURCE@@@@@@QAEXXZ 0x0051763C
// build: symbol ?NewNode@?$TSList@UTMESSAGESOURCE@@U?$TSGetExplicitLink@UTMESSAGESOURCE@@@@@@QAEPAUTMESSAGESOURCE@@III@Z 0x00517669
// build: symbol ??_GTMESSAGESOURCE@@QAEPAXI@Z 0x005176B4
// build: symbol ?Clear@?$TSList@UTMESSAGESOURCE@@U?$TSGetExplicitLink@UTMESSAGESOURCE@@@@@@QAEXXZ 0x005176F8
// build: symbol ?DeleteNode@?$TSList@UTMESSAGESOURCE@@U?$TSGetExplicitLink@UTMESSAGESOURCE@@@@@@QAEPAUTMESSAGESOURCE@@PAU2@@Z 0x0051772A
// build: symbol ??_R0?AUTMESSAGESOURCE@@@8 0x0072F9F4
template TSLink<TMESSAGESOURCE>* TSLink<TMESSAGESOURCE>::NextLink(int);
template void TSLink<TMESSAGESOURCE>::Unlink();
template void TMESSAGESOURCELIST::InitializeTerminator();
template TSLink<TMESSAGESOURCE>* __fastcall TSGetExplicitLink<TMESSAGESOURCE>::Link(const TMESSAGESOURCE*, int);
template TMESSAGESOURCE* TMESSAGESOURCELIST::Head();
template TSLink<TMESSAGESOURCE>::~TSLink();
template TSLink<TMESSAGESOURCE>* TMESSAGESOURCELIST::Link(const TMESSAGESOURCE*);
template void TMESSAGESOURCELIST::SetLinkOffset(int);
template void TMESSAGESOURCELIST::LinkNode(TMESSAGESOURCE*, unsigned int, TMESSAGESOURCE*);
template TMESSAGESOURCE* TMESSAGESOURCELIST::Next(const TMESSAGESOURCE*);
template TMESSAGESOURCELIST::TSList();
template void TMESSAGESOURCELIST::UnlinkNode(TMESSAGESOURCE*);
template TMESSAGESOURCE* TMESSAGESOURCELIST::RawNext(const TMESSAGESOURCE*);
template TSLink<TMESSAGESOURCE>::TSLink();
template void TMESSAGESOURCELIST::UnlinkAll();
template TMESSAGESOURCE* TMESSAGESOURCELIST::NewNode(unsigned int, unsigned int, unsigned int);
template void TMESSAGESOURCELIST::Clear();
template TMESSAGESOURCE* TMESSAGESOURCELIST::DeleteNode(TMESSAGESOURCE*);

// build: symbol ??__EgFaultHandlerList@@YAXXZ 0x006CAE5F
// build: symbol ??__FgFaultHandlerList@@YAXXZ 0x006CB401
TMESSAGESOURCELIST gFaultHandlerList; // 0x0072FA14


struct D2CriticalSectionStrc;

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(D2CriticalSectionStrc* pLock); // 0x006CC1FC

// The fault handler list's lock, and whether it has been initialised.
struct D2FaultHandlerLockStrc
{
    D2CriticalSectionStrc tLock; // 0x00
    int bInitialized; // 0x18
};

D2FaultHandlerLockStrc gtFaultHandlerLock; // 0x00881818
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(D2CriticalSectionStrc* pLock); // 0x006CC210
extern "C" int __cdecl atexit(void (__cdecl* callback)()); // 0x00683824
void FAULT_FreeHandlerList(); // 0x0051775A

// 0x0051775A
void FAULT_FreeHandlerList()
{
    EnterCriticalSection(&gtFaultHandlerLock.tLock);
    gFaultHandlerList.Clear();
    LeaveCriticalSection(&gtFaultHandlerLock.tLock);
    DeleteCriticalSection(&gtFaultHandlerLock.tLock);
    gtFaultHandlerLock.bInitialized = 0;
}

// Body of 0x00517788; 0x005177B2 carries it inlined.
static __forceinline void InitFaultHandlerListInline()
{
    if (!gtFaultHandlerLock.bInitialized) {
        InitializeCriticalSection(&gtFaultHandlerLock.tLock);
        atexit(FAULT_FreeHandlerList);
        gtFaultHandlerLock.bInitialized = 1;
    }
}

// 0x00517788
void FAULT_InitHandlerList()
{
    InitFaultHandlerListInline();
}


// 0x005177B2
void __fastcall FAULT_SetLoadStringFn(void* pfnLoadString)
{
    InitFaultHandlerListInline();
    EnterCriticalSection(&gtFaultHandlerLock.tLock);
    TMESSAGESOURCE* pSource = gFaultHandlerList.NewNode(1, 0, 0);
    pSource->pfnLoadString = (int (__stdcall*)(unsigned int, char*, unsigned int))pfnLoadString;
    LeaveCriticalSection(&gtFaultHandlerLock.tLock);
}

// 0x00517804
void __fastcall FAULT_GetMessage(unsigned int id,char* dest,unsigned int size) {
 if(gtFaultHandlerLock.bInitialized) {
  EnterCriticalSection(&gtFaultHandlerLock.tLock);
  TMESSAGESOURCE* p=gFaultHandlerList.Head();
  for(; (int)p>0; p=gFaultHandlerList.Link(p)->m_next) {
   if(p->pfnLoadString(id,dest,size)) {
    LeaveCriticalSection(&gtFaultHandlerLock.tLock);
    return;
   }
  }
  LeaveCriticalSection(&gtFaultHandlerLock.tLock);
 }
 SStrCopy(dest,"D2Hell Fault.cpp error.",size);
}

extern "C" __declspec(dllimport) int __stdcall wvsprintfA(char*,const char*,char*);  // 0x006CC4AC
void __fastcall FAULT_GetMessage(unsigned int,char*,unsigned int);
int __fastcall FAULT_FatalBox(const char* text); // 0x005173EF
#define BUFFER_SIZE 512
// 0x005178E9
void __cdecl FAULT_FatalFormat(unsigned int id,...) {
 char formatted[BUFFER_SIZE];
 char format[BUFFER_SIZE];
 FAULT_GetMessage(id,format,BUFFER_SIZE);
 wvsprintfA(formatted,format,(char*)(&id+1));
 FAULT_FatalBox(formatted);
}

extern "C" __declspec(dllimport) int __stdcall wvsprintfA(char* szDest, const char* szFormat, char* pArgs);
void __fastcall FAULT_GetMessage(unsigned int id,char* dest,unsigned int size); // 0x00517804
int __fastcall FAULT_ErrorBox(const char* szText); // 0x0051740B

// 0x0051793E
void __cdecl FAULT_FormatAndRaise(unsigned long dwError, ...)
{
    char szText[512];
    char szFormat[512];

    FAULT_GetMessage(dwError, szFormat, sizeof(szFormat));
    char* pArgs = (char*)&dwError + sizeof(dwError);
    wvsprintfA(szText, szFormat, pArgs);
    FAULT_ErrorBox(szText);
}

extern "C" D2_IMPORT void* __stdcall VirtualAlloc(void* address, unsigned int size, unsigned int allocationType, unsigned int protection); // 0x006CC21C
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, unsigned int size, unsigned int freeType); // 0x006CC220

// 0x00517993
void* __fastcall HELL_AllocExecutableMemory(unsigned int size)
{
    return VirtualAlloc(0, size, 0x3000, 0x40);
}

// 0x005179A4
void __fastcall HELL_FreeVirtualMemory(void* address)
{
    VirtualFree(address, 0, 0x8000);
}


#pragma pack(push, 1)
struct d2data_006DEBE8_t
{
    unsigned char b0[112];
    const void* p1;
    const void* p2;
};
#pragma pack(pop)

extern "C" const char* const gData_006CC848 = "Diablo 2.EXE"; // 0x006CC848
#pragma comment(linker, "/alternatename:?gpszModuleName@@3QBDB=_gData_006CC848")

extern "C" const struct d2data_006DEBE8_t gData_006DEBE8 = { // 0x006DEBE8
    {
        0x41, 0x6E, 0x20, 0x61, 0x73, 0x73, 0x65, 0x72, 0x74, 0x69, 0x6F, 0x6E, 0x20, 0x68, 0x61, 0x73,
        0x20, 0x66, 0x61, 0x69, 0x6C, 0x65, 0x64, 0x2E, 0x0A, 0x0A, 0x46, 0x69, 0x6C, 0x65, 0x3A, 0x09,
        0x09, 0x25, 0x73, 0x0A, 0x4C, 0x69, 0x6E, 0x65, 0x3A, 0x09, 0x09, 0x25, 0x64, 0x0A, 0x45, 0x78,
        0x70, 0x72, 0x65, 0x73, 0x73, 0x69, 0x6F, 0x6E, 0x3A, 0x09, 0x25, 0x73, 0x0A, 0x0A, 0x41, 0x62,
        0x6F, 0x72, 0x74, 0x20, 0x74, 0x6F, 0x20, 0x65, 0x78, 0x69, 0x74, 0x2C, 0x20, 0x52, 0x65, 0x74,
        0x72, 0x79, 0x20, 0x74, 0x6F, 0x20, 0x62, 0x72, 0x65, 0x61, 0x6B, 0x2C, 0x20, 0x49, 0x67, 0x6E,
        0x6F, 0x72, 0x65, 0x20, 0x74, 0x6F, 0x20, 0x63, 0x6F, 0x6E, 0x74, 0x69, 0x6E, 0x75, 0x65, 0x00
    },
    sgszAssertFormatString,
    "D2Hell Fault.cpp error."
};
#pragma comment(linker, "/alternatename:?sgszAssertFormatString@@3QBDB=_gData_006DEBE8")

extern const char* gpReference = "Blizzard Entertainment, Inc."; // 0x0072F9F0


extern "C" const char* gData_0072FA20[32] = { // 0x0072FA20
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
    0,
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
