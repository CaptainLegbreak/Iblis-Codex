# Lane 12

Written by lane 12 only. Newest entries at the top of each section; delete what is done.

Lane 12: link debt for the ordinary build (tools/linkdebt.py): type_disagreement, duplicate_data, local_copy and
renamed_definition. Per-module export headers other modules include (the FogApi2.h way), most-referenced targets
first; the extra definitions of duplicated globals removed. Branches lane12/<topic>, based on lane10/short-data until
it is on main; from #473, based on main.

## Ready
- Sat Nov 28 17:14 PST 2026: **lane12/void-calls** (896d9f8d5, on main f7aea8dfc; independent): the 15:05 ruling's void callees, in the one
  caller file no lane holds today: D2WinMain.cpp's control-destroy switch calls IMAGE_Destroy, IMAGE2_Destroy,
  ANIMIMAGE_Destroy, SCROLLBAR_Destroy, TIMER_Destroy and PROGRESSBAR_Destroy through `D2WinDestroyResultFn`, and the
  WINDOW_PlayCutscene export's tail call goes through `D2WinVoidResultFn`; the declarations take the definitions' void
  prototypes; one comment per group. Full build equal, VERIFIED tree 1e47362faf422d85f1adc52907049bfa3f1bd678.
  linkdebt: those 7 type_disagreement refs go (D2Win), nothing else moves; auditguard vs main: no count rose (the casts
  aren't counted as pointer casts, so no AUDIT_ALLOW needed). The other callers (gdiCore.cpp, WardenClient.cpp,
  Unknown_006B7250.cpp, SBig.cpp, Bnclient Unknown_0052A240.cpp, Storm Unknown_00425720.cpp, D2Client Game.cpp) are in
  files lanes 1, 3, 4, 7, 9 or the day's scopes hold: next once they're free. All listed in lanes/from-lane12-for-engine.md.
- Sat Nov 28 17:01 PST 2026: **lane12/decls-13** (0a3dae82d; decls-12's six commits replayed on #520 14df6abc1, main a5fb578ab merged in;
  **replaces decls-12**; the contents are decls-12's, see its description in the commits): statics, one definition per
  function and per global (295 -> 247 functions, 81 -> 31 globals defined more than once), type_disagreement outside
  D2Game by unit. Files main had changed under it take main's version (Game_0044D080.cpp dropped, main joined it;
  Game.cpp keeps GAME_DrawGameView's old declaration, which the joined code stores as a callback; Drlg.cpp main's).
  Full build equal, VERIFIED tree 5e7aac3411db6505d855e534f5a166a7e455908b. linkdebt vs main a5fb578ab: 13,316 ->
  13,067 (type_disagreement 3,180 -> 3,062, duplicate_data 379 -> 263, local_copy 608 -> 602, renamed_definition 68 ->
  62; D2Client -141, D2Direct3D -33, D2Common -29, D2BNClient -16, D2Glide -12, D2Launch -6, D2Lang -3, D2Game,
  D2DDraw, D2Gdi, D2Win -2, D2Multi -1; no module rises). auditguard vs a5fb578ab: no count rose (casts 4,484 ->
  4,477). **Main f7aea8dfc has since changed Object.cpp, d3dCore.cpp and glCore.cpp under it**: if it's held, I'll
  take main's side of those three and rebuild them the moment you say so.
- Sat Nov 28 15:44 PST 2026: **lane12/bulkrename-d2game** (7c38e4be1, on bulkrename-d2client-2; merges clean with main 14df6abc1): bulkrename
  --module D2Game: 6 names in 4 files (outside lane 1's and lanes 5-7's claims). Full build equal, VERIFIED tree
  0b3fdc95c48bc5f507fc97fd5798a90148db46c7. linkdebt: different_identifier -5 (D2Game 2,562 -> 2,557), no module rises;
  auditguard vs 1e3ab50eb: no count rose. D2Common, D2Launch and D2Multi ran too: D2Common 0 (its pairs are in files
  lanes 1, 5, 7 claim), D2Launch's and D2Multi's renames landed in lane 11's Unknown_0042E5D0.cpp / Unknown_004456D0.cpp,
  which main has since renamed itself, so I dropped them. Reports: tools/bulkrename.py writes
  out/ordinary/BULKRENAME_<module>.txt (renamed, put back with the compiler's error or namecount's reading, left by reason).
- Sat Nov 28 15:11 PST 2026: **lane12/bulkrename-d2client-2** (1452c1521, on bulkrename-d2client, contains it; merges clean with main
  5ac5aafd0): bulkrename now renames a name declared only in .cpp files file by file, so one unit that fails keeps only
  its own old spelling. D2Client again: 10 names in 19 files (Unicode::strcat / strncpy for sub_00526700 / sub_00526790,
  SOUNDINST_PlaySound, AUTOMAP_UnregisterHandlerTable, TEXTURE_CelDraw, PATH_SetDirection, ...). Full build equal,
  VERIFIED tree 7b8ec58dd7d62897a20b0d7df90771c5e6caead9. linkdebt vs bulkrename-d2client: 14,048 -> 13,955
  (different_identifier 4,993 -> 4,900; D2Client -63, D2Win -11, D2Lang -8, D2Game -7, D2Launch -3, D2Common -1).
  auditguard vs its base 1e3ab50eb: no count rose. **What holds D2Client's other ~1,500 refs:** placeholder definitions
  831 (lane 11), files in lanes 2-5's scopes of the day (most sub_00526700 callers are D2Client Unknown_ files), header
  names with a claimed user (D2COMMON_10170_PathSetTargetPos 26, ...), and renames whose types differ in use (28 refs,
  listed with the compiler's error). The tool runs again once the day's scopes end.
- Sat Nov 28 14:33 PST 2026: **lane12/bulkrename-d2client** (7c444230e, on main 1e3ab50eb; independent of decls-12, merges clean with main 5ac5aafd0):
  **tools/bulkrename.py** (first item, the 12:25 entry) and its first two runs, D2Win (pilot) and D2Client: a module's
  different_identifier references take the definition's name, tree-wide where safe (every declaration of the old name
  at one address, none of the new name at another); the old name's declarations take the definition's own prototype or
  extern; a static member's callers write Class::name. Left and listed: placeholder definitions (lane 11),
  renamed_definition, members, names only in build/data_plan.json's externs, claimed files, and anything that changes a
  unit (with the compiler's error or namecount.py's reading). Full build equal, VERIFIED tree
  fb18849a095f5c747615b0390f1ec96fd871edb8. linkdebt vs main: 14,115 -> 14,048 (different_identifier 5,060 -> 4,993;
  D2Client -38, D2Win -20, D2Lang -5, D2Game -4; no module rises). auditguard: no count rose. Small, because in this
  version one unit that fails drops the pair everywhere; **-2 (renames file by file) is running** and should take most of
  the ~1,400 refs the dry run counts for D2Client.
