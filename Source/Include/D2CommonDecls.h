#pragma once
// D2Common's exports that the other modules call; included only by the units that use it.

struct D2ActiveRoomStrc;
struct D2AnimDataRecordStrc;
struct D2AnimDataTableStrc;
struct D2AnimSeqRecordStrc;
struct D2AnimSeqTxt;
struct D2BinFieldStrc;
struct D2CoordStrc;
struct D2CubeMainTxt;
struct D2DrlgActStrc;
struct D2DrlgCoordStrc;
struct D2DrlgCoordsStrc;
struct D2DrlgGridStrc;
struct D2DrlgLevelStrc;
struct D2DrlgMapStrc;
struct D2DrlgRoomStrc;
struct D2DrlgRoomTilesStrc;
struct D2DrlgStrc;
struct D2DrlgSubstGroupStrc;
struct D2DrlgTileDataStrc;
struct D2DrlgVertexStrc;
struct D2DynamicPathStrc;
struct D2FieldStrc;
struct D2HirelingTxt;
struct D2InventoryStrc;
struct D2LvlPrestTxt;
struct D2LvlSubTxt;
struct D2LvlWarpTxt;
struct D2MissileDamageDataStrc;
struct D2MissileStreamStrc;
struct D2MonPresetTxt;
struct D2NpcTxt;
struct D2ObjectsTxt;
struct D2PathFoWallContextStrc;
struct D2PathFoWallNodeStrc;
struct D2PathInfoStrc;
struct D2PathPointStrc;
struct D2PoolSystemStrc;
struct D2PresetUnitStrc;
struct D2RoomCollisionGridStrc;
struct D2RoomCoordListStrc;
struct D2RuneDataTbl;
union D2SeedStrc;
struct D2ShrinesTxt;
struct D2SkillListStrc;
struct D2SkillStrc;
struct D2StatListStrc;
struct D2StatStrc;
struct D2TileLibraryEntryStrc;
struct D2TokRecord;
struct D2UnitStrc;
struct D2UnkOutdoorStrc;
struct D2UnkOutdoorStrc2;

