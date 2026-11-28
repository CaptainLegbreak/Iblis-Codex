#include "Fog.h"
#include "D2FogTypes.h"

struct D2CrashGuidStrc
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

struct D2CvRsdsStrc
{
    unsigned long dwCvSignature;
    D2CrashGuidStrc tGuid;
    unsigned long dwAge;
    char szPdbName[4];
};

struct D2CrashModuleStrc
{
    void* pBase;
    unsigned long nSize;
    char szName[0x100];
    char szPath[0x100];
    unsigned long nTimeStamp;
    D2CrashGuidStrc tGuid;
    unsigned long nAge;
    unsigned long nTimeDateStamp;
    unsigned long nVersion;

    D2CrashModuleStrc()
    {
        pBase = 0;
        nSize = 0;
        nTimeStamp = 0;
        tGuid.Data1 = 0;
        tGuid.Data2 = 0;
        tGuid.Data3 = 0;
        *(unsigned long*)&tGuid.Data4[0] = 0;
        *(unsigned long*)&tGuid.Data4[4] = 0;
        nAge = 0;
        nTimeDateStamp = 0;
        nVersion = 0;
        szName[0] = 0;
        szPath[0] = 0;
    }
};

struct D2CrashModuleListStrc
{
    unsigned int nCount;
    D2CrashModuleStrc aModules[0x100];
};


bool __stdcall ERRORMANAGER_VisitModule(void* pContext, const D2ImageDosHeaderStrc* pImage, const wchar_t* wszName, int nNameLength); // 0x00404AB0
extern "C" int __cdecl strncpy_s(char* szDest, size_t nDestSize, const char* szSource, size_t nCount);      // 0x006859D2
extern "C" void* __cdecl memcpy(void* pDst, const void* pSrc, size_t nSize);
extern "C" void* __cdecl memset(void* pDst, int nValue, size_t nSize);

BOOLEAN __stdcall AUTOMAP_IsDebugDirectorySizeValid(unsigned int nValue);
bool __stdcall ERRORMANAGER_ReadImageInfo(D2CrashModuleStrc* pModule, const D2ImageDosHeaderStrc* pImage); // 0x004049A0
bool ERRORMANAGER_ReadNb10(D2CrashModuleStrc* pModule, const D2CvNb10Strc* pCv); // 0x00404F80
bool ERRORMANAGER_ReadRsds(const D2CvRsdsStrc* pCv, D2CrashModuleStrc* pModule); // 0x00404FF0

// build: symbol ?ERRORMANAGER_GetImageKind@* 0x00404730
static int ERRORMANAGER_GetImageKind(const D2ImageOptionalHeaderStrc* pHeader)
{
    if (pHeader->Magic == 0x10B)
    {
        return 1;
    }
    if (pHeader->Magic == 0x20B)
    {
        return 2;
    }
    return 0;
}

// build: symbol ?ERRORMANAGER_IsDosHeaderValid@* 0x00404760
static bool ERRORMANAGER_IsDosHeaderValid(const D2ImageDosHeaderStrc* pImage)
{
    if (IsBadReadPtr(pImage, 0x40))
    {
        return false;
    }
    if (pImage->e_magic != 0x5A4D)
    {
        return false;
    }
    return true;
}

// build: symbol ?ERRORMANAGER_IsNtHeaderValid@* 0x00404780
static bool ERRORMANAGER_IsNtHeaderValid(const D2ImageNtHeadersStrc* pNt)
{
    if (IsBadReadPtr(pNt, 4))
    {
        return false;
    }
    if (pNt->Signature != 0x4550)
    {
        return false;
    }
    if (IsBadReadPtr(&pNt->FileHeader, 0x14))
    {
        return false;
    }
    if (IsBadReadPtr(&pNt->OptionalHeader, pNt->FileHeader.SizeOfOptionalHeader))
    {
        return false;
    }
    if (!ERRORMANAGER_GetImageKind(&pNt->OptionalHeader))
    {
        return false;
    }
    return true;
}

