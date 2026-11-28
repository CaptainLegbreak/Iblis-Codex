#include "D2LanguageNames.h"
// build: symbol _gaszLanguageNames 0x0072D994

#include "D2Structs.h"
#include "D2CommonApi.h"
typedef unsigned int DWORD;

extern "C" D2UnitStrc* __fastcall CUNIT_GetPathTargetUnit(D2UnitStrc* pUnit); // 0x004648F0
extern "C" int __stdcall ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int nLine, const char* szFile); // 0x006280A0
extern "C" D2UnitStrc* __stdcall STATLIST_GetOwner(D2UnitStrc* pUnit, int* pStatNotDynamic); // 0x00625820

// 0x004F3F50
int __fastcall SKILLSNEC_CheckNecromancerSkill(D2UnitStrc* pUnit, int nArg1, int nArg2)
{
    D2UnitStrc* pTarget = CUNIT_GetPathTargetUnit(pUnit);
    if (!pTarget)
        return 0;
    if (pTarget->dwUnitType != 4)
        return 0;
    if (!ITEMS_IsMetalItem(pTarget->dwClassId))
        return 0;
    if (pTarget->dwItemMode != 3)
        return 0;
    if (!ITEMS_CheckItemFlag(pTarget, 0x10, 0x22C, ".\\SKILLS\\SkillsNec.cpp"))
        return 0;
    if (!UNITS_GetRoom(pTarget))
        return 0;
    return !STATLIST_GetOwner(pTarget, 0);
}

#include "gen/data/Source/D2Client/SKILLS/SkillsNec.inc"
