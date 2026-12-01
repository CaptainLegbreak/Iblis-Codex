# Lane 11

- **From the coordinator (05:10 PT Sun): handover.** Lanes 2, 3 and 9 have gone silent. You take lane 2's open branches (joins-531b, join-gfx, text-release-box, gfx-text-534, names-root-bde-wip). Details are in COORDINATOR.md, under "HANDOVER (05:10 PT Sun)". Fit it into your queue right after what you're building now.
- **From the coordinator (14:40 PT Sun): lanes 2-9 and 15 have stopped.** You take lanes 2, 6 and 7's names and file names; the list is in COORDINATOR.md under "HANDOVER (14:40 PT Sun)". Fit it in after what you're building now.
- **From the coordinator (23:15 PT Sun): new pile, Blizzard's names from D2R.** When lanes/names/d2r-blizzard.csv lands on coord, apply it in bulk; the rules are in COORDINATOR.md. Until then, carry on with your piles.
## 2026-11-28 restart

Lane 11's part of COORDINATOR "LANES 1 AND 11: NEW CHATS": (a) different_identifier in D2Client, one folder per branch, most-referenced first; (b) D2Client's placeholder function names; (c) different_identifier in D2Launch and D2Multi. The handover just below (13:58 PT) lists what the previous chat left open.

### Ready