bool ERRORMANAGER_GetDebugDirectory(const D2ImageOptionalHeaderStrc* pHeader, unsigned long* pRva, unsigned long* pSize); // 0x004047D0
static bool ERRORMANAGER_GetDebugDirectory(const D2ImageOptionalHeaderStrc* pHeader, unsigned long* pRva, unsigned long* pSize)
{
    const int nKind = ERRORMANAGER_GetImageKind(pHeader);
    if (!nKind)
    {
        return false;
    }
    *pRva = 0;
    *pSize = -1;
    unsigned long nRva;
    unsigned long nSize;
    if (nKind == 2)
    {
        const D2ImageOptionalHeader64Strc* pHeader64 = (const D2ImageOptionalHeader64Strc*)pHeader;
        if (pHeader64->NumberOfRvaAndSizes <= 6)
        {
            return false;
        }
        nSize = pHeader64->DataDirectory[6].Size;
        nRva = pHeader64->DataDirectory[6].VirtualAddress;
    }
    else
    {
        if (pHeader->NumberOfRvaAndSizes <= 6)
        {
            return false;
        }
        nSize = pHeader->DataDirectory[6].Size;
        nRva = pHeader->DataDirectory[6].VirtualAddress;
    }
    *pSize = nSize;
    *pRva = nRva;
    return (!nRva && !nSize) || (nRva && AUTOMAP_IsDebugDirectorySizeValid(*pSize));
}

static BOOLEAN __stdcall AUTOMAP_IsDebugDirectorySizeValid(unsigned int nValue)
{
    return nValue >= 0x1C;
}

// build: symbol ?ERRORMANAGER_SetNb10Info@* 0x00404860
static void ERRORMANAGER_SetNb10Info(D2CrashModuleStrc* pModule, const D2CvNb10Strc* pCv)
{
    pModule->nTimeStamp = pCv->dwSignature;
    memset(&pModule->tGuid, 0, sizeof(pModule->tGuid));
}

// build: symbol ?ERRORMANAGER_CopyRsdsGuid@* 0x00404890
static void ERRORMANAGER_CopyRsdsGuid(D2CrashModuleStrc* pModule, const D2CvRsdsStrc* pCv)
{
    pModule->tGuid = pCv->tGuid;
}

// 0x00404F80
static bool ERRORMANAGER_ReadNb10(D2CrashModuleStrc* pModule, const D2CvNb10Strc* pCv)
{
    if (IsBadReadPtr(pCv, 0x14))
    {
        return false;
    }
    if (IsBadStringPtrA(pCv->szPdbName, 0x104))
    {
        return false;
    }
    strncpy_s(pModule->szPath, sizeof(pModule->szPath), pCv->szPdbName, -1);
    pModule->nAge = pCv->dwAge;
    ERRORMANAGER_SetNb10Info(pModule, pCv);
    return true;
}

// 0x00404FF0
static bool ERRORMANAGER_ReadRsds(const D2CvRsdsStrc* pCv, D2CrashModuleStrc* pModule)
{
    if (IsBadReadPtr(pCv, 0x1C))
    {
        return false;
    }
    if (IsBadStringPtrA(pCv->szPdbName, 0x104))
    {
        return false;
    }
    strncpy_s(pModule->szPath, sizeof(pModule->szPath), pCv->szPdbName, -1);
    pModule->nAge = pCv->dwAge;
    ERRORMANAGER_CopyRsdsGuid(pModule, pCv);
    return true;
}

// build: symbol ?ERRORMANAGER_ReadCodeView@* 0x004048C0
static bool ERRORMANAGER_ReadCodeView(const unsigned long* pCv, D2CrashModuleStrc* pModule, unsigned int nSize)
{
    if (nSize < 4)
    {
        return false;
    }
    if (IsBadReadPtr(pCv, nSize))
    {
        return false;
    }
    if (*pCv == 0x3031424E)
    {
        return ERRORMANAGER_ReadNb10(pModule, (const D2CvNb10Strc*)pCv);
    }
    if (*pCv == 0x53445352)
    {
        return ERRORMANAGER_ReadRsds((const D2CvRsdsStrc*)pCv, pModule);
    }
    return false;
}