int __fastcall DATATBLS_AppendMemoryBuffer(char** ppCodes, int* pSize, int* pSizeEx, void* pBuffer, int nBufferSize); // 0x006118B0
void* __stdcall DATATBLS_CompileTxt(void* hArchive, const char* szName, D2BinFieldStrc* pTbl, int* pRecordCount, int nRecordSize); // 0x006122F0
void __stdcall DATATBLS_UnloadBin(void* pBinFile); // 0x006125C0
void __fastcall DATATBLS_GetBinFileHandle(void* hArchive, const char* szFile, char** ppFileHandle, int* pSize, int* pSizeEx); // 0x00613E90
D2PoolSystemStrc* __fastcall DUNGEON_GetMemPoolFromAct(D2DrlgActStrc* pAct); // 0x00619550
D2LvlWarpTxt* __stdcall DUNGEON_GetLvlWarpTxtRecordFromRoomAndUnit(D2ActiveRoomStrc* ptRoom, D2UnitStrc* pUnit); // 0x00619620
D2ActiveRoomStrc* __fastcall DUNGEON_AllocRoom(D2DrlgActStrc* ptAct, D2DrlgRoomStrc* pDrlgRoom, D2DrlgCoordsStrc* pDrlgCoords, D2DrlgRoomTilesStrc* pRoomTiles, int nLowSeed, unsigned int dwFlags); // 0x00619890
D2RoomCollisionGridStrc* __fastcall DUNGEON_GetCollisionGridFromRoom(D2ActiveRoomStrc* pRoom); // 0x0061A010
void __fastcall DUNGEON_SetCollisionGridInRoom(D2ActiveRoomStrc* pRoom, D2RoomCollisionGridStrc* pCollisionGrid); // 0x0061A040
void __fastcall DRLGACTIVATE_SetClientIsInSight(D2DrlgStrc* pDrlg, int nLevelId, int nX, int nY, D2DrlgRoomStrc* pDrlgRoomHint); // 0x0061B640
void __fastcall DRLGACTIVATE_UnsetClientIsInSight(D2DrlgStrc* pDrlg, int nLevelId, int nX, int nY, D2DrlgRoomStrc* pDrlgRoomHint); // 0x0061B690
void __fastcall DRLGACTIVATE_InitializeRoomExStatusLists(D2DrlgStrc* pDrlg); // 0x0061B7E0
void __fastcall DRLGACTIVATE_GetRoomsAllocationStats(int* pOutStatsClientAllocatedRooms, int* pOutStatsClientFreedRooms, int* pOutStatsAllocatedRooms, int* pOutStatsFreedRooms); // 0x0061B8F0
void __fastcall DATATBLS_LoadLevelsTxt(void* hArchive); // 0x0061C540
void __fastcall DATATBLS_UnloadLevelsTxt(); // 0x0061DC60
void __fastcall DATATBLS_LoadLevelDefsBin(void* hArchive); // 0x0061DE00
void __fastcall DATATBLS_UnloadLevelDefsBin(); // 0x0061E440
void __fastcall DATATBLS_UnloadLevelTypesTxt(); // 0x0061EA90
void __fastcall DATATBLS_UnloadLvlPrestTxt(); // 0x0061F030
D2LvlPrestTxt* __fastcall DATATBLS_GetLvlPrestTxtRecordFromLevelId(int nLevelId); // 0x0061F0E0
void __fastcall DATATBLS_LoadLvlWarpTxt(void* hArchive); // 0x0061F130
void __fastcall DATATBLS_UnloadLvlWarpTxt(); // 0x0061F300
void __fastcall DATATBLS_LoadLvlMazeTxt(void* hArchive); // 0x0061F380
void __fastcall DATATBLS_UnloadLvlMazeTxt(); // 0x0061F480
void __fastcall DATATBLS_LoadLvlSubTxt(void* archive,int loadFiles,int extra); // 0x0061F500
void __fastcall DATATBLS_UnloadLvlSubTxt(); // 0x0061F9C0
void __fastcall DATATBLS_AllocGlobalTileLibraryHash(void* hArchive); // 0x0061FAE0
void __fastcall DATATBLS_FreeGlobalTileLibraryHash(); // 0x0061FBF0
void __fastcall DATATBLS_LoadAutomapTxt(void* hArchive); // 0x0061FCF0
void __fastcall DATATBLS_FreeAutomap(); // 0x006200D0
int __stdcall UNITS_HasCollision(D2UnitStrc* pUnit); // 0x006219C0
bool __fastcall UNITS_CheckIfObjectOrientationIs1(D2UnitStrc* ptUnit); // 0x00621AC0
D2UnitStrc* __stdcall UNITS_GetEquippedWeaponFromMonster(D2UnitStrc* pMonster); // 0x00622830
void __stdcall sub_00622E90_Nop(D2UnitStrc* pUnit, int a2); // 0x00622E90
int __stdcall UNITS_GetStashGoldLimit(int nUnused); // 0x00623460
void __stdcall UNITS_MergeDualWieldWeaponStatLists(D2UnitStrc* pUnit, int a2); // 0x00623C80
int __stdcall STATLIST_GetBaseStatValueByLayer(D2StatListStrc* pStatList, int nStatId, unsigned short nLayer); // 0x006254E0
void __stdcall D2Common_10534(D2UnitStrc* pUnit); // 0x00625A00
void __stdcall STATLIST_ToggleState(D2UnitStrc* pUnit, int nState, int bSet); // 0x00625A70
int __stdcall STATLIST_CheckState(D2UnitStrc* pUnit, int nState); // 0x00625B70
unsigned int* __stdcall D2COMMON_STATES_GetListGfxFlags(D2UnitStrc* pUnit); // 0x00625BE0
int __stdcall STATLIST_GetFullStatsDataFromUnit(D2UnitStrc* pUnit, D2StatStrc* pOutStatBuffer, int nBufferSize); // 0x00625C30
void __stdcall STATLIST_FreeStatListEx(D2UnitStrc* pUnit); // 0x00626D10
int __stdcall D2Common_10531_SetStatInStatListLayer0(D2StatListStrc* pStatList, int nStatId, int nValue, int nUnused); // 0x00627810
int __stdcall STATLIST_SetStateListSetFlag(D2UnitStrc* pUnit, int nStateId, int bSet); // 0x006279A0
int __fastcall STATLIST_HasSkillDesc(int nSkillId); // 0x00627AF0
int __stdcall ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int nLine, const char* szFile); // 0x006280A0
unsigned int __stdcall ITEMS_GetWeaponClassCode(D2UnitStrc* pItem); // 0x00628500
unsigned int __stdcall ITEMS_Get2HandWeaponClassCode(D2UnitStrc* hItem); // 0x00628530
unsigned char __stdcall ITEMS_GetMeleeRange(D2UnitStrc* pItem); // 0x006288D0
int __stdcall ITEMS_CheckWeaponClass(D2UnitStrc* pItem, int nWeapClass); // 0x00628950
int __stdcall ITEMS_ComparePotionTypes(D2UnitStrc* pItem1, D2UnitStrc* pItem2); // 0x00628A40
int __stdcall ITEMS_IsClassValidByItemId(int nItemId); // 0x00629F70
unsigned char __stdcall ITEMS_GetHitClassFromItem(D2UnitStrc* hItem); // 0x0062A180
int __stdcall ITEMS_GetQuestFromItemId(int nItemId); // 0x0062B4D0
unsigned char* __stdcall ITEMS_GetColor(D2UnitStrc* pPlayer, D2UnitStrc* pItem, unsigned char* pColor, int nTransType); // 0x0062C100
void __fastcall DATATBLS_LoadItemsTxt(void* hArchive); // 0x006315D0
void __fastcall DATATBLS_UnloadItemsTxt(); // 0x00633540
void __fastcall DATATBLS_LoadMagicSuffix_Prefix_AutomagicTxt(void* hArchive); // 0x00633730
void __fastcall DATATBLS_UnloadMagicSuffix_Prefix_AutomagicTxt(); // 0x00633EA0
void __fastcall DATATBLS_LoadRareSuffix_PrefixTxt(void* hArchive); // 0x00633F40
void __fastcall DATATBLS_UnloadRareSuffix_PrefixTxt(); // 0x00634220
void __fastcall DATATBLS_LoadUniqueItemsTxt(void* hArchive); // 0x006342B0
void __fastcall DATATBLS_UnloadUniqueItemsTxt(); // 0x00634D90
void __fastcall DATATBLS_UnloadSets_SetItemsTxt(); // 0x00636730
void __fastcall DATATBLS_LoadQualityItemsTxt(void* hArchive); // 0x00636770
void __fastcall DATATBLS_UnloadQualityItemsTxt(); // 0x00636B00
void __fastcall DATATBLS_LoadGemsTxt(void* hArchive); // 0x00636B70
void __fastcall DATATBLS_UnloadGemsTxt(); // 0x006372A0
void __fastcall DATATBLS_LoadBooksTxt(void* hArchive); // 0x00637320
void __fastcall DATATBLS_UnloadBooksTxt(); // 0x00637490
void __fastcall DATATBLS_LoadLowQualityItemsTxt(void* hArchive); // 0x00637500
void __fastcall DATATBLS_UnloadLowQualityItemsTxt(); // 0x006375A0
void __fastcall DATATBLS_LoadItemRatioTxt(void* hArchive); // 0x00637620
void __fastcall DATATBLS_UnloadItemRatioTxt(); // 0x006378F0
void __fastcall DATATBLS_LoadItemStatCostTxt(void* hArchive); // 0x00637A00
void __fastcall DATATBLS_UnloadItemStatCostTxt(); // 0x006385D0
void __fastcall DATATBLS_LoadPropertiesTxt(void* hArchive); // 0x00638630
void __fastcall DATATBLS_UnloadPropertiesTxt(); // 0x00638AA0
void __fastcall DATATBLS_LoadGambleTxt(void* hArchive); // 0x00638AE0
void __fastcall DATATBLS_UnloadGambleTxt(); // 0x00638C80
void __fastcall DATATBLS_LoadItemTypesTxt(void* hArchive); // 0x00638D80
void __fastcall DATATBLS_UnloadItemTypesTxt(); // 0x006393E0
void __fastcall DATATBLS_UnloadRunesTxt(); // 0x00639C90
D2RuneDataTbl* __fastcall DATATBLS_GetRuneDataTables(); // 0x00639CB0
int __fastcall STATES_CheckStateMaskRestrictOnUnit(D2UnitStrc* pUnit); // 0x0063A510
void __cdecl ITEMS_Nop(); // 0x0063A800
int __stdcall INVENTORY_GetUseableItemFromBeltSlot(D2InventoryStrc* inventory, D2UnitStrc* item, int slot, D2UnitStrc** previous); // 0x0063C830
D2UnitStrc* __stdcall INVENTORY_IsItemInInventory(D2InventoryStrc* pInventory, D2UnitStrc* pItem); // 0x0063E070
int __fastcall MONSTERS_CanBeInTown(D2UnitStrc* pMonster); // 0x0063E860
void __fastcall DATATBLS_LoadObjectsTxt(void* hArchive); // 0x0063F690
void __fastcall DATATBLS_UnloadObjectsTxt(); // 0x00640EE0
void __fastcall DATATBLS_UnloadObjGroupTxt(); // 0x00640F00
void __fastcall DATATBLS_LoadObjGroupTxt(void* hArchive); // 0x00640F20
void __fastcall DATATBLS_UnloadShrinesTxt(); // 0x00641510
void __fastcall DRLG_UpdateRoomExCoordinates(D2DrlgLevelStrc* pLevel); // 0x00642590
void __fastcall DRLGANIM_InitCache(D2DrlgStrc* pDrlg, D2DrlgTileDataStrc* pTileData); // 0x00642A30
void __stdcall DUNGEON_GameToClientTileDrawPositionCoords(int nX, int nY, int* pX, int* pY); // 0x006433C0
void __stdcall DUNGEON_ClientToGameCoords(int* pX, int* pY); // 0x00643540
int __fastcall SKILLS_GetMinimum(int nA, int nB, int nUnused1, int nUnused2); // 0x006436E0
int __fastcall SKILLS_GetMaximum(int nA, int nB, int nUnused1, int nUnused2); // 0x006436F0
int __stdcall SKILLS_Return1(int nArg); // 0x00643880
D2SkillStrc* __fastcall SKILLS_GetLeftSkillFromSkillList(D2SkillListStrc* pSkillList); // 0x00643930
D2SkillStrc* __fastcall SKILLS_GetRightSkillFromSkillList(D2SkillListStrc* pSkillList); // 0x00643960
void __fastcall SKILLS_SetUsedSkillInSkillList(D2SkillListStrc* pSkillList, D2SkillStrc* pUsedSkill); // 0x00643990
D2SkillStrc* __fastcall SKILLS_GetUsedSkillFromSkillList(D2SkillListStrc* pSkillList); // 0x006439A0
void __stdcall SKILLS_FreeSkillList(D2UnitStrc* pUnit); // 0x00643A60
int __fastcall SKILLS_GetSeqNumFromSkill(D2UnitStrc* pUnit, D2SkillStrc* pSkill); // 0x00643D00
int __stdcall SKILLS_GetRequiredLevel(int nSkillId); // 0x00644710
unsigned int __stdcall SKILLS_GetShapeshiftedAttackRate(D2UnitStrc* pUnit); // 0x00646170
int __stdcall sub_00646260_AlwaysOne(int nArg); // 0x00646260
int __stdcall sub_00646270_AlwaysOne(int nArg); // 0x00646270
void __cdecl sub_00648370_Nop(); // 0x00648370
void __cdecl sub_00648380_Nop(); // 0x00648380
int __stdcall sub_00648390_AlwaysZero(int nUnused1, int nUnused2); // 0x00648390
void __cdecl sub_00648430_Nop(); // 0x00648430
void __cdecl sub_00648440_Nop(); // 0x00648440
void __cdecl sub_00648450_Nop(); // 0x00648450
void __stdcall PATH_SetVelocity(D2DynamicPathStrc* pDynamicPath, int nVelocity, const char* szFile, int nLine); // 0x00648690
int __stdcall PATH_GetPrecisionX(D2DynamicPathStrc* hPath); // 0x00648940
int __stdcall PATH_GetPrecisionY(D2DynamicPathStrc* hPath); // 0x00648970
int __stdcall PATH_GetClientCoordX(D2DynamicPathStrc* pDynamicPath); // 0x006489C0
int __stdcall PATH_GetClientCoordY(D2DynamicPathStrc* pDynamicPath); // 0x006489D0
void __fastcall PATH_SetClientCoordX(D2DynamicPathStrc* pPath, int nX); // 0x006489E0
void __fastcall PATH_SetClientCoordY(D2DynamicPathStrc* pPath, int nY); // 0x006489F0
void __stdcall PATH_SetRoom(D2DynamicPathStrc* pDynamicPath, D2ActiveRoomStrc* pRoom); // 0x00648A90
int __stdcall PATH_IsCurrentRoomInvalid(D2DynamicPathStrc* pDynamicPath); // 0x00648B30
int __stdcall PATH_GetDistance(D2DynamicPathStrc* pDynamicPath); // 0x00649120
void __stdcall PATH_AddToDistance(D2DynamicPathStrc* pDynamicPath, int nAddition); // 0x00649140
void __fastcall MISSILE_SetStream(D2UnitStrc* pMissile, D2MissileStreamStrc* pStream); // 0x0064A6D0
D2MissileStreamStrc* __fastcall MISSILE_GetStream(D2UnitStrc* pMissile); // 0x0064A6F0
int __fastcall MISSILE_GetMinimum(int nA, int nB, int nUnused1, int nUnused2); // 0x0064B700
int __fastcall MISSILE_GetMaximum(int nA, int nB, int nUnused1, int nUnused2); // 0x0064B710
void __stdcall MISSILE_CalculateDamageData(D2MissileDamageDataStrc* pMissileDamageData, D2UnitStrc* pOwner, D2UnitStrc* pOrigin, D2UnitStrc* pMissile, int nLevel); // 0x0064B860
unsigned short __fastcall COLLISION_TryMoveUnitCollisionMask(D2ActiveRoomStrc* pRoom, int nX1, int nY1, int nX2, int nY2, int nUnitSize, unsigned short nCollisionMask, unsigned short nMoveConditionMask); // 0x0064ED20
unsigned short __fastcall COLLISION_TryTeleportUnitCollisionMask(D2ActiveRoomStrc* pRoom, int nX1, int nY1, int nX2, int nY2, int nCollisionPattern, unsigned short nFootprintCollisionMask, unsigned short nMoveConditionMask); // 0x0064EDA0
unsigned short __fastcall COLLISION_ForceTeleportUnitCollisionMaskAndGetCollision(D2ActiveRoomStrc* pRoom1, int nX1, int nY1, D2ActiveRoomStrc* pRoom2, int nX2, int nY2, int nUnitSize, unsigned short nFootprintCollisionMask, unsigned short nMoveConditionMask); // 0x0064EE70
unsigned short __fastcall COLLISION_TeleportUnitCollisionMask(D2ActiveRoomStrc* pRoom1, int nX1, int nY1, D2ActiveRoomStrc* pRoom2, int nX2, int nY2, int nUnitSize, int nMask); // 0x0064EED0
int __fastcall COLLISION_TrySetUnitCollisionMask(D2ActiveRoomStrc* pRoom1, int nX1, int nY1, D2ActiveRoomStrc* pRoom2, int nX2, int nY2, int nCollisionPattern, unsigned short nFootprintCollisionMask, unsigned short nMoveConditionMask); // 0x0064EF10
void __fastcall COLLISION_SetUnitCollisionMask(D2ActiveRoomStrc* pRoom1, int nX1, int nY1, D2ActiveRoomStrc* pRoom2, int nX2, int nY2, int nCollisionPattern, unsigned short nCollisionMask); // 0x0064EFA0
void __stdcall D2Common_10884_COMPOSIT_unk(D2UnitStrc* unit,int cls,int mode,int type,D2InventoryStrc* inv,char* path,int* weapon,int full,int determine); // 0x0064F5B0
int __stdcall PATH_ComputeDirectionFromPreciseCoords(unsigned int dwStartPrecisionX, unsigned int dwStartPrecisionY, unsigned int dwTargetPrecisionX, unsigned int dwTargetPrecisionY); // 0x0064FE10
int __stdcall PATH_IsAtTarget(D2UnitStrc* pUnit); // 0x00650540
void __fastcall DATATBLS_LoadMonItemPercentTxt(void* hArchive); // 0x00654F20
void __fastcall DATATBLS_UnloadMonItemPercentTxt(); // 0x00654FC0
D2HirelingTxt* __stdcall DATATBLS_GetNextHirelingTxtRecordFromNameId(int bExpansion, unsigned short nNameId, D2HirelingTxt* pOldRecord); // 0x00656390
D2HirelingTxt* __stdcall DATATBLS_GetNextHirelingTxtRecordFromClassId(int bExpansion, int nClass, D2HirelingTxt* pOldRecord); // 0x00656440
D2NpcTxt* __stdcall DATATBLS_GetNpcTxtRecord(unsigned int dwNpcId); // 0x00656900
void __fastcall DATATBLS_FreeMonTypeTxt(); // 0x006586D0
D2MonPresetTxt* __stdcall DATATBLS_GetMonPresetTxtActSection(int nAct, int* pRecordCount); // 0x00659B40
void __fastcall DATATBLS_LoadSoundsTxt(void* hArchive); // 0x00659BB0
void __fastcall DATATBLS_UnloadSoundsTxt(); // 0x00659C30
D2AnimSeqRecordStrc* __stdcall DATATBLS_GetMonSeqTableRecord(int nIndex); // 0x00659E30
void __fastcall DATATBLS_UnloadSomeMonsterTxts(); // 0x0065A190
void __fastcall DATATBLS_LoadSomeMonsterTxts(void* hArchive); // 0x0065A400
void __fastcall DATATBLS_LoadPlrType_ModeTxt(void* hArchive); // 0x0065ADC0
void __fastcall DATATBLS_LoadMonModeTxt(void* hArchive); // 0x0065AEF0
void __fastcall DATATBLS_LoadObjType_ModeTxt(void* hArchive); // 0x0065B1B0
void __fastcall DATATBLS_LoadCompositTxt(void* hArchive); // 0x0065B2E0
void __fastcall DATATBLS_LoadArmTypeTxt(void* hArchive); // 0x0065B350
void __fastcall DATATBLS_UnloadPlrMode_Type_MonMode_ObjMode_Type_Composit_ArmtypeTxt(); // 0x0065B3C0
D2TokRecord* __stdcall DATATBLS_GetMonModeTxtRecord(unsigned int nIndex, int bGetMode); // 0x0065B500
void __fastcall DATATBLS_LoadInventoryTxt(void* hArchive); // 0x0065B660
void __fastcall DATATBLS_UnloadInventoryTxt(); // 0x0065C130
void __stdcall D2Common_10844_ITEMMODS_First(int nDataBits, int* pLayer, int* pValue); // 0x0065C7A0
void __stdcall ITEMMODS_DecodeChargedSkill(int nDataBits, int* pSkillId, int* pSkillLevel, int* pCharges, int* pMaxCharges); // 0x0065C7D0
void __stdcall ITEMMODS_DecodeChanceSkill(int nDataBits, int* pSkillId, int* pSkillLevel, int* pChance); // 0x0065CB10
void __stdcall ITEMMODS_DecodeSkillTab(int nDataBits, int* pClass, int* pTab, int* pLevel); // 0x0065CB60
void __fastcall DATATBLS_LoadBeltsTxt(void* hArchive); // 0x00660290
void __fastcall DATATBLS_UnloadBeltsTxt(); // 0x00660C60
void __fastcall DATATBLS_LoadMissilesTxt(void* hArchive); // 0x00661B20
void __fastcall DATATBLS_UnloadMissilesTxt(); // 0x00663210
void __stdcall DATATBLS_ComputeSequenceAnimation(D2AnimSeqTxt* pMonSeqTxt, int nTargetFramePoint, int nCurrentFramePoint, unsigned int* pMode, unsigned int* pFrame, int* pDirection, int* pEvent); // 0x00663410
void __fastcall DATATBLS_LoadOverlayTxt(void* hArchive); // 0x00664150
void __fastcall DATATBLS_UnloadOverlayTxt(); // 0x00664530
void __fastcall DATATBLS_LoadArenaTxt(void* hArchive); // 0x006649B0
void __fastcall DATATBLS_UnloadArenaTxt(); // 0x00664AF0
void __fastcall DATATBLS_LoadCharTemplateTxt(void* hArchive); // 0x00664B80
void __fastcall DATATBLS_UnloadCharTemplateTxt(); // 0x00665740
void __fastcall DRLGPRESET_GetTombStoneTileCoords(D2DrlgRoomStrc* pDrlgRoom, D2CoordStrc** ppTombStoneTiles, int* pnTombStoneTiles); // 0x00666A80
int __fastcall DRLGPRESET_SetPickedFileInDrlgMap(D2DrlgMapStrc* pDrlgMap, int nPickedFile); // 0x00666EC0
void __fastcall DRLGPRESET_InitLevelData(D2DrlgLevelStrc* pLevel); // 0x00667430
void __fastcall DRLGPRESET_ResetDrlgMap(D2DrlgLevelStrc* pLevel, int bKeepPreset); // 0x006674D0
void __fastcall DRLGPRESET_FreeDrlgMap(D2PoolSystemStrc* pMemPool, D2DrlgMapStrc* pDrlgMap); // 0x006683D0
void __fastcall DATATBLS_LoadCubeMainTxt(void* hArchive); // 0x00669130
void __fastcall DATATBLS_UnloadCubeMainTxt(); // 0x0066A1A0
void __fastcall sub_0066A260_PlayerDataFreeHook(D2UnitStrc* pUnit); // 0x0066A260
void __fastcall sub_0066A270_Nop(void* hArchive); // 0x0066A270
void __fastcall D2COMMON_10916_Return(); // 0x0066A280
int __stdcall DATATBLS_FreeCollisionFieldTable(); // 0x0066A420
void __stdcall DATATBLS_SetFieldCoordinates(D2FieldStrc* pField, int nX, int nY); // 0x0066A540
int __fastcall DATATBLS_LoadExpFieldD2(void* hArchive); // 0x0066A700
D2AnimDataTableStrc* __fastcall DATATBLS_LoadAnimDataD2(void* hArchive); // 0x0066A770
void __fastcall DATATBLS_UnloadAnimDataD2(D2AnimDataTableStrc* pAnimData); // 0x0066A830
D2AnimDataRecordStrc* __fastcall DATATBLS_GetAnimDataRecord(D2UnitStrc* pUnit, int nClassId, int nMode, int nUnitType, D2InventoryStrc* pInventory); // 0x0066A9B0
int __stdcall DATATBLS_GetAnimDataInfo(char* szPath, int* pOutLength, int* pOutAnimSpeed, int* pOutFirstFrameTagged); // 0x0066AA80
D2LvlWarpTxt* __fastcall DRLGWARP_GetLvlWarpTxtRecordFromUnit(D2DrlgRoomStrc* pDrlgRoom, D2UnitStrc* pUnit); // 0x0066AF80
D2ActiveRoomStrc* __fastcall DRLGWARP_GetLevelEntryRoom(D2DrlgStrc* pDrlg, int nLevelId, int nTileIndex, int* pX, int* pY); // 0x0066B2B0
int __fastcall DRLGROOM_AreXYInsideCoordinates(D2DrlgCoordStrc* pDrlgCoord, int nX, int nY); // 0x0066B980
int __fastcall DRLGROOM_ReorderNearRoomList(D2DrlgRoomStrc* pDrlgRoom, D2ActiveRoomStrc** ppRoomList); // 0x0066BD00
D2PresetUnitStrc* __fastcall DRLGROOM_AllocPresetUnit(D2DrlgRoomStrc* pDrlgRoom, D2PoolSystemStrc* pMemPool, int nUnitType, int nIndex, int nMode, int nX, int nY); // 0x0066BF30
void __fastcall DRLGROOM_SetRoom(D2DrlgRoomStrc* pDrlgRoom, D2ActiveRoomStrc* pRoom); // 0x0066BFC0
void __fastcall DRLGROOM_GetRGB_IntensityFromRoomEx(D2DrlgRoomStrc* pDrlgRoom, unsigned char* pIntensity, unsigned char* pRed, unsigned char* pGreen, unsigned char* pBlue); // 0x0066BFD0
void __fastcall DRLGROOM_FreeRoomEx(D2DrlgRoomStrc* pDrlgRoom); // 0x0066C100
void __fastcall DRLGROOM_InitNearRooms(D2PoolSystemStrc* pMemPool, D2DrlgRoomStrc* pDrlgRoom); // 0x0066C370
D2RoomCoordListStrc* __fastcall DRLGLOGIC_GetRoomCoordListAtSubtile(D2DrlgRoomStrc* pDrlgRoom, int nX, int nY); // 0x0066CEB0
D2RoomCoordListStrc* __fastcall DRLGLOGIC_GetRoomCoordList(D2DrlgRoomStrc* pDrlgRoom); // 0x0066CF30
void __fastcall DRLGANIM_TestLoadAnimatedRoomTiles(D2DrlgRoomStrc* pDrlgRoom, D2DrlgGridStrc* pDrlgGrid, D2DrlgGridStrc* pTileTypeGrid, int nTileType, int nTileX, int nTileY); // 0x0066D290
void __fastcall DRLGANIM_AnimateTiles(D2DrlgRoomStrc* pRoom); // 0x0066D410
void __fastcall DRLGANIM_UpdateFrameInAdjacentRooms(D2DrlgRoomStrc* pRoom1, D2DrlgRoomStrc* pRoom2); // 0x0066D750
int __fastcall DRLGANIM_MapTileType(int nId); // 0x0066D7E0
int __fastcall DRLGPRESET_MapTileType(int nId); // 0x0066D7F0
void __fastcall DRLGANIM_TileToClientCoords(int* pX, int* pY); // 0x0066D800
void __fastcall DRLGROOMTILE_InitTileData(D2DrlgRoomStrc* pDrlgRoom, D2DrlgTileDataStrc* pTileData, int nX, int nY, unsigned int nPackedTileInformation, D2TileLibraryEntryStrc* pTileLibraryEntry); // 0x0066DDE0
void __fastcall DRLGROOMTILE_FreeTileGrid(D2DrlgRoomStrc* pDrlgRoom); // 0x0066F0B0
int __stdcall DRLGTILESUB_CanPlaceSubstGroup(int nX, int nY, D2UnkOutdoorStrc2* pOutdoor, D2DrlgSubstGroupStrc* pSubstGroup, D2LvlSubTxt* pLvlSubTxtRecord); // 0x0066FCF0
void __fastcall DRLGTILESUB_FreeDrlgFile(D2LvlSubTxt* pLvlSubTxtRecord); // 0x00670630
int __fastcall DRLGTILESUB_PickSubThemes(D2DrlgRoomStrc* pDrlgRoom, int nSubType, int nSubTheme); // 0x006706A0
void __fastcall DRLGTILESUB_ApplySubstitutionBorder(D2UnkOutdoorStrc* pOutdoor); // 0x00670750
void __fastcall DRLGTILESUB_SubstWaypointShrine(D2UnkOutdoorStrc2* pOutdoor); // 0x006707A0
void __fastcall DRLGMAZE_InitLevelData(D2DrlgLevelStrc* pLevel); // 0x00673B10
void __fastcall DRLGMAZE_ResetMazeRecord(D2DrlgLevelStrc* pLevel, int bKeepMazeRecord); // 0x00673FE0
int __fastcall DRLGOUTDOORS_GetOutLinkVisFlag(D2DrlgLevelStrc* pLevel, D2DrlgVertexStrc* pVertex); // 0x00674040
int __fastcall DRLGOUTDOORS_GetPresetIndexFromGridCell(D2DrlgLevelStrc* pLevel, int nX, int nY); // 0x00674120
void __fastcall DRLGOUTDOORS_AlterAdjacentPresetGridCells(D2DrlgLevelStrc* pLevel, int nX, int nY); // 0x00674160
void __fastcall DRLGOUTDOORS_SetBlankGridCell(D2DrlgLevelStrc* pLevel, int nX, int nY); // 0x006741A0
int __fastcall DRLGOUTDOORS_TestGridCellSpawnValid(D2DrlgLevelStrc* pLevel, int nX, int nY); // 0x00674200
int __fastcall DRLGOUTDOORS_TestOutdoorLevelPreset(D2DrlgLevelStrc* pLevel, int nX, int nY, int nLevelPrestId, int nOffset, int nFlags); // 0x00674230
void __fastcall DRLGOUTDOORS_SpawnOutdoorLevelPresetEx(D2DrlgLevelStrc* pLevel, int nX, int nY, int nPresetId, int nPickedFile, int bFlag); // 0x006743C0
int __fastcall DRLGOUTDOORS_SpawnPresetFarAway(D2DrlgLevelStrc* pLevel, D2DrlgCoordStrc* pCoords, int nLevelPrestId, int nPickedFile, int nOffset, int nFlags); // 0x006744F0
int __fastcall DRLGOUTDOORS_SpawnOutdoorLevelPreset(D2DrlgLevelStrc* pLevel, int nLevelPrestId, int nRand, int nOffset, char nFlags); // 0x00674730
int __fastcall DRLGOUTDOORS_SpawnRandomOutdoorDS1(D2DrlgLevelStrc* pLevel, int nLvlPrestId, int nRand); // 0x00674920
void __fastcall DRLGOUTDOORS_SpawnAct12Waypoint(D2DrlgLevelStrc* pLevel); // 0x00674B70
void __fastcall DRLGOUTDOORS_SpawnAct12Shrines(D2DrlgLevelStrc* pLevel, int nShrines); // 0x00674E40
void __fastcall DRLGOUTDOORS_AddAct124SecondaryBorder(D2DrlgLevelStrc* pLevel, int nLvlSubId, int nLevelPrestId); // 0x006752A0
void __fastcall DRLGOUTDOORS_AllocOutdoorInfo(D2DrlgLevelStrc* pLevel); // 0x00675320
void __fastcall DRLGOUTDOORS_GenerateLevel(D2DrlgLevelStrc* pLevel); // 0x00675360
void __fastcall DRLGOUTDOORS_FreeOutdoorInfo(D2DrlgLevelStrc* pLevel, int bKeepRoomData); // 0x006754C0
void __fastcall DRLGOUTPLACE_SetBlankBorderGridCells(D2DrlgLevelStrc* pLevel); // 0x00675670
void __fastcall DRLGOUTPLACE_SetOutGridLinkFlags(D2DrlgLevelStrc* pLevel); // 0x00675770
void __fastcall DRLGOUTPLACE_PlaceAct1245OutdoorBorders(D2DrlgLevelStrc* pLevel); // 0x00675850
void __fastcall DRLGOUTPLACE_CreateLevelConnections(D2DrlgStrc* pDrlg, unsigned char nAct); // 0x00678AD0
void __fastcall PATHUTIL_GetTargetPathPoint(D2PathPointStrc* pOutPathPoint, D2DynamicPathStrc* ptPath); // 0x00679250
int __fastcall PATH_ComputePathBlessedHammer(D2DynamicPathStrc* pPath, D2SeedStrc* pSeed); // 0x0067A140
int __fastcall PATH_ComputePathChargedBolt(D2DynamicPathStrc* pDynamicPath, D2SeedStrc* pSeed); // 0x0067A240
D2PathFoWallNodeStrc* __fastcall PATH_AStar_AllocNewNode(D2PathFoWallContextStrc* pContext); // 0x0067B1C0
int __fastcall PATH_AStar_ComputePath(D2PathInfoStrc* pPathInfo); // 0x0067B850
void __fastcall DRLGGRID_AlterFlagsAlongVertexLine(D2DrlgGridStrc* pGrid, D2DrlgVertexStrc* pVertex, D2DrlgCoordStrc* pCoords, int nFlag, int eOperation, int nSize); // 0x0067C8E0
void __fastcall DRLGGRID_AssignCellsOffsetsAndFlags(D2DrlgGridStrc* pDrlgGrid, int* pCellPos, D2DrlgCoordStrc* pDrlgCoord, int nWidth, int* pCellFlags); // 0x0067CD30
void __fastcall DRLGOUTDOORS_InitAct4OutdoorLevel(D2DrlgLevelStrc* pLevel); // 0x0067E890
void __fastcall DRLGOUTPLACE_InitAct3OutdoorLevel(D2DrlgLevelStrc* pLevel); // 0x0067F450
void __stdcall DRLGOUTDESR_PlaceColumns(D2DrlgLevelStrc* pLevel, int nColumn); // 0x0067FE90
void __stdcall DRLGOUTDESR_SpawnRiverAndCliffCaves(D2DrlgLevelStrc* pLevel); // 0x00680200
void __fastcall DRLGOUTWILD_InitAct1OutdoorLevel(D2DrlgLevelStrc* pLevel); // 0x006807F0
void __fastcall DRLG_OUTDOORS_GenerateDirtPath(D2DrlgLevelStrc* pLevel, D2DrlgRoomStrc* pRoom); // 0x00680C80
void __stdcall DRLGOUTDOORS_SetRoadEnds(D2DrlgLevelStrc* pLevel); // 0x00681000
void __fastcall DRLGOUTDOORS_SpawnAct1DirtPaths(D2DrlgLevelStrc* pLevel); // 0x00681420
extern int DATATBLS_LoadFromBin; // 0x00744308
extern int gbCompileTxt; // 0x0096C8B4
extern D2ShrinesTxt* gpShrinesTxt; // 0x0096D468
extern D2ObjectsTxt* gpObjectsTxt; // 0x0096D470
extern void* gpObjgroupTxt; // 0x0096D478
extern int gnObjgroupTxtRecordCount; // 0x0096D47C
extern D2CubeMainTxt* gpCubeMainTxt; // 0x0096D628
extern int gnCubeMainTxtRecordCount; // 0x0096D62C