## Claimed
- Sat Nov 28 17:36 PST 2026 status: rebasing for the next round as asked (#522's note): **lane12/round-522** = #522 + decls-13's commits + the bulkrename stack (d2client, -2, -d2game) + void-calls + bulkrename-3 (D2Win 32 refs, D2BNClient 2), one branch so it merges in one go; verifying now, Ready within the hour. Where main had changed a file under a commit, main's version is kept (Object.cpp, Drlg.cpp, d3dCore.cpp, glCore.cpp, PlrSave.cpp, editbox.cpp, D2WinTextBox.cpp).
- Sat Nov 28 16:26 PST 2026 status: **Coordinator: none of my Ready branches has gone into #517-#520 and none is listed as held** (bulkrename-d2client, -d2client-2, -d2game merge clean with main; decls-12 conflicted after #519, so it is being replaced by **lane12/decls-13**, main a5fb578ab merged in, verifying now). Is something wrong with how they're posted? Done meanwhile: the register-shim list for lane 2 (Notes for other lanes) and lanes/from-lane12-for-engine.md (the 27 void callees whose callers read eax). Next: the void-callee casts branch, then bulkrename again once the day's scopes end.
- Sat Nov 28 13:33 PST 2026 status, **bulkrename**: the tool works (D2Win pilot built, 2 pairs: most of D2Win's 300 refs are placeholder data names, gData_<VA> plan entries, which stay lane 11's). D2Client running now (80 pairs, about 1,480 refs nominal; dry runs: D2Game 45 pairs / 193 refs, D2Common 21 / 50, D2Launch 26 / 89, D2Multi 6 / 24). What holds the rest: (1) **claims**: a name declared in a header goes with every file that uses it, and one claimed file holds the pair; read from each lane's first Claimed section, lane 13's and lane 11's running-log sections name a great many files (lane 11 has all of Source/D2Client/UI/). **Lanes 11 and 13: could each of you keep one current "Claimed files:" line** (paths or globs, nothing else) so the tool can read it? (2) names only in build/data_plan.json's externs; (3) a rename whose types differ in use (an int read of a tagPOINT, a Unicode::strcpy called with unsigned short*): the compiler stops it and it's listed.
- Sat Nov 28 3:22 PST 2026: status. Ready: abi-1, abi-2. Waiting on two answers (Questions): the void ruling vs the cast audit, and
  whether the register-shim group goes to the Fable chat. Next without an answer: item 7's 157 declarations with
  no `// 0x` marker (lane 14's 18:20 list, if it is on the board) and the 60 renamed_definition statics.
- Sat Nov 28 0:52 PST 2026: queue item 7 started from lanes/from-lane14.md (thanks for the copy): the 151 calling-interface
  disagreements. First pass on lane12/abi-1 (from compile-1): for each of the 144 addresses, every declaration takes
  the definition's prototype where its unit stays equal (no-argument convention differences and the like); then the
  rest by hand in groups: void returns the callers read (the void ruling), __thiscall vs free functions, and the
  argument-byte disagreements (folded no-op bodies called with more arguments).
- Sat Nov 28 0:31 PST 2026: status. Ready: compile-1 (queue item 5). Item 7 waits on lane 14's list (see Questions: Iblis-Engine is
  not reachable from this session). From linkdebt alone I can see the convention disagreements among the
  type_disagreement items: the real ones are few and need each call read against the original, e.g.
  MISSMODE_FillDamageParams 0x5A89A0 (defined __stdcall (unit, unit, damage...), MissMode.cpp calls __fastcall
  (game, unit, ...)), D2GAME_SAVE_SerializeItem 0x5316D0 (stdcall vs fastcall with a game argument),
  sub_0055F4F0_Nop and D2Game_10034_Return (stdcall one-int vs fastcall three-argument: folded no-op bodies);
  the rest are no-argument functions (convention makes no difference) and handler addresses taken as data. I'll
  start on those four unless lane 14's list says otherwise.
- Fri Nov 27 22:32 PST 2026: status. Ready: types-5. On types-6 (from types-5): ui.cpp's gold panel typed as the dialog it is
  (DIALOG_AddTextLine's last disagreeing caller), and the next 120 targets (394 refs: the long tail now, about 3
  refs each) running one at a time. Not doing by hand, because each would add a pointer cast:
  D2COMMON_10475_PostStatToStatList (defined on D2StatListExStrc*, 35 units pass D2StatListStrc*) and SStrChr
  (returns const char*, callers keep char*): both need the stat-list and string ownership decided first.
- Fri Nov 27 20:37 PST 2026: status. Ready: types-4. Running: types-5, the next 120 type_disagreement targets (1,221 refs) one
  address at a time with each unit rebuilt (43 of 120 done); then the hand cases (PostStatToStatList's stat-list
  struct, SStrChr's const, DIALOG_AddTextLine's dialog type).
- Fri Nov 27 15:10 PST 2026: status. On top of api-d2client-2: D2Game (11 copies), and a second genheaders pass over the modules
  module-api-headers covered (D2Gfx 16, D2CMP 4, D2Sound 12, D2Net 2, D2MCPClient 49 copies so far), with new
  exports in <M>Api2.h and existing header lines left alone (--no-fix-headers: correcting them flipped
  declaration-count units such as inv_0048BC10.cpp). Running: D2Win, D2Launch, D2Multi, D2BNClient, Bnclient,
  D2Glide, D2DDraw; then one verified branch for the lot.
- Fri Nov 27 13:45 PST 2026: status. Ready: api-d2client-2 (declunits + D2Client). Next: genheaders for D2Game, then a second pass
  over D2Win/D2Gfx/D2CMP/D2Sound (module-api-headers was made before the tool). Files: Source/Include/D2GameApi.h
  (new) and the private copies of D2Game's functions in other modules.
- Fri Nov 27 8:40 PST 2026: status. D2Lang done on top of api-storm-2 (only 3 copies can go: D2LangApi.h already agrees with the
  definitions, and dropping the rest changes their units; it will ride with D2Common). D2Common through genheaders
  is running (905 symbols, 1,237 copies; round 1: 42 of 251 units still differ). Finding for the owners:
  D2COMMON_10475_PostStatToStatList (0x626E10) is defined taking D2StatListExStrc* while 21 D2Game units declare
  D2StatListStrc*; those keep their copies for now (a definition-side type question, not a void return).
- Fri Nov 27 7:20 PST 2026: status. Ready: module-api-headers-8, genheaders-3, api-fog-2, api-storm (a stack, in that order on #477).
  Next: D2Lang, then D2Common (new exports to a new narrowly included D2CommonApi3.h), on api-storm.
- Fri Nov 27 05:12 PST 2026: status. Held branches done (module-api-headers-7 Ready; the other three dropped, see
  below). genheaders: a third commit (includes placed where the copy stood, forward declarations for corrected
  header lines, --plan) is verifying on #476 as lane12/genheaders-2. Next: Storm, D2Lang, then D2Common through
  genheaders, each stacked on api-fog. Files claimed: Source/Include/StormApi*.h, D2LangApi*.h, D2CommonApi*.h and
  the private copies of Storm's, D2Lang's and D2Common's functions in other modules' units.
- Fri Nov 27 03:54 PST 2026: the other three held branches, checked on #474: **lane2/gfxdata-record-3 dropped**: its one
  commit is module-api-headers-6's first commit, carried there. **lane9/decls-renderers-2 dropped**: already on main
  (git cherry marks its commit equivalent; D2Glide.h has the 41 declarations). **lane5/decls-d2game-8 dropped**:
  12 of its 14 commits are already on main (each cherry-picks empty); the other two, Task.cpp taking in
  TASK_TASK_ProcessGame (0x5645E0) and Items.cpp taking in D2GAME_CreateItemUnit (0x559CE0), add two noinline
  (auditguard: noinline 109 -> 111) and a __forceinline, which the current rules forbid, so I don't carry them; they
  are function placement, not declarations, if lane 5's owner wants them ruled on.
  Next: genheaders module by module, Fog, Storm and D2Lang first, then D2Common (new exports to a narrowly included
  D2CommonApi3.h: appending to the widely included D2CommonApi.h changes units that count declarations), then the
  rest. These branches stack on lane12/module-api-headers-6 (its 130 units are the same ones), and say so.
  Files claimed: Source/Include/FogApi*.h, StormApi*.h, D2LangApi*.h, D2CommonApi*.h and the private copies of
  those modules' functions in other modules' units.

## Units that flip when their declarations change (queue item 4)
- Fri Nov 27 15:58 PST 2026: from every genheaders run so far: the unit, and the exports whose declaration change (the private copy
  dropped or retyped, or "via a header": the export header's line) changes the unit's code or stops it compiling.
  Counts include unnamed compile errors, so not every entry is a code change.
    D2Client/UNIT/Player.cpp (45): COLLISION_CheckMaskWithPattern, COLLISION_GetFreeCoordinates, COMPOSIT_GetWeaponClassId, D2Common_10958, DUNGEON_CheckLOSDraw, DUNGEON_GetLevelIdFromRoom, DUNGEON_GetPortalFlagFromLevelId, DUNGEON_IsRoomInTown, DUNGEON_UpdatePops, INVENTORY_AllocInventory, PATH_GetLastPointX, PATH_GetLastPointY, PATH_GetNextRoom, PATH_GetUnitCollisionPattern, PATH_SetDirection, PATH_SetDist, PATH_SetFootprintCollisionMask, SKILLS_AssignSkill, SKILLS_GetSkillsTxtRecordFromSkill, SKILLS_SetFlags, STATES_IsUnitShapeShifted, STATLIST_AllocStatListEx, STATLIST_GetOwner, STATLIST_SetUnitStat, STATLIST_UnitGetStatValue, UNITROOM_RemoveUnitFromRoom, UNITS_AllocPlayerData, UNITS_ChangeAnimMode, UNITS_FreePlayerData, UNITS_GetLeftSkill, UNITS_GetPlayerPortalFlags, UNITS_GetRightSkill, UNITS_GetRoom, UNITS_GetRunAndWalkSpeedForPlayer, UNITS_GetUnitSizeX, UNITS_GetUsedSkill, UNITS_IsCurrentRoomInvalid, UNITS_IsInMeleeRange, UNITS_IsInMovingModeEx, UNITS_IsObjectInInteractRange, UNITS_SetCurrentRoomInvalid, UNITS_SetPlayerPortalFlags, UNITS_SetUsedSkill, UNITS_StopSequence, UNITS_TestCollisionBetweenInteractingUnits
    D2Game/ITEMS/Items.cpp (30): DATATBLS_GetItemRatioTxtRecord, DATATBLS_GetItemRecordFromItemCode, DUNGEON_AllocDrlgDelete, ITEMMODS_AssignProperty, ITEMMODS_SetRandomElixirFileIndex, ITEMS_AssignPrefix, ITEMS_AssignRareSuffix, ITEMS_CheckIfSocketable, ITEMS_CheckIfStackable, ITEMS_CheckIfThrowable, ITEMS_CheckItemTypeIfThrowable, ITEMS_GetBaseCode, ITEMS_GetEarLevel, ITEMS_GetFileIndex, ITEMS_GetItemQuality, ITEMS_GetItemType, ITEMS_GetMaxSockets, ITEMS_GetMinStack, ITEMS_GetSpawnStack, ITEMS_GetVarInvGfxCount, ITEMS_SetInvPage, ITEMS_SetItemFormat, ITEMS_SetItemLevel, ITEMS_SetItemQuality, STATLIST_FreeStatList, STATLIST_GetMaxDurabilityFromUnit, UNITROOM_RemoveUnitFromRoom, UNITS_ChangeAnimMode, UNITS_FreeCollisionPath, UNITS_GetInventoryGoldLimit
    D2Game/PLAYER/PlrMsg.cpp (27): CHAT_SetLangIdInHoverMsg, DRLG_GetDistanceToXY, DUNGEON_GetTownLevelIdFromActNo, INVENTORY_AllocInventory, ITEMS_GetItemType, ITEMS_SetInvPage, ITEMS_SetItemCell, PATH_GetLastPointX, PATH_GetLastPointY, PATH_GetMoveTestCollisionMask, PATH_SetMoveTestCollisionMask, PATH_SetPathTarget, PATH_SetTargetPos, SKILLS_CheckRequiredAttributes, SKILLS_CheckRequiredSkills, SKILLS_GetSkillsTxtRecordFromSkill, SKILLS_GetUseState, SKILLS_SetParam4, STATLIST_GetListExpireFrame, STATLIST_GetMaxManaFromUnit, STATLIST_GetMaxStaminaFromUnit, UNITS_ChangeAnimMode, UNITS_GetCurrentLifePercentage, UNITS_GetInventoryRecordId, UNITS_GetLeftSkill, UNITS_GetRightSkill, UNITS_SetInteractData
    D2Game/SKILLS/SkillAss.cpp (26): D2Common_10235_PATH_UpdateRiderPath, DATATBLS_GetLevelsTxtRecord, DRLG_GetDistanceToXY, INVENTORY_GetEightWayDirection, INVENTORY_GetLeftHandWeapon, ITEMS_GetBaseCode, ITEMS_GetBodyLocation, MISSILE_SetCurrentFrame, MISSILE_SetTargetY, MISSILE_SetTotalFrames, MONSTERS_GetHirelingTypeId, MONSTERS_IsBoss, PATH_SetNumberOfPathPoints, SEED_GetSeeds, SEED_SetSeeds, SKILLS_GetToHitFactor, SKILLS_SetParam3, SKILLS_SetParam4, STATES_ToggleGfxStateFlag, STATES_UpdatePgsvFlags, STATLIST_FreeStatList, STATLIST_GetOwner, STATLIST_GetSkillId, STATLIST_GetStatListFromUnitAndFlag, STATLIST_MergeStatLists, UNITS_GetDirectionToCoords
    D2Game/OBJECTS/ObjMode.cpp (24): COLLISION_GetFreeCoordinates, DATATBLS_GetLevelDefRecord, DATATBLS_GetTreasureClassExRecordFromActAndDifficulty, DUNGEON_AllocDrlgDelete, DUNGEON_GetTownLevelIdFromActNo, DUNGEON_ToggleHasPortalFlag, ENVIRONMENT_GetPeriodOfDayFromAct, INVENTORY_GetLeftHandWeapon, INVENTORY_GetWieldType, ITEMS_GetItemType, ITEMS_SetItemCell, MONSTERS_IsBoss, MONSTERS_IsDead, SKILLS_GetSkillMode, SKILLS_GetSkillsTxtRecordFromSkill, SKILLS_GetWeaponMasteryBonus, STATLIST_FreeStatList, STATLIST_GetMaxManaFromUnit, STATLIST_GetMaxStaminaFromUnit, UNITS_ChangeAnimMode, UNITS_CheckObjectPortalFlag, UNITS_FreeCollisionPath, UNITS_GetUnitSizeX, UNITS_GetUnitSizeY
    D2Client/UNIT/CUnit.cpp (24): COLLISION_GetFreeCoordinates, D2COMMON_10209_PathCheckPathingFlag, D2COMMON_11013_ConvertMode, D2Common_10216, D2Common_10958, D2Common_11020, DATATBLS_GetNoPerFromLevelsTxt, DATATBLS_GetSuperUniquesTxtRecord, DUNGEON_FindRoomBySubtileCoordinates, DUNGEON_GameSubtileToClientCoords, ENVIRONMENT_GetPeriodOfDayFromAct, INVENTORY_AllocInventory, MONSTERS_GetHirelingTypeId, PATH_SetPathingFlag, SKILLS_GetSkillsTxtRecordFromSkill, SKILLS_SetFlags, UNITROOM_RemoveUnitFromRoom, UNITS_ChangeAnimMode, UNITS_GetAnimOrSeqMode, UNITS_GetClientCoordX, UNITS_GetClientCoordY, UNITS_GetLeftSkill, UNITS_GetRightSkill, UNITS_GetUnitSizeX
    D2Game/PLAYER/PlrModes.cpp (22): DUNGEON_AllocDrlgDelete, INVENTORY_GetCorpseCount, ITEMS_CheckIfStackable, ITEMS_CheckIfThrowable, ITEMS_GetBodyLocation, ITEMS_GetItemType, ITEMS_SetInvPage, LOG_11100, PATH_SetPathTarget, SKILLS_GetSkillsTxtRecordFromSkill, SKILLS_GetUseState, SKILLS_SetFlags, STATLIST_FreeStatList, STATLIST_GetMaxManaFromUnit, STATLIST_GetMaxStaminaFromUnit, UNITS_ChangeAnimMode, UNITS_FreeCollisionPath, UNITS_GetInventoryGoldLimit, UNITS_GetInventoryRecordId, UNITS_GetLeftSkill, UNITS_GetRightSkill, UNITS_SetUsedSkill
    D2Game/SKILLS/SkillSor.cpp (21): CLIENTS_GetUnitX, CLIENTS_GetUnitY, DATATBLS_GetLevelsTxtRecord, GAME_GetUnitTypeOrInvalid, INVENTORY_GetEightWayDirection, MISSILE_SetCurrentFrame, MISSILE_SetTotalFrames, MONSTERS_GetHirelingTypeId, SEED_RollLimitedRandomNumber, SKILLDESC_GetSkillParamByLevel, SKILLDESC_GetSkillParamTwo, SKILLS_GetElementalLength, SKILLS_GetParam1, SKILLS_GetSkillsTxtParam7, STATES_ToggleGfxStateFlag, STATLIST_FreeStatList, UNITS_GetDirectionToCoords, UNITS_SetOverlay, sub_0045C4B0_GetSkillsTxtRecord, sub_00463740_FindRoomAtPoint, sub_0046ACE0_GetMissilesTxtRecord
    D2Win/Src/D2WinMain.cpp (21): D2GFX_ClearScreen, D2GFX_DrawBoxAlpha, D2GFX_EndScene, D2GFX_GetBackBuffer, D2GFX_GetResolutionMode, D2GFX_HardwareAcceleratedRenderMode, D2GFX_IsFixedAspectRatio, D2GFX_StartDraw, SCROLLBAR_Destroy, WINDOW_CenterWindow, WINDOW_CheckCutScene, WINDOW_ClearCaches, WINDOW_Create, WINDOW_Destroy, WINDOW_EndCutScene, WINDOW_GetDimensions, WINDOW_GetResolutionSize, WINDOW_GetWindow, WINDOW_IsFullScreen, WINDOW_Resize, WINDOW_SetPaused
    D2Game/PLAYER/PlrTrade.cpp (18): ITEMMODS_AddCraftPropertyList, ITEMS_AssignRareSuffix, ITEMS_CheckIfStackable, ITEMS_CheckItemTypeIdByItemId, ITEMS_GetBaseCode, ITEMS_GetEarLevel, ITEMS_GetFileIndex, ITEMS_GetItemQuality, ITEMS_GetItemType, ITEMS_GetMaxSockets, ITEMS_GetSockets, ITEMS_SetInvPage, ITEMS_SetItemCell, ITEMS_SetItemQuality, STATLIST_GetFullStatsCountFromUnit, UNITS_ChangeAnimMode, UNITS_GetInventoryGoldLimit, sub_00408090
    D2Glide/Unknown_0050BD30.cpp (18): DDCORE_CreateSurface, DDCORE_ReleaseSurfaces, gaDDrawDebugFontGlyphOffsets, gbDDrawBinkDone, gdwDDrawDebugFontBkColor, gdwDDrawDebugFontTextColor, gnDDrawBinkFlags, gnDDrawBinkX, gnDDrawBinkY, gnGlideBinkFlags, gnGlideBinkY, gnGlideDebugX, gnGlideDebugY, gpDDrawBink, gpDDrawDebugFontGlyphs, gpDDrawPalette, gppGlideDebugBuffer, sub_00512710_DDrawDrawBox
    D2Game/SKILLS/SkillBar.cpp (17): COLLISION_CheckAnyCollisionWithPattern, COLLISION_GetFreeCoordinates, COLLISION_ResetMaskWithPattern, DRLG_GetDistanceToXY, PATH_GetUnitCollisionPattern, PATH_SetFootprintCollisionMask, PATH_SetMoveTestCollisionMask, SKILLS_GetParam1, SKILLS_SetFlags, SKILLS_SetParam3, SKILLS_SetParam4, STATES_ToggleGfxStateFlag, STATLIST_FreeStatList, STATLIST_SetListExpireFrame, UNITS_GetUnitSizeX, UNITS_SetOverlay, UNITS_SetUsedSkill
    D2Game/UNIT/SUnit.cpp (15): DUNGEON_FindRoomBySubtileCoordinates, DUNGEON_GetPresetUnitsFromRoom, DUNGEON_IncreaseAlliedCountOfRoom, DUNGEON_StreamRoomAtCoords, STATLIST_RemoveAllStatsFromOverlay, UNITS_AllocStaticPath, UNITS_AllocUnit, UNITS_ChangeAnimMode, UNITS_FreeStaticPath, UNITS_FreeUnit, UNITS_GetCurrentLifePercentage, UNITS_GetInventoryRecordId, UNITS_GetUnitSizeX, UNITS_InitializeSequence, UNITS_SetAnimData
    D2Multi/Src/ChatDlg.cpp (15): ARCHIVE_FreeCellFile, BUTTON_SetBaseFrame, CONTROL_MouseInsideRect, CONTROL_SetCellFile, D2Win_10005, D2Win_10015, D2Win_10016, D2Win_10045, D2Win_10050_TEXTBOX_SetLine, D2Win_10057, D2Win_10076, D2Win_10142_CompUnitDestroy, D2Win_10146, D2Win_10161, D2Win_StopMessageLoop
    D2Client/UI/inv_0048BC10.cpp (14): D2COMMON_10267_Return (via a header), D2Win_10129_DrawFramedText, DATATBLS_GetLevelThreshold (via a header), DUNGEON_GetFloorTilesFromRoom (via a header), ENVIRONMENT_GetPeriodOfDayFromAct, FOG_GetInstallPath (via a header), ITEMS_GetItemQuality, MONSTERS_GetActFromHirelingTxt (via a header), STATLIST_GetOwner, STATLIST_GetUnitBaseStat, STATLIST_MergeStatLists, STATLIST_UnitGetStatValue, UNITS_GetInventoryRecordId, sub_00420290_BreakHandlerChain
    D2Game/SKILLS/SkillDruid.cpp (13): COLLISION_CheckAnyCollisionWithPattern, COLLISION_CheckMask, D2COMMON_11013_ConvertMode, MISSILE_SetTargetY, PATH_GetFinalTargetX, PATH_GetFinalTargetY, PATH_GetUnitCollisionPattern, SKILLS_GetElementalLength, SKILLS_GetParam1, SKILLS_GetToHitFactor, STATES_ToggleGfxStateFlag, STATLIST_FreeStatList, STATLIST_SetListExpireFrame
    D2Client/UNIT/Item.cpp (12): D2COMMON_10160_PathUpdateDirection, DATAARRAYS_FreeEntry (via a header), DUNGEON_GameSubtileToClientCoords, DUNGEON_GetTileDataFromAct, ITEMMODS_AssignProperty, SBigDel (via a header), UNITROOM_RemoveUnitFromRoom, UNITS_ChangeAnimMode, UNITS_FreeCollisionPath, UNITS_GetInventoryRecordId, UNITS_GetLeftSkill, UNITS_GetRightSkill
    D2Game/PLAYER/PlrSave.cpp (11): INVENTORY_AllocInventory, INVENTORY_GetLeftHandWeapon, ITEMS_CheckIfFlagIsSet, ITEMS_GetBodyLocation, ITEMS_SetInvPage, STATLIST_GetMaxManaFromUnit, STATLIST_GetMaxStaminaFromUnit, UNITS_ChangeAnimMode, UNITS_GetInventoryGoldLimit, UNITS_SetSwitchLeftSkill, UNITS_SetSwitchRightSkill
    D2Client/SKILLS/SkillsMon.cpp (11): D2COMMON_10160_PathUpdateDirection, D2COMMON_10475_PostStatToStatList, D2Common_10216, INVENTORY_GetEightWayDirection, MISSILE_SetCurrentFrame, MISSILE_SetStreamMissile, MISSILE_SetStreamRange, MISSILE_SetTotalFrames, SKILLS_SetFlags, SKILLS_SetParam3, UNITS_GetWeaponClass
    D2Client/UI/ui.cpp (10): D2GFX_DrawBox, D2GFX_GetResolutionMode, D2LANG_GetStringByReferenceString, D2LANG_GetStringFromTblIndex, DUNGEON_GetLvlWarpTxtRecordFromRoomAndUnit (via a header), WINDOW_GetWindow, WINDOW_IsFullScreen, sub_00526320_ToUnicode, sub_005269D0_FormatText, sub_005272B0_FormatText
    D2Client/GAME/Game.cpp (10): D2GFX_DisableFixedAspectRatio, D2GFX_EnableVSync, D2GFX_GetResolutionMode, D2GFX_Release, D2GFX_SetAmbientColor, TEXTURE_CelDraw, WINDOW_Destroy, WINDOW_GetWindow, WINDOW_IsFullScreen, WINDOW_ShowAll
    D2Client/UI/text_0049C9C0.cpp (8): D2GFX_DrawBox, D2LANG_GetStringFromTblIndex, D2Win_10117_DrawText, D2Win_10121_GetTextWidth, DUNGEON_GetLevelIdFromRoom, FOG_IsExpansion, QUESTRECORD_GetQuestState, UNITS_GetRoom
    D2Launch/Src/CharSel.cpp (6): D2COMP_CreateCompositeUnit, D2Win_10156, D2Win_10161, FOG_Decode14BitsFromString, SMemAlloc, SMemFree
    D2BNClient/BnDownload.cpp (6): SMemCopy, SRegSaveData, SRegSaveString, SRegSaveValue, SStrCopy, SStrLen
    D2Multi/Src/ComCallback.cpp (6): D2Win_10078_IsNumber, SErrGetErrorStr, SMsgDispatchMessage, SRegSaveValue, SStrCopy, SStrPrintf
    D2Common/DATATBLS/DataTbls.cpp (6): D2LANG_GetStringByReferenceString, D2LANG_GetStringFromTblIndex, STRTABLE_FindString, UNICODE_ToAscii, gpAnimData, sub_00526320_ToUnicode
    D2Client/UI/UseItem.cpp (6): D2WINFONT_SplitText, D2Win_10117_DrawText, D2Win_10121_GetTextWidth, D2Win_10129_DrawFramedText, UNITS_ChangeAnimMode, WINDOW_GetWindow
    D2Gdi/Src/gdiCore.cpp (6): CelGetHeight, CelGetOffsetX, CelGetOffsetY, CelGetWidth, CmpDoLensEffect, WINDOW_GetWindow
    D2Client/UI/inv_0048DD90.cpp (5): D2Win_10117_DrawText, D2Win_10121_GetTextWidth, D2Win_10129_DrawFramedText, D2Win_10131_GetTextDimensions, FOG_IsExpansion
    D2Client/UI/automap.cpp (4): D2GFX_DrawLine, FOG_Encode14BitsToString, gadwLogOpenTick, gadwLogWriteTick
    D2Common/DATATBLS/ItemTbls_00634DC0.cpp (3): FOG_10216_AddRecordToLinkingTable, FOG_AllocLinker, sub_00408090
    D2Client/UI/SkillDesc_004F30A0.cpp (3): D2LANG_GetStringFromTblIndex, sub_00526320_ToUnicode, sub_005269D0_FormatText
    D2Client/Unknown_004E89A0.cpp (3): D2LANG_GetStringFromTblIndex, sub_00526320_ToUnicode, sub_005269D0_FormatText
    D2Client/Unknown_004EDCA0.cpp (3): D2LANG_GetStringFromTblIndex, sub_00526320_ToUnicode, sub_005269D0_FormatText
    D2Game/Unknown_0054DAC0.cpp (3): DATATBLS_GetLevelsTxtRecord, DATATBLS_GetSuperUniquesTxtRecordCount, DUNGEON_GetWarpCoordinatesFromRoom
    D2Game/MISSILES/MissMode.cpp (3): COLLISION_CheckMaskWithSize, PATH_SetNewDistance, STATLIST_SetState
    D2Client/GAME/Wall2.cpp (3): D2GFX_CheckLowQuality, D2GFX_CheckPerspective, D2GFX_GetResolutionMode
    D2Client/UI/Hireables.cpp (3): D2GFX_DrawBox, D2GFX_DrawLine, D2GFX_GetResolutionMode
    D2CMP/Unknown_006009C0.cpp (2): ARCHIVE_ReadFileToBuffer, sub_00408090
    D2Gfx/SRC/Window.cpp (2): ERRORMANAGER_RaiseErrorReport, FOG_IsExpansion
    D2Common/DATATBLS/ItemTbls.cpp (2): SStrCmpI (via a header), sub_0040EB10 (via a header)
    D2Hell/SRC/Archive.cpp (2): SFileCloseArchive, SStrChr (via a header)
    D2Game/GAME/Game.cpp (2): SMemZero, UNITS_GetInventoryGoldLimit
    D2Client/UNIT/MonUnique.cpp (2): D2LANG_GetStringFromTblIndex, sub_00526320_ToUnicode
    D2Client/DRAW/dLightMap.cpp (2): UNITS_GetPrecisionX, UNITS_GetPrecisionY
    Main/Unknown_004059D0.cpp (2): WINMAIN_InitInterface, sub_0042E590_SetOwner
    D2Client/ENGINE/Cursor.cpp (2): CelGetHeight, CelGetWidth
    D2Client/Unknown_004BBE10.cpp (2): CelGetHeight, CelGetWidth
    D2Win/Src/D2WinEditBox.cpp (2): D2GFX_DrawBox, WINDOW_GetWindow
    D2Client/Unknown_00477620.cpp (1): sub_0040ABE0
    D2Common/DATATBLS/MissileTbls.cpp (1): FOG_AllocLinker
    D2Common/DATATBLS/TokTbls.cpp (1): sub_00408090
    D2Direct3D/Src/d3dCore.cpp (1): LOGMANAGER_WriteLogLine
    D2Game/UNIT/SUnitMsg.cpp (1): BITMANIP_GetSize
    D2Multi/Unknown_0043C8A0.cpp (1): FOG_Encode14BitsToString
    Bnclient/Unknown_0052A240.cpp (1): SMemZero
    D2Common/DATATBLS/ItemTbls_00633730.cpp (1): STRTABLE_FindString
    D2Common/Unknown_0063F690.cpp (1): D2LANG_GetStringByReferenceString
    D2Common/Unknown_006634F0.cpp (1): D2LANG_GetStringFromTblIndex
    Fog/Src/ErrorManager.cpp (1): STRTABLE_GetSystemLanguage
    D2Client/ENGINE/Gfx.cpp (1): ITEMS_GetColor (via a header)
    D2Client/ENGINE/GfxUtil.cpp (1): ITEMS_GetColor (via a header)
    D2Client/ENGINE/Gfx_0046DB90.cpp (1): DATATBLS_GetMonModeTxtRecord (via a header)
    D2Client/ENGINE/Particle.cpp (1): WAYPOINTS_AllocWaypointData
    D2Game/MONSTER/MonsterAI.cpp (1): MONSTERS_GetActFromHirelingTxt
    D2Game/MONSTER/MonsterEval.cpp (1): DATATBLS_CalculateMonsterStatsByLevel
    D2Game/Quests/QUESTS.CPP (1): ITEMS_SetItemCell
    D2Game/PLAYER/Player.cpp (1): D2Common_10231
    D2Client/GAME/SCmd.cpp (1): STATLIST_SetUnitStat
    D2Game/UNIT/SUNITNPC.CPP (1): ITEMS_SetItemCell
    D2Common/DATATBLS/LvlTbls.cpp (1): ITEMS_RollLimitedRandomNumber
    Storm/SOURCE/SMEM.CPP (1): gpFreeBlockSweep
    D2Client/SKILLS/Skills.cpp (1): ITEMS_RollLimitedRandomNumber
    D2Client/Unknown_0046ACE0.cpp (1): ITEMS_RollLimitedRandomNumber
    D2Client/Unknown_004C9420.cpp (1): ITEMS_RollLimitedRandomNumber
    D2Common/DRLG/Preset.cpp (1): ITEMS_RollLimitedRandomNumber
    D2Common/ITEMS/ItemMods.cpp (1): ITEMS_RollLimitedRandomNumber
    D2Client/UI/npcmenu.cpp (1): ITEMS_RollLimitedRandomNumber
    D2Common/DATATBLS/AnimTbls.cpp (1): DATATBLS_GetAnimData
    D2Client/GAME/Record.cpp (1): WINDOW_GetWindow
    D2Client/UI/text_0049D5A0.cpp (1): WINDOW_GetWindow
    D2Client/UI/text_004A10E0.cpp (1): WINDOW_GetWindow
    D2Sound/Unknown_00513BC0.cpp (1): WINDOW_GetWindow
    D2Win/Src/D2WinPopup.cpp (1): D2GFX_DrawBox
    D2Win/Src/D2WinProgressBar.cpp (1): D2GFX_DrawBox

## Questions (owner's ruling: void definitions whose callers use a result)
- (answered 15:05 PT: lane 2's, listed in Notes for other lanes) Sat Nov 28 3:22 PST 2026: **lane 14's __thiscall and argument-byte groups are register shims, not wrong types.** Checked by hand:
  PLRMSG_CheckBeltItem/CursorItem/StoredItem/StoredOrEquippedItem are defined __fastcall (pGame, nUnused, pUnit,
  guid) and called through a fake class (`((D2GameItemChecks*)pGame)->PLRMSG_CheckBeltItem(pUnit, guid)`, __thiscall)
  so the call leaves edx alone, as the original's caller did; D3DFLOORCACHE_FloorCacheUnlink/Release and the
  D3DSUBTILECACHE pair are declared twice in one file as __fastcall overloads with one and two parameters, so one
  call site doesn't load edx. In each case the original caller didn't set a register the callee's declared
  signature reads or ignores; with one declaration the compiler loads it and the caller's bytes change. Those can't
  agree byte-for-byte without a forcing construct; they look like Fable items (the original's callers saw another
  header). The D2Launch Name/Realm/SetCurGateway/Unload (__stdcall vs __thiscall) and the D2Hell/Fog Destroy pairs
  look the same way. I'll leave this group unless you want them listed in the flip-unit section for the Fable chat.
- (answered 15:05 PT: go ahead under AUDIT_ALLOW, list in lanes/from-lane12-for-engine.md; doing it after bulkrename's runs) Sat Nov 28 2:49 PST 2026: **the void ruling's second step conflicts with the audit rule.** For the other 35 "return eax vs void"
  items (the D2Win *_Destroy family, whose last call CONTROL_RemoveFromList is void itself; the SBig* functions,
  whose last statements call static void helpers; INV_FormatArgs, the DRLGOUTDOORS grid setters, CmpDoLensEffect,
  the iterator callbacks, ...) the definitions are void and their bytes leave nothing meaningful in eax, so the
  ruling says: callers call through an int-returning function-pointer type, with a comment. Each such call is a
  C-style function-pointer cast, so "pointer casts" rises by one per call site (about 60). May I do that under
  AUDIT_ALLOW for pointer casts, or would you rather the callers' result use be written another way (a
  one-line inline wrapper per callee that returns 0 changes the callers' bytes, so that's out)?
- (resolved) width_only: the coordinator ruled at 19:35 PT to keep counting width disagreements as type_disagreement; no linkdebt.py change.
- Fri Nov 27 16:00 PST 2026: **parameter width, the same kind of question as the void ruling.** The most-referenced type_disagreement
  targets left are definitions taking a narrower parameter than their callers declare: STATLIST_SetUnitStat (197
  refs), STATLIST_UnitGetStatValue (185), STATLIST_GetUnitBaseStat (36), STATLIST_UnitGetItemStatOrSkillStatValue
  (28) take `unsigned short nLayer`, the D2Game/D2Client callers declare `int`; AITACTICS_SetAiParam (93) takes an
  `unsigned char`, callers `int`; ITEMS_CheckItemFlag (165) is `unsigned int` vs the callers' `int`. In the
  original each DLL had its own header, so both existed. Making the definition take `int` changes its own code
  (tried for the four STATLIST ones: each alone changes StatsEx.cpp), and giving the callers the narrow type
  changes theirs (the genheaders runs left those copies in place for that reason). **Ruling wanted:** keep these
  as they are, or write the definition with an `int` parameter narrowed inside (`unsigned short nLayer =
  (unsigned short)nLayerArg;`) if that keeps its bytes. I won't do either without a ruling.

## Notes for other lanes
- Sat Nov 28 15:24 PST 2026, **for lane 2 (the coordinator's 15:05 ruling: the register-shim group is yours; I write only in this file,
  so it is here rather than in lanes/lane2.md's Questions).** Calls written so the caller leaves a register alone,
  which a single declaration can't reproduce (with one declaration the compiler loads it and the caller's bytes change):
  - **PLRMSG_CheckBeltItem / CheckCursorItem / CheckStoredItem / CheckStoredOrEquippedItem** (D2Game PLAYER/PlrMsg.cpp):
    defined `__fastcall (pGame, nUnused, pUnit, guid)`, called through a fake `__thiscall` class
    (`((D2GameItemChecks*)pGame)->PLRMSG_Check...(pUnit, guid)`), so the call sets ecx and leaves edx as it was.
  - **D3DFLOORCACHE_FloorCacheUnlink / FloorCacheRelease, D3DSUBTILECACHE_SubtileCacheUnlink / SubtileCacheRelease**
    (D2Direct3D): each declared twice in its own file as `__fastcall` overloads with one and two parameters; the
    one-parameter call site doesn't load edx.
  - **D2Launch Name / Realm / SetCurGateway / Unload** (__stdcall in the callers, __thiscall at the definition) and the
    **D2Hell / Fog Destroy pairs** (`sub_005174E2_DestroyMember`, `sub_0051763C_Destroy`, Fog `Destroy`: __fastcall vs
    __thiscall): the same pattern (lane 14's 20:30 PT list in lanes/from-lane14.md).
  For the engine these are real: under VS 2022 the callee reads a register the caller never set.
- Sat Nov 28 8:17 PST 2026, **for the naming owners (lane 11; lanes 2-5 in today's scopes): one name, several functions.** These names are defined at more than one address, so an ordinary link can bind only one of them (a callback copied from one quest file to another kept the first quest's name, a Storm template member got one name in every module): `D2ChatStormListCStrc::D2ChatStormListCStrc` (SFILE.CPP 0x00418470, SERR.CPP 0x0041C6E0, SEVT.CPP 0x00426C60, Ignorelist.cpp 0x0060E800); `D2ListStrc::D2ListStrc` (Unknown_00517623.cpp 0x00517628, Unknown_005176D3.cpp 0x005176E4); `D2Warden47F930Strc::D2Warden47F930Strc` (Game.cpp 0x0044DF10, WardenClient.cpp 0x0047F930); `ACT1Q1_Callback10_PlayerLeavesGame` (a5q2.cpp 0x00587F20, a1q1.cpp 0x005901F0); `ACT3Q5_Callback10_PlayerLeavesGame` (a2q1.cpp 0x00598980, a2q2.cpp 0x00599A10, a2q4.cpp 0x0059AD40, a2q5.cpp 0x0059BF70, a3q1.cpp 0x005B7610, a3q4.cpp 0x005BA990, a3q5.cpp 0x005BB400); `ACT3Q7_StatusFilterCallback` (a2q0.cpp 0x00598770, Unknown_00596BB0.cpp 0x00596BB0, a2q7.cpp 0x0059E2B0, a2q8.cpp 0x0059E4A0, a3q0.cpp 0x005B6F90, a4q1.cpp 0x005B3740, a4q3.cpp 0x005B69E0, a3q7.cpp 0x005BD0B0); `ACT4Q3_Callback10_PlayerLeavesGame` (a5q1.cpp 0x005870D0, a4q1.cpp 0x005B3E30, a4q3.cpp 0x005B6050); `AITHINK_Fn001_100_Idle_Buffy` (AiThink4.cpp 0x005E7F50, AiThink.cpp 0x005B0CD0); `ARCHIVE_LoadCellFileWithFileSize` (ARCHIVE.CPP 0x00478950, D2WinArchive.cpp 0x004FAA40); `DRLGPRESET_GetLinkRawNext` (SFILE.CPP 0x00416800, Game.cpp 0x0044BDD0, Game.cpp 0x0052E100, Unknown_00650D70.cpp 0x00650E90, Preset.cpp 0x00666EB0); `GAME_GetGamesCount` (Game.cpp 0x0052DB30, D2Net.cpp 0x0052BFE0); `D2ChatStormListAStrc::IGNORELIST_GetStringListHead` (SFILE.CPP 0x004177C0, SEVT.CPP 0x00426A60, Game.cpp 0x0044ED00); `D2ChatStormListAStrc::IGNORELIST_ResetStringList` (LogManager.cpp 0x0040F860, SFILE.CPP 0x004179F0, SERR.CPP 0x0041C540, SEVT.CPP 0x00426AC0, Game.cpp 0x0044EE50); `ITEMMODE_CheckEquipRequirements` (Item.cpp 0x004C10E0, ItemMode.cpp 0x0055DB00); `MISSILES_ToWord` (strtable.cpp 0x00525010, Missiles.cpp 0x0059FFF0); `MISSMODE_CatapultChargedBall_LightningTrailingJavelin_SubmissileInitFunc` (Missile.cpp 0x004CCCC0, MissMode.cpp 0x005AC040); `MONSTERMODE_EventUpdateStatListExpirations` (PlrModes.cpp 0x00580800, MonsterMode.cpp 0x005A7EF0); `MONSTERMODE_GetHpPercent128` (PlrModes.cpp 0x005805D0, MonsterEval.cpp 0x005A5650); `MONSTERMODE_GetTargetTimerPtr` (Unknown_0041E9C0.cpp 0x00420E60, Unknown_0041F6A0.cpp 0x00420E70, MonsterMode.cpp 0x005A6250); `OBJMODE_DropItemWithCodeAndQuality` (Skills.cpp 0x0056DAB0, ObjMode.cpp 0x00585970); `PLAYER_CloseInteraction` (PlrSave.cpp 0x005350F0, Player.cpp 0x005351C0); `PLRMODE_ModeCheck_Death` (SCmd.cpp 0x0053B210, PlrModes.cpp 0x0057F070); `SKILLDESC_InitCappedChargedPath` (SkillDesc_004E1FF0.cpp 0x004E2ED0, SkillSor.cpp 0x005C9290); `SKILLDESC_ToggleStateOffCallback` (Item.cpp 0x004C21E0, SkillDesc_004E1FF0.cpp 0x004E3050, MissMode.cpp 0x005ADAF0, SkillAss.cpp 0x005D3310); `SKILLS_GetFirstSkillFromSkillList` (Inventory.cpp 0x0063D630, Skills.cpp 0x00643910); `SKILLS_Return0` (ComCallback.cpp 0x00446880, Game.cpp 0x0052E090, Skills.cpp 0x00646000); `SKILLS_SrvSt65_Throw_LeftHandThrow` (Skills.cpp 0x0056CAB0, SkillBar.cpp 0x005DA8B0); `WARDENCLIENT_SwapBytes` (SBig.cpp 0x004212C0, WardenClient.cpp 0x0047F8B0); `D2StormArray408Strc::sub_0051D690_Init` (ErrorManager.cpp 0x00407260, BNNews.cpp 0x0051D690, Ignorelist.cpp 0x0060F940); `sub_0060E280_AddLinkOffset` (Game.cpp 0x0044DED0, Ignorelist.cpp 0x0060E280); `sub_0060E360_AddLinkOffset` (Game.cpp 0x0044DEF0, Ignorelist.cpp 0x0060E360).
- For lane 11 (the D2Multi/D2Launch renames): in CharSel.cpp, MainMenus.cpp, ChatDlg.cpp and ComCallback.cpp these
  private declarations keep a type other than their definition's, because the unit's code changes with the
  definition's type (type_disagreement items; leave them as they are when renaming):
    CharSel.cpp: MAINMENUS_JoinGame (0x00434a00), MAINMENUS_DeleteCharFiles (0x0043c750), 
      CONTROL_SetFocusedEditBox (0x004f91c0), D2Win_10051 (0x004fc9b0), IMAGE_SetCoordinates (0x004fd0b0), 
      EDITBOX_SetText (0x004ff5a0), ANIMIMAGE_SetIsRunning (0x00500810)
    ChatDlg.cpp: CHATDLG_RequestCharLogon (0x00449e10), WINMAIN_SendMcpCreateGame (0x0044a400), 
      CONTROL_SetFocusedEditBox (0x004f91c0), D2Win_10052_TEXTBOX_GetNumLines (0x004fb910), D2Win_10196 (0x004fbb90), 
      D2Win_10188 (0x004fbde0), EDITBOX_SetText (0x004ff5a0), D2Win_10076 (0x004ffe10), BUTTON_SetIsPressed 
      (0x005009a0), STR_GroupUint64DigitsWithSuffix (0x005255c0), STRTABLE_LoadStringTables (0x005259c0), 
      gpLevelDiffCheck (0x00798c40)
    ComCallback.cpp: SStrChr (0x00413490), CHATDLG_IsPrintableChar (0x00443600), CONTROL_SetFocusedEditBox 
      (0x004f91c0), IMAGE_GetFrameCount (0x004fd1b0), D2Win_10078_IsNumber (0x004fe770), BUTTON_SetIsPressed 
      (0x005009a0), gData_0070CD84 (0x0070cd84), gData_0070CD94 (0x0070cd94), gpBnetJoinGameScrollBarsCelFile 
      (0x0077bc20), gpJoinGameBckgCelFile (0x0077bc50), gpGameButtonBlankCelFile (0x0077bc5c), 
      gpJoinGameClickBoxCelFile (0x0077bc60), gpGreyLevelBoxCelFile (0x0077bc64), gpRadioButtonCelFile (0x0077bc68), 
      gpNumberArrowsCelFileA (0x0077bcc0), gpNumberArrowsCelFileB (0x0077bcc4), gpNumberArrowsCelFileC (0x0077bcc8), 
      gpNumberArrowsCelFileD (0x0077bccc), gpNumberGreyArrowsCelFile (0x0077bcd0), gpCreateGameBckgCelFile 
      (0x0077bd0c), gpBnetWideButtonBlankCelFile (0x0077bd18), gpBnetCancelButtonBlankCelFileB (0x0077bd2c), 
      gpLadderChoiceExpCelFile (0x0077bd34), gpPlayerProfileBckgCelFileA (0x0077bd3c), gpPlayerProfileBckgCelFileB 
      (0x0077bd40)
    MainMenus.cpp: FOG_ComputeChecksum (0x00411130), GAME_GetPreferredRealm (0x00437d00), 
      CHATDLG_RequestCharCreate (0x00449df0), CHATDLG_RequestCharLogon (0x00449e10), CONTROL_SetFocusedEditBox 
      (0x004f91c0), CONTROL_Create (0x004f93c0), D2Win_10053 (0x004fba30), D2Win_10055 (0x004fbab0), D2Win_10051 
      (0x004fc9b0), IMAGE_SetFrame (0x004fd110), IMAGE_ForceNormalDrawMode (0x004fd170), IMAGE_GetFrameCount 
      (0x004fd1b0), D2Win_10082 (0x004fdd00), D2Win_10077_EDITBOX_GetText (0x004fdd90), D2Win_10106 (0x00500310), 
      D2Win_10104 (0x00500340), BUTTON_SetIsPressed (0x005009a0), BUTTON_SetText (0x005009d0)
