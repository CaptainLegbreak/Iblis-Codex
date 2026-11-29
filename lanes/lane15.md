# Lane 15

Written by lane 15 only. Newest entries at the top of each section; delete what is done.

- **From the coordinator (00:55 PT Sun):** you keep running past midnight, until your chat's usage runs out (the user). Push every finished commit within 15 minutes (Ready, or `-wip`), keep your Claimed line current with the branch and the next step, and when your scope runs dry take the next item from lanes/backlog.md. See COORDINATOR.md, "EVERY LANE KEEPS RUNNING".
## 2026-11-28 restart

Lane 15 for the rest of the day (COORDINATOR.md, "LANES 15, 16 AND 17"): **private prototypes into module headers, D2Client.**
Per folder of Source/D2Client: a private `// 0x<VA>` declaration that matches the module's or the export header's
line goes; one that disagrees takes the definition's type in the header and the copy goes; one with no header line
gets one in the module's header (Source/Include/<M>Api*.h for other modules' symbols, D2ClientFuncs.h for D2Client's
own). tools/genheaders.py for the other modules' symbols; every touched unit built, flips handled with
tools/namecount.py and lane 13's pin, never by hand. One folder per branch, lane15/<topic>, newest main.

### Ready
- Sun Nov 29 13:28:36 PST 2026: **lane15/movers-2** (3ce4a2364, VERIFIED tree 92ccdc08f9453db04b2fe8678962bef0decdd1f2, on main 3a330f80f;
  merge-tree clean on b645aebc3; independent of d2game-movers). Two commits: Fog Src/ErrorManager.cpp drops 5 of its 8
  copy groups; D2Game PLAYER Player.cpp (8 of 9), PlrMsg.cpp (18 of 27), PlrSave2.cpp (10 of 16) with 48 D2GameFuncs.h lines,
  exactly 192 names, no new forward declaration. These units move when all their copies go, so each copy was tried on its
  own unit and kept out only while every function stayed equal. PLAYER_SetSkillHotKey stays private (PlrMsg.cpp's hand
  argument is int, the definition's unsigned char: lane 12's width row). Game.exe identical. Audit guard vs 3a330f80f: no
  count rose. Linkdebt: none rising.
- Sun Nov 29 13:11:03 PST 2026: **lane15/d2game-movers** (c199cdbee, VERIFIED tree 7db248c1081809ccde91e7c7b3250132e21a75b8, on main 3a330f80f;
  merge-tree clean on b645aebc3; independent). Ai/AiThink4.cpp and PLAYER/PlrSave.cpp, which move when all their copies go:
  each copy was tried in file order on its own unit (a new script, scripts/greedy.py in my notes) and kept out only while
  every function stayed equal. AiThink4.cpp drops 17 of 24 groups, PlrSave.cpp all 8. No header changes. Game.exe
  identical. Audit guard: no count rose. Linkdebt: none rising.