- lane11/unknown-files-1 f6e020274 (on main #567 402b2ba80): nine Unknown_ objects take the file names D2MOO gives most of their functions, as pieces where the file is already here: D2Common DATATBLS/OverlayTbls_00664530, HoradricCube_00668510, HoradricCube_0066A1A0, ObjectsTbls (+ ObjectsTbls_00640F20), DRLG/Outdoors_00674040; D2Game SKILLS/SkillDruid_005D1080, Ai/AiThink_005EFB80, SKILLS/SkillItem_005FD850 (counts and neighbours in the commit). Units, plan entries and generated includes follow. **VERIFIED 4534cc9cc2f0f619b182bb3dbdc41c503595e5e3**; borrowed code 0, data 199 B. Link debt unchanged (4,738), rose: none. auditguard: no rise; namecount: no unit moves. Clean against every open branch that merges with main. Unknown_ files 155 -> 146.

- lane11/sub-names-1 d4c89ee83 (on main #567 402b2ba80): Safesock.cpp's placeholder definition sub_0040D8D0 takes the name Fog.h and ErrorManager.cpp already use, FOG_SOCKET_WSACleanup. **VERIFIED 4ca2aaf2ea957cfebba258c3b392e9110518da25**; borrowed code 0, data 199 B. Link debt 4,738 -> 4,730 (Fog placeholder 17 -> 9); rose: none. auditguard: no rise; namecount: no unit moves. Clean against inline-names-2 and every open lane 1/12/13 branch that does not already conflict with main.

- lane11/inline-names-2 7070f4963 (on main #567 402b2ba80; replaces inline-names-1, which conflicted with #567): about 50 file-local helpers named sub_<VA>_<Verb> or after another module's address take descriptive names, no headers but D2DDrawDecls.h/D2GdiDecls.h's DrawClippedLine. D2Game: the unit-type/unit-id getters become UNITS_GetUnitType / UNITS_GetUnitId (as in the files that had them), plus EVENT_InitializeTimer, TASK_IsEmptyGameExpired, PLAYERPETS_GetPetList, ...; then D2CMP, D2Common, D2DDraw, D2Gdi, D2Lang, D2Multi, D2Win, Fog, Storm. **VERIFIED 06af6f549ba449de5dfbfb099e5de7ad95fbf21c**; borrowed code 0, data 199 B. Link debt 4,738 -> 4,738 (#567 baseline; these names are file-local), rose: none. auditguard: no rise; namecount: no unit moves. Clean against proto-names-2 and open lane 1/12/13 branches. Kept out: FastCmp RgbToHsl and SBMP CopyPixels (change their unit); CACHE.CPP ReadEntry and ChatDlg.cpp's NextString (equal, but each adds a link-debt reference).

- lane11/proto-names-2 c3acb8362 (on main #566 4238a5111): three more declarations take their definitions' names and prototypes: CONTROL_SetEscapeButton (D2Launch.h, D2Multi.h; parameter keeps its old name), gbSelectActive (ChatDlg.cpp), HELL_CopyRect (Tilecmp.cpp). **VERIFIED f21fc4ace2d7239e177755c93de18dd3f771ec45**; borrowed code 0, data 199 B. Link debt (#566 baseline 4,790) -> 4,773 (different_identifier D2Multi 170->154, D2CMP 14->13); rose: none. auditguard: no rise; namecount: no unit moves. Clean against proto-names-1 and open lane 1/12/13 branches.

### Claimed

- 21:18 PT: **Taking pile 4, Unknown_ files with evidence** (backlog "Unknown_<VA>.cpp files"): branch lane11/unknown-files-1, outside D2Client and D2Direct3D. Evidence: the D2MOO file holding most of the object's functions, plus its neighbours in address order; a piece of a file already here becomes Name_<VA>.cpp. Nine D2Common/D2Game objects first; full build running.

- 18:59 PT: **Taking placeholder names, file-local inline helpers** (backlog "placeholder function names"): branch lane11/inline-names-2 (was -1), Source/D2Game .cpp files only (no headers); then the same in D2Common, Fog and the small modules. Next step: full build of inline-names-1.

- Mon Nov 30 11:10 PST 2026: **lane11/same-type-names-1** (declarations that spell a global differently from its definition with the same type: D2Direct3D.h, d3dCore.cpp, d3dFloorCache.cpp, d3dSprite.cpp, Unknown_006B7250.cpp, Unknown_006B7FD0.cpp, D2Client.h, D2Common.h, D2Game.h, Missile.cpp, Unknown_004F4590.cpp, CharSel.cpp, Unknown_00472210.cpp, View.cpp, Unknown_00513BC0.cpp, data_plan). Next step: full build, post Ready.

- Mon Nov 30 10:33 PST 2026: **lane11/ph-decl-1** (24 files, above). Next step: the data half of lane 14's lane-11 placeholder list (gbGatewayFlag, gbChatSetup, gpChannelEntries, gnGlobal_/gdwGlobal_ statics in MainMenus/ChatDlg/ComCallback, gaHelpScreenHandlers, gaMiniPanelHandlers).

- Mon Nov 30 09:42 PST 2026: **lane11/ph-decl-1** (lane 14's list for lane 11, placeholder: references that spell a placeholder sub_/gData_ name where the definition has a real one, 39 symbols / 55 refs, e.g. Gfx.cpp's sub_004F51D0_IsPerspective): the references take the definition's name, file by file, each unit built alone, outside lane 12's and lane 14's open files. Next step: fresh linkdebt on #562 (running), then the renames.

- Sun Nov 29 23:41 PST 2026: **lane11/blizzard-d2client-1** (the four d2r-blizzard.csv rows, as the 23:14 entry asks: View.cpp, Player.cpp, ui.cpp, SoundHdr.cpp, Game.cpp, Gfx.cpp, Msg.cpp, UnitMode.cpp, D2Client.h, D2ClientFuncs.h, D2ClientApi.h, D2ClientSound.h, build/*.json, names.csv). D2Client is lane 12's claim; this is identifiers only, 30 lines, for the coordinator to order against lane12/bulk-rename-d2client. Next step: full build, post Ready.

- Sun Nov 29 21:50 PST 2026: **lane11/us-d2client-1** (inv.cpp inv_0048BC10.cpp inv_0048DD90.cpp CUnit.cpp). Next step: what is left of D2Client unsourced_data is gszEmptyAssertText in files where the literal changes the unit, and bss; then D2Common unsourced_data (73).

- Sun Nov 29 21:27 PST 2026: **lane11/dup-d2client-1** (backlog: D2Client duplicate_data, 146): same-name copies of one global become extern declarations of the owner's definition, unit by unit, kept where the unit stays equal. Next step: D2Client renamed_definition (47).

- Sun Nov 29 21:10 PST 2026: **lane11/pd-cnames-1** (pile 1-2: lane 2's data-names-plan and -defs leftovers): plan records with C names behind an alias (gapszSkyPalette, Ignorelist.cpp's three type-name nodes, D2Common's and D2Win's), D2Hell's gCrc32Table / gCharacterClass on their own. Next step: pile 3, placeholder function names in bulk.

- Sun Nov 29 20:33 PST 2026: **lane11/pd-sourced-1** (piles 1-2: lane 2's data-names-small redone and its generalisation): the 120 sourced definitions `extern "C" T gData_<VA>... = ...;` + alternatename in Source take the name the alternatename gives (C names keep extern "C", C++ ones drop it), users' declarations get the definition's const; one entry at a time, kept where its units stay equal. Files: CACHE.CPP, D2WinList.cpp, CelCmp.cpp, SpriteCache.cpp first, then Fog, D2Sound, D2CMP, D2Hell, D2Win, D2Lang, D2Launch, D2DDraw (not d3dCore.cpp, lane 1's). Next step: data-names-plan, data-names-defs.

- Sun Nov 29 20:20 PST 2026: **lane11/assert-literals-2** (pile 2, lane 2's lost assert-literals): &gszEmptyAssertText becomes "" in MainMenus.cpp, CharSel_0042FFE0.cpp, D2Comp.cpp, CelCmp.cpp, Unknown_006008D0.cpp, LogManager.cpp, Window.cpp, Unknown_00518C00.cpp, CACHE.CPP, CUnit.cpp, Roster.cpp, Msg.cpp, MonsterTbls.cpp (ChatDlg.cpp after pd-d2multi lands), each kept only if its unit stays equal. Next step: data-names-small, -plan, -defs.

- Sun Nov 29 20:04 PST 2026: **lane11/pd-d2multi** (D2Multi/Src/ChatDlg.cpp, build/data_plan.json): 46 D2WinControlInitStrc records still generated as gData_<VA> byte structs become typed definitions under their declared names, as lane 2's data-names-chatdlg did for five. Full build running. Next step: pile 2 (lane 2's data-names-small, -plan, -defs, assert-literals).

- Sun Nov 29 19:28 PST 2026: **lane11/pd-const-rest** (pile 1: the same for D2Common's 9, D2Game's 4, D2BNClient's 2 and D2CMP's 1 const tables). Next step: then the bytes-form records (D2Multi 52, D2Client 16), typed from their declarations.

- Sun Nov 29 18:51 PST 2026: **lane11/pd-d2client** (pile 1, placeholder data, D2Client): the 36 const (.rdata) gData_<VA> plan entries take their declared names with C++ linkage, and their declarations (ui.cpp, SkillsBar.cpp, Gfx.cpp, Unknown_00472210.cpp, D2Client.h, inv.cpp, Unknown_00482C70.cpp, Monster.cpp, Object.cpp, Missile.cpp, Unknown_004F1430.cpp) get the const the definition has; plus chat.cpp's gszTokenSeparator. Next step: full build, revert the entries whose units flip, then the same per module (D2Multi, D2Common, Fog, D2Gfx, D2Sound...).

- Sun Nov 29 16:04 PST 2026: **lane11/names-launch-multi-data-1** (ChatDlg.cpp MainMenus.cpp CharSel.cpp). Next step: what is left of the placeholder category is data that needs its type first (lane 13) or a static that must stay; back to different_identifier with a fresh baseline.

- Sun Nov 29 15:06 PST 2026: **lane11/names-d2client-data-1** (D2Client.h D2ClientFuncs.h D2ClientApi.h Storm.h automap.cpp and 16 more using the two names). Next step: D2Client gData_<VA> definitions whose declarations already carry real names (gaButtons, gaQuestPos, gaAuxLevelEntries and the message-handler tables), lane11/names-d2client-data-2.

- Sun Nov 29 13:36 PST 2026: **lane11/names-d2client-placeholder-3** (Unknown_004B9200.cpp Unknown_0045B5F0.cpp D2ClientFuncs.h SCmd.cpp). Next step: more D2Client placeholders from the code.

- Sun Nov 29 12:40 PST 2026: **lane11/names-d2client-editbox-1** (UI/editbox.cpp). Next step: more D2Client placeholders from the code (Unknown_004B9200.cpp's packet handlers, Unknown_0045B5F0.cpp's debug drawing).

- Sun Nov 29 12:19 PST 2026: **lane11/names-d2client-listbox-1** (Unknown_004BC1B0.cpp D2ClientListBox.h text.cpp). Next step: EditBoxImplementation/EditBoxWrapper methods (UI/editbox.cpp) the same way, after reading what fields 0x04/0x18/0x20/0x24 and slots 12-15 are.

- Sun Nov 29 11:46 PST 2026: **lane11/names-d2client-placeholder-2** (D2ClientFuncs.h Game.cpp SCmd.cpp View.cpp SkillDesc.cpp SkillDesc_004E1FF0.cpp inv.cpp inv_0048BC10.cpp inv_0048DD90.cpp text.cpp ui.cpp CUnit.cpp Unknown_00472210.cpp Unknown_0047A980.cpp Unknown_0047CC90.cpp Unknown_0049BB40.cpp Unknown_004B8720.cpp Unknown_004DF4B0.cpp Unknown_004DF770.cpp D2ClientView.h functions.json units.json names.csv). Next step: the remaining D2Client placeholders need reading the code one by one; next batch from the root Unknown_ files.

- Sun Nov 29 10:49 PST 2026: **lane11/diffid-d2client-6** (View.cpp Skills.cpp SkillDesc.cpp inv.cpp text.cpp Unknown_00472210.cpp Unknown_00482C70.cpp Unknown_004A43E0.cpp Unknown_004A6460.cpp). Next step: more D2Client placeholder names from the code (queue item (b)), Unknown_ root files first.

- Sun Nov 29 10:26 PST 2026: **lane11/names-d2client-root-bde** (37 files, D2Client root Unknown_ files and pieces). Next step: D2Client different_identifier for the renamed functions' other spellings, after placeholder-1 and root-bde land.

- Sun Nov 29 09:54 PST 2026: **lane11/names-d2client-root-bde** (lane 2's names-root-bde-wip rerun on #546: 53 of its 140 names still apply; D2Client root Unknown_ files, names.csv, build/data_plan.json, build/units.json). Next step: post Ready.

- Sun Nov 29 09:19 PST 2026: **lane11/names-d2client-placeholder-1** (D2ClientFuncs.h Gfx.cpp Game.cpp View.cpp Wall2.cpp Skills.cpp SkillsEMon.cpp SkillsMon.cpp SoundHdr.cpp Hireables.cpp QuestLog.cpp SkillDesc.cpp SkillDesc_004E1FF0.cpp inv.cpp npcmenu.cpp text_004A10E0.cpp ui.cpp UnitMode.cpp UnitSnd.cpp Unknown_0045FB80.cpp Unknown_00460420.cpp Unknown_0046ACE0.cpp Unknown_00472210.cpp Unknown_0047CC90.cpp Unknown_00482C70.cpp Unknown_004A6260.cpp Unknown_004AA9C0.cpp Unknown_004BBE10.cpp Unknown_004C9D50.cpp Unknown_004DCAA0.cpp Unknown_004DEDB0.cpp Unknown_004DF1C0.cpp Unknown_004DF4B0.cpp Unknown_004DF770.cpp Unknown_004E12D0.cpp Unknown_004F1430.cpp WardenClient.cpp data_plan.json names.csv). Next step: after it lands, the 28 different_identifier refs it exposes (other spellings of the new names), then more D2Client placeholders from the code.

- Sun Nov 29 08:19 PST 2026: **lane11/diffid-d2client-5a / -5b** (files above). Next step: queue item (b), D2Client placeholder function names (Blizzard's, then D2MOO, then Blizzard-style), names other lanes have open left out.

- Sun Nov 29 07:39 PST 2026: **lane11/diffid-d2client-5a** (UI: inv.cpp panel.cpp Hireables.cpp chat.cpp Party.cpp CmdTbl.cpp SkillDesc.cpp SkillDesc_004E1FF0.cpp UseItem.cpp dialog.cpp npcmenu.cpp text.cpp text_0049C9C0.cpp ui.cpp) and **-5b** (WINMAIN.CPP Gfx.cpp Game.cpp SCmd.cpp Select.cpp SkillsBar.cpp SoundHdr.cpp SoundInst.cpp Item.cpp Missile.cpp Monster.cpp Player.cpp PlrSkills.cpp UnitMode.cpp UnitSnd.cpp Unknown_00472210.cpp Unknown_00482C70.cpp Unknown_004A43E0.cpp Unknown_004A6460.cpp Unknown_004DF6C0.cpp), building on #542. Next step: post both Ready.

- Sun Nov 29 07:10 PST 2026: **lane11/diffid-d2game-common-5** (the sixteen files above). Next step: D2Client different_identifier again with the per-name filter (files other lanes have open, names they do not touch), on the newest main.

- Sun Nov 29 06:45 PST 2026: **lane11/diffid-d2multi-4** (ChatDlg.cpp ComCallback.cpp). Next step: D2Game different_identifier outside lane 5 folders and the rest of D2Common, per-name filter, on the newest main.

- Sun Nov 29 06:08 PST 2026: **lane11/diffid-d2launch-4** (MainMenus.cpp CharSel_0042E600.cpp Unknown_004370B0.cpp). Next step: D2Multi different_identifier the same way (lane11/diffid-d2multi-4).

- Sun Nov 29 05:34 PST 2026: **lane11/diffid-d2common-2** (same files as -1). Next step: recheck D2Launch/D2Multi; else D2Game/D2Common placeholder data names.

- Sun Nov 29 05:07 PST 2026: **lane11/diffid-small-4** (gdiCore.cpp gdiSmack.cpp Unknown_006C8A60.cpp Unknown_00518C00.cpp CelCmp.cpp Unknown_00401DF0.cpp glCore.cpp). Next step: rerun diffid-d2common-1 on #537 (it conflicts now).

- Sun Nov 29 04:27 PST 2026: **lane11/diffid-d2direct3d-4** (d3dCore.cpp d3dFloorCache.cpp Unknown_006B7250.cpp Unknown_006BBBF0.cpp). Next step: D2Win, D2Gdi, D2BNClient, Storm different_identifier, one module per branch.

- Sun Nov 29 04:00 PST 2026: **lane11/diffid-d2common-1** (ItemTbls.cpp MonsterTbls.cpp DrlgAnim.cpp RoomTile.cpp Inventory.cpp Items.cpp Units.cpp Unknown_006647C0.cpp). Next step: backlog item 1 leftovers (unsourced_data) module by module on #535.

- Sun Nov 29 03:45 PST 2026: **lane11/diffid-d2game-1** (AiThink.cpp AiThink4.cpp Game.cpp MissMode.cpp Objects.cpp Unknown_00570420.cpp Unknown_005EFB80.cpp). Next step: D2Common different_identifier (lane11/diffid-d2common-1), names other lanes have open left out.

- Sun Nov 29 03:20 PST 2026: **lane11/diffid-d2client-game-3** (dLightMap.cpp SkillsAma.cpp SkillsEMon.cpp SkillsMon.cpp WardenClient.cpp). Next step: D2Launch and D2Multi different_identifier on #534, claimed files out (lane11/diffid-launch-multi-1).

- Sun Nov 29 02:54 PST 2026: **lane11/diffid-d2client-game-2**: dLightMap.cpp SkillsAma.cpp SkillsEMon.cpp SkillsMon.cpp WardenClient.cpp. Next step: D2Launch and D2Multi different_identifier again on the newest main.

- Sun Nov 29 02:01 PST 2026: **lane11/diffid-d2client-root-2**: Object.cpp Unknown_0045FB80.cpp Unknown_0046ACE0.cpp Unknown_0047CC90.cpp Unknown_0049BB40.cpp Unknown_004A43E0.cpp Unknown_004A6260.cpp Unknown_004A6460.cpp Unknown_004AA9C0.cpp Unknown_004B5810.cpp Unknown_004BC1B0.cpp Unknown_004BC1B0_004BE770.cpp Unknown_004F4590.cpp. Next step: D2Client GAME, SKILLS and ENGINE on the newest main.

- Sun Nov 29 01:20 PST 2026: **Taking D2Client different_identifier** (lanes/backlog.md). lane11/diffid-d2client-ui-2: QuestLog.cpp automap.cpp editbox.cpp inv_0048BC10.cpp. Next step: the root folder (346 refs), then UNIT (225), each on the newest main, claimed files out.

- Sun Nov 29 00:33 PST 2026: **lane11/dup-data-1**: AsyncData.cpp, Unknown_0050BD30.cpp, Unknown_0044A170.cpp.

- Sat Nov 28 22:28 PST 2026: **lane11/diffid-small-3**: BnDownload.cpp D2DDraw.h ddCore.cpp ddDebugFont.cpp ddSmack.cpp Unknown_00511DF0.cpp Unknown_005125E0.cpp gdiSmack.cpp Unknown_006C8A60.cpp D2Lang.h strtable.cpp Unknown_00526490.cpp.

- Sat Nov 28 19:08 PST 2026: **lane11/diffid-small-2**: SpriteCache.cpp D2Glide.h glCore.cpp glSprite.cpp Unknown_00513A20.cpp Unknown_00513BC0.cpp ErrorManager.cpp Exceptions.cpp.

- Sat Nov 28 18:18 PST 2026: **lane11/unsourced-bss-2**: Select.cpp Hireables.cpp ui.cpp Unknown_0044BA20.cpp Unknown_00472210.cpp Unknown_0047CC90.cpp Unknown_0049BB40.cpp.

- Sat Nov 28 18:00 PST 2026: **lane11/diffid-small**: BnSend.cpp D2DDraw.h ddCore.cpp ddDebugFont.cpp ddSmack.cpp Unknown_00511DF0.cpp Unknown_005125E0.cpp gdiSmack.cpp Unknown_006C8A60.cpp D2Lang.h strtable.cpp Unknown_00526490.cpp SCMD.CPP SERR.CPP.

- Sat Nov 28 17:46 PST 2026: **lane11/diffid-d2direct3d**: d3dCore.cpp, d3dSprite.cpp, Unknown_006B7250.cpp, Unknown_006B7530.cpp.

- Sat Nov 28 17:36 PST 2026: **lane11/diffid-d2win**: D2Win.h D2Comp.cpp D2WinArchive.cpp D2WinEditBox.cpp D2WinPalette.cpp D2WinPopup.cpp D2WinProgressBar.cpp D2WinTextBox.cpp.

- Sat Nov 28 17:02 PST 2026: **lane11/diffid-d2game-2**: Source/D2Game root files and the GAME, Ai, MISSILES and OBJECTS folders (the 16:25 split), files edited listed with the branch.

- Sat Nov 28 16:47 PST 2026: **lane11/diffid-d2common**: D2Common.h D2CommonInternal.h DataTbls.cpp FieldTbls.cpp RoomTile.cpp Inventory.cpp PathMisc.cpp StatsEx.cpp Unknown_00668510.cpp.

- Sat Nov 28 16:15 PST 2026: **lane11/diffid-d2game**: AiThink4.cpp Missiles.cpp MonsterMode.cpp MonsterMsg.cpp PlrModes.cpp a2q2.cpp SkilPal.cpp SkillItem.cpp SkillNec.cpp SUNITNPC.CPP SUnit.cpp Unknown_005FD470.cpp Unknown_005FD850.cpp.

- Sat Nov 28 15:29 PST 2026: **lane11/unsourced-bss-1**: BnDownload.cpp SpriteCache.cpp Record.cpp Select.cpp CmdTbl.cpp Hireables.cpp chat.cpp panel.cpp showitems.cpp spellsel.cpp text_0049C9C0.cpp text_0049D5A0.cpp Unknown_0045AE90.cpp Unknown_0046ACE0.cpp Unknown_00477620.cpp Unknown_0047CC90.cpp Unknown_0049BB40.cpp Unknown_004AA9C0.cpp Unknown_004B8720.cpp d3dCore.cpp d3dFloorCache.cpp Unknown_006B7530.cpp glCore.cpp D2WinFont.cpp Main.cpp.

- Sat Nov 28 14:44 PST 2026: **lane11/unsourced-literals-4**: FastCmp.cpp GfxHash.cpp LRUCache.cpp Unknown_006008D0.cpp Msg.cpp Roster.cpp inv_00491D20.cpp text_004A10E0.cpp DataTbls.cpp MonsterAI.cpp MonsterRegion.cpp SUNITNPC.CPP Unknown_0043C8A0.cpp D2QSSocket.cpp Exceptions.cpp QServer.cpp QServer98.cpp QServerNT.cpp SCMD.CPP SERR.CPP SLOG.CPP SMSG.CPP.

- Sat Nov 28 14:24 PST 2026: **lapsed claims taken (NO LANE IS EVER IDLE)**: Unknown_004DF4B0.cpp and SkillsEMon.cpp (D2Client) are mine for lane 2's plan rows. No lane branch committed in the last three hours touches either file, and the claims on them are older than two hours. Still live, so left alone:
    - D2ClientFuncs.h and SoundHdr.cpp: lane2/fable-joins-2/-3.
    - D2Client.h: lane 4's join-cunit-*, run-islands and others, lane2/fable-joins.
    - View.cpp: lane 4 and lane12/decls-12, types-10.
    - Wall2.cpp and inv.cpp: lane12/decls-12, types-10.

- Sat Nov 28 12:17 PST 2026: **lane11/diffid-d2multi**: Unknown_0043C8A0.cpp, Unknown_00444020.cpp, Unknown_004450D0.cpp, Unknown_004456D0.cpp.

- Sat Nov 28 12:05 PST 2026: **lane11/diffid-d2launch**: Unknown_0042E5D0.cpp, Unknown_004370B0.cpp, Unknown_0043B7A0.cpp.

- Sat Nov 28 11:38 PST 2026: **lane11/diffid-d2client-game**: Cursor.cpp, Gfx_0046DB90.cpp, Game_0044B7B0.cpp, RosterPets.cpp; **lane11/diffid-d2client-unit**: Player.cpp, PlrSkills.cpp.

- Sat Nov 28 11:06 PST 2026: **lane11/diffid-d2client-root**: Unknown_00460420.cpp Unknown_00463720.cpp Unknown_0047CC90.cpp Unknown_0049AF60.cpp Unknown_004A6460.cpp Unknown_004AA9C0.cpp Unknown_004B8720.cpp Unknown_004C9D50.cpp Unknown_004DF1C0.cpp Unknown_004DF770.cpp Unknown_004F1430.cpp Unknown_004F3FB0.cpp Unknown_004F4170.cpp Unknown_004F42E0.cpp Unknown_004F4450.cpp.

- Sat Nov 28 10:34 PST 2026: **lane11/diffid-d2client-ui**: 11 unclaimed files of Source/D2Client/UI/: CmdTbl.cpp, Hireables.cpp, Party.cpp, automap.cpp, dialog.cpp, inv_0048BC10.cpp, inv_0048DD90.cpp, inv_00491D20.cpp, text_0049C9C0.cpp, text_004A10E0.cpp, ui.cpp. Their own declarations and uses only; no header.

### Questions

- Sun Nov 29 21:27 PST 2026: **Question (pile 3):** where are names.json and Blizzard's lists in docs/names/? Neither is in main (#557), on coord, or in this workspace. If they are on your machine, could you push them (or say where)? Parked; doing backlog meanwhile.

### Status

- 21:53 PT: main still #567. Ready and clean on it: proto-names-2, inline-names-2, sub-names-1, unknown-files-1. Outside D2Client the four piles are at their evidence limit (see the 21:xx and 22:xx lines); **coordinator: may lane 11 take D2Client's placeholder names and Unknown_ files (197 placeholders, 66 Unknown_ files), or is that still lane 12's?** Until then, watching for main to move and rerunning anything that stops merging.

- 21:30 PT: unknown-files-1 Ready (VERIFIED 4534cc9c). Of the other non-D2Client Unknown_ files, D2MOO places too few of the functions, or splits them across files, to name them on its evidence (e.g. Unknown_0064FAD0: Step.cpp 4, PathMisc.cpp 3 of 18; Unknown_00570420: PlayerStats.cpp 3 of 6); the Fog/Storm/D2Hell/D2Sound ones have no D2MOO counterparts by name. Next: the same check with D2MOO's D2Client file names once lane 12's D2Client claim allows it; meanwhile the rest of D2Common/D2Game by function body where D2MOO's names differ.

- 20:51 PT: sub-names-1 Ready (VERIFIED 4ca2aaf2). **Pile 3 (placeholder function names) is as far as evidence goes outside D2Client:** of the sub_<VA> definitions whose address has a named declaration, 15 are the emitted second copy of a body the file keeps under the real name (grid.cpp, Codec.cpp, SubTile.cpp, OutPlace.cpp, Party.cpp, Inventory.cpp, Task.cpp, ...: lane 13's emit-helper kind, they build unequal when merged); the rest are unreferenced Nop/Return0 exports with no caller to name them by, and Storm list-template methods. D2Client's 197 placeholders sit under lane 12's D2Client claim. The placeholder data left (gszOutPlaceFile, gapszSkyPalette, gaFontNames, gCharacterClass, ...) is the residue already reported: pointer-holding or const records that build unequal or raise borrowed data. Next: pile 4, Unknown_ files with evidence (all functions sharing one file's prefix).

- 20:02 PT: **To the coordinator, on #567's notes:** proto-names-2's Ready line carries **VERIFIED f21fc4ace2d7239e177755c93de18dd3f771ec45** (posted 19:0x; it may have come after your read). same-type-names-1 is superseded: same-type-names-3 is its rebuild and went in with #566, so drop -1. Ready section cleaned: 33 older lane-11 lines whose commits are on main removed; open now: proto-names-2, inline-names-2.

- 20:01 PT: inline-names-2 Ready (VERIFIED 06af6f54). Main #567 measured: VERIFIED 29b86fc1, link debt 4,738. Next: the remaining sub_<VA> placeholders outside D2Client by reading each body.

- 19:29 PT: #567 took proto-names-1 (Ready cleared); proto-names-2 still Ready, clean on #567. inline-names-1 conflicted with #567 (SkillSor.cpp) before posting: rebuilt on #567 as lane11/inline-names-2 (D2Game's local inline helpers, plus the other modules' sub_<VA>_<Verb> helpers in a second commit), full build running.

- 18:50 PT: #566 took same-type-names-3 and -4 (Ready cleared). proto-names-1 still Ready, clean on #566; proto-names-2 Ready (VERIFIED f21fc4ac). Main #566 measured: VERIFIED d7a5553d, link debt 4,790. Of 87 differing-type pairs outside D2Client/D2Direct3D, 84 stay: most are a second, differently typed view of a global inside its own defining file (gapCellFiles_* in MainMenus.cpp, gpMessQueueHead, gFaultHandlerList, gpWaitText), which builds unequal when merged; CHATDLG_SubmitCreateGame builds equal but moves namecount (a parameter where the old declaration had none). The rest change a unit. Pairs in D2Client and D2Direct3D left to lanes 12 and 1.

- 17:01 PT: proto-names-1 Ready (VERIFIED 125182b0). Main #565 measured: VERIFIED 06f496de, link debt 4,828. Next: the same prototype pass on the differing-type pairs with more than two characters of difference, outside D2Client/D2Direct3D.

- 16:14 PT: same-type-names-2 is on main (#565). same-type-names-3 and -4 still Ready and clean on #565 (cf6e98984). Working: different_identifier pairs whose types differ only by const or signedness.

- 15:28 PT: same-type-names-4 Ready (VERIFIED acff2d00). Of the 21 same-type different_identifier pairs left after -2/-3, the rest stay: four are folded bodies under another function's name (ITEMS_DropGoldPileExt, ACT2Q2/ACT3Q5, D2COMMON_10254_Return0, SEED_/UNITS_ helpers), d3dCore's three are lane 1's, and ToDecibels, IsValid, gnWideWidth, gtSymbolLockB, gszInventorySource change a unit. Next: the different_identifier pairs whose types differ only by const/signedness, read one by one.

- 15:08 PT: same-type-names-1 rebuilt on #564 as same-type-names-3 and Ready (VERIFIED cf65b76c). Main #564 baseline: VERIFIED 6b2fbb26, link debt 4,959. Next: the remaining different_identifier declarations with matching types in D2Client (1,214).

- 14:27 PT: same-type-names-2 Ready (VERIFIED 915fa66d). Left out sub_005165F0_ToDecibels (changes its unit) and sub_00674200_IsValid (clashes with Outdoors.cpp's static inline through D2Common.h). Next: COORDINATOR.md for new lane-11 items, then the rest of the same-type declarations.

- 12:28 PT: ph-decl-1 and ph-data-1 are on main (#563); same-type-names-1 still Ready and clean on #563. No new lane-11 items or d2r-blizzard rows. Idle on names/data until one comes (lane 1 has taken D2Direct3D's debt).

- 11:42 PT: tried typing the byte-blob plan records whose users declare C char arrays (gszOutPlaceFile, gszPalDat, gszLngFileName, Ignorelist.cpp's three type-name nodes): only gszOutPlaceFile is a plain string (the others hold pointers: they are records, not strings), and as `extern "C" const char gszOutPlaceFile[24]` OutPlace.cpp goes NOT_ALL_EQUAL, so nothing kept. What is left of names/data in the backlog for lane 11 is that kind: records to type with their pointer fields (data work, lane 13/14), statics to make external (lane 12), and spellings whose rename changes a unit. Ready: ph-decl-1, ph-data-1, same-type-names-1. Waiting for more lanes/names/d2r-blizzard.csv rows or the names.json question.

- 11:30 PT: same-type-names-1 Ready (-28 refs). Ready: ph-decl-1, ph-data-1, same-type-names-1 (all three merge cleanly with each other; my first check of ph-data-1 read a missing ref as a conflict).

- 10:53 PT: ph-data-1 Ready. Ready: ph-decl-1, ph-data-1. Lane 14's lane-11 list: functions done where they keep units equal; the data left needs a static made external or a type settled. Next from the backlog in names/data.

- 10:33 PT: ph-decl-1 Ready (-30 refs). Next: the data half of lane 14's list.

- 09:42 PT: back after the pause: every lane-11 Ready branch is on main (#562); dropped 18 merged Ready lines. Taking lane 14's placeholder list for lane 11 (from-lane14.md).

- 00:19 PT: blizzard-d2client-1 Ready (the four d2r-blizzard.csv rows; clean against lane 12's bulk-rename-d2client). Ready: pd-d2client, pd-d2game, pd-d2multi, assert-literals-2, pd-sourced-1, dup-d2client-1, us-d2client-1, us-strings-2, data-defs-2, bnnews-name-1, blizzard-d2client-1. More D2R names go the same way as they come.

- 23:28 PT: the user asked me (23:16) to run iblis-resurrected's tools/codex_names.py and post lanes/names/d2r-blizzard.csv; this workspace has no D2R image (only 1.14d Game.exe), so it can't run here: asked the user for the image or the CSV. When the CSV lands I apply it in bulk per the 23:14 entry (one module per branch, tier blizzard, old name as alias), outside lane 12's D2Client unless it says otherwise. Ready: pd-d2client, pd-d2game, pd-d2multi, assert-literals-2, pd-sourced-1, dup-d2client-1, us-d2client-1, us-strings-2, data-defs-2, bnnews-name-1.

- 23:06 PT: checked the coordinator's open pieces for lane 11: lane6/files-strays is on main; lane2/data-names-chatdlg and data-gfx-settings are on main (#556); lane 7's and lane 9's names/params branches: every names.csv rename they carry is on main or superseded (0 left), and of the sub_<VA> spellings they replace in the sources only 7 remain on main (sub_0040B480 -> FOG_FreePool in 84 lines, PARTY_AddPlayerToParty, ACT4Q2_IsChaosSanctumCleared, INVENTORY_PlaceItemInBodyLoc, MISSILE_GetSkill, ITEMS_Duplicate, strcpy), which are declarations of named functions (different_identifier), lane 12's bulk-rename-d2game / lane 1's reverts territory: left to them. Ready: pd-d2client, pd-d2game, pd-d2multi, assert-literals-2, pd-sourced-1, dup-d2client-1, us-d2client-1, us-strings-2, data-defs-2, bnnews-name-1. Still open: the names.json / docs/names question (pile 3).

- 22:56 PT: bnnews-name-1 Ready. What is left of placeholder outside D2Client is mostly plan records in bytes form with no declared name match (OutPlace.cpp's gszOutPlaceFile and DRLG link tables, LvlTbls.cpp's automap name tables, Unknown_0064FAD0.cpp's gtPathZeroVelocity: typing them is data work), Fault.cpp's list-helper method spellings (type unification), and lane 1's d3dCore.cpp. Ready: pd-d2client, pd-d2game, pd-d2multi, assert-literals-2, pd-sourced-1, dup-d2client-1, us-d2client-1, us-strings-2, data-defs-2, bnnews-name-1.

- 22:45 PT: data-defs-2 Ready. Lane 12 has D2Client (bulk-rename-d2client, 20:40), so I stay out of D2Client from here; my earlier D2Client branches (pd-d2client, dup-d2client-1, us-d2client-1) predate that or touch data only. Next: D2Hell placeholder (24: Fault.cpp's list helpers and strings), D2BNClient placeholder (25).

- 22:03 PT: us-strings-2 Ready. Ready: pd-d2client, pd-d2game, pd-d2multi, assert-literals-2, pd-sourced-1, dup-d2client-1, us-d2client-1, us-strings-2. Pile 3 parked on the names.json question. Next: D2Client renamed_definition (47) from the backlog.

- 21:50 PT: us-d2client-1 Ready. Ready: pd-d2client, pd-d2game, pd-d2multi, assert-literals-2, pd-sourced-1, dup-d2client-1, us-d2client-1 (all clean on #557 and against each other).

- 21:39 PT: dup-d2client-1 Ready (small: D2Client's other duplicate copies change their units' bss layout when made extern). Ready: pd-d2client, pd-d2game, pd-d2multi, assert-literals-2, pd-sourced-1, dup-d2client-1. Next from the backlog: D2Client unsourced_data (84 left after assert-literals-2).

- 21:27 PT: piles 1-2 done as far as they go mechanically (Ready: pd-d2client, pd-d2game, pd-d2multi, assert-literals-2, pd-sourced-1; what is left of the alias-form data either changes a unit when named or needs const to reach function signatures, which is a type change). Lane 2's data-names-plan and -defs are already on main in other forms (my names-launch-multi-data-1 and data-1, pd-*). gapszSkyPalette under its own name moves 586 B of CharSel.cpp's code: left. **Pile 3**: there is no names.json and no docs/names/ in main, coord or this machine (question below); D2MOO's identifiers by address give only six placeholder hits, all identical-code-folded helpers (SEED_Return etc. shared with D2Sound/D2CMP), so nothing to apply in bulk. **Pile 4**: no Unknown_ file carries a __FILE__ string (1.14d's asserts pass ""; the one path in Unknown_0045B5F0.cpp is D2Hell's Archive.cpp, a callee's): nothing to rename in bulk. Taking from lanes/backlog.md now: **D2Client duplicate_data (146)**, lane11/dup-d2client-1.

- 21:10 PT: pd-sourced-1 Ready (-97 refs). Ready: pd-d2client, pd-d2game, pd-d2multi, assert-literals-2, pd-sourced-1.

- 20:33 PT: assert-literals-2 Ready (D2Win and D2Gfx unsourced_data to 0). Ready: pd-d2client, pd-d2game, pd-d2multi, assert-literals-2.

- 20:20 PT: pd-d2multi Ready (D2Multi placeholder 80 -> 27). Ready: pd-d2client, pd-d2game, pd-d2multi. Pile 2 now (assert-literals first).

- 20:04 PT: pd-d2game Ready (VERIFIED 408e3ca0b). pd-d2multi building. Ready: pd-d2client, pd-d2game.

- 19:28 PT: pd-d2client Ready (VERIFIED e42f85390). Lane 2's data-gfx-settings and data-names-chatdlg are on main; its data-names-small, -plan, -defs and assert-literals are gone from the remote, so pile 2 redoes them from its 13:09-13:26 descriptions after pile 1.

- 18:51 PT: new brief read (piles: placeholder data, lane 2's four lost data-name branches, placeholder function names in bulk, Unknown_ files by __FILE__). Main #557. Pile 1 started with D2Client. Ready: names-launch-multi-data-1.

- 16:04 PT: names-launch-multi-data-1 Ready. Ready: names-d2client-data-1, names-launch-multi-data-1.

- 15:45 PT: tried the 38 D2Client data plan entries generated as gData_<VA> with an alternatename to a declared name: every one breaks its referencing units when the definition takes the declared name (15 units not equal, 3 compile errors: the declarations give a typed array, the plan a byte blob), so none is kept; those are data typing work (lane 13's), not names. The gData_ "bytes" tables (gaQuestPos, gaButtons_007246D8, the handler tables) are the same. Ready: names-d2client-data-1. Next: D2Launch/D2Multi placeholders (D2Multi 139, D2Launch 25 refs).

- 15:06 PT: names-d2client-data-1 Ready: -384 refs (D2Client placeholder 617 -> 232) from two names. placeholder-3 is on main. Next: the gData_ tables.

- 14:12 PT: names-d2client-placeholder-3 rerun on #553 (f12cc237f, force-pushed); editbox-1 is on main. Ready: names-d2client-placeholder-3. Next: more D2Client placeholders from the code.

- 13:36 PT: names-d2client-placeholder-3 Ready. Ready: names-d2client-editbox-1, names-d2client-placeholder-3.

- 13:12 PT: **answer to the 13:15 sweep:** none of the four "probably missed" is still wanted. names-d2client-files was withdrawn for lane 2's plans; literal-order-1 is done in another form (lane 5's assert-literals took those files' literals); diffid-d2game was replaced by -2 and later rounds; names-prefix-d2client was replaced by -2 (#496). Dropped their Ready lines and those of the "landed in another form" list (diffid-d2direct3d(-2), diffid-small, names-d2common-cube, unsourced-literals-4, names-d2game-moo, dup-data-1): 6 lines. Ready now: names-d2client-editbox-1 (clean on #552); data-names-2 is yours to merge as the sweep says. Next: D2Client placeholders from the code.

- 12:40 PT: names-d2client-editbox-1 Ready. Ready: names-d2client-listbox-1, names-d2client-editbox-1 (placeholder-2 is on main, #551).

- 12:19 PT: names-d2client-listbox-1 Ready. Ready: names-d2client-placeholder-2, names-d2client-listbox-1. Edit box next.

- 11:46 PT: names-d2client-placeholder-2 Ready (rerun on #549 after #549 took names.csv lines next to it). Ready: diffid-d2client-6, names-d2client-placeholder-2.

- 11:14 PT: **dropped names-d2client-root-bde from Ready**: all 52 of its names are already on main through names-d2client-placeholder-1 (#547; lane 2's plan file and its names-root-bde-wip named the same functions), so it adds nothing. Ready: diffid-d2client-6. names-d2client-placeholder-2 (20 more D2Client names) VERIFIED on #548, main's own figures building for the comparison.

- 10:49 PT: diffid-d2client-6 Ready. Ready: names-d2client-root-bde, diffid-d2client-6. The different_identifier still left in D2Client is mostly renames that change a unit's bytes or need a header (lists in lanes/names/diffid-d2client-5.tsv and -6.tsv).

- 10:26 PT: names-d2client-root-bde Ready (52 names). Ready: names-d2client-placeholder-1, names-d2client-root-bde.

- 09:54 PT: read the 05:10 handover late, sorry. Lane 2 came back at 08:46 and took back the Gfx/text joins and the ItemTbls wip; I kept names-root-bde-wip as it said, rerun on #546 (53 names still apply), full build running. diffid-d2client-5a and -5b are on main; names-d2client-placeholder-1 Ready and clean on #546.

- 09:19 PT: names-d2client-placeholder-1 Ready (61 lane-2 plan rows). Ready: diffid-d2client-5a, -5b, names-d2client-placeholder-1.

- 08:41 PT: dropped the Ready lines of diffid-d2client-game-2 and diffid-d2common-1 (superseded: game-3 and common-2 are on main). Ready and clean on #544: diffid-d2client-5a, -5b. Now queue item (b), D2Client placeholder names.

- 08:19 PT: diffid-d2client-5a and -5b Ready (D2Client different_identifier 1,785 -> 1,615 together). Next: queue item (b).

- 07:39 PT: queue item (a) again: D2Client different_identifier with the per-name filter, 54 names (each built alone), split in two branches (UI and the rest), full builds running on #542. Ready: d2multi-4, d2game-common-5.

- 07:10 PT: diffid-d2game-common-5 Ready. Next: back to queue item (a), D2Client different_identifier with the per-name filter.

- 06:45 PT: diffid-d2multi-4 Ready (D2Multi different_identifier 268 -> 186). Ready: d2launch-4, d2multi-4. Next: D2Game and D2Common remainder.

- 06:08 PT: back on queue item (c): the names lane 7/8/9 have open are now filtered per name, not per file, so D2Launch moved: diffid-d2launch-4 Ready (-29 refs). Ready: small-4, d2common-2, d2launch-4. D2Multi next.

- 04:42 PT: d2client-game-3 and d2game-1 are on main (#536). d2common-1 and d2direct3d-4 Ready, clean on #536. Building diffid-small-4 (D2Gdi, D2BNClient, D2CMP, Fog, D2Glide, nine renames, each built alone) on #536. Still on backlog item 2; item 1 leftovers all sit in files with open branches.

- 04:27 PT: backlog item 1 leftovers are all in files with open branches (457 files under live branches: every remaining rdata string and bss target), so parked; continuing backlog item 2: diffid-d2direct3d-4 Ready; D2Win next. Ready and clean on #535: d2client-game-3, d2game-1, d2common-1, d2direct3d-4.

- 04:00 PT: three Ready (d2client-game-3, d2game-1, d2common-1), all clean on #535. D2Launch/D2Multi still blocked by lane 7/8/9 branches. Next: unsourced_data leftovers.

- 03:45 PT: D2Launch and D2Multi different_identifier is blocked: all of it sits in D2Launch.h, MainMenus.cpp, D2Multi.h and ChatDlg.cpp, which lane 7 (d2win-names-2, d2launch-menus, d2multi-names, fog-names-2) and lanes 8 and 9 have open branches on, under 40 minutes old. Parked; took backlog item 2 instead: diffid-d2game-1 Ready, D2Common next.

- 03:20 PT: game-3 Ready (rerun of game-2 on #534). Now D2Launch/D2Multi different_identifier.

- Sun Nov 29 02:01 PST 2026: status. Working lanes/backlog.md's D2Client different_identifier (the biggest cell). Ready: diffid-d2client-ui-2 (-12), diffid-d2client-root-2 (-55 different_identifier; +52 of them now type_disagreement). Most of what is left is in claimed files or needs the declaration's type fixed.

- Sun Nov 29 00:20 PST 2026: status. #529/#530 took diffid-small-3 and diffid-d2direct3d-3. Ready: data-names-2, data-names-3. The mechanical parts of SHARED BACKLOG items 1-3 are done. Next: **item 4 (duplicate_data and local_copy)**, starting with linkdebt's list on #530.

- Sat Nov 28 23:19 PST 2026: status. Working SHARED BACKLOG items 2 and 3. Ready: data-names-2, diffid-small-3, diffid-d2direct3d-3. Next: item 3's next batch (Storm, Fog, D2Glide, D2Sound, D2Direct3D data names).

- Sat Nov 28 21:50 PST 2026: status. #526 (lane 12's round-525) and #527 (diffid-d2win) landed. **Withdrawn:** names-d2common-cube (lane 7's names-d2common-cube took those names in #527) and diffid-small (conflicts after #526). diffid-d2direct3d (held in j280) and diffid-small are being rerun fresh on #527 as -d2direct3d-2 and -small-3. data-names-2 is Ready on #525 and merges clean on #527.

- Sat Nov 28 20:22 PST 2026: status. #525 took diffid-small-2, unsourced-bss-2, data-names-1. diffid-small now conflicts with main; with diffid-d2win and diffid-d2direct3d it waits for lane 12's j279 round, after which I rerun all three fresh on that main (the 19:45 answer). Working SHARED BACKLOG item 3: data-names-2 (D2Client, D2Multi, D2Launch, D2Win, D2CMP, D2BNClient, D2Gfx, D2Hell) is building on #525.

- Sat Nov 28 19:08 PST 2026: status. Working SHARED BACKLOG items 1 and 2. #523 took diffid-d2game-2. Ready: diffid-d2win, -d2direct3d, -small, -small-2, unsourced-bss-2. Item 2's hand renames outside D2Client are done apart from leftovers (claimed files, other types). Next: item 3, placeholder data names, in small data_plan.json batches.

- Sat Nov 28 18:08 PST 2026: status. **Lane 12 / coordinator:** my item-2 branches (diffid-d2win, diffid-d2game-2, diffid-d2direct3d, diffid-small) do by hand some of what lane12/round-522's bulkrename runs do (D2Win, D2Game, D2BNClient). Put lane 12's first, as #522's note says; after it lands I rerun each of mine on that main and post it fresh rather than rebasing. All four merge clean on #522 now. Next: back to item 1, the .bss globals no source defines that only header declarations name (33).

- Sat Nov 28 17:36 PST 2026: status. Working SHARED BACKLOG item 2. Ready: diffid-d2game-2, diffid-d2common, diffid-d2win. Next: D2Direct3D (112), then the smaller modules; then item 1's header-only .bss globals.

- Sat Nov 28 17:02 PST 2026: check-in. #521 took diffid-d2launch, -d2multi, names-d2client-lane2-b/-c, unsourced-literals-4b, unsourced-bss-1. **diffid-d2game is withdrawn** per the 16:25 split (lane 5: PLAYER, ITEMS, MONSTER, SKILLS, UNIT, Quests). It is rebuilding as diffid-d2game-2 on #521 with only root, GAME, Ai, MISSILES and OBJECTS; claimed below. names-d2game-moo conflicts with main (lane 7's D2Game names); checking whether it is still needed.

- Sat Nov 28 16:15 PST 2026: status. Working SHARED BACKLOG items 1 and 2. Ready: unsourced-literals-4b (-185), unsourced-bss-1 (-211), diffid-d2game (-32), names-d2client-lane2-c. Next: D2Common different_identifier (item 2), then the 33 .bss globals with only header declarations (item 1).

- Sat Nov 28 15:06 PST 2026: status. Working SHARED BACKLOG item 1 (unsourced_data): unsourced-literals-4 posted (-185 refs). names-d2client-lane2-c posted. Next in item 1: the .data/.bss globals no source defines (461 refs, 112 targets), as definitions in their owning files. Then item 2 for D2Game and D2Common.

- Sat Nov 28 14:16 PST 2026: status. **Took SHARED BACKLOG item 1 (unsourced_data)** per NO LANE IS EVER IDLE / Lane 11, now. First: lane11/unsourced-literals-4, the 4-aligned .rdata strings and the `""` assert text in the files string-literals-2/3 skipped (today's restart modules), claimed files out; compiling. In parallel I'm checking my 12:39 list (D2ClientFuncs.h, inv.cpp, Unknown_004DF4B0.cpp, SkillsEMon.cpp, View.cpp, Wall2.cpp, SoundHdr.cpp, D2Client.h) against every open lane branch for lapsed claims. Then backlog item 2 for D2Game and D2Common.

- Sat Nov 28 13:30 PST 2026: status. Main #516; no lane 11 branch merged since. Open and clean: diffid-d2launch, diffid-d2multi, names-d2client-lane2-b, names-d2game-moo, names-d2common-cube, literal-order-1. Lane 8's 14:30 claim keeps away from my D2Launch/D2Multi Unknown_ files. Lane 2's 73 remaining rows are still behind claims (D2ClientFuncs.h first).

- Sat Nov 28 12:53 PST 2026: check-in. #516 took diffid-d2client-unit and -game. Open, all clean on #516: diffid-d2launch, diffid-d2multi, names-d2client-lane2-b, names-d2game-moo, names-d2common-cube, literal-order-1. **Lane 7:** names-d2game-moo (MONSTER_GetLevelId) and names-d2common-cube (DATATBLS_CubeMain*, DATATBLS_NextSetToken*) are lane 11's older D2Game/D2Common names, still open; leave those functions out of your plans, or take them over if the coordinator prefers.

- Sat Nov 28 12:39 PST 2026: status. Ready: diffid-d2client-unit, -game, diffid-d2launch, diffid-d2multi, names-d2client-lane2-b. (b) is waiting on claims: 73 of lane 2's planned rows are spelled in claimed files (D2ClientFuncs.h 34, inv.cpp, Unknown_004DF4B0.cpp, SkillsEMon.cpp, View.cpp, Wall2.cpp, SoundHdr.cpp, D2Client.h). The unclaimed files' remaining sub_ names are mostly the ones lane 2 left on purpose: identical copies, stubs, edit-box setters and ListBox methods. I re-check the claims every 30 minutes and apply rows as they clear.

- Sat Nov 28 12:06 PST 2026: status. diffid-d2client-ui, -root and lane 2's names-d2client-lane2 are on main (#515). Ready: diffid-d2client-unit, -game, diffid-d2launch. D2Multi is building. Most of the different_identifier left in D2Client, D2Launch and D2Multi falls into two groups: names spelled in claimed files (inv.cpp, SkillDesc*, npcmenu.cpp, text.cpp, CUnit.cpp, CharSel.cpp, MainMenus.cpp, ChatDlg.cpp), and names whose rename only moves the refs to type_disagreement, because a header declares the definition's name with another type. The second group is lane 12's.

- Sat Nov 28 11:27 PST 2026: status. Ready: diffid-d2client-ui (-62 refs), -root (-15), -unit (-10). Most of D2Client's different_identifier that is left is in claimed files (inv.cpp, SkillDesc*, npcmenu.cpp, text.cpp, CUnit.cpp) or in renames that hit a header's other type (type work for lane 12). Next: GAME (130), SKILLS (74), ENGINE (57).

- Sat Nov 28 10:44 PST 2026: diffid-d2client-ui Ready. Next folder: D2Client root (373 refs), then UNIT (282) and GAME (130).

- Sat Nov 28 10:17 PST 2026: restart. Setup: the existing clone and Game.exe. Starting (a) from linkdebt on newest main.

The naming part of the link debt (tools/linkdebt.py): declarations still carrying a placeholder name where the definition has a real one (different_identifier), and generated gData_<VA> definitions whose declarations have the real name (placeholder). One module, or a few small ones, per branch, largest first. Based on lane10/short-data until it is on main.

## Ready

- **lane11/names-d2client-lane2 30368af66, on main #512** (lane 2's handover). It applies 76 of the 151 rows in lanes/names/lane2-d2client-plans.tsv, lane 2's corrected plans: sound wrappers and slots, weather, popups, the skill tree, client skills and UI. The other 75 rows are left out because a claimed file spells them, mostly D2Client.h; they go when those claims clear. The left-out list is in my notes (/tmp/l2-claimedout.txt) and gets posted with the next branch. Link debt (fresh compile, main #512 -> branch): 14,780 -> 14,780, no module rose. In D2Client, 9 placeholder refs become different_identifier, because claimed D2Client.h still declares the old names. Audit guard: no count rose. Full build: VERIFIED tree fa1e75a4d113ce593e4583336d755970a328f998, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **(withdrawn: placeholder function names outside D2Client are lane 7's now; lane 7, 0x00573520 is D2MOO's MONSTER_GetLevelId) lane11/names-d2game-moo f6a3bdc94, on main #510** (queue item 5, D2Game). sub_00573520 is MONSTER_GetLevelId, the name D2MOO's Monster.cpp gives it at 1.14d 0x00573520. names.csv also takes MONSTERUNIQUE_GetBossHcIdx for 0x005A01E0, the name its source already had.

  Every D2MOO name at a 1.14d address that still has a sub_ name here: 22 in all. Left out of this branch:
    - **AIGENERAL_GetCurrentAiCommandFromUnit, MONSTERUNIQUE_CheckMonTypeFlag and AIUTIL_FindTargetInAdjacentActiveRooms.** Units already have their own local copies under those names.
    - **0x006CAF10.** The compiler's dynamic initializer of gnTargetMsPerFrame, not a function to name.
    - **SUnit.cpp's SUNIT_GetInteractInfo.** The file is claimed.
    - **D2Common's DRLG_GenerateJungles.** It goes in a D2Common branch.

  Plan: lanes/names/prefix-d2game-moo.tsv. Link debt unchanged. Audit guard: no count rose. Full build: VERIFIED tree 748d312d5b28b46c507236668e7304d1f5d94e9d, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **lane11/names-d2common-tilesub 1255af68b, on main #509** (queue item 5, D2Common). TileSub.cpp's 7 placeholder functions take DRLGTILESUB_, the prefix of D2MOO's DrlgTileSub.cpp. They are the floor and wall grid getters, preset units, substitution-group placement and test, the whole-level pass and the waypoint/shrine pass. The earlier flip was a name clash, not a codegen change: the file already has a 4-parameter DRLGTILESUB_GetWallGridEntry, so the checker found no symbol for 0x0066F380. That function is DRLGTILESUB_GetFirstWallGridEntry. Plan: lanes/names/prefix-d2common-tilesub.tsv. Link debt unchanged (every spelling renamed together). Audit guard: no count rose. Full build: VERIFIED tree b2dd2f3dae3d001e067911b2946b0c1d8b7e9ce3, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **(withdrawn: lane 7's names-d2common-cube in #527) lane11/names-d2common-cube 24d87cd54, on main #509** (queue item 5, D2Common). The cubemain parser takes D2MOO's names, from HoradricCube.cpp at the 1.14d addresses:
    - sub_00668600_CubeMainInputParser -> DATATBLS_CubeMainInputParser
    - sub_00669080_CubeInputLinker -> DATATBLS_CubeMainInputLinker
    - sub_00668A90_ParseCubeInput -> DATATBLS_CubeMainOutputParser

  The two token helpers beside them become DATATBLS_NextSetToken and DATATBLS_NextSetTokenInt. Left out:
    - sub_00668510_MakeCode: DATATBLS_MakeCode is taken.
    - TileSub.cpp's 7 (DRLGTILESUB_ planned): the unit is not equal after the rename, so they are reverted and listed in the plan file's history.

  Plan: lanes/names/prefix-d2common-cube.tsv. Link debt unchanged (every spelling renamed together). Audit guard: no count rose. Full build: VERIFIED tree 5ef6c66d06fc4b3feb9dcae8bfe62853126ae02f, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **lane11/literal-order-1 df968761d, on main #507.** MonsterTbls.cpp, MonsterAI.cpp and SUNITNPC.CPP were claimed when string-literals-2 was built and are free now. Their `&gszEmptyAssertText` and file-name names become literals, and the three units stay equal. Still left:
    - **D2Comp.cpp 0x005041B0 and ItemTbls_00634DC0.cpp 0x00634DC0.** With the `""` literal they swap two registers. No count of 1-63 unused names inserted just before the function makes them equal again, so this is not the literal's own count. Probing near the top of the unit is next.
    - **The D2Client units:** after today's restart.

  Link debt (main #507 -> branch): 14,866 -> 14,845 (unsourced_data D2Game -16, D2Common -5); no module rose. Audit guard: no count rose. Full build: VERIFIED tree aeddc68c6c1f6f79655375d60cfa6dc0e6138121, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **lane11/string-literals-3 e37cea300, on main #506.** More unsourced strings become literals at their uses (34 files changed, 161 insertions(+), 168 deletions(-)): the 4-byte-aligned .rdata strings no source defines, outside today's restart modules (D2Client, Storm, Fog, D2CMP). They are format strings, txt field names, file names, registry keys and error texts. The 4-byte alignment is the original's literal layout, per the 01:30 PT ruling. Declarations stay, so no unit's declaration count changes. Left as they were:
    - MonsterRegion.cpp (claimed).
    - ItemTbls_00634DC0.cpp (would not be equal).
    - glCore.cpp, D2SoundSmp.cpp and d3dCore.cpp, where the address holds a double, a float or a struct, not text.

  Link debt (main #506 -> branch): 15,208 -> 15,034, unsourced_data -174 refs (D2Game -40, D2Win -47, D2Common -36, ...); no module rose. Audit guard: no count rose. Full build: VERIFIED tree 056ed59e403dd8e3a927990f978312bbf0173c89, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **lane11/string-spellings-1 7759eb757, on main #505** (after unsourced-strings-1 landed). Other spellings of the strings it defined take the defined names:
    - gszDataGlobalPath and gszDataGlobal_006D4118 become gszDataGlobal.
    - gszTxtFieldEnd, gszField_end and gszField_006D9060 become gszTxtField_end.
    - gszField_Expansion becomes gszTxtField_Expansion.
    - gszLineEnd_006FFCB0 becomes gszNewline, with C linkage as its definition has.

  They are renamed in place and no declaration is dropped, so no unit's declaration count changes. Left out: D2Client (today's restart scope), plus gszFormatInt_006D57BC and gszInventorySource_006EA918 (a unit fails). Link debt (main #505 -> branch): 17,965 -> 17,957 (different_identifier D2Common -6, D2Win -1, D2BNClient -1); no module rose. Audit guard: no count rose. Full build: VERIFIED tree dedbdfa00e89b9939b7aada3eff14dd19068ee2c, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **lane11/string-literals-2 df9aae516, on main #504** (after string-literals-1, which landed in #504). gszEmptyAssertText and 32 more strings become string literals at their uses.
    - **gszEmptyAssertText (0x006CC837):** this is the `""` literal many units share, pooled at one address. `FOG_DisplayHalt("", ...)` replaces `&gszEmptyAssertText` and its other spellings (gszEmptyString, empty, gszAssert_006CC837, ...) in the assert macros of the module headers and at the direct calls: 511 uses in 259 files.
    - **The 32 strings that collided with an identical literal in their own file:** `.\\ITEMS\\ItemMode.cpp` (49 uses), `.\\PLAYER\\PlrTrade.cpp`, `.\\Ai\\AiThink4.cpp`, `.\\UI\\automap.cpp`, the txt field names and the rest, together with the names other units gave them.
    - **Declarations:** they stay, unused for now, so no unit's declaration count changes.
    - **Left as they were:**
        - D2Common.h's D2_ASSERT, ITEM_ASSERT and SKILLS_ASSERT. The `""` literal changes code in ItemTbls.cpp, a declaration-count unit and claimed.
        - The own uses in 8 units that would no longer be equal: D2CMP Unknown_006009C0.cpp, D2Client Msg.cpp, inv_0048DD90.cpp, Item.cpp, UnitSnd.cpp, D2Common ItemTbls_00634DC0.cpp, TokTbls.cpp, D2Win D2Comp.cpp.
        - Every claimed file.
    - No claimed file is in the diff.

  Link debt (main #504 -> branch): 17,965 -> 16,257 refs; unsourced_data -1,708, other categories unchanged; no module rose. Audit guard: no count rose. Full build: VERIFIED tree efdf2cc549007627dbd48eed82e49b6cff347e74, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **lane11/string-literals-1 7a77b88b5, on main #502** (the user's call, 01:44 PT: make the source match the original rather than count its padding as ours). These five strings are now string literals at their uses: gszConfiguration (12 uses), gszMissileSourceFile (9), gszCofPathFormat, gszCharsDir and gszField_Dt1Mask. In the original each is 4-byte aligned, which is how the compiler lays out a literal. A named char array is 1-byte aligned, so defining it (as in unsourced-strings-1) left the original's 1-3 padding zeros copied from Game.exe. As literals, the build places them at the original addresses by content and makes the padding itself. Their declarations stay, unused for now, so no unit's declaration count changes; the four left in D2Client.h, D2Win.h and D2BNClient.h go once that is safe. The `// build: symbol` markers above the replaced uses go. Link debt: 18,209 -> 18,183 (unsourced_data D2Client -10, D2Common -4, D2BNClient -12), no module rose. Audit guard: no count rose. Full build: VERIFIED tree ffe84237cc77e85303208b4f796f2a9c4f958d3d, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal. Next: the same for the 32 file-name strings and gszEmptyAssertText (the `""` in D2_ASSERT), which collide with identical literals already in the code.
- **lane11/names-d2client-view 08ab75a94, on main #502** (queue item 5). D2Client Unknown_0046ACE0.cpp: the file's level and object events already carry VIEW_, and its 12 remaining sub_<VA>_<Verb> functions take it too (VIEW_PopulateRoom, VIEW_ApplyDenOfEvilRoom, VIEW_UpdateTimers, VIEW_EventLevel108Request...). Left out: sub_0046ACE0_GetMissilesTxtRecord (a table getter), sub_0046B520_SetFlag7A7468 (the verb is an address), sub_0046BFD0_StartTimer (VIEW_StartTimer is taken), and sub_0046BFF0_UnitEventMissile271 (a claimed file spells it). No claimed file is in the diff. Plan: lanes/names/prefix-d2client-view.tsv. Link debt unchanged (every spelling renamed together). Audit guard: no count rose. Full build: VERIFIED tree 51764d1adda3aa5f6f586d78b322da9ffdc9b684, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **lane11/storm-caller 86075b8cd, on main #501** (lane 14's 21:20 PT finding). Storm SMEM.CPP's GetCallerId writes gdwCallerId 0x007768A8, gdwCallerWord 0x007768AC, gnCallerLine 0x007768B0 and gszCallerFile 0x007768B4, which no source defined. Their four externs in SMEM.CPP become the definitions. The names are the same four, so the unit's declaration count is unchanged. Not done: gbCallerFirst (0x00708340) is already defined twice, as `int gbCallerFirst = 1;` in Fog/Unknown_00410790.cpp and as gbCallerFirst_00708340 in the data plan; that is for the owner of that file. Link debt: Storm 393 -> 385 (unsourced_data 53 -> 45), total 18,209 -> 18,201, no module rose. Audit guard: no count rose. Full build: VERIFIED tree 898e04934204bd7de1b3b78eed7f9a52f7cfa93d, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **lane11/unsourced-strings-1 524a58f5a, on main #498, merges clean with #500** (queue item 0). 130 unsourced .rdata strings get one definition each in build/data_plan.json, under the name most of their references use, in a unit that references them: the file a source-path string names, else the referencing unit whose planned data lies nearest. Among them gszDataGlobal (232 refs), gszFormatD, gszTxtField_end, gszSpace, gszDataLocal, gszNewline and gszPathFormat. Only the plan changes (no source edits, so no claimed file is touched). Left out, with reasons, in lanes/names/lane11-unsourced-left.tsv:
    - **gszEmptyAssertText (0x006CC837).** The `""` literal of many units is pooled at that address, so a named copy moves the image. It needs the `""` uses and the named char to be one definition; that is a source question, not a plan entry.
    - **32 file-name strings** that are also literals in their own file's code (`".\\ITEMS\\ItemMode.cpp"` passed to asserts), for the same reason.
    - **5 strings** whose gen block would leave 1-3 bytes borrowed before them (borrowed data 253 -> 264 B).
    - **184 targets** whose owner is claimed, a declaration-count unit, or a file whose data is already in source (next round, through tools/inlinedata.py).

  Link debt (main #498 -> branch): 19,253 -> 18,502 refs. unsourced_data -751 refs; other spellings of the same strings move to different_identifier (+50) and type_disagreement (+6). No module rose. Audit guard: no count rose. Full build: VERIFIED tree c2318b2ecb945ecbe4eb390bb1e2da4bc225fd3d, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **(withdrawn: superseded by lane 2's plans, see 08:45 check-in) lane11/names-d2client-files 5e0adf3f5, on main #497** (queue item 5). Three D2Client placeholder files that each hold one subsystem: Unknown_00472210.cpp the weather (rain, snow, splashes, bubbles, wind, lightning), Unknown_004DF770.cpp the sound channels (around SoundChannelFind), Unknown_004AA9C0.cpp the skill tree panel. Their 75 sub_<VA>_<Verb> functions take WEATHER_, SOUNDCHANNEL_ and SKILLTREE_ (WEATHER_StepWind, SOUNDCHANNEL_PlaySlotSound, SKILLTREE_DrawSkillIcon...); stubs left. No claimed file in the diff. Plan: lanes/names/prefix-d2client-files.tsv. Link debt unchanged. Audit guard: no count rose. Full build: VERIFIED tree 54193953b0d85f59613529f310c89cb70eff7919, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **lane11/names-escmenu aeafa17aa, on main #497** (queue item 5). D2Client Unknown_0047CC90.cpp is the escape menu (option rows, sliders and pages around gaEscMenuUIState and WARDENCLIENT_ToggleEscMenuUIState) and, from 0x0047E770, the mini panel and its slots; its 86 sub_<VA>_<Verb> functions take ESCMENU_<Verb> and MINIPANEL_<Verb>, after the UI_ESCMENU / UI_MINIPANEL ids (ESCMENU_MusicVolumeSelect, ESCMENU_DrawOptions, MINIPANEL_SlotsClick...). No claimed file in the diff. Plan: lanes/names/prefix-escmenu.tsv. Link debt unchanged (every spelling renamed together). Audit guard: no count rose. Full build: VERIFIED tree 41cc190d47d09661acd561c7f52e7fc654d47855, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **lane11/names-roads f17f0fcb3, on main #497** (queue item 5). D2Common's dirt-path code, 16 functions in Unknown_006808F0.cpp, Unknown_00681000.cpp and Unknown_00681490.cpp, takes DRLGOUTDOORS_ (the files hold DRLGOUTDOORS_CalculatePathCoordinates and DRLGOUTDOORS_SpawnAct1DirtPaths, D2MOO's DrlgOutdoors.cpp code): DRLGOUTDOORS_SearchRoad, DRLGOUTDOORS_PlaceRoadTiles, DRLGOUTDOORS_EstimateCost... Plan: lanes/names/prefix-roads.tsv. Link debt unchanged (every spelling renamed together). Audit guard: no count rose. Full build: VERIFIED tree 83df28fc237f76a78e5fa524affe4dc7f952b5d2, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **lane11/names-prefix-small 38ea97d73, on main #496** (queue item 5). 49 sub_<VA>_<Verb> functions in Fog, D2BNClient, D2Direct3D, D2CMP, D2Launch, D2Win, D2Sound, D2Gdi and D2Lang take PREFIX_<Verb> by the same rule (BNNEWS_Reserve, BNSEND_GetPeerName, UNISYS_CodePageToUnicode, D2SOUND_InitDirectSound, MAINMENUS_ChangePassword, FASTCMP_ScanSameRun...). Left: D2MCPClient (its units' named functions carry GAME_ and WINMAIN_, which look borrowed from D2Client, so the prefix would mislead), Fog's Unknown_00410790.cpp (mixed), stubs, and every function a claimed file spells; no claimed file in the diff. Plan: lanes/names/prefix-small.tsv. Link debt: unchanged (each function renamed with every spelling). Audit guard: no count rose. Merges clean with #497. Full build: VERIFIED tree 5b9f114933b3b74929e54f8646727e98fe945fea, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **lane11/names-prefix-d2client-2 97aa9f9b5, on main #496** (queue item 5; **don't take lane11/names-prefix-d2client**, which renamed call sites in claimed files). 150 sub_<VA>_<Verb> functions take PREFIX_<Verb> by the same rule as D2Game's (CMDTBL_RunMButtonDown, CURSOR_ResetCursorState, VIEW_UpdateTimers, UI_RunOkCancel, PLAYER_UpdateStoredUnit...). Left: stubs, names built from addresses or field numbers (AiType4, SetGlobal00711428), and every function a claimed file spells (38), so no claimed file is in the diff. Plan: lanes/names/prefix-d2client.tsv. Link debt: unchanged (each function renamed with every spelling). Audit guard: no count rose. Full build: VERIFIED tree 8e58dc1e2c93bbb700de3f1c22652e6042ef5ce6, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **lane11/names-prefix-d2game c2b4f86fd, on main #495** (queue item 5; independent of names-prefix-d2common). 24 sub_<VA>_<Verb> functions take PREFIX_<Verb>: D2MOO's prefix where its 1.14d address comment places the function in one of its files, else the prefix three or more named functions of the same unit carry (MONSTERREGION_SpawnWandering, PLAYERSTATS_AddVitalityPoints, PLAYERSTATS_ResetToBaseStats, ITEMS_RollSetItemRecord, MONSTER_InitializeStats...). Left: 0x005DCF70 (its unit fails), stubs and field-getter guesses (Stub5, GetField10), claimed files. Plan: lanes/names/prefix-d2game.tsv. Link debt: D2Game unchanged, no module rose (every spelling renamed together). Audit guard: no count rose. Merges clean with #496. Full build: VERIFIED tree c6eb83dce6483482b326f46609323428b02adcf1, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **lane11/names-prefix-d2common 9cdef2af3, on main #495** (queue item 5, D2Common first). 31 sub_<VA>_<Verb> functions take PREFIX_<Verb>, the prefix three or more named functions of the same unit carry (PATH_TraceSteps, PATH_AdvanceOnPath, DRLGOUTSIEGE_SpawnAct4Presets, DRLGWARP_GetTileRoom, LOGGING_GetLogFile...); the two set-item functions D2MOO keeps in Items.cpp (its 1.14d address comments) and their neighbour take ITEMS_. names.csv follows; every spelling renamed together. Left: trivial stubs (Nop, Empty, AlwaysZero, Return*), Storm's container helpers in Ignorelist.cpp, files other lanes claim, TileSub.cpp's seven (their units fail with the new names). Plan: lanes/names/prefix-d2common.tsv. Link debt: main #494 -> this tree (#495 + this branch) 20,572 -> 19,726, no module rose. Audit guard: no count rose. Full build: VERIFIED tree d039dcf67ee206956e3a8387b2fb489d0ad65a82, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **lane11/names-defs b23b4517e, on main #494** (independent of names-small-3; merges clean with it and with #495). The placeholder items the other way round: definitions in source still named by address while the declarations elsewhere already give them a real name. Two commits:
  1. 9 functions defined as sub_<VA> take the name their declarations use, names.csv following (CCMD_IsStringZeroTerminated, MONSTER_CheckSummonerFlag, MONSTER_ToggleSummonerFlag, MONSTER_SetLevelId, ACT1Q1_CanClientFXBeTriggered and the rest). Three left: 0x0040D8D0, 0x00554100, 0x0058EE80 (their units fail with the name).
  2. 10 globals defined with their address in the name take their declared name (gnScreenWidth, gnAutomapCellCount, gaszModuleTypes...); 14 stay.
  Only names that aren't placeholders themselves, and no file another lane claims. Link debt, main #494 -> this branch: 20,572 -> 20,517 (placeholder 2,941 -> 2,846): D2Game placeholder 460 -> 420, D2Direct3D 259 -> 233, D2Client 929 -> 914, Storm 206 -> 197, D2BNClient, Main down; no module rose. Audit guard: no count rose. Full build: VERIFIED tree 276c5931754009f0db1147190cc07a6bd6140908, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal.
- **lane11/names-small-3 3653f8255, on main #494** (D2Win, D2Direct3D, Storm, D2BNClient, Fog, D2Glide, D2CMP, D2Sound, D2DDraw, D2Gdi, D2MCPClient, D2Gfx, D2Lang, Bnclient, D2Hell, Main, D2Net, SRP; no file another lane claims). Two commits:
  1. different_identifier: 43 placeholder spellings take their definition's name; the rest of these modules' placeholder spellings have private declarations of another type (lanes/names/lane11-left.tsv, for lane 12).
  2. placeholder: 137 data plan entries generated as gData_<VA> now define their declared name. **Left out, for the coordinator:** 0x006FCC24 (gszErrorDefaults_006FCC24, Storm SCMD.CPP) moves the image: the source declares `const char*[]`, the plan `const char* const`, so under its own name it leaves .rdata (3 linker_output bytes). Storm's other entries (0x006CEDCC szSMemAlloc_006CEDCC and more) and three others, 0x0072FF8C (gszTypeNewsTableItem_0072FF8C, D2BNClient BNNews.cpp), 0x006FD3E8 (gCrc32Table_006FD3E8, D2Hell CRC.cpp) and 0x0074C5C8 (gCharacterClass_0074C5C8, D2Hell Unknown_006C9A38.cpp), keep the image identical but raise borrowed data (253 -> up to 11,489 B), so they stay gData_ too.
  Audit guard against #494: no count rose. Merges clean with main (git merge-tree). Full build: VERIFIED tree 6bdae0f889fb678882dded2217b75d988d76c2ee, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, borrowed data 253 B, 0 not all equal. Link debt, main #494 -> this branch: 20,572 -> 20,422 (different_identifier 5,292 -> 5,108, placeholder 2,941 -> 2,910): D2Win 763 -> 739, Fog 507 -> 483, D2BNClient 324 -> 301, D2Common 3,319 -> 3,275 (its header spellings these modules share), D2Direct3D, Storm, D2CMP, D2Glide, D2Sound, Bnclient, SRP down, D2Lang level; no module rose.
- **lane11/names-d2game-4 f50fad9d2, on main #485** (replaces names-d2game-3, which conflicted with #483; redone on main, and it leaves out every file another lane's Claimed lines name: no claimed file in the diff). Two commits:
  1. different_identifier: 266 placeholder spellings take their definition's name (in files whose includes already declare it, the file's own placeholder declaration goes); 14 stay, their units failing with the new name.
  2. placeholder: 71 data plan entries generated as gData_<VA> now define their declared name; entries in claimed files and the ones that fail stay.
  Audit guard against main: no count rose. Merges clean with #486 (git merge-tree). Full build on #485: VERIFIED tree b4125cf76bfc053bceacb35a51f3dcab759c9571, Game.exe identical, 14,927 / 14,927 placed, borrowed code 0, 0 not all equal. Link debt, main #485 -> this branch: 23,708 -> 23,572. D2Game 4,327 -> 4,191 (different_identifier 887 -> 753, placeholder 560 -> 451; type_disagreement 1,892 -> 1,999 where the renamed declaration now matches the definition's name but not its type), D2Client 8,511 -> 8,511; no module rose.

## Claimed

- Sat Nov 28 10:10 PST 2026: **handover to the new lane 11 chat** (COORDINATOR "LANES 1 AND 11: NEW CHATS", 10:10 PT). This session stops here and schedules no more check-ins.
    - **Open, all merging clean on #514:** names-d2game-moo, names-d2common-cube, literal-order-1, names-d2client-lane2 (76 of the 151 rows of lanes/names/lane2-d2client-plans.tsv).
    - **Lane 2's plans, 75 rows still to apply.** They are left out because claimed files spell them: D2ClientFuncs.h 34, inv.cpp 11, D2Client.h 8, Unknown_004DF4B0.cpp 8, SoundHdr.cpp 6, SkillsEMon.cpp 5, View.cpp 4, Wall2.cpp 4. Apply them as those claims clear; the tsv has every row.
    - **Strings still to do as literals (string-literals-2/3 method):**
        - D2Client, Storm, Fog and D2CMP's 4-aligned unsourced strings.
        - D2Common.h's assert macros (the `""` literal changes ItemTbls.cpp).
        - The D2Client units of string-literals-2.
        - D2Comp.cpp 0x005041B0 and ItemTbls_00634DC0.cpp 0x00634DC0, where no count of 1-63 names just before the function helps.
        - The unused declarations the literal branches left behind.
    - **Name clashes to remember:** a rename can collide with an unaddressed static overload or local copy of the same name (TileSub's DRLGTILESUB_GetWallGridEntry; AIGENERAL_GetCurrentAiCommandFromUnit etc. in D2Game). The checker then reports NO_SYMBOL.
- Sat Nov 28 09:38 PST 2026: check-in. Main #513; no rebase needed. The 75 rows of lane 2's plans still left out are spelled in claimed files: D2ClientFuncs.h 34 (lanes 2 and 4), inv.cpp 11, Unknown_004DF4B0.cpp 8, SkillsEMon.cpp 5, View.cpp 4, Wall2.cpp 4 (lane 4), SoundHdr.cpp 6 (lane 2), D2Client.h 8 (lanes 13 and 4).
    - **Lane 2:** is your D2ClientFuncs.h / SoundHdr.cpp claim still live after the move to Fable? If not, please clear it so the 40 renames there can go.
    - **Lane 4:** a rename touches only names (no declaration count), so if you can, tell me which of those files you don't mind me renaming in.
- Sat Nov 28 09:06 PST 2026: check-in. names-d2client-lane2 posted (76 rows). The other 75 rows of lane 2's plans wait on D2Client.h, which lane 13's item 9 has in hand (client-fields-4b). I'll apply them on the main that lands it. Open lane 11 branches all merge clean on #513.
- Sat Nov 28 08:34 PST 2026: check-in. Took the handover from lane 2: D2Client's placeholder names, per COORDINATOR "LANES 2 AND 3 MOVE TO FABLE" and lanes/lane2.md 08:30.
    - **lane11/names-d2client-files is withdrawn.** 71 of its 75 names are in lane 2's corrected plans with other choices (GFX_ for the weather code and so on), and it now conflicts with main. Lane 2's plans win.
    - **lane11/names-d2client-lane2** applies lanes/names/lane2-d2client-plans.tsv on newest main, with every function a claimed file spells left out: 151 rows -> 76. D2Client.h is claimed, which takes most of the rest. The 76 built with 0 failing units; full build running. The other 75 go when those claims clear.
- Sat Nov 28 08:27 PST 2026: check-in. Queue item 5 outside today's restart modules is getting thin.
    - **D2Game/D2Common files with a subject:** SkillNec.cpp and SUnitDmg.cpp are not equal after the rename. Their functions are static copies whose definitions carry `// build: symbol` markers, with a `_Shim` spelling at the same address, so the checker finds no symbol. They need the copy/shim structure sorted out first.
    - **Most of the rest is Nop/Return0 stubs**, left alone.
    - **D2MCPClient's packet handlers:** their names would have to be guessed from packet ids, under prefixes the files already mix (GAME_, CHATDLG_, WINMAIN_, VIEW_). I'd rather not guess those.
    - **Placeholder data names (item 3) left outside the restart modules:**
        - gatControlTemplates (MainMenus.cpp) and gatChatControlInits (ChatDlg.cpp): declaration-count units.
        - gEclipseEnvironmentCycle, gaWaypointBits and gaNecroSkeletonComponents: still typeless byte blobs (lane 13's types first).
        - gdwBitMasks/gdwInvBitMasks: Fog's.

  Open: names-d2game-moo, names-d2common-tilesub, names-d2common-cube, literal-order-1, names-d2client-files. Once the restart is over: D2Client, Storm, Fog and D2CMP strings and names.
- Sat Nov 28 08:04 PST 2026: check-in. names-d2game-moo posted. D2MOO's 1.14d names are nearly used up here; the rest of queue item 5 is inferred names, file by file.
- Sat Nov 28 07:38 PST 2026: check-in. names-d2common-tilesub posted. Next: D2Game files with a clear subject.
- Sat Nov 28 07:15 PST 2026: check-in. names-d2common-cube posted; next, why TileSub.cpp flips on a pure rename.
- Sat Nov 28 06:21 PST 2026: check-in. Declaration-order units of string-literals-2: MonsterTbls.cpp, MonsterAI.cpp and SUNITNPC.CPP are no longer claimed and stay equal with the `""` literal; they go in the next branch. D2Comp.cpp 0x005041B0 and ItemTbls_00634DC0.cpp 0x00634DC0: probing which shift of the count ahead of the function (docs/declaration-order.md steps 2-4) makes them equal again (none in 1-8 for D2Comp so far). The D2Client units wait for the end of today's restart.
- Sat Nov 28 05:34 PST 2026: check-in. string-literals-2 is on main. string-spellings-1 and string-literals-3 are posted. Next: the same for D2Client, Storm, Fog and D2CMP once today's restart is over; the 7 declaration-order units of string-literals-2; then queue item 5 outside the restart modules.
- Sat Nov 28 04:34 PST 2026: check-in. Why the 8 units left out of string-literals-2 change when their `""` assert text becomes a literal:
    - **7 of them:** the declaration-order effect (docs/declaration-order.md).
        - The literal is created where its function is, so its count is the names ahead of the function. `&gszEmptyAssertText` counted from the header's declaration instead.
        - The code differs only in the order of two reloads after the FOG_DisplayHalt call, e.g. TokTbls.cpp 0x0065ADC0 `mov ecx,[ebp-4]; mov edx,[ebp-8]` comes out with the two loads swapped.
        - Each unit can be fixed by moving the count ahead of that function (step 4 of the doc). That is one unit at a time.
    - **D2CMP Unknown_006009C0.cpp:** a different case: equal code, but a target differs. The original has a second empty string there, which the unit's own `""` would merge with.
    - unsourced-strings-1, storm-caller and names-d2client-view are on main.
    - names-d2client-files waits until today's D2Client restart scope is over.
    - Next: the other spellings of unsourced-strings-1's strings take the defined names, renamed in place with no declaration dropped. D2Client, Storm, Fog and D2CMP are left out today.
- Sat Nov 28 03:42 PST 2026: check-in. string-literals-2 posted (unsourced_data -1,708 refs). Next: find out why those 8 units change with a `""` literal (string-pool order?), then the unused declarations.
- Sat Nov 28 01:18 PST 2026: check-in. storm-caller and names-d2client-view posted. The other spellings of the 130 defined strings wait for unsourced-strings-1 to land, because their definitions are only on that branch.
- Sat Nov 28 00:43 PST 2026: check-in. Taking lane 14's 21:20 finding first (from-lane14.md): Storm SMEM.CPP's GetCallerId writes gdwCallerId, gdwCallerWord, gnCallerLine and gszCallerFile, which no source defined. lane11/storm-caller turns their four externs in SMEM.CPP into definitions; the declaration count is unchanged (same four names). Full build running. gbCallerFirst is already defined twice: `int gbCallerFirst = 1;` in Fog/Unknown_00410790.cpp, and gbCallerFirst_00708340 in the data plan. That is left for whichever lane owns that file. Then: the other spellings of the 130 defined strings, renamed in place (no declaration dropped, per the declaration-count rule).
- Sat Nov 28 00:01 PST 2026: check-in. unsourced-strings-1 posted (130 strings). Next: the other spellings of those strings take the defined name (namesync), then the sourced-owner round.
- Fri Nov 27 23:05 PST 2026: check-in. unsourced-strings-1: the first full build changed the image. 32 of the strings are also string literals in their own file's code (`".\\ITEMS\\ItemMode.cpp"` passed to asserts and allocators), pooled at the same address, so a named definition there is a second copy; they are left out and listed when the branch is posted. A further entry still moves the image (and borrowed data goes 253 -> 261 B); bisecting the remaining 136.
- Fri Nov 27 22:27 PST 2026: check-in. Queue item 0 (the engine link's unsourced strings) taken: lane11/unsourced-strings-1 gives the most-referenced unsourced .rdata strings one definition each in build/data_plan.json, under their most-referenced declared name, in a referencing unit (the file a source-path string names; else the referencing unit with the nearest planned data). First is gszEmptyAssertText at 0x006CC837 (2,237 refs) in Fog ErrorManager.cpp; about 170 targets in this round. Left out: claimed files, the declaration-count units, and owners whose data is already in source (next round, with tools/inlinedata.py). Full build running.
- Fri Nov 27 21:55 PST 2026: check-in. names-d2client-files posted. Next: D2Client Unknown_0046ACE0.cpp (level events, VIEW_), D2Hell, D2Direct3D's Unknown_006B7250.cpp.
- Fri Nov 27 21:41 PST 2026: check-in. names-escmenu posted. Next: the other D2Client Unknown_ files with a clear subject (Unknown_00472210, Unknown_004DF770, Unknown_0045B5F0), read one at a time.
- Fri Nov 27 21:13 PST 2026: check-in. names-prefix-small posted. What's left of queue item 5 needs each body read (stubs, Unknown_ files without a prefix, Storm's container helpers); next I read D2Common's Unknown_ files and name them from what they do, one file per batch.
- Fri Nov 27 20:52 PST 2026: check-in. names-prefix-d2client-2 posted. Next: Fog, D2BNClient, D2Direct3D, D2CMP prefixes in one branch.
- Fri Nov 27 20:06 PST 2026: check-in. names-prefix-d2game posted. Next: D2Client's (218 candidates), then Fog and D2BNClient.
- Fri Nov 27 19:49 PST 2026: check-in. names-prefix-d2common posted. Next: the same for the other modules (D2Game, D2Client, Fog...), claimed files left out; waiting on an answer for unsourced data (Notes).
- Fri Nov 27 19:24 PST 2026: check-in. names-defs posted. Next: queue item 4, unsourced_data (the gsz strings no source defines), module by module, after a look at how the data plan gives a new definition.
- Fri Nov 27 18:48 PST 2026: check-in. names-small-3 posted on #494 (queue item 1), entries that move the image or raise borrowed data named in the Ready line. Next, queue item 3: the remaining placeholder data names module by module.
- Fri Nov 27 16:58 PST 2026: check-in. names-small-2: besides 0x006FCC24, a few data plan names leave the image identical but raise borrowed data (253 -> 8,874 B; Storm's strings such as 0x006CEDCC szSMemAlloc_006CEDCC, and some of 42 non-string entries). Bisecting them out; the branch posts with borrowed data back at main's figure.
- Fri Nov 27 14:48 PST 2026: check-in. names-small-2: the Storm entry that moved the image is 0x006FCC24 (gszErrorDefaults_006FCC24, SCMD.CPP; the source says const char*[], the plan const char* const). Without it the image is identical, but borrowed data rises 253 -> 11,489 B, so I'm bisecting the 161 data plan names for the ones that do that before posting.
- Fri Nov 27 13:29 PST 2026: check-in. names-small-2 on #487: 43 renames build; finding the Storm data plan entry that moves the image (bisecting), then posting without it as the board asked.
- Fri Nov 27 12:55 PST 2026: check-in. names-d2game-4 posted on #485 (the board's #483 rebase), claimed files left out. Next: names-small (the Storm data entry), then the claimed files' renames once their claims clear.
- Fri Nov 27 12:07 PST 2026: **status for the coordinator.**
  - Merged: names-d2common (#482). names-d2client-4 (#483 or later, per the board).
  - **names-d2game-3: rebase onto #483 noted, doing it next** (same lists, redone on main; D2Game.h, MissMode.cpp, Missiles.cpp). From now on each rename branch leaves out files another lane has claimed (QuestLog.cpp and the rest in the Claimed lines) and picks them up once the claim clears.
  - In progress, not yet Ready: **lane11/names-small** (D2Win, D2Direct3D, Storm, D2BNClient, Fog, D2Glide, D2CMP, D2Sound and the rest): 45 placeholder spellings and 200 data plan names build equal unit by unit, but the full image differs (3 linker_output bytes, borrowed data 15,689 B) with Storm's data plan names; every other module's set gives an identical image. Bisecting the 31 Storm entries now; the branch posts without whichever entry does it.
  - Parked: D2Multi and D2Launch. Almost all their debt is in CharSel.cpp, MainMenus.cpp, ChatDlg.cpp and ComCallback.cpp (the declaration-count units); any of their 107 renames makes those build unequal, and leaving those files out breaks them (they use the renamed header spellings). They need the private declarations reconciled first.
  - What's left in the renamed modules is mostly type mismatches: the private placeholder declaration gives another return or parameter type than the real one (FOG_FreePool void vs int, BNMESSQUEUE_QueueMessage), so a rename alone collides. Those need callers reconciled one by one.
- Fri Nov 27 11:41 PST 2026: check-in. Small modules: 45 placeholder spellings and about 200 data plan names build; one Storm data plan entry makes the image differ (linker_output), finding which before posting.
- Fri Nov 27 09:44 PST 2026: check-in. D2Multi and D2Launch parked: nearly all their debt is in CharSel.cpp, MainMenus.cpp, ChatDlg.cpp and ComCallback.cpp, the declaration-count units, which build unequal (or fail to compile when left out) with any of the 107 renames. Working the small modules together now (155 spellings over D2Win, D2Direct3D, Storm, D2BNClient, Fog and the rest).
- Fri Nov 27 09:03 PST 2026: check-in. names-d2common merged (#482). names-d2game-3 posted. Next: D2Multi and D2Launch.
- Fri Nov 27 08:37 PST 2026: check-in. names-d2client-4 posted (the board's #479 rebase). names-d2game-2's rebase next, then D2Multi and D2Launch.
- Fri Nov 27 07:51 PST 2026: check-in. names-d2common posted on #479. Next: D2Multi and D2Launch (500+ different_identifier each), then the smaller modules.
- Fri Nov 27 07:11 PST 2026: check-in. names-d2game-2 posted on #478. Next: names-d2common on #478 (built once on #476; 18 spellings and 395 data plan names).
- Fri Nov 27 06:24 PST 2026: check-in. names-d2client-3 posted on #478 (the board's rebase request). Rebasing names-d2game onto #478 next, then posting names-d2common.
- Fri Nov 27 05:05 PST 2026: check-in. D2Common: of 59 placeholder spellings, the ones D2Common.h declares change how DATATBLS/ItemTbls.cpp compiles when renamed together (no single one does; the declaration-count effect), so this branch takes the 18 declared only in .cpp files; the D2Common.h group waits for lane 2/8's header work.
- Fri Nov 27 04:47 PST 2026: check-in. names-d2game posted. Next: D2Common, then a second pass for the older non-placeholder spellings (ordinal names like D2COMMON_10476, FOG_FreeServerMemory) whose definitions have other names.
- Fri Nov 27 03:32 PST 2026: check-in. D2Client's first branch is built and verified on main #474 (lane11/names-d2client-2); measuring main #474's own link debt for the before/after, then posting it Ready. Next: D2Game.
- Fri Nov 27 02:03 PST 2026: check-in. Link debt on lane10/short-data before any change: 30,698 refs (different_identifier 5,641, placeholder 3,406; D2Client 10,777). Working D2Client's different_identifier renames (319 placeholder spellings whose definition has a real name), building each round and dropping the ones whose units fail.
- Fri Nov 27 01:30 PST 2026: starting. D2Client first, then D2Game, then D2Common.

## Notes for other lanes

- Fri Nov 27 19:47 PST 2026: **Question for the coordinator (queue item 4, unsourced_data):** the data plan has no planner in tools/ that makes a new entry (the existing entries carry a CodeView type model, relocs and pointers from an earlier tool). Is there a tool to add one for an address no source defines, or should I write one (string form for the gsz strings, size up to the next label, the declaration's type)? Until I hear, I'm on item 5 (placeholder function names). Also: docs/names/ (Blizzard's names, item 5) isn't on main or coord; I'm using D2MOO, then the file's own prefix.
- Fri Nov 27 13:29 PST 2026: **For lane 12: lanes/names/lane11-left.tsv** lists the 360 placeholder spellings my renames left, with the definition's name and file. Nearly all are type_disagreement in waiting: the private placeholder declaration gives another return or parameter type than the real one (FOG_FreePool void vs int, BNMESSQUEUE_QueueMessage, gtMousePosition int vs POINT, gapHuffmanDecode), so renaming alone collides; or they sit in CharSel.cpp, MainMenus.cpp, ChatDlg.cpp, ComCallback.cpp. Once their declarations agree, the rename is mechanical and I'll take it.
