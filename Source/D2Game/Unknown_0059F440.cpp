#include "D2MonsterIds.h"
#include "D2Game.h"
#include "D2Structs.h"
#include "D2Path.h"
#include "D2Structs.h"
#include "D2GameTypes.h"
#include "D2CommonApi.h"
#include "D2ClientApi.h"
struct D2ActiveRoomStrc;
struct D2CoordStrc;
struct D2UnitStrc;

struct D2MonsterDataStrc;
struct D2QuestExStrc;
struct D2ObjInitFnStrc;
struct D2Act2Quest4Strc;

struct D2GameStrc
{
    char unk00[0xA8];
    int dwGameFrame;
    unsigned char unk_AC[0x1874];
    char unk0x1920[0x7A00];
};


struct D2MonsterDataStrc { int unk00[12]; void* interact; };


struct D2QuestExStrc {
    char unk00[12]; unsigned char oldSpawned; unsigned char spawned;
    char unk0E[7]; unsigned char coordinatesSet; char unk16[18];
    int x; int y; int guardX; int guardY; int blockerId; int unitId;
};

struct D2QuestDataStrc
{
    int id;
    union
    {
        D2GameStrc* game;
        D2GameStrc* pGame;
    };
    unsigned char act;
    union
    {
        unsigned char notIntro;
        bool bNotIntro;
    };
    unsigned char active;
    unsigned char lastState;
    union
    {
        unsigned char state;
        unsigned char fState;
    };
    char unk0D[11];
    union
    {
        D2QuestExStrc* ex;
        void* pQuestDataEx;
    };
};

D2UnitStrc* __fastcall SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID); // 0x00552F60
int __fastcall MONSTERAI_HasInteractUnit(void*); // 0x00572DC0
void __fastcall MONSTERAI_CloseNpcInteractions(D2GameStrc* pGame, D2UnitStrc* pMonster, void(__fastcall* pCallback)(D2UnitStrc*), char bClientSide); // 0x00573180
D2QuestDataStrc* __fastcall QUESTS_GetQuestData(D2GameStrc*,int); // 0x00543640
#include "D2GameFuncs.h"
#include "D2CommonApi2.h"
D2UnitStrc* __fastcall D2GAME_SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, int nMaxSearchRings, short nFlags); // 0x005B2F20


struct D2Act2Quest4Strc
{
    unsigned char unused0x00[4];
    unsigned char bDrognanActivated;
    unsigned char pad0x05[3];
    D2ActiveRoomStrc* pRoom;
    unsigned char bJerhynStartInitialized;
    unsigned char bJerhynPalaceInitialized;
    unsigned char bPalaceOpen;
    unsigned char bJerhynTeleportedToPalace;
    unsigned char bGuardMoveStarted;
    unsigned char bHaremBlockerInitialized;
    unsigned char unk0x12;
    unsigned char unk0x13;
    unsigned char bJerhynInPalace;
    unsigned char bJerhynCoordinatesStored;
    unsigned char bPortalToCanyonOpen;
    unsigned char unused0x17;
    unsigned char bGuardAtPost;
    unsigned char bGuardSteppedAside;
    unsigned char bPlayerCloseToHaremBlocker;
    unsigned char pad0x1B;
    int nPlayerCloseToHaremBlockerGUID;
    D2CoordStrc pHaremBlockerCoords;
    D2CoordStrc pJerhynCoords;
    D2CoordStrc pGuardCoords;
    int nHaremBlockerGUID;
};

typedef int (__fastcall* SUNIT_ITERATEFN)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);
D2UnitStrc* __fastcall SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, SUNIT_ITERATEFN pfIterate); // 0x005537D0
int __fastcall SUNIT_TeleportUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pInputRoom, int nX, int nY, int bSkipCollisionSearch, int bSyncOtherPlayersOnly); // 0x00554EA0
bool __fastcall ACT2Q6_IsJerhynTalkDone(D2GameStrc* pGame); // 0x0059D7C0
unsigned char __fastcall ACT2Q6_IsAwaitingJerhynTalk(D2GameStrc* pGame); // 0x0059D7E0
int __fastcall AIUTIL_GetDistanceToCoordinates(D2UnitStrc* pUnit, int nX, int nY); // 0x005DC5C0
int __fastcall ACT2Q4_UnitIterate_CheckDistanceToHaremBlocker(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData); // 0x0059B820
extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned int nSize); // 0x00681EF0

static inline void* GetMonsterInteract(D2UnitStrc* unit) {
    if (unit && unit->dwUnitType==UNIT_MONSTER && unit->pMonsterData) return unit->pMonsterData->interact;
    return 0;
}

static
void __stdcall ACT2Q4_InitializeJerhynMonster(D2QuestDataStrc* quest,D2ActiveRoomStrc* room,D2CoordStrc* coords);

// 0x0059F820
void __fastcall sub_0059F820_ClearGameBlock(D2GameStrc* pGame)
{
    memset(pGame->unk0x1920, 0, sizeof(pGame->unk0x1920));
}