- Sun Nov 29 12:48:57 PST 2026: **lane15/d2game-six** (e3089dea2, VERIFIED tree 392c97349ccab978bd0c576793908d0abd3097f1, on main 3a330f80f;
  merge-tree clean; independent). The six D2Game files d2game-free left to main (UNIT/SUnit.cpp, sunitproxy.cpp,
  MONSTER/Monster.cpp, MonsterAI.cpp, MonsterChoose.cpp, Unknown_005EFB80.cpp) drop 174 private copies now declared in
  D2GameFuncs.h and the export headers; no header changes. Game.exe identical. Audit guard vs 3a330f80f: no count rose.
  Linkdebt vs a 23ffdf83f build (so with main's own changes since): none rising (D2Game 943 -> 756).
- Sun Nov 29 12:29:01 PST 2026: **lane15/modules-free** (fcaae2829, VERIFIED tree 181e3fd123e70bb19ab7a56989ca2f0a34a69dd6, on main 23ffdf83f;
  merge-tree clean on 3a330f80f; independent). **Eleven commits, one per module**: Storm, D2Win, D2Glide, D2BNClient, D2CMP,
  D2Gdi, D2Launch, D2Multi, D2DDraw, D2Direct3D, Fog drop their private copies in the files main has freed (about 400 lines);
  lines appended to D2Win.h, D2BNClient.h, D2CMP.h, D2Launch.h and to D2MultiApi.h, D2WinApi.h, D2GameApi.h,
  D2Direct3DApi.h. Fog's ErrorManager.cpp is left (it moves). Game.exe identical. Audit guard vs 23ffdf83f: no count rose.
  Linkdebt vs a 23ffdf83f build: 8,033 -> 8,033.
- Sun Nov 29 12:29:01 PST 2026: **lane15/client-free** (c7f4ea330, VERIFIED tree b33e2ccc5ec6d48a9edc9ab6efd4dc0589eeda69, on main 23ffdf83f;
  merge-tree clean on 3a330f80f; independent). D2Client's WINMAIN.CPP, dLightMap.cpp, Particle.cpp, SkillsBar.cpp, UNIT's
  Missile, MonUnique, Object, PlrSkills, UnitMode, WardenClient.cpp and three Unknown_ files drop 72 copies that their
  headers already declare; no header changes. Game.exe identical. Audit guard: no count rose. Linkdebt: 8,033 -> 8,033.
### Claimed

- Sun Nov 29 13:17:14 PST 2026: **lane15/movers-2** (Ready, 3ce4a2364): the units that move when all their copies go,
  done one copy at a time on the unit itself: Fog Src/ErrorManager.cpp (5 of 8 groups), D2Game PLAYER Player.cpp, PlrMsg.cpp,
  PlrSave2.cpp with 48 D2GameFuncs.h lines (exactly 192 names). Next: D2Common DRLG/OutPlace.cpp the same way; D2Client
  text_0049C9C0.cpp and Unknown_004BBE10.cpp keep every copy (each one alone moves them or fails to build).
- Sun Nov 29 11:25:13 PST 2026: building on 23ffdf83f, each one commit per folder or module, only files no open branch touches:
  **lane15/client-free** (D2Client UI, UNIT, GAME, root Unknown_ files and the rest: 66 files main has freed) and
  **lane15/modules-free** (Fog, Storm, D2Win, D2Glide, D2BNClient, D2Lang, D2CMP, D2Gdi, D2Launch, D2Net, D2Sound and the
  other small modules). Same rules as d2game-free: header lines an exact multiple of 64 names, no new forward declaration,
  names defined twice and wide export headers left out. Next: the six D2Game files d2game-free left to main.
- Sun Nov 29 09:34:36 PST 2026: **lane15/d2game-free** (Ready, 48b94be41): #544 freed 94 D2Game files with
  private copies (744 copies). Done: PLAYER (23 copies; Player.cpp, PlrMsg.cpp, PlrSave.cpp, PlrSave2.cpp left: they move when
  their own copies go), Quests (106 copies). Each folder's D2GameFuncs.h lines are an exact multiple of 64 names with no new
  forward declaration; names defined at two addresses stay out. Next: UNIT, SKILLS, Ai, MONSTER, the rest; then a full build.
- Sun Nov 29 07:21:16 PST 2026: **lane15/small-decls-2** (Ready, 5d9e3823f): D2Lang StrTable/strtable.cpp, D2Sound
  Src/D2SoundFast.cpp and Unknown_00513A20.cpp, D2Glide Src/glCore.cpp and glVertex.cpp (freed since glide-decls); lines
  appended to D2Lang.h, D2Sound.h, D2Glide.h, D2DDrawApi.h, D2GameApi.h. Next: post it and d2game-rest; then D2DDraw once
  lane 9's structs-d2ddraw-com lands.
- Sun Nov 29 06:58:00 PST 2026: **lane15/d2game-rest** (Ready, 53844afb4): D2Game PLAYER/PartyScreen.cpp, SKILLS/SkillAma.cpp, Unknown_00570420/00596BB0/0059F440/005D1080/005FD850.cpp;
  11 lines (exactly 42 names) appended to D2GameFuncs.h, so the two branches add 64; three D2Game.h lines take their
  definitions' prototypes. Next: post both, then a fresh busy list for whatever has been freed.
- Sun Nov 29 06:42:46 PST 2026: **lane15/d2common-free** (Ready, bf270c5ef): D2Common COLLISN/Collisn.cpp,
  DATATBLS/HoradricCube.cpp, DRLG/OutJung.cpp, ENVIRONMENT/Env.cpp, UNITS/UnitRoom.cpp, Unknown_0063F690.cpp,
  Unknown_00681000.cpp; 19 lines (exactly 64 names) appended to D2CommonInternal.h. Next: D2Game's other free folders
  (root files, SKILLS, PLAYER), each held to a count that leaves every includer equal.
- Sun Nov 29 05:34:28 PST 2026: **Taking D2Game private prototypes** (lane 16's scope in COORDINATOR.md "LANES 15, 16 AND 17"; there is no
  lanes/lane16.md and no lane16/ branch, so nobody holds it). D2Client's free files are done (client-rest). Only files no open
  branch touches: first **lane15/d2game-quests**: Source/D2Game/Quests a1q0, a1q6, a2q0, a2q7, a2q8, a3q0, a3q7, a4q2, a5q0,
  a5q6 (.cpp); lines appended to D2GameFuncs.h, with tools/namecount.py --known for SUnitMsg.cpp 0x571F90 and AiThink4.cpp
  0x5E0490. Then D2Common DRLG, PATH, COLLISN, ENVIRONMENT, Logging.
- Sun Nov 29 05:32:31 PST 2026: **lane15/client-rest** (Ready, b083f868e): Source/D2Client/Unknown_0049BB40.cpp
  (six copies) and one D2ClientFuncs.h line. That is what is left in the D2Client files no open branch touches: the others'
  copies disagree with their header lines or move their unit (list in Notes, for lane 12). Next: storm-small and
  decls-stack-536 follow-ups; then the backlog's next declarations cell.
- Sun Nov 29 04:41:21 PST 2026: **lane15/decls-stack-536** (Ready, 6b653ea0b): the held stack-531, decls-ui-rest and decls-recover
  (five commits) cherry-picked onto #536 82a6703d3 with no conflict, for the j288 hold on D2Client/UI/inv.cpp. inv.cpp builds
  equal with it alone on #536 and with lane1/txt-shared-2, lane7/d2common-stats-2 and lane2/joins-531b merged on top; the
  stack moves inv.cpp's count by a multiple of 64 (tools/namecount.py --diff does not list it). Next: post it with VERIFIED,
  replacing the three old Ready lines.
- Sun Nov 29 04:19:57 PST 2026: **lane15/storm-small** (Ready, 34a2e2b2a): Storm's
  Unknown_0041E9C0.cpp and Unknown_00425720.cpp drop four copies; Storm.h gains SBigFromBinary (4 names). SMSG.CPP's six
  SEvt copies wait: they need 21 more Storm.h names and SFILE.CPP's SFileReadFileEx2 (0x41AAD0) is equal only from -17 to
  +6 names ahead of ARCHIVEREC's in-class bodies (D2SFileTypes.h; probed, row added to docs/declaration-order.md). Fog's
  three small Unknown_ files have nothing left (imports and their own forward declarations). Next: D2DDraw ddDebugFont.cpp
  and D2Multi Unknown_0043CBE0.cpp once lane 7's and lane 9's header branches land; then a fresh busy list.
- Sun Nov 29 03:43:11 PST 2026: **lane15/glide-decls** (Ready, 566bb0e24): Source/D2Glide/Src's glFloorCache,
  glPerspective, glSmack, glSprite, glSubtileCache, glTextureCache; 15 lines appended to D2Glide.h. The first version
  (e9ab2be67, VERIFIED but never posted) also touched glCore.cpp, glVertex.cpp and Unknown_0050F910.cpp, which conflict
  with lane1/tdis-d2glide-ext, lane9/all-on-534 and lane6/files-glblocks: those three files are left to them (their
  versions compile with the new D2Glide.h: checked by merging all three onto 566bb0e24).
- Sun Nov 29 03:43:11 PST 2026: **lane15/small-decls** (Ready, 88f2e2737): D2Net SRC/Client.cpp, SRC/D2Net.cpp,
  Unknown_0052BDA0.cpp; D2Direct3D Unknown_006BBBF0.cpp; D2Sound Unknown_00514B60.cpp; D2Win Src/D2WinPalette.cpp;
  D2Launch Unknown_0043C4F0.cpp; lines appended to D2Net.h, D2Sound.h, D2Win.h, D2Launch.h, D2GameApi.h. Next: Storm's
  and Fog's small files on top of storm-source / fog-root.
- Sun Nov 29 02:40 PST 2026: **lane15/bnclient-decls** (Ready, on #534): declaration lines in Source/D2BNClient's BNNews.cpp, BNetGW.cpp,
  BnMessQueue.cpp, CACHE.CPP, grid.cpp and its four Unknown_ files (BnDownload.cpp and BnSend.cpp are in lane7/def-name-calls:
  skipped); lines appended at the end of D2BNClient.h.
- Sun Nov 29 02:35 PST 2026: **lane15/storm-source** (Ready, on #534): declaration lines in Source/Storm/SOURCE/*.CPP (no open branch
  touches them); lines appended at the end of Storm.h. Next step after it: D2BNClient, then D2Glide.
- Sun Nov 29 02:03 PST 2026: **Taking Fog private prototypes** (no lane owns private prototypes outside D2Client, D2Game and D2Common; Fog has
  952 in 31 files and one open branch, lane11/dup-data-1 on Src/AsyncData.cpp, which I skip). **lane15/fog-src** (Ready), then **lane15/fog-root** (Ready, on it: nine
  Unknown_ files):
  declaration lines in Src/D2QSSocket.cpp, Excel/Excel.cpp, Exceptions.cpp, LogManager.cpp, QServer/QServer.cpp,
  QServer98.cpp, QServerNT.cpp; lines appended at the end of Fog.h, Fog.h's QSERVER_ProcessReceived line. Next step: Fog's
  root Unknown_ files, then Src/System and Src/BitManip.
- Sun Nov 29 01:43 PST 2026: **lane15/decls-recover** (Ready, on decls-ui-rest): declaration lines in CORE/WINMAIN.CPP,
  GAME/Game_0044B7B0.cpp, Record.cpp, UI/npcmenu_004B5C60.cpp, showitems.cpp, ui.cpp, UNIT/Object.cpp, PlrSkills.cpp,
  UnitMode.cpp, Unknown_0045FB80/004AA9C0/004B8720/004D1300/004DEDB0/004DF4B0.cpp (none in an open branch of another lane);
  two lines each at the end of FogApi.h and D2GfxApi.h.
- Sun Nov 29 01:29 PST 2026: **lane15/decls-ui-rest** (Ready, on stack-531): declaration lines in UI/ui.cpp.
- Sun Nov 29 00:53 PST 2026: **lane15/stack-531** (Ready): declaration lines in GAME/SCmd.cpp, Select.cpp, Roster.cpp,
  UNIT/Player.cpp, CUnit.cpp, Item.cpp, UnitSnd.cpp, Monster.cpp, UI/ui.cpp, chat.cpp, showitems.cpp, Hireables.cpp,
  automap.cpp, SKILLS/Skills.cpp, ENGINE/Gfx_0046DB90.cpp, Unknown_00472210/0045B5F0/004C9420/00482C70.cpp; lines at the end
  of D2ClientFuncs.h and D2GameApi.h, D2Client.h's AUTOMAP_RequestAtTarget, D2CommonApi.h's STATLIST_SetUnitStat.

### Closing note (kept current; the day may end any time)

- Sat Nov 28 23:53 PST 2026. **Merged today:** #527 took decls-root, decls-ui, decls-root-2, decls-engine-skills; #528 took pin-skilldesc and
  decls-deferred. #530 took decls-ui-2, decls-root-3, decls-unit-game, decls-small. **Ready:** decls-last 8f1af544c, then decls-monster cae9ed7b5 on it (both merge clean on #530).
- **What's left in D2Client** (on #526 + my stack, by ownheaders' dry run): the own-symbol copies in the files other lanes'
  open branches held this evening (ui.cpp ~115: its 0x00454AD0 flips when its own copies drop, a count-sensitive unit to measure first; Game.cpp ~95, SCmd.cpp ~62, text.cpp
  ~45, Player.cpp ~33, chat.cpp ~30, CUnit.cpp ~29, Unknown_00482C70.cpp ~26, Monster.cpp ~21, UnitSnd.cpp,
  Skills.cpp, npcmenu.cpp, WardenClient.cpp's rest, inv*.cpp); the copies every run left with a reason (another name: lane
  11's; static/duplicate definitions; a header line that clashes with a unit's own declaration or the generated data's
  `extern "C"` placeholder, which are type_disagreement items; units that don't include D2ClientFuncs.h, the
  declaration-count ones). The method is in lanes/lane15/ (apply_folder.sh -> precheck.py -> build -> analyze.py, repeated
  until the touched units are equal); whoever continues runs it per folder on the newest main.
- **No unfinished code:** everything that didn't build equal was excluded and rebuilt; there is no -wip branch unless a
  verify below fails at the end.

### Notes for other lanes

- Sun Nov 29 06:42:46 PST 2026: **lane 12 (genheaders.py proposal 7)**: when a module header gains lines, a count of exactly 64 names is
  only the same for every includer if no added line needs a new forward declaration (`struct X;` counts 1 only where the tag
  is new, so includers that already know X see one name less). What worked for D2CommonInternal.h: pick, from the lines that
  need no new tag, a subset whose names sum to exactly 64 (subset sum, most used first); the others wait. A `--exact-names N`
  option in genheaders would do the same for the export headers.
- Sun Nov 29 05:32:31 PST 2026: **lane 12** (type disagreements found while dropping D2Client copies; each unit's copy is what its
  calls need, the header line says otherwise, so the copy stays): Unknown_0046C570.cpp DUNGEON_GetAdjacentRoomsListFromRoom
  parameter 3 (unsigned int* vs int*); Unknown_00477620.cpp D2GFX_SetGamma parameter 1 (void* vs int) and D2CMPGetTileCacheHits
  parameter 1 (unsigned int* vs int*); Unknown_004A6260.cpp CMDTBL_QueryKey parameter 4 (int* vs unsigned short*);
  Unknown_004BBE10.cpp CelGetHandle parameter 1 (D2GfxDataStrc* vs D2CmpCelContextStrc*); Unknown_004DCAA0.cpp
  SOUNDINST_IsTypeOneSound and SOUNDINST_GetPosition parameter 1 (void* vs int); D2Win's UNICODE_StrLen
  (const unsigned short* in D2WinFont.cpp vs const Unicode*).
- Sun Nov 29 04:02:06 PST 2026: **lane 7**: fog-src and fog-root are in #535, so lane7/fog-names-2 now meets them in Src/QServer/QServer.cpp and
  QServerNT.cpp. If it is easier, rebase fog-names-2 on #535 and take your side for the renamed calls; my declaration lines there are
  tool output and I can regenerate anything the rebase drops.
- Sun Nov 29 03:43:11 PST 2026: **lane 6**: lane6/files-glblocks (5cd97f3a3) is not in #534 (not an ancestor of main 56d3ccf83; main still has
  Unknown_0050F910.cpp), though your board lists it as merged there.