// build: symbol ?ERRORMANAGER_FindCodeView@* 0x00404900
bool __stdcall ERRORMANAGER_FindCodeView(const D2ImageDosHeaderStrc* pImage, const D2ImageDebugDirStrc* pDirs, D2CrashModuleStrc* pModule, unsigned long nSize)
{
    const unsigned int nCount = nSize / sizeof(D2ImageDebugDirStrc);
    for (unsigned int i = 0; i < nCount; i++)
    {
        const unsigned long* pData = (const unsigned long*)((const char*)pImage + pDirs[i].AddressOfRawData);
        if (pDirs[i].Type == 2 && ERRORMANAGER_ReadCodeView(pData, pModule, pDirs[i].SizeOfData))
        {
            return true;
        }
    }
    return false;
}

// 0x004049A0
bool __stdcall ERRORMANAGER_ReadImageInfo(D2CrashModuleStrc* pModule, const D2ImageDosHeaderStrc* pImage)
{
    pModule->pBase = (void*)pImage;
    if (!ERRORMANAGER_IsDosHeaderValid(pImage))
    {
        return false;
    }
    const D2ImageNtHeadersStrc* pNt = (const D2ImageNtHeadersStrc*)((const char*)pImage + pImage->e_lfanew);
    if (!ERRORMANAGER_IsNtHeaderValid(pNt))
    {
        return false;
    }
    pModule->nSize = pNt->OptionalHeader.SizeOfImage;
    pModule->nTimeDateStamp = pNt->FileHeader.TimeDateStamp;
    if (pImage->e_res2[2] == 0xB74F && pImage->e_res2[3] == 0x2D98)
    {
        pModule->nVersion = (pImage->e_res2[1] << 16) + pImage->e_res2[0];
        if (pModule->nVersion)
        {
            pModule->nVersion *= 0xFDCA75BB;
        }
    }
    unsigned long nRva = 0;
    unsigned long nSize = 0;
    if (ERRORMANAGER_GetDebugDirectory(&pNt->OptionalHeader, &nRva, &nSize) && nRva && nSize)
    {
        const D2ImageDebugDirStrc* pDirs = (const D2ImageDebugDirStrc*)((const char*)pImage + nRva);
        if (!IsBadReadPtr(pDirs, nSize) && AUTOMAP_IsDebugDirectorySizeValid(nSize))
        {
            ERRORMANAGER_FindCodeView(pImage, pDirs, pModule, nSize);
        }
    }
    return true;
}


static inline void CrashModule_ToUtf8(D2CrashModuleStrc* pModule, const wchar_t* wszSource, int nSourceLength)
{
    const int nLength = WideCharToMultiByte(0xFDE9, 0, wszSource, nSourceLength, pModule->szName, sizeof(pModule->szName), 0, 0);
    if (nLength < 0)
    {
        pModule->szName[0] = 0;
    }
    else if (nLength > sizeof(pModule->szName) - 1)
    {
        pModule->szName[sizeof(pModule->szName) - 1] = 0;
    }
    else
    {
        pModule->szName[nLength] = 0;
    }
}

// 0x00404AB0
bool __stdcall ERRORMANAGER_VisitModule(void* pContext, const D2ImageDosHeaderStrc* pImage, const wchar_t* wszName, int nNameLength)
{
    D2CrashModuleStrc tModule;
    CrashModule_ToUtf8(&tModule, wszName, nNameLength);
    char* pName = 0;
    char* pSep = strrchr(tModule.szName, '/');
    if (pSep > pName)
    {
        pName = pSep;
    }
    pSep = strrchr(tModule.szName, '\\');
    if (pSep && pSep > pName)
    {
        pName = pSep;
    }
    pSep = strrchr(tModule.szName, ':');
    if (pSep && pSep > pName)
    {
        pName = pSep;
    }
    pName = pName ? pName + 1 : tModule.szName;
    memcpy(tModule.szName, pName, sizeof(tModule.szName));
    if (!ERRORMANAGER_ReadImageInfo(&tModule, pImage))
    {
        return true;
    }
    D2CrashModuleListStrc* pList = (D2CrashModuleListStrc*)pContext;
    if (!pList)
    {
        return false;
    }
    pList->aModules[pList->nCount] = tModule;
    ++pList->nCount;
    return pList->nCount < 0x100 ? true : false;
}







