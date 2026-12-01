#include "D2LanguageNames.h"
#include "D2LaunchDecls.h"

extern char gaTable_0070896C[]; // 0x0070896C

void* gpOwner; // 0x00779324

// 0x0042E590
void* __fastcall sub_0042E590_SetOwner(void* pOwner)
{
    gpOwner = pOwner;
    return gaTable_0070896C;
}

// 0x0042E5A0
void __cdecl sub_0042E5A0_Nop()
{
}

struct D2ConfigStrc;
extern "C" int (__fastcall* gData_0070896C[1])(D2ConfigStrc* pConfig) = { &MAINMENUS_RunFrontEnd }; // 0x0070896C
#pragma comment(linker, "/alternatename:?gaTable_0070896C@@3PADA=_gData_0070896C")