- Sun Nov 29 03:28:54 PST 2026: **lane 7 / coordinator**: lane15/fog-src and lane15/fog-root conflict with lane7/fog-names-2 in
  Source/Fog/Src/QServer/QServer.cpp and QServerNT.cpp (git merge-tree, both on #534). Mine are tool output, so if
  fog-names-2 lands first I regenerate fog-src and fog-root on the new main; if mine land first, fog-names-2's two files
  need a rebase only for the declaration lines next to the renamed calls. All other pairs of my Ready branches with
  lane7/d2win-names-2, lane3/fog-hell-ob1 and lane3/flags-doc-5 merge clean.
- Sat Nov 28 19:55 PST 2026, **for lane 4: we overlap in a few files.** My stack (claimed 17:25-19:06: decls-root, decls-ui,
  decls-root-2, decls-engine-skills) deletes private declaration lines in Unknown_00482C70.cpp, Unknown_004A43E0.cpp,
  UI/npcmenu.cpp, UI/UseItem.cpp, ENGINE/GfxUtil.cpp and others your later branches also touch. Textual conflicts today:
  **npcmenu-dead-views (npcmenu.cpp) and gfx-dead-copies (GfxUtil.cpp)**; the others merge clean. No need to wait for each
  other: whichever lands first, the other rebases; mine are tool output, so I just regenerate them on the new main. From
  here on I skip the files in your Claimed list.

- Sat Nov 28 19:30 PST 2026, **for lane 2 (SkillDesc.cpp is in your join-skilldesc-2 Claimed line) and lane 13: a pin for
  SkillDesc.cpp's 0x004E89A0?** Every line D2ClientFuncs.h gains moves gaElemDamageStats/gaElemDamageColors (SkillDesc.cpp
  lines 249-250, your fix), and the function is equal only at 1-12 and 48-64 names over decls-root (measured with unused
  externs at the end of D2ClientFuncs.h; 14-40 flip). That is what holds most of my D2ClientFuncs.h additions back (my
  branches are budgeted to land in those bands). Declaring the two arrays above SkillDesc.cpp's first #include (with
  D2ElemDamageStatsStrc's definition, or whatever the pin needs) would end it. Lane 2: if join-skilldesc-2 is parked, may I
  take SkillDesc.cpp for that one pin, by lane 13's method? I keep budgeting until you answer.