extern void* gahPsapiModules[0x400]; // 0x00992B20

// 0x00404C60
bool __stdcall ERRORMANAGER_EnumModulesPsapi(void* pContext)
{
    void* hProcess = GetCurrentProcess();
    void* hPsapi = LoadLibraryW(L"psapi.dll");
    if (!hPsapi)
    {
        return false;
    }

    EnumProcessModulesFn pfnEnumProcessModules = (EnumProcessModulesFn)GetProcAddress(hPsapi, "EnumProcessModules");
    GetModuleInformationFn pfnGetModuleInformation = (GetModuleInformationFn)GetProcAddress(hPsapi, "GetModuleInformation");
    GetModuleBaseNameWFn pfnGetModuleBaseNameW = (GetModuleBaseNameWFn)GetProcAddress(hPsapi, "GetModuleBaseNameW");
    if (pfnEnumProcessModules && pfnGetModuleInformation && pfnGetModuleBaseNameW)
    {
        unsigned long cbNeeded;
        if (pfnEnumProcessModules(hProcess, gahPsapiModules, sizeof(gahPsapiModules), &cbNeeded))
        {
            const unsigned int nCount = cbNeeded / sizeof(void*);
            for (unsigned int i = 0; i < nCount; ++i)
            {
                D2PsapiModuleInfoStrc tInfo;
                if (pfnGetModuleInformation(hProcess, gahPsapiModules[i], &tInfo, 0xC))
                {
                    wchar_t wszName[0x104];
                    if (!pfnGetModuleBaseNameW(hProcess, gahPsapiModules[i], wszName, 0x104))
                    {
                        wszName[0] = 0;
                    }
                    if (!ERRORMANAGER_VisitModule(pContext, (const D2ImageDosHeaderStrc*)tInfo.lpBaseOfDll, wszName, -1))
                    {
                        break;
                    }
                }
            }
            FreeLibrary(hPsapi);
            return true;
        }
    }

    FreeLibrary(hPsapi);
    return false;
}

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);                                  // 0x006CC134
extern "C" unsigned long __readfsdword(unsigned long nOffset);
#pragma intrinsic(__readfsdword)
extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleW(const wchar_t* wszModuleName); // 0x006CC2DC

// 0x00404DC0
static bool ERRORMANAGER_EnumModulesToolhelp(void* pContext)
{
    void* hSnapshot = CreateToolhelp32Snapshot(8, 0);
    if (hSnapshot == (void*)-1)
    {
        return false;
    }
    D2ModuleEntry32Strc tEntry;
    tEntry.dwSize = 0x428;
    if (Module32FirstW(hSnapshot, &tEntry))
    {
        do
        {
            if (!ERRORMANAGER_VisitModule(pContext, (const D2ImageDosHeaderStrc*)tEntry.modBaseAddr, tEntry.szModule, -1))
            {
                break;
            }
            tEntry.dwSize = 0x428;
        } while (Module32NextW(hSnapshot, &tEntry));
    }
    CloseHandle(hSnapshot);
    return true;
}

inline D2TebStrc* D2_NtCurrentTeb()
{
    return (D2TebStrc*)__readfsdword(0x18);
}

// 0x00404E60
bool __fastcall ERRORMANAGER_EnumLoadedModules(void* pContext)
{
    if (!GetModuleHandleW(L"ntdll.dll"))
    {
        return false;
    }
    __try
    {
        D2LdrDataStrc* pLdr = D2_NtCurrentTeb()->ProcessEnvironmentBlock->Ldr;
        D2ListEntryStrc* pHead = &pLdr->InMemoryOrderModuleList;
        for (D2ListEntryStrc* pLink = pHead->Flink; pLink != pHead; pLink = pLink->Flink)
        {
            D2LdrEntryStrc* pEntry = (D2LdrEntryStrc*)((char*)pLink - 8);
            if (!ERRORMANAGER_VisitModule(pContext, (const D2ImageDosHeaderStrc*)pEntry->DllBase, pEntry->FullDllName.Buffer, pEntry->FullDllName.Length))
            {
                break;
            }
        }
    }
    __except (1)
    {
    }
    return true;
}
