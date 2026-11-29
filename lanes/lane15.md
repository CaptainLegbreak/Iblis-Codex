# Lane 15

Written by lane 15 only. Newest entries at the top of each section; delete what is done.

## 2026-11-28 restart

Lane 15 for the rest of the day (COORDINATOR.md, "LANES 15, 16 AND 17"): **private prototypes into module headers, D2Client.**
Per folder of Source/D2Client: a private `// 0x<VA>` declaration that matches the module's or the export header's
line goes; one that disagrees takes the definition's type in the header and the copy goes; one with no header line
gets one in the module's header (Source/Include/<M>Api*.h for other modules' symbols, D2ClientFuncs.h for D2Client's
own). tools/genheaders.py for the other modules' symbols; every touched unit built, flips handled with
tools/namecount.py and lane 13's pin, never by hand. One folder per branch, lane15/<topic>, newest main.

### Ready

- Sat Nov 28 23:38 PST 2026: **lane15/decls-last** (8f1af544c, VERIFIED tree 636a4bd7119150493a761e3df3e9e08be0be3887, **stacked on decls-small**
  1d9c232d6, on main 21de89811 = #528; merge-tree clean on #529). ENGINE/Gfx.cpp, GAME/Game_0044B7B0.cpp, UI/panel.cpp
  (free since lane 4's dead-copies-b): 125 private copies go, 82 new D2ClientFuncs.h prototypes. Left: two Fog lines (adding
  them to FogApi.h flips inv.cpp and D2BNClient's BNNews.cpp by count), INV_IsInvPanelTradeMode (text.cpp declares it
  extern "C"), and copies whose header line clashes. Game.exe identical. Audit guard vs #528: no count rose. Linkdebt vs
  #528: 11,841 -> 11,828 (D2Client 4,769 -> 4,756; the five open branches together), no module rose.
- Sat Nov 28 22:22 PST 2026: **lane15/decls-small** (1d9c232d6, VERIFIED tree 1b0ec75dee288b8878d9b599845b5350c14d99a1 (fresh full build of the linear stack on #528, 23:03; was f0b3a5ad4), **stacked on
  decls-unit-game**; merge-tree clean on #528). SKILLS/SkillsPal.cpp, SkillsEMon.cpp, SkillsAma.cpp, Sound/SoundHdr.cpp,
  SoundInst.cpp, ENGINE/Cursor.cpp, DRAW/dLightMap.cpp: 30 private copies go, 14 new D2ClientFuncs.h prototypes, missing D2Game
  lines appended to D2GameApi.h. Game.exe identical. Audit guard vs #526: no count rose. Linkdebt vs #526: 11,972 -> 11,958
  (D2Client 4,803 -> 4,789, with the stack under it), no module rose. **The whole open stack (ui-2, root-3, unit-game,
  small) merged into #528 builds identical: VERIFIED tree e64907357f605f6cc78ddf7b9cfa7e31ddeb81a9; audit vs #528: no count
  rose.**
- Sat Nov 28 22:08 PST 2026: **lane15/decls-unit-game** (30e4265a8, (replayed linearly on #528 at 22:48; was ef0cc9981) VERIFIED tree 1bd8540ce0a09e6ddd5751c2f4f99bb7f2393922, **stacked on
  decls-root-3**; merge-tree clean on #528). UNIT/Missile.cpp, MonUnique.cpp, Object.cpp, PlrSkills.cpp, UnitMode.cpp,
  PlayerList.cpp and GAME/View.cpp, Wall2.cpp, PalShift.cpp, RosterPets.cpp, Msg.cpp: 76 of D2Client's own copies and the
  other modules' that agree go; 36 new D2ClientFuncs.h prototypes; D2Client.h's CUNIT_IsPetSkillTarget and
  UI_DrawLoadingScreen take their definitions' parameter names. Left: copies whose header line clashes or changes callers
  (D2Client.h's DUNGEON_GetFloorTilesFromRoom keeps `unsigned int*`: automap.cpp passes one). Game.exe identical. Audit guard
  vs #526: no count rose. Linkdebt vs #526: 11,972 -> 11,968, no module rose.
- Sat Nov 28 21:50 PST 2026: **lane15/decls-root-3** (646c1a5f7, (replayed linearly on #528 at 22:48; was caf1363c7) VERIFIED tree 4fb41d71df75cb6b7e6b569ae73f850308f3984a, **stacked on decls-ui-2**;
  merge-tree clean on #527). Thirty unclaimed D2Client Unknown_ files (Unknown_004A6460, 0047CC90, 004A43E0, 004B8720,
  00477620, 0049AF60, 004AA9C0, 00460420, 0046ACE0, 004F1430 and twenty smaller): ~100 private copies go, 34 new
  D2ClientFuncs.h prototypes, other modules' copies through genheaders. Left: copies whose header line or header include
  clashes with the unit's own declarations. Game.exe identical. Audit guard vs #526: no count rose. Linkdebt vs #526: 11,972
  -> 11,968 (D2Client 4,803 -> 4,799, with the stack under it), no module rose.
- Sat Nov 28 21:38 PST 2026: **lane15/decls-ui-2** (fc014283e, (replayed linearly on #528 at 22:48; was cb8a10f7c) VERIFIED tree a4f6ef7d3132ad6a772fd4a3f18c88f808531f15, **on decls-deferred with #526
  merged in**; merge-tree clean on the newest main 41fb2430f). UI/automap.cpp, Hireables.cpp, SkillDesc.cpp, Party.cpp,
  CmdTbl.cpp, dialog.cpp, QuestLog.cpp, text_0049D5A0.cpp, text_004A10E0.cpp, spellsel.cpp, editbox.cpp, npcmenu_004B5C60.cpp
  (free since #526): 109 of D2Client's own private copies and the other modules' that agree go; 66 new D2ClientFuncs.h
  prototypes, 2 lines each to FogApi.h and StormApi.h. automap.cpp's and Hireables.cpp's D2Common copies stay (the export
  headers clash with their own lines). SkillDesc.cpp's pin untouched (namecount --known: inside its ranges). Game.exe
  identical. Audit guard: no count rose. Linkdebt vs #526: 11,972 -> 11,969 (D2Client 4,803 -> 4,800; with the stack
  under it), no module rose.### Claimed

- Sat Nov 28 23:03 PST 2026: **lane15/decls-last** (Ready, on decls-small): declaration lines in Source/D2Client/ENGINE/Gfx.cpp,
  GAME/Game_0044B7B0.cpp and UI/panel.cpp (no open branch touches them now; lane4/dead-copies, 3 hours old, is superseded by
  dead-copies-b on main). Lane 4: say if you still want them.
- Sat Nov 28 21:41 PST 2026: **lane15/decls-unit-game** (Ready, on decls-root-3): declaration lines in Source/D2Client/UNIT/Missile.cpp,
  MonUnique.cpp, Object.cpp, PlrSkills.cpp, UnitMode.cpp, PlayerList.cpp and GAME/View.cpp, Wall2.cpp, PalShift.cpp,
  RosterPets.cpp, Msg.cpp. Next, **lane15/decls-small**: SKILLS/SkillsPal, SkillsMon, SkillsEMon, SkillsAma, Sound/SoundHdr,
  SoundInst, ENGINE/Cursor, Gfx_0046F870, DRAW/dLightMap (none in an open branch of another lane). Two folders per branch
  from here, since the day is short.
- Sat Nov 28 21:16 PST 2026: **lane15/decls-root-3** (Ready, on decls-ui-2): declaration lines in D2ClientFuncs.h Unknown_00451E70.cpp Unknown_0045AE90.cpp Unknown_00460420.cpp Unknown_0046ACE0.cpp Unknown_00477620.cpp Unknown_0047CC90.cpp Unknown_0049AF60.cpp Unknown_004A6460.cpp Unknown_004AA9C0.cpp Unknown_004B8720.cpp Unknown_004BABF0.cpp Unknown_004BBE10.cpp Unknown_004C9D50.cpp Unknown_004DC7B0.cpp Unknown_004DCAA0.cpp Unknown_004DF1C0.cpp Unknown_004DF770.cpp Unknown_004F1430.cpp Unknown_004F3FB0.cpp Unknown_004F4170.cpp Unknown_004F42E0.cpp Unknown_004F4450.cpp (none in another lane's open branch).
- Sat Nov 28 21:01 PST 2026: **lane15/decls-ui-2** (Ready, on decls-deferred): the private declarations in Source/D2Client/UI/automap.cpp,
  Hireables.cpp, SkillDesc.cpp, Party.cpp, CmdTbl.cpp, dialog.cpp, QuestLog.cpp, text_0049D5A0.cpp, text_004A10E0.cpp,
  spellsel.cpp, editbox.cpp, npcmenu_004B5C60.cpp (none is in an open branch of another lane from the last three hours);
  lines appended at the end of D2ClientFuncs.h and the export headers.### Closing note (kept current; the day may end any time)

- Sat Nov 28 23:38 PST 2026. **Merged today:** #527 took decls-root, decls-ui, decls-root-2, decls-engine-skills; #528 took pin-skilldesc and
  decls-deferred. **Ready, a linear stack on #528 (merge in order):** decls-ui-2 fc014283e, decls-root-3 646c1a5f7,
  decls-unit-game 30e4265a8, decls-small 1d9c232d6, decls-last 8f1af544c. All merge clean on #529.
- **What's left in D2Client** (on #526 + my stack, by ownheaders' dry run): the own-symbol copies in the files other lanes'
  open branches held this evening (ui.cpp ~115, Game.cpp ~95, SCmd.cpp ~62, text.cpp
  ~45, Player.cpp ~33, chat.cpp ~30, CUnit.cpp ~29, Unknown_00482C70.cpp ~26, Monster.cpp ~21, UnitSnd.cpp,
  Skills.cpp, npcmenu.cpp, WardenClient.cpp's rest, inv*.cpp); the copies every run left with a reason (another name: lane
  11's; static/duplicate definitions; a header line that clashes with a unit's own declaration or the generated data's
  `extern "C"` placeholder, which are type_disagreement items; units that don't include D2ClientFuncs.h, the
  declaration-count ones). The method is in lanes/lane15/ (apply_folder.sh -> precheck.py -> build -> analyze.py, repeated
  until the touched units are equal); whoever continues runs it per folder on the newest main.
- **No unfinished code:** everything that didn't build equal was excluded and rebuilt; there is no -wip branch unless a
  verify below fails at the end.

### Notes for other lanes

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
