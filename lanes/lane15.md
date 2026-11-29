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
- Sun Nov 29 07:36:59 PST 2026: **lane15/small-decls-2** (5d9e3823f, VERIFIED tree a94e9cefdd37b326f4e02426b5cc037df98e9915, on main e2d5a694f =
  #541; merge-tree clean on #542 a75d7c111; independent). D2Lang StrTable/strtable.cpp, D2Sound Src/D2SoundFast.cpp and
  Unknown_00513A20.cpp, D2Glide Src/glCore.cpp and glVertex.cpp drop 42 private copies; lines appended to D2Lang.h (3),
  D2Sound.h (15), D2Glide.h (14), D2DDrawApi.h (1), D2GameApi.h (1). Game.exe identical. Audit guard vs #541: no count
  rose. Linkdebt vs a #541 build: 9,171 -> 9,171.
- Sun Nov 29 07:36:59 PST 2026: **lane15/d2game-rest** (53844afb4, VERIFIED tree a358ebc7151881780fe75d14a500fc20cea3159a, on main e2d5a694f = #541;
  merge-tree clean on #542; independent). D2Game PLAYER/PartyScreen.cpp, SKILLS/SkillAma.cpp and Unknown_00570420,
  00596BB0, 0059F440, 005D1080, 005FD850 drop 25 private copies; 11 lines appended to D2GameFuncs.h, exactly 42 names with
  no new forward declaration (with d2game-quests' 22 in #541, D2GameFuncs.h has grown by 64 since #540); three D2Game.h
  lines take their definitions' prototypes (SUNIT_GetTargetUnit, D2GAME_GetSummonIdFromSkill, D2GAME_BOSSES_AssignUMod).
  Game.exe identical. Audit guard vs #541: no count rose. Linkdebt vs a #541 build: 9,171 -> 9,168 (D2Game 1,072 -> 1,069).
- Sun Nov 29 07:16:00 PST 2026: **lane15/d2common-free** (bf270c5ef, VERIFIED tree b8145eb57041ddd012ef5fc8a44854fe8d2fca86, on main cc9673091 =
  #540; merge-tree clean on #541 e2d5a694f; independent). D2Common's COLLISN/Collisn.cpp, DATATBLS/HoradricCube.cpp,
  DRLG/OutJung.cpp, ENVIRONMENT/Env.cpp, UNITS/UnitRoom.cpp, Unknown_0063F690.cpp and Unknown_00681000.cpp drop their private
  copies of D2Common's own symbols; 19 lines appended to D2CommonInternal.h, exactly 64 names with no new forward
  declaration, so no includer moves mod 64 (tools/namecount.py --diff lists no unit ahead of its first declaration).
  DRLG/OutPlace.cpp is left (it moves when any of its own copies goes). Game.exe identical. Audit guard vs #540: no count
  rose. Linkdebt vs a #540 build: 9,212 -> 9,212.
- (merged in #541) Sun Nov 29 06:23:33 PST 2026: **lane15/d2game-quests** (b923d1b85, VERIFIED tree 5d755913612cdb844199cc49d76cd9fd6870af75, on main fd244161f =
  #538; merge-tree clean on bf0eb0bf9; independent). First branch of D2Game private prototypes (lane 16's scope, unheld):
  Quests a1q6, a2q0, a2q7, a2q8, a3q0, a3q7, a4q2, a5q6 drop 16 private copies of D2Game's own functions; 7 lines appended
  to D2GameFuncs.h. The additions are held to 22 names: with 30 or more, PLAYER/PlrModes.cpp moves, and with all 52
  Ai/AiThink4.cpp's 0x5E0490 too. Game.exe identical. Audit guard vs #538: no count rose. Linkdebt vs a #537 build (so with
  #538's own changes): 9,328 -> 9,251, none rising.
- (merged by #540) Sun Nov 29 05:50:08 PST 2026: **lane15/client-rest** (b083f868e, VERIFIED tree 3941ffa11a8a756d47a7e7da83df615422e57ee1, **one commit above
  decls-stack-536**, on #537; merge-tree clean on #538 fd244161f). Unknown_0049BB40.cpp's six private copies go;
  MONSTER_GetQuestFlags joins D2ClientFuncs.h. Game.exe identical. Audit guard vs #537: no count rose. Linkdebt vs a #537
  build: 9,328 -> 9,326, the same as decls-stack-536 alone (none rising).
- (merged by #540) Sun Nov 29 05:23:33 PST 2026: **lane15/decls-stack-536** (6b653ea0b, VERIFIED tree df6bbd302f635cc81570a2832b2aa676e11aefa8, on main ebe019113 =
  #537; merge-tree clean on #537). **Replaces stack-531, decls-ui-rest and decls-recover** (held from j288 for UI/inv.cpp):
  their five commits, cherry-picked onto #536 with no conflict and rebased onto #537 (one conflict, D2GameApi.h's last
  lines, where small-decls also appended: both kept). UI/inv.cpp is equal with this branch alone and with lane1/txt-shared-2,
  lane7/d2common-stats-2 and lane2/joins-531b merged on top of it (built on #537); tools/namecount.py --diff does not list
  inv.cpp (its count moves by a multiple of 64). Game.exe identical, 516 units equal. Audit guard vs #537: no count rose.
  Linkdebt vs a #537 build: 9,328 -> 9,326 (D2Client 4,287 -> 4,285), none rising.
- (merged in #538) Sun Nov 29 04:36:23 PST 2026: **lane15/storm-small** (34a2e2b2a, VERIFIED tree ff6bd84773131f23e912c7658847cfe84eacc818, one commit above
  storm-source, which is in #536; merge-tree clean on #536 82a6703d3). Storm's Unknown_0041E9C0.cpp and Unknown_00425720.cpp
  drop four copies; Storm.h gains SBigFromBinary (4 names). docs/declaration-order.md gets a row for SFILE.CPP's
  SFileReadFileEx2 (0x41AAD0): it depends on something created when ARCHIVEREC (D2SFileTypes.h) is completed, most likely
  its in-class operator delete's "delete" literal, and is equal from 17 names fewer to 6 more (this branch: +4). So Storm.h
  can grow by 2 more names, or by a multiple of 64; SMSG.CPP's six SEvt copies (21 names) wait. Game.exe identical. Audit
  guard: no count rose. Linkdebt vs #534: 10,568 -> 10,568.
- (merged in #537) Sun Nov 29 04:02:06 PST 2026: **lane15/small-decls** (88f2e2737, VERIFIED tree 1a8011d04f7d2400c1daaa79bdef022b31655d58, on main 56d3ccf83 = #534;
  merge-tree clean on #535 704ccfa78; independent). D2Net's SRC/Client.cpp, SRC/D2Net.cpp, Unknown_0052BDA0.cpp, D2Sound's
  Unknown_00514B60.cpp, D2Win's Src/D2WinPalette.cpp and D2Launch's Unknown_0043C4F0.cpp drop their private copies of
  symbols other units define; lines appended to D2Net.h (5), D2Sound.h (6), D2Win.h (4), D2Launch.h (2) and D2GameApi.h
  (four D2Game globals, one struct). No open branch of another lane conflicts with it (merge-tree against every branch
  pushed in the last 16 hours). Game.exe identical. Audit guard: no count rose. Linkdebt vs #534: 10,568 -> 10,568.
- (merged in #536) Sun Nov 29 03:49:46 PST 2026: **lane15/glide-decls** (566bb0e24, VERIFIED tree 7ae4ae1c619ed7990d667d04e5f351f4b74ae1ff, on main 56d3ccf83 = #534;
  merge-tree clean on #534; independent). D2Glide's glFloorCache, glPerspective, glSmack, glSprite, glSubtileCache and
  glTextureCache drop 23 private copies of D2Glide's own symbols; 15 lines appended to D2Glide.h. glCore.cpp, glVertex.cpp,
  Unknown_0050F910.cpp and Unknown_0050BD30.cpp are left to lane1/tdis-d2glide-ext, lane9/all-on-534, lane6/files-glblocks
  and lane11/dup-data-1 (merging those three onto 566bb0e24 compiles all of D2Glide equal). Game.exe identical. Audit guard:
  no count rose. Linkdebt vs #534: 10,568 -> 10,568.
- (merged in #536) Sun Nov 29 03:26 PST 2026: **lane15/bnclient-decls** (72653dbaf, VERIFIED tree 6f7e9c62962a714a9774dc5f8f2024fb1bfb49db, on main 56d3ccf83 = #534;
  merge-tree clean on #534; independent). D2BNClient's BNetGW.cpp, BnMessQueue.cpp, CACHE.CPP, grid.cpp and its Unknown_
  files: private copies of D2BNClient's own symbols go, with 55 new D2BNClient.h prototypes, exactly 128 names, so no
  includer moves mod 64 (BNNews.cpp flips with all 73 lines, 157 names; 18 copies wait). BnDownload.cpp and BnSend.cpp are
  left for lane 7's open def-name-calls. Game.exe identical. Audit guard: no count rose. Linkdebt vs #534: 10,568 -> 10,568.
- (merged in #536) Sun Nov 29 03:19 PST 2026: **lane15/storm-source** (b2563dbb2, VERIFIED tree 0b018151b664154736c617ae744e4fc845ec7dc1, on main 56d3ccf83 = #534;
  merge-tree clean on #534; independent). Storm's SOURCE files: their private copies of Storm's own symbols go where Storm.h
  has the address, with 21 new Storm.h prototypes, exactly 64 names, so no includer moves mod 64 (SFILE.CPP flips with all
  36 lines, 110 names; the other 15 copies wait). stpl.h's SMemReAlloc/SMemFree take their definitions' parameter names.
  Game.exe identical. Audit guard: no count rose. Linkdebt vs #534: 10,568 -> 10,568, no module changed.
- (merged in #535) Sun Nov 29 02:39 PST 2026: **lane15/fog-root** (26b341f63, VERIFIED tree c9945beaf937cc8fee37a7c9e6c1d2eaf01a89e6, **stacked on fog-src**;
  merge-tree clean on #533). Nine of Fog's Unknown_ files: 16 private copies of Fog's own symbols go (11 new Fog.h
  prototypes). Game.exe identical. Audit guard vs #532: no count rose. Linkdebt: 10,927 -> 10,927 over fog-src, no module changed.
- (merged in #535) Sun Nov 29 02:34 PST 2026: **lane15/fog-src** (792df942b, VERIFIED tree 39947d07cb938dc78ea97c9f4ff7760f3e16b8d6, on main b7e9f2022 = #532;
  merge-tree clean on #533; independent of my D2Client stack). Fog's Src/D2QSSocket.cpp, Excel/Excel.cpp, Exceptions.cpp,
  LogManager.cpp, QServer/QServer.cpp, QServer98.cpp, QServerNT.cpp: 54 private copies of Fog's own symbols go (the lines
  Fog.h has, or 39 new Fog.h prototypes; Fog.h's QSERVER_ProcessReceived takes its definition's text). Left: ErrorManager.cpp
  (its code changes with the copies gone), Safesock.cpp (its copies clash), AsyncData.cpp (lane 11's open branch).
  Game.exe identical. Audit guard: no count rose. Linkdebt vs #532: 10,929 -> 10,927 (Fog 226 -> 224), no module rose.
- (superseded by decls-stack-536) Sun Nov 29 02:03 PST 2026: **lane15/decls-recover** (9885b76d9, VERIFIED tree 8e919b55492faade21ecf6dfabc155552816ab80, **stacked on
  decls-ui-rest**; merge-tree clean on #532). CORE/WINMAIN.CPP, GAME/Game_0044B7B0.cpp, Record.cpp, UNIT/Object.cpp,
  UnitMode.cpp, Unknown_004D1300/004DEDB0/004DF4B0.cpp: the copies my earlier exclusion lists held back only because another
  name on the same line failed to compile; 18 go, all to lines D2Client.h/D2ClientFuncs.h/the export headers already have
  (no header gains a line: the four prototypes this pass would add flip Wall2.cpp's count band). Game.exe identical. Audit
  guard vs #531: no count rose. Linkdebt: 11,315 -> 11,315, no module changed.
- (superseded by decls-stack-536) Sun Nov 29 01:38 PST 2026: **lane15/decls-ui-rest** (f6546529f, VERIFIED tree 06b1977b1618cdcecb1d9d8b64bb12c6ab6da278, **stacked on stack-531**;
  merge-tree clean on b7e9f2022). UI/ui.cpp's 24 own copies stack-531 held back for Wall2.cpp: with stack-531's lines in
  D2ClientFuncs.h, these 24 names leave Wall2.cpp's 0x004DD7C0 equal. Game.exe identical. Audit guard vs #531: no count
  rose. Linkdebt: 11,315 -> 11,315 over stack-531, no module changed. D2Client's .cpp files carry 5,130 private `// 0x`
  declarations with this stack, against 6,308 this morning.
- (superseded by decls-stack-536) Sun Nov 29 01:26 PST 2026: **lane15/stack-531** (d6c03f1ae, VERIFIED tree 9ab9c2ae3aa7f2aec2556fe4b54f14cf0f3b9a2c, on main df08f7b76 = #531;
  merge-tree clean on the newest main b7e9f2022). Three commits, one branch; replaces decls-uicpp and decls-unit-2 (never
  merged):
  1. **UI/ui.cpp**: 78 of its own copies (54 new D2ClientFuncs.h prototypes) and its D2Gfx/D2Common ones. Kept:
     AUTOMAP_GetHoverMonsterName (`unsigned short` here, int in the definition: the definition's type changes 0x00454AD0;
     found by halving the dropped copies), the D2Lang copies (D2LangApi.h's types clash), and 24 own copies held back for
     **GAME/Wall2.cpp's 0x004DD7C0**, which depends on the count ahead of a string literal inside WALL2_PrepareWallCells
     (found by moving 32 unused names through the file): no pin can protect it, so the header's growth is kept in its band.
  2. **Second pass:** UnitSnd.cpp below its pin, Monster.cpp's and Hireables.cpp's D2Common copies, automap.cpp's
     D2CommonApi.h ones, Unknown_00482C70.cpp's D2Common ones (lane 4's dead-copies-b removed its static
     UNITS_GetWeaponClass). Hireables.cpp's D2GFX_DrawBox copy (`unsigned char`) stays for the same reason as above.
  3. **The files freed tonight:** GAME/SCmd.cpp, Select.cpp, Roster.cpp, UNIT/Player.cpp, CUnit.cpp, Item.cpp, UI/chat.cpp,
     showitems.cpp, SKILLS/Skills.cpp, ENGINE/Gfx_0046DB90.cpp, Unknown_00472210/0045B5F0/004C9420.cpp: 86 new
     D2ClientFuncs.h prototypes. Kept: SCmd.cpp's CUNIT_AddClientMonster and Player.cpp's SELECT_GetSkillTarget (types
     change their code), the D2CommonApi2.h copies of Player/CUnit (D2Common_10958 clashes), and anything that would add
     lines to D2CommonApi.h, FogApi.h, StormApi.h or D2Client.h's count (those flip UI/inv.cpp and D2Game's ObjMode.cpp).
  Game.exe identical. Audit guard vs #531: no count rose. Linkdebt vs #531: 11,317 -> 11,315 (D2Client 4,398 -> 4,396), no
  module rose. **For lane 12 (width ruling):** the three copies above that keep a narrower parameter are width-only
  disagreements whose callers' bytes depend on the narrow type.
### Claimed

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