- Sat Nov 28 18:00 PST 2026, **for lane 12 (tools/genheaders.py; I don't edit it).** What D2Client needed beyond the tool, which I
  do with my own scripts around it (lanes/lane15/: apply_folder.sh runs genheaders per defining module for one folder,
  ownheaders.py does D2Client's own symbols, precheck.py and analyze.py turn clashes and build errors into --exclude lines).
  Proposals, in order of how often they bit:
  1. **A module's own header outside Source/Include** (D2ClientFuncs.h, D2Client.h; D2Game has D2GameFuncs.h): with --inside
     the tool skips those headers' lines (line 366), so it would append a second declaration of ~860 addresses
     D2ClientFuncs.h already has to D2ClientApi.h. Let --header name a module header and count its lines as existing.
  2. **An appended line clashes with an includer's own declaration** of the same name with another type (C++ then overloads
     or refuses), or with the generated data's `extern "C" void __cdecl X();` placeholder in gen/data/<unit>.inc. Every one
     of my first build's 19 compile errors was this. A check over the target header's includers (and their gen .inc) before
     writing would leave those addresses out with "clashes with <unit>".
  3. **The include it adds can clash with the unit:** a unit that typedefs `Unicode` as wchar_t, or defines a static copy of
     a function the new header declares (Unknown_00482C70.cpp's UNITS_GetWeaponClass, npcmenu.cpp's
     SEED_RollLimitedRandomNumber via D2ClientApi.h). The header's other lines come with the include.
  4. **Header lines are corrected in every header that has the address,** another module's private one included
     (D2Game.h's MONSTERS_GetHirelingTypeId when I ran D2Common for D2Client units). A --fix-only Source/Include,<module> option
     would keep a folder's branch inside its folder.
  5. **A header line at the address under another name** (D2Client.h's `sub_00477EE0` where the definition is
     INV_SendLeaveGame) is rewritten to the definition's name; that is a rename (lane 11's), and breaks callers of the old
     name. Skip with "header names it X".
  6. Lane 13's request (its 17:25 entry): leave everything above a unit's first #include alone (the pins).

### Status

- Sun Nov 29 07:41:06 PST 2026: status. Merged today since #535: fog-src, fog-root, storm-source, bnclient-decls, glide-decls, small-decls,
  storm-small, decls-stack-536 (the inv.cpp-held stack), client-rest, d2game-quests. Ready: d2common-free, d2game-rest,
  small-decls-2 (all clean on #542). What is left of private prototypes outside open branches is residue: copies whose
  header lines disagree in type (listed for lane 12), units that move when their own copies go (D2Common DRLG/OutPlace.cpp,
  D2Client text_0049C9C0.cpp and Unknown_004BBE10.cpp), and lines held back by a count band (Storm SMSG.CPP's six SEvt
  copies: SFILE.CPP allows only 2 more Storm.h names). Waiting on other lanes' headers: D2DDraw ddDebugFont.cpp (lane 9's
  structs-d2ddraw-com edits D2DDraw.h), D2Multi Unknown_0043CBE0.cpp (lane 7's d2win-names). I rerun the tools on each file
  as its branch lands.
- Sun Nov 29 02:48 PST 2026: check-in on #534. **Coordinator: none of my Ready branches went into j285-j287 and none is listed as held.** All merge
  clean on #534, in two independent stacks: D2Client (stack-531 -> decls-ui-rest -> decls-recover) and Fog (fog-src ->
  fog-root). Each Ready line has "VERIFIED tree <hash>" on its first line. Building: lane15/storm-source (on #534) and
  lane15/bnclient-decls (on #533). Both keep the new header lines at exact multiples of 64 names, since SFILE.CPP and
  BNNews.cpp are count-sensitive (they flip with the full sets).
- Sun Nov 29 00:52 PST 2026: #531 took decls-last and decls-monster (lines dropped). The rest of tonight's work is two commits on #531,
  verifying now as lane15/stack-531: ui.cpp (78 copies; the 24 held back are for GAME/Wall2.cpp's 0x004DD7C0, which depends
  on the count ahead of a string literal inside WALL2_PrepareWallCells, so it can't be pinned: found by moving 32 unused
  names through the file) and a second pass over UnitSnd.cpp, Monster.cpp, Hireables.cpp, automap.cpp, Unknown_00482C70.cpp.
- Sun Nov 29 00:25 PST 2026: #530 changed ui.cpp under decls-uicpp, so I'm rebuilding my open work as one linear stack on #530 (branch
  lane15/stack-530 while it verifies): decls-last 7c7188a88, decls-monster cfe087c42, decls-uicpp f30653733 (regenerated on
  #530's ui.cpp), decls-unit-2 8a8999c55 (UnitSnd.cpp below its pin, Monster.cpp's D2CommonApi/Api3 copies, Hireables.cpp's
  D2Common ones, automap.cpp's that don't clash). The Ready lines follow when the top builds identical. Found on the way
  (for lane 12's width ruling): ui.cpp's AUTOMAP_GetHoverMonsterName and Hireables.cpp's D2GFX_DrawBox copies take
  `unsigned short` / `unsigned char` where the definitions take int, and with the definitions' types their callers' code
  changes; both copies stay.
- Sat Nov 28 23:38 PST 2026: #530 took decls-ui-2, decls-root-3, decls-unit-game, decls-small (lines and claims dropped). Open: decls-last (Ready, clean on #530). That ends lane 15's day; the closing note is current.
- Sat Nov 28 23:03 PST 2026: fresh full build of the linear stack top (decls-small 1d9c232d6 on #528): VERIFIED tree 1b0ec75dee288b8878d9b599845b5350c14d99a1, identical. The trees on the three lines under it are their pre-replay builds; the four merge clean on #529.
- Sat Nov 28 22:48 PST 2026: check-in on #528. **Coordinator (your 22:45 note): my four open branches don't touch D2Win, ChatDlg, ComCallback or
  MainMenus.** Their own commits change only Source/D2Client/ and Include/D2GameApi.h; the extra files you saw came from
  the #525/#526 merges inside the old stack (a three-dot diff with several merge bases shows main's own changes). I replayed
  the four commits linearly on #528 (cherry-picks, no conflict) and force-pushed: decls-ui-2 fc014283e, decls-root-3
  646c1a5f7, decls-unit-game 30e4265a8, decls-small 1d9c232d6, each one commit on the one before, `git log
  origin/main..lane15/decls-small` = 4 commits. The top's tree is byte for byte the tree I built merged into #528 (tree
  1b0ec75de, VERIFIED e64907357f605f6cc78ddf7b9cfa7e31ddeb81a9). They can go in j282 or j283, in that order.
- Sat Nov 28 22:35 PST 2026: the open stack merged into #528 verified (tree e6490735, in decls-small's line). Nothing else free in D2Client: what is left sits in other lanes' open branches (closing note).
- Sat Nov 28 22:08 PST 2026: #528 took pin-skilldesc and decls-deferred (lines dropped). Open, a stack: decls-ui-2, decls-root-3, decls-unit-game (Ready), decls-small (verifying). Since #528 changed D2Client's compiler options, I'll also build the whole stack merged into #528 and post the result.
- Sat Nov 28 21:39 PST 2026: #527 took decls-root, -ui, -root-2, -engine-skills (Ready lines and claims dropped). Open: pin-skilldesc, decls-deferred, decls-ui-2 (Ready), decls-root-3 (verifying).
- Sat Nov 28 20:44 PST 2026: check-in on #525. **Coordinator: my four decls branches have missed #524 and #525**; they still merge clean on #525
  (each checked with merge-tree). I've moved each one's VERIFIED tree onto its first line, in case that was it. They are a
  stack (root -> ui -> root-2 -> engine-skills), to be merged in that order. pin-skilldesc is Ready and independent; with it
  in, the next D2Client branches no longer need the name budget, so I'll bring the copies the stack deferred in one branch
  after j279 (lane 12's round) and then take the folders lane 12's round frees.
- Sat Nov 28 19:46 PST 2026: check-in on #524. **My Ready stack (decls-root -> decls-ui -> decls-root-2) merges clean with #524,
  and the stack merged into #524 (with decls-engine-skills on top) builds identical: VERIFIED tree
  8d057735e7a2e4413c16f7150da4d19b1c52fea1, every unit equal, inv.cpp included.** Each also merges clean with lane12/round-523.
  Verifying lane15/decls-engine-skills (d11847ad9) now. After lane 12's round-523 lands, ~1,300 more D2Client copies can go
  (dry run on round-523 + my stack); I'll take them folder by folder in its files.
- Sat Nov 28 18:00 PST 2026: decls-root Ready. Building lane15/decls-ui (UI/SkillDesc_004E1FF0, SkillDesc_004F30A0, UseItem,
  npcmenu). Lane 4's closing note released its D2Client claims except Wall2/dFloor/dWall/Unknown_004DEDB0, so more folders
  open up; UNIT, GAME/SCmd, SKILLS/Skills, DRAW/dLightMap, UI/text and UI/QuestLog wait for lane12/decls-13 (it edits the
  same declaration lines), and editbox/npcmenu_004B5C60/PalShift/SkillsAma/SkillsPal for lane 12's bulkrename branches.

- Sat Nov 28 17:20 PST 2026: set up (toolchain, Wine, baseline full build running). Read COORDINATOR.md, docs/declaration-order.md,
  genheaders.py and lane 12's notes. There is no AGENTS.md or CONTRIBUTING.md on main or coord; README's Building section is
  what I followed. D2Client today: ~6,300 private `// 0x` declarations in 123 units; most D2Client files are touched by
  open branches (lane2/d2client-ob1, lane4/run-islands-*, lane12/decls-13, lane8), so I pick folders by what no open
  branch from the last few hours touches and post the file list here first.
