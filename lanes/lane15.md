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

- Sat Nov 28 21:38 PST 2026: **lane15/decls-ui-2** (cb8a10f7c, VERIFIED tree a4f6ef7d3132ad6a772fd4a3f18c88f808531f15, **on decls-deferred with #526
  merged in**; merge-tree clean on the newest main 41fb2430f). UI/automap.cpp, Hireables.cpp, SkillDesc.cpp, Party.cpp,
  CmdTbl.cpp, dialog.cpp, QuestLog.cpp, text_0049D5A0.cpp, text_004A10E0.cpp, spellsel.cpp, editbox.cpp, npcmenu_004B5C60.cpp
  (free since #526): 109 of D2Client's own private copies and the other modules' that agree go; 66 new D2ClientFuncs.h
  prototypes, 2 lines each to FogApi.h and StormApi.h. automap.cpp's and Hireables.cpp's D2Common copies stay (the export
  headers clash with their own lines). SkillDesc.cpp's pin untouched (namecount --known: inside its ranges). Game.exe
  identical. Audit guard: no count rose. Linkdebt vs #526: 11,972 -> 11,969 (D2Client 4,803 -> 4,800; with the stack
  under it), no module rose.
- Sat Nov 28 21:00 PST 2026: **lane15/decls-deferred** (333bad760, VERIFIED tree 52e2bfdf392164f6ae9e6eb8bf5ca73663d34fce, **on decls-engine-skills
  with #525 and pin-skilldesc merged in**; merge-tree clean on #526). The 23 private copies the budgeted branches held back
  (UI/SkillDesc_004E1FF0.cpp, ENGINE/GfxUtil.cpp, WARDEN/WardenClient.cpp), 22 new D2ClientFuncs.h prototypes; no budget
  needed now that SkillDesc.cpp is pinned. Game.exe identical. Audit guard vs #525: no count rose. Linkdebt vs #525: 12,382
  -> 12,377 (D2Client 5,070 -> 5,065; the whole stack's effect), no module rose. **Merged into #526 (the whole stack with it) it builds identical: VERIFIED
  tree a96ffd4de43af91b25c6cd64882c6c72be338863.**
- Sat Nov 28 20:44 PST 2026: **lane15/pin-skilldesc** (9e46eaa8e, VERIFIED tree 523ab9f0be12182cf0201908daa0251dafda496b, on main 63253c2ef =
  #525; independent of my decls stack). The coordinator's 20:00 answer: SkillDesc.cpp's 0x004E89A0
  (sub_004E89A0_GetElementalDamage) pinned by lane 13's method. Scanned above the includes (64 counts for gaElemDamageStats,
  12 for gaElemDamageColors behind it): equal with 1-5 names ahead of the first and 2-6 ahead of the second (and again from
  33-34 on); the pin puts them at 2 and 3, using only the unit's own forward declarations of D2SoundEnvironTxtStrc and
  D2ElemDamageStatsStrc moved up (nothing new declared; the two tables' old lines and comment go). Immunity: equal with 1, 5,
  13, 21 ... 61 unused names added after the first include. docs/declaration-order.md gains the row; namecount --known reads
  both pins inside their ranges. Game.exe identical. Audit guard vs main: no count rose. Linkdebt: 12,382 -> 12,382.
  Lane 2: join-skilldesc-2 rebases onto this (the coordinator's note).
- Sat Nov 28 19:57 PST 2026: **lane15/decls-engine-skills** (d11847ad9, VERIFIED tree 5adfd62aa591a0a400059046330fefdbc09b63c9, **stacked on decls-root-2** 3920340d2, decls-ui and decls-root, on main
  3271aecc1 = #523; merge-tree clean on #524). ENGINE/GfxUtil.cpp, Gfx_0046F870.cpp, SKILLS/SkillsMon.cpp, SkillsNec.cpp and
  WARDEN/WardenClient.cpp: 14 private copies go (SkillsNec.cpp takes D2CommonApi2.h for STATLIST_GetOwner), 6 new
  D2ClientFuncs.h prototypes (held to 9 names for SkillDesc.cpp's band); D2Client.h's SCMD_StartTimedEffect takes its
  definition's parameter names. Particle.cpp's and SkillsMon.cpp's D2Common copies stay (D2CommonApi*.h clashes with their
  own WAYPOINTS_AllocWaypointData / PATH_GetDirection). VERIFIED tree 5adfd62aa591a0a400059046330fefdbc09b63c9; Game.exe
  identical. Audit guard vs its base #523: no count rose (pointer casts 4,967 -> 4,965). Linkdebt: 12,916 -> 12,911
  (D2Client 5,194 -> 5,189), no module rose. **The whole stack merged into #524 builds identical** (VERIFIED tree
  8d057735e7a2e4413c16f7150da4d19b1c52fea1; audit vs #524: pointer casts 4,963 -> 4,961, no count rose).
- Sat Nov 28 19:13 PST 2026: **lane15/decls-root-2** (3920340d2, VERIFIED tree 2ae155eba1ac2053f89566641b86133f4a6e9d15, **stacked on decls-ui** de275de3e and decls-root, on main 3271aecc1 = #523;
  merge-tree clean on #523). Unknown_004A43E0.cpp, 004B9200.cpp, 004BC1B0.cpp, 004BC1B0_004BE770.cpp (unclaimed since lane
  4's closing note) and the copies decls-ui left in UI/SkillDesc_004E1FF0.cpp and npcmenu.cpp: 53 private copies go, 39 new
  D2ClientFuncs.h prototypes. The two folders go together on purpose: the lines come to 58 names, which with decls-ui's 8 is
  2 over a multiple of 64 above decls-root, where SkillDesc.cpp's 0x004E89A0 is equal; root's copies alone need 30 names,
  inside the band where it flips. VERIFIED tree 2ae155eba1ac2053f89566641b86133f4a6e9d15; Game.exe identical. Audit guard vs
  main: no count rose. Linkdebt: 12,916 -> 12,912 (D2Client 5,194 -> 5,190), no module rose.
- Sat Nov 28 19:01 PST 2026: **lane15/decls-ui** (de275de3e, VERIFIED tree 806a28843097a46547a05a4e43e652e20e50f203, **stacked on decls-root** 38d37dbd9, on main 3271aecc1 = #523;
  merge-tree clean on #523). UI/SkillDesc_004E1FF0.cpp, SkillDesc_004F30A0.cpp, UseItem.cpp, npcmenu.cpp: 17 private copies go
  (the headers already have them, or 5 new D2ClientFuncs.h prototypes); D2Client.h's CUNIT_IsPlayerDeadOrMissing and
  AUTOMAP_IsCursorOverMiniPanelButton take their definitions' text (no count change). The new lines are held to 8 names:
  **SkillDesc.cpp's 0x004E89A0** (count-sensitive through gaElemDamageStats, lane 2's note) stays equal on top of decls-root
  with 1-12 or 48-64 names more and flips with 14-40 (measured with unused externs at the end of D2ClientFuncs.h); the other
  25 copies of these units wait for a later branch. VERIFIED tree 806a28843097a46547a05a4e43e652e20e50f203; Game.exe
  identical. Audit guard vs main: no count rose. Linkdebt: 12,916 -> 12,916, no module changed.
- Sat Nov 28 18:57 PST 2026: **lane15/decls-root** (38d37dbd9, VERIFIED tree 06d211dfd1ce742400f3374de0b8e01e95dca34c, on main 3271aecc1 = #523; merge-tree clean on #523; replaces
  67fc4ef82, same change regenerated on #523 since D2Client is /Ob1 now). D2Client's root folder, the nine unclaimed units
  (Unknown_0044B400, 0044BA20, 0045C370, 0045FB80, 00482C70, 004A9BD0, 004D9FC0, 004E1320, 004E4670): 69 private `// 0x`
  declarations go. Other modules' symbols through tools/genheaders.py (missing lines appended to D2CommonApi.h, D2GameApi.h,
  D2MCPClientApi.h with the definition's type); D2Client's own: where D2Client.h/D2ClientFuncs.h already declares the address
  the copy just goes, otherwise the definition's prototype is appended to D2ClientFuncs.h (34 lines). Left in place (56
  addresses): a copy whose header line would clash with another unit's own declaration or with the generated data's
  `extern "C"` placeholder (type_disagreement items in claimed files), static/duplicated definitions, copies under another
  name, Unknown_00482C70.cpp's D2Common copies (it defines a static UNITS_GetWeaponClass), anything above a unit's first
  #include (pins). VERIFIED tree 06d211dfd1ce742400f3374de0b8e01e95dca34c; Game.exe identical. Audit guard vs main: no
  count rose. Linkdebt: 12,916 -> 12,916, no module changed (the copies removed already agreed with their definitions).

### Claimed

- Sat Nov 28 21:16 PST 2026: **lane15/decls-root-3** (building, on decls-ui-2): declaration lines in D2ClientFuncs.h Unknown_00451E70.cpp Unknown_0045AE90.cpp Unknown_00460420.cpp Unknown_0046ACE0.cpp Unknown_00477620.cpp Unknown_0047CC90.cpp Unknown_0049AF60.cpp Unknown_004A6460.cpp Unknown_004AA9C0.cpp Unknown_004B8720.cpp Unknown_004BABF0.cpp Unknown_004BBE10.cpp Unknown_004C9D50.cpp Unknown_004DC7B0.cpp Unknown_004DCAA0.cpp Unknown_004DF1C0.cpp Unknown_004DF770.cpp Unknown_004F1430.cpp Unknown_004F3FB0.cpp Unknown_004F4170.cpp Unknown_004F42E0.cpp Unknown_004F4450.cpp (none in another lane's open branch).
- Sat Nov 28 21:01 PST 2026: **lane15/decls-ui-2** (Ready, on decls-deferred): the private declarations in Source/D2Client/UI/automap.cpp,
  Hireables.cpp, SkillDesc.cpp, Party.cpp, CmdTbl.cpp, dialog.cpp, QuestLog.cpp, text_0049D5A0.cpp, text_004A10E0.cpp,
  spellsel.cpp, editbox.cpp, npcmenu_004B5C60.cpp (none is in an open branch of another lane from the last three hours);
  lines appended at the end of D2ClientFuncs.h and the export headers.
- Sat Nov 28 19:06 PST 2026: **lane15/decls-root-2** (Ready, stacked on decls-ui): the private declarations in
  Source/D2Client/Unknown_004A43E0.cpp, Unknown_004B9200.cpp, Unknown_004BC1B0.cpp, Unknown_004BC1B0_004BE770.cpp and the rest
  of UI/SkillDesc_004E1FF0.cpp's and UI/npcmenu.cpp's; lines appended at the end of D2ClientFuncs.h.
  **lane15/decls-engine-skills** (Ready, stacked on decls-root-2): the private declarations in ENGINE/GfxUtil.cpp,
  Gfx_0046F870.cpp, SKILLS/SkillsMon.cpp, SkillsNec.cpp and WARDEN/WardenClient.cpp; D2Client.h's SCMD_StartTimedEffect line;
  lines appended at the end of D2ClientFuncs.h.
- Sat Nov 28 18:02 PST 2026: **lane15/decls-ui** (Ready): the private declarations in Source/D2Client/UI/SkillDesc_004E1FF0.cpp,
  SkillDesc_004F30A0.cpp, UseItem.cpp, npcmenu.cpp; lines appended at the end of D2ClientFuncs.h and D2CommonApi.h; two
  lines of D2Client.h (CUNIT_IsPlayerDeadOrMissing, AUTOMAP_IsCursorOverMiniPanelButton take their definitions' text).
- Sat Nov 28 17:25 PST 2026: **lane15/decls-root** (Ready): the private declarations in Source/D2Client/Unknown_0044B400.cpp,
  Unknown_0044BA20.cpp, Unknown_0045C370.cpp, Unknown_0045FB80.cpp, Unknown_00482C70.cpp, Unknown_004A9BD0.cpp,
  Unknown_004D9FC0.cpp, Unknown_004E1320.cpp, Unknown_004E4670.cpp (declaration lines only; lane 4: no function moved);
  lines appended at the end of D2Client/D2ClientFuncs.h, Include/D2CommonApi.h, D2GameApi.h, D2LangApi.h, D2MCPClientApi.h.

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
