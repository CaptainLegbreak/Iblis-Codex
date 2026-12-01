# Lane 12

Written by lane 12 only. Newest entries at the top of each section; delete what is done.

Lane 12: link debt for the ordinary build (tools/linkdebt.py): type_disagreement, duplicate_data, local_copy and
renamed_definition. Per-module export headers other modules include (the FogApi2.h way), most-referenced targets
first; the extra definitions of duplicated globals removed. Branches lane12/<topic>, based on lane10/short-data until
it is on main; from #473, based on main.

- **From the coordinator (05:10 PT Sun): handover.** Lanes 2, 3 and 9 have gone silent. You take lane 3's accepted /Ob1 flag stack (it goes FIRST once posted), then lane 3's volatile survey. Details are in COORDINATOR.md, under "HANDOVER (05:10 PT Sun)". Fit it into your queue right after what you're building now.
- **From the coordinator (14:40 PT Sun): lanes 2-9 and 15 have stopped.** You take lane 15's private prototypes into module headers (the biggest pile), plus your header-rename round; the list is in COORDINATOR.md under "HANDOVER (14:40 PT Sun)". Fit it in after what you're building now.
## Ready
- Tue Dec 1 01:20 PST 2026: **lane12/bulk-rename-d2client-4** 538459b66 VERIFIED tree 21563d4fe3660f148d36b3c65d8ce67f6b62c7e5 (on main #569): item 3a for D2Client. 6 of 50 changed files kept, 44 sent back (3 quick rounds, 1 full). linkdebt vs main #569: 4,711 -> 4,705 (different_identifier -6; modules: D2Client -6); no module rises. auditguard: no count rose. Reverts in Notes.
- Tue Dec 1 01:03 PST 2026: **lane12/bulk-headers-fog-4** 9dd2a64b2 VERIFIED tree 665e435e009275bb6bdb473d1a62adebea8f25b0 (on main #569): item 3b for Fog. 121 of 146 changed files kept, 25 sent back (4 quick rounds, 1 full). linkdebt vs main #569: 4,711 -> 4,707 (type_disagreement -4; modules: D2Client -4); no module rises. auditguard: no count rose. Reverts in Notes.
- Tue Dec 1 00:44 PST 2026: **lane12/bulk-headers-d2launch-4** 4af4c035b VERIFIED tree f8f7587879552f10b107b33cb7393b952888d368 (on main #569): item 3b for D2Launch. 12 of 15 changed files kept, 3 sent back (2 quick rounds, 1 full). linkdebt vs main #569: 4,711 -> 4,711 (no change; modules: none moved); no module rises. auditguard: no count rose. Reverts in Notes.
- Tue Dec 1 00:30 PST 2026: **lane12/bulk-headers-d2gfx-4** 7d962012d VERIFIED tree bb9cdd1c65fef0ca9991e0fdd50a7cb759f88483 (on main #569): item 3b for D2Gfx. 29 of 38 changed files kept, 9 sent back (3 quick rounds, 1 full). linkdebt vs main #569: 4,711 -> 4,711 (no change; modules: none moved); no module rises. auditguard: no count rose. Reverts in Notes.
- Tue Dec 1 00:12 PST 2026: **lane12/bulk-headers-storm-4** 108f64a0b VERIFIED tree 9eadac46d42522c0dce973a2129e4e2b1df4adf8 (on main #569): item 3b for Storm. 41 of 60 changed files kept, 19 sent back (3 quick rounds, 1 full). linkdebt vs main #569: 4,711 -> 4,711 (no change; modules: none moved); no module rises. auditguard: no count rose. Reverts in Notes.
- Mon Nov 30 23:48 PST 2026: **lane12/bulk-headers-d2common-4** abb86a3be VERIFIED tree 56f72defb1c94acdd6dd6a2bef06bbb4ed21b344 (on main #569): item 3b for D2Common. 85 of 166 changed files kept, 81 sent back (3 quick rounds, 1 full). linkdebt vs main #569: 4,711 -> 4,708 (renamed_definition -1, local_copy -2; modules: D2Common -3); no module rises. auditguard: no count rose. Reverts in Notes.
- Mon Nov 30 21:47 PST 2026: **lane12/bulk-types-d2client-4** bed2d21c1 VERIFIED tree 0bbce7c98cbbc9d8a93ad2e0d49dd7c278f1de1c (on main #567): item 3c for D2Client. 12 of 12 changed files kept, 0 sent back (1 quick rounds, 1 full). linkdebt vs main #567: 4,738 -> 4,712 (type_disagreement -26; modules: D2Client -26); no module rises. auditguard: no count rose. Reverts in Notes.

## Claimed
- Mon Nov 30 23:04 PST 2026: **rebuilds on origin/main #569** (the coordinator's 22:40 held list), cut from main: bulk-headers -4 for D2Common, Storm, D2Gfx, D2Launch, Fog; bulk-rename-d2client-4.
- Tue Dec 1 07:25 PST 2026 status: still no round since #569; the seven Ready branches are unchanged and merge clean. Waiting.
- Tue Dec 1 04:22 PST 2026 status: no new round since #569; seven branches Ready (bulk-headers -4 for D2Common, Storm, D2Gfx, D2Launch, Fog; bulk-rename-d2client-4; bulk-types-d2client-4), all merging clean with #569. Waiting on the next round to run 3c/3a once more.
- Tue Dec 1 01:20 PST 2026 status: **every #569-held branch is rebuilt on #569 and Ready**: bulk-headers -4 for D2Common (-3), Storm, D2Gfx, D2Launch (0 each: header moves only), Fog (-4); bulk-rename-d2client-4 (-6). Plus bulk-types-d2client-4 (merges clean with #569, -26). Next: when these land, one last 3c/3a on the newest main, posting only what lowers the count.
- Tue Dec 1 00:57 PST 2026 status: #569 rebuilds: bulk-headers -4 Ready for D2Common, Storm, D2Gfx, D2Launch; Fog running, then bulk-rename-d2client-4.
- Mon Nov 30 23:50 PST 2026 status: #569 rebuilds: bulk-headers-d2common-4 built and verified (posting); Storm, D2Gfx, D2Launch, Fog, then bulk-rename-d2client-4.
- Mon Nov 30 23:04 PST 2026 status: #569 took bulk-headers-d2glide-3, -d2lang-3 and bulk-types-d2direct3d-3; the held -3 branches are off Ready and rebuilding on #569 (claim above); the older -2 branches are dropped. bulk-types-d2client-4 stays Ready (merges clean with #569).
- Mon Nov 30 21:47 PST 2026 status: bulk-types-d2client-4 Ready on #567 (4,738 -> 4,712, all 12 files kept). Ready now: that, bulk-headers -3 for D2Common, D2Launch, Storm, Fog, D2Lang, D2Glide, D2Gfx, bulk-rename-d2client-3, bulk-types-d2direct3d-3.
- Mon Nov 30 21:03 PST 2026 status: #567 took bulk-headers-d2client-3 (Ready line cleared). bulk-types-d2client-3 conflicts with it: dropped, rerunning on #567 as bulk-types-d2client-4 (claimed). The other -3 branches stay Ready.
- Mon Nov 30 21:02 PST 2026 status: **every held branch is rebuilt on origin/main #566 and Ready**, each cut from main itself: bulk-headers -3 for D2Client, D2Common, D2Launch, Storm, Fog, D2Lang, D2Glide, D2Gfx; bulk-rename-d2client-3; bulk-types-d2direct3d-3; plus bulk-types-d2client-3 (from #562, still merges clean). The yields are now a few refs each: the mechanical passes have reached what main can take without hand work. After this round I'll run 3c/3a once more on the newest main and post only what moves the count; the hand-work lists stay in Notes for lanes 1, 11 and 13.
- Mon Nov 30 19:57 PST 2026 status: rebuilds on #566: bulk-headers -3 Ready for D2Client, D2Common, D2Launch, Storm, Fog; D2Lang, D2Glide, D2Gfx running, then bulk-rename-d2client-3, bulk-types-d2direct3d-3.
- Mon Nov 30 18:59 PST 2026 status: #566 measures 4,790. Rebuilds on #566: bulk-headers-d2client-3 and -d2common-3 Ready; D2Launch, Storm, Fog, D2Lang, D2Glide, D2Gfx running, then bulk-rename-d2client-3 and bulk-types-d2direct3d-3.
- Mon Nov 30 17:55 PST 2026 status: #565 and #566 took bulk-headers d2hell/d2sound/d2gdi/d2bnclient/d2multi/d2mcpclient/d2ddraw -2 and bulk-types-d2game-2: Ready lines cleared, along with the held ones, which rebuild now on #566 (claim above). Only bulk-types-d2client-3 stays Ready (merges clean with #566). bulk-types-d2client, -d2client-2, -d2direct3d, -d2game (first runs): dropped, the -3/-2 reruns replace them.
- Mon Nov 30 16:47 PST 2026 status: **the 09:25 reruns are all Ready on #562**: bulk-headers -2 for the 14 modules, bulk-types-d2game-2 (-19), -d2direct3d-2, -d2client-3. Still Ready from before: bulk-rename-d2client-2, bulk-headers-d2client-2, bulk-headers-d2launch, bulk-headers-d2common. Next: when these land, one more pass of 3c and 3a on the newest main; otherwise the passes are at their end on what main has.
- Mon Nov 30 15:58 PST 2026 status: **all 14 bulk-headers -2 reruns on #562 are Ready** (D2Glide, D2MCPClient, D2DDraw, D2Gfx added). Types: bulk-types-d2game-2 built (posting), D2Direct3D next, then D2Client as -3.
- Mon Nov 30 14:38 PST 2026 status: #562 reruns: bulk-headers -2 now also Ready for D2Gdi, D2Hell, D2Lang, D2Sound; D2Glide, D2MCPClient, D2DDraw, D2Gfx left, then bulk-types-d2game-2, -d2direct3d-2, -d2client-3.
- Mon Nov 30 13:38 PST 2026 status: #562 reruns: bulk-headers -2 Ready for D2Win, D2Multi, Fog, D2CMP, D2BNClient, Storm; D2Gdi, D2Hell, D2Lang, D2Sound, D2Glide, D2MCPClient, D2DDraw, D2Gfx to go, then the three types branches.
- Mon Nov 30 12:48 PST 2026 status: #563 took bulk-rename-d2launch-2, -d2game-2, -d2sound-2, -fog-2, -d2cmp-2 and bulk-headers-d2game-2 (Ready lines cleared). Still Ready, not in #563: bulk-rename-d2client-2, bulk-headers-d2client-2, bulk-headers-d2launch, bulk-headers-d2common, bulk-headers-d2win-2, -d2multi-2, -fog-2. The #562 reruns go on (D2CMP now); they're on #562, and I'll rerun any that stop merging clean.
- Mon Nov 30 12:08 PST 2026 status: #562 measures 5,424. Reruns on #562: bulk-headers-d2win-2 Ready; D2Multi, Fog, D2CMP, D2BNClient, Storm, D2Gdi, D2Hell, D2Lang, D2Sound, D2Glide, D2MCPClient, D2DDraw, D2Gfx running in that order, then bulk-types-d2game-2, -d2direct3d-2, -d2client-3. Each posts as it verifies.
- Mon Nov 30 11:23 PST 2026 status: #562 took bulk-headers-d2direct3d and bulk-types-d2bnclient/-d2cmp/-d2common/-d2win (Ready lines cleared); the 17 that conflict with #562 are off Ready and rerunning on #562 as the coordinator asked (claim below). bulk-types-d2client and header-rename-d2client dropped. linkdebt baseline on #562 running.
- Mon Nov 30 11:06 PST 2026 status: **second runs done on #561.** Ready: bulk-rename -2 for D2Client (-10), D2Launch (-24), D2CMP (-10), D2Game (-4), D2Sound (-2), Fog (0); bulk-headers -2 for D2Client (-1), D2Game (0). D2Common, D2Multi, D2Win, D2Direct3D kept nothing new. The mechanical passes are close to their end on what main has: about 50 refs this round against 260 the first. Still Ready from the first runs: bulk-headers for 17 modules, every bulk-types branch. Next, once those land: 3c again on the newest main (headers that agree free more types), and the hand-work lists in Notes stay with lanes 1 and 13.
- Mon Nov 30 10:52 PST 2026 status: second 3a run on #561: bulk-rename-d2client-2 (-10), -d2cmp-2, -fog-2 Ready; D2Game, D2Common, D2Launch, D2Multi, D2Win, D2Direct3D rerunning after a bulkverify fix (3d046553e: a changed header an unchanged unit flips with goes back first, alone; before it, one bad D2Client.h rename sent every D2Client file back). Renames are nearly exhausted: what's left is placeholders (lane 11) and names whose types disagree in use.
- Mon Nov 30 09:37 PST 2026 status: main #561 measures 5,546 link-debt refs (6,565 at pin-all). Second 3b run: bulk-headers-d2client-2 Ready (14 files; 75 sent back again, mostly the same count-sensitive units); D2Game running, then 3a again over every module.
- Mon Nov 30 08:36 PST 2026 status: #559-#561 took pin-all, bulkverify, every bulk-rename branch and bulk-headers-d2client/-d2game: **clear those Ready lines** (done below). Still Ready: bulk-headers for the other modules, every bulk-types branch. genheaders already drops `[av]\d+` parameter names (the coordinator's 00:55 ask; e37acc553, now on lane12/bulkverify-2 = main #561 + genheaders + typeagree, afd1c5745). Second runs on #561 starting: linkdebt baseline, then 3b again for D2Client and D2Game (the files #560 kept main's lines in: text.cpp, Unknown_0045FB80.cpp, Unknown_004A9BD0.cpp, AiBaal.cpp, CelCmp.cpp, PlayerPets.cpp, SkillSor.cpp, SUNITNPC.CPP, Unknown_005EFB80.cpp), then 3a over every module.
- Mon Nov 30 07:33 PST 2026 status: **all three bulk passes have run once over every module** (Ready lines above, each its own branch on lane12/bulkverify, each VERIFIED, no module rising): 3a renames about -140 link-debt refs, 3b headers -24 (and about 3,000 private declaration lines gone into <M>Decls.h), 3c types -97. What each pass left is in Notes, by module, for lanes 1 and 13. **Coordinator:** the branches overlap in a few files (D2Client.h, D2Common.h edits from 3a vs 3b); take them in the order pin-all, bulkverify, then 3a, 3b, 3c per module, and I rerun any that stop merging clean rather than rebase. Next: once a round with these lands, rerun 3a-3c on the newest main (the passes feed each other: types that agree free renames, and headers free types).
- Mon Nov 30 06:28 PST 2026 status: 3c (typeagree --halve) Ready for D2Game (-22 type_disagreement), D2Common, D2Win, D2Direct3D; D2Launch and D2Multi had nothing that stays equal. Storm onward running, then D2Client again (-2).
- Mon Nov 30 05:09 PST 2026 status: **3b done for every module** (Ready lines above). 3c started: the first D2Client run kept 1 of 62 units, because bulkverify sends a whole unit back for one declaration a caller depends on; tools/typeagree.py --halve (e0dbdc9d4) now builds each unit (3 s) and keeps the edits it stays equal with. Rerunning D2Game onward with it; D2Client again as bulk-types-d2client-2 at the end. Most of what's left in type_disagreement is a caller using the old type (compile errors listed per module in Notes, lane 1's list).
- Mon Nov 30 04:41 PST 2026 status: 3b Ready through D2DDraw (D2Lang, D2Sound, D2Glide, D2MCPClient, D2DDraw added); D2Gfx last, then 3c (typeagree) starts with D2Client.
- Mon Nov 30 03:33 PST 2026 status: 3b Ready through D2Hell (D2BNClient, Fog, D2Hell added). D2Lang, D2Sound, D2Glide, D2MCPClient, D2DDraw, D2Gfx left, then 3c starts by itself.
- Mon Nov 30 02:34 PST 2026 status: 3b Ready through D2Gdi (Storm, D2CMP, D2Gdi added). D2BNClient onward running; 3c follows.
- Mon Nov 30 01:35 PST 2026 status: 3b Ready through D2Direct3D (D2Launch, D2Multi, D2Win added; D2Win's header needed a named callback parameter for the audit). Storm onward running. 3c queued right behind it: tools/typeagree.py (0df33fcdd) through bulkverify, dry run 214 declarations in D2Client, 174 in D2Game, 53 in D2Common.
- Mon Nov 30 00:48 PST 2026 status: 3a done for every module. 3b (genheaders --inside into Source/Include/<M>Decls.h, through bulkverify) Ready for D2Client (81 files, -1,289 private lines), D2Game (53), D2Common (74); D2Launch built, the small modules running. The new headers first copied a1-style parameter names from definitions (audit +5, +2); fixed on both branches and in genheaders (e37acc553). After 3b: 3c types.
- Sun Nov 29 23:14 PST 2026 status: 3a nearly through every module (D2Sound, D2Glide, D2MCPClient, D2DDraw, D2Gfx left, minutes each); Storm and D2Hell had nothing to apply, D2Direct3D/D2CMP/D2Gdi had everything sent back (in Notes). bulkverify now does quick rounds over the changed units before the full build (1df08d9b5, 38308dd59). Next: 3b, genheaders --inside per module into a new Source/Include/<M>Decls.h that only the changed units include, so a unit sent back never moves another unit's count. D2Client first.
- Sun Nov 29 22:08 PST 2026 status: 3a: D2Client, D2Game, D2Common Ready. The rest (D2Launch, D2Multi, D2Win, D2Direct3D, Storm, D2CMP, D2Gdi, D2BNClient, Fog, D2Hell, D2Lang, D2Sound, D2Glide, D2MCPClient, D2DDraw, D2Gfx) running in one chain, a branch each (lane12/bulk-rename-<module>), on bulkverify be9bc4d97. Next: 3b genheaders, largest module first.
- Sun Nov 29 21:37 PST 2026 status: item 3a running module by module through bulkverify, on lane12/bulkverify: D2Client posted Ready; **D2Game** VERIFIED (6b3e00429, 10 of 48 files kept), linkdebt running. Next: D2Common, D2Launch, D2Multi, the rest; then 3b. (Fixed the time on the D2Client Ready line: 21:05, not 21:25.)
- Sun Nov 29 19:54 PST 2026 status: **pin-all**: pushed (2b173734c), full build VERIFIED tree ae6414e94de5; linkdebt running, then Ready. `namecount.py --unpinned` now lists nothing a header can move: MissileTbls.cpp pinned (the 147 field strings and 3 names above the includes; immune at all 63 + 45 shifts); a1q5.cpp depends on a header prototype it passes by address (ACT1Q5_UnitIterate_UpdateQuestStateFlags, D2GameFuncs.h; a pin doesn't hold); OutPlace.cpp and Wall2.cpp on their `""` assert literals (Wall2's first made in WALL2_PrepareWallCells, ahead of it). All in docs/declaration-order.md. tools/bulkverify.py written, testing next.
- Sun Nov 29 18:47 PST 2026 status: new brief from the user (bulk fixes): pin-all first, then tools/bulkverify.py, then the bulk passes module by module with --active 1,11,12,13,14. header-rename-d2client stays Ready (VERIFIED 489ef4b6d); its strict second pass is parked.
- Sun Nov 29 16:25 PST 2026 status: header-rename-d2client: bulkrename now puts back at once any name its compile errors point to (most of the 178 changed units were header retypes naming a type D2Client.h doesn't see), then halves the rest; 10 units still change, 35 names left to halve. A second pass will retry the names put back only by type (--strict-errors).
- Sun Nov 29 15:25 PST 2026 status: header-rename-d2client running again on main c2c687604 (the machine also restarted at 15:02; the run now checkpoints). First build: 178 units changed, about 60 of them from one name (gdwBitMasks_006CE268, a redefinition with different type modifiers: put back); now halving the rest. Next after it, per the 13:50 board: lane 15's private prototypes into module headers with tools/genheaders.py, one module per branch.
- Sun Nov 29 14:31 PST 2026 status: bulkrename-7 merged (Ready line cleared). **header-rename-d2client restarted**: the machine restarted at 14:11 and the 3-hour run was lost with no checkpoint, so tools/bulkrename.py now does one build with every rename applied, keeps every name that touches none of the changed units, halves only the rest (building only the changed units), and keeps a journal so a stopped run resumes (--resume). Rerun on main c2c687604: D2Client 110 pairs, 1,234 refs.
- Sun Nov 29 6:07 PST 2026 status: **lane3/fog-enum-gl-wip stays parked**: it waits on lane 3's question for a ruling (lanes/lane3.md, Parked: let tools/ltcg.py accept `ltcg-noroot` for an image function nothing in the image calls, so the five out-of-line helper copies can come from link-time generation), and the pushed state is behind its best point. Coordinator: say the word on that and I'll take it. Meanwhile, once ob1-stack is in (every module /Ob1), I rerun the one-definition pass: the local copies that changed their unit did so because /Ob2 inlined them, which /Ob1 no longer does.
- Sun Nov 29 6:07 PST 2026 status, **lane 3's volatile row (handover), re-measured on main fd244161f**: every `volatile` outside the Interlocked prototypes taken out at once and the 15 files built: 12 change (Fog Unknown_004025F0, D2Client dLightMap, dialog, SkillDesc, D2BNClient Unknown_00521BF0, D2Game Game, PlrModes, AiThink4, AiThink, MonsterSpawn, SkillAss, D2Common Drlg); the other 3 (PartyScreen, SkillItem, SUNITNPC) only had the word in comments. So the /Ob1 changes freed none of them: each stays a reading problem of the kind lane 3's notes describe (register webs across calls, a stack argument reloaded per pass): Fable work, lane 13 when it's back. The 11 Interlocked `long volatile*` prototypes are the Windows SDK's own signature (lane 3's question, still open for a ruling). Next: lane3/fog-enum-gl-wip.
- Sun Nov 29 3:35 PST 2026 status, **emit helpers: none of the easy kind left.** emitdrop.py tried the 44 in files no lane holds: removing each (or each plus `static` off its callees) changes its unit in every case. Most are not wrappers at all but real functions of the image under an emit-style placeholder name (`sub_M274_Emit_0046DCC0` is the function at 0x0046DCC0): they want a name (lane 7/11), not removal. The few true shims left (DrlgActivate's sub_K14_EmitSetColorForId, ItemMods' two EmitRoll, OutPlace, Unknown_00555C90) change their unit's declaration count when they go, so they're Fable work (the pin rule). Released. Still asking the coordinator for lane 12's next item (status above).
- Sun Nov 29 3:13 PST 2026 status, **coordinator: lane 12's own queue is close to empty under the current claims; what next?** Ready:
  bulkrename-modules-2, void-calls-2, copies-3 (all merge clean). What's left of mine and why: bulkrename has a few refs
  a module until lane 4's D2Client Unknown_ files and lane 7's placeholder definitions are done (then one more run per
  module); the referenced local copies left (238 refs) all change their unit when the copy goes: D2Common's are inlined
  (/Ob2; lane 2's /Ob1-and-inline approach would settle them, as for D2Client and D2Game), Fog's ERRORMANAGER_UnlockSymbols
  copies are LTCG units; the void-callee callers left are in files lanes 1, 3, 7 hold. The backlog's type_disagreement is
  lanes 1 and 8's, unsourced data lane 11's, header moves lanes 15/16's. Options I'd take: (a) /Ob1 + inline helpers for
  D2Common (the local copies there), like d2client-ob1; (b) any module's type_disagreement you hand over; (c) the
  "renames whose types differ in use" from bulkrename's reports (each needs a typed use, e.g. gtMousePosition.x), which
  also feed lane 8.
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
- **bulk-rename-d2client reverts (1:20  PT), for lanes 1 and 13**:
  - D2Client/D2Client.h (via D2Client/CORE/ARCHIVE.CPP): COMPILE_ERROR Source\D2Client\D2Client.h(344) : error C2146: syntax error : missing ';' before identifier 'gwszImeResult'
  - D2Client/D2Client.h (via D2Client/CORE/WINMAIN.CPP): COMPILE_ERROR Source\Include\D2LangApi.h(12) : error C4430: missing type specifier - int assumed. Note: C++ does not support default-i
  - D2Client/D2Client.h (via D2Client/ENGINE/Cursor.cpp): COMPILE_ERROR Source\D2Client\D2Client.h(344) : error C2146: syntax error : missing ';' before identifier 'gwszImeResult'
  - D2Client/DRAW/dLightMap.cpp: COMPILE_ERROR error C2664: 'D2GFX_DebugDraw' : cannot convert parameter 1 from 'unsigned int [64][64]' to 'unsigned int *'
  - D2Client/ENGINE/Gfx.cpp: COMPILE_ERROR error C3861: 'MONSTER_GetMonInteractPtr': identifier not found
  - D2Client/ENGINE/GfxUtil.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'D2GfxMotionStrc *' to 'D2BallisticStrc *'
  - D2Client/GAME/Game.cpp: COMPILE_ERROR error C2446: '!=' : no conversion from 'Context *' to 'D2DrlgActStrc *'
  - D2Client/GAME/Lng.cpp: COMPILE_ERROR error C2556: 'Auxiliary *CUNIT_GetPlayerRoom(void)' : overloaded function differs only by return type from 'D2ActiveRoom
  - D2Client/GAME/Roster.cpp: COMPILE_ERROR error C2039: 'Squelch' : is not a member of 'D2CommonIgnoreListStrc'
  - D2Client/GAME/SCmd.cpp: COMPILE_ERROR error C3861: 'UNITMODE_DispatchUnitCommand': identifier not found
  - D2Client/GAME/View.cpp: NOT_ALL_EQUAL 0x00476BC0
  - D2Client/GAME/Wall2.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'void **' to 'D2TileStrc *'
  - D2Client/SKILLS/Skills.cpp: COMPILE_ERROR error C3861: 'UNITMODE_DispatchUnitCommand': identifier not found
  - D2Client/SKILLS/SkillsEMon.cpp: COMPILE_ERROR error C3861: 'AUTOMAP_RequestAtNearTarget': identifier not found
  - D2Client/SKILLS/SkillsMon.cpp: COMPILE_ERROR error C3861: 'AUTOMAP_RequestAtNearTarget': identifier not found
  - D2Client/Sound/SoundHdr.cpp: COMPILE_ERROR error C2440: 'return' : cannot convert from 'int *' to 'int'
  - D2Client/Sound/SoundInst.cpp: COMPILE_ERROR error C3861: 'SOUNDINST_StopSlot': identifier not found
  - D2Client/UI/Hireables.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'D2HirelingIconRecordStrc *' to 'void **'
  - D2Client/UI/Party.cpp: COMPILE_ERROR error C3861: 'GAME_GetBuySellButtonCells': identifier not found
  - D2Client/UI/QuestLog.cpp: COMPILE_ERROR error C3861: 'MONSTER_GetGameQuestFlags': identifier not found
  - D2Client/UI/SkillDesc.cpp: COMPILE_ERROR error C3861: 'SKILLDESC_RandomSpread': identifier not found
  - D2Client/UI/SkillDesc_004E1FF0.cpp: COMPILE_ERROR error C3861: 'AUTOMAP_RequestAtNearTarget': identifier not found
  - D2Client/UI/chat.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'Unicode [32]'
  - D2Client/UI/dialog.cpp: COMPILE_ERROR error C2040: 'gpDialogList' : 'int' differs in levels of indirection from 'D2ClientDialogStrc *'
  - D2Client/UI/npcmenu_004B5C60.cpp: NOT_ALL_EQUAL 0x004B5C60
  - D2Client/UI/panel.cpp: COMPILE_ERROR error C2446: '==' : no conversion from 'int' to 'D2UnitStrc *'
  - D2Client/UI/text.cpp: COMPILE_ERROR error C2039: 'AddName' : is not a member of 'D2CommonIgnoreListStrc'
  - D2Client/UI/ui.cpp: COMPILE_ERROR error C3861: 'ROSTER_GetNameEx': identifier not found
  - D2Client/UNIT/CUnit.cpp: COMPILE_ERROR error C3861: 'PARTICLE_GetGfxOffsetX': identifier not found
  - D2Client/UNIT/Item.cpp: COMPILE_ERROR error C3861: 'INVENTORY_CanItemBePlaced': identifier not found
  - D2Client/UNIT/Missile.cpp: COMPILE_ERROR error C3861: 'AUTOMAP_RequestAtNearTarget': identifier not found
  - D2Client/UNIT/Monster.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'D2UnitStrc *' to 'int'
  - D2Client/UNIT/Player.cpp: NOT_ALL_EQUAL 0x00461250
  - D2Client/UNIT/UnitMode.cpp: COMPILE_ERROR error C2143: syntax error : missing ';' before '__stdcall'
  - D2Client/Unknown_0044BA20.cpp: COMPILE_ERROR error C3861: 'D2WIN_SetResolution': identifier not found
  - D2Client/Unknown_00460420.cpp: COMPILE_ERROR error C3861: 'PALETTE_LoadActPalette': identifier not found
  - D2Client/Unknown_0046ACE0.cpp: COMPILE_ERROR error C3861: 'SYSTEM_GetSyncTime': identifier not found
  - D2Client/Unknown_0047A980.cpp: COMPILE_ERROR error C2371: 'gdwClientFlags' : redefinition; different basic types
  - D2Client/Unknown_004A43E0.cpp: NOT_ALL_EQUAL 0x004A60B0 0x004A61A0
  - D2Client/Unknown_004A6260.cpp: COMPILE_ERROR error C2065: 'gnMessage' : undeclared identifier
  - ... 6 more in the branch's report
- **bulk-headers-fog reverts (1:03  PT), for lanes 1 and 13**:
  - D2CMP/D2CMP.h (via D2CMP/SRC/SpriteCache.cpp): COMPILE_ERROR error C2668: 'FOG_AsyncDataLoadFileEx' : ambiguous call to overloaded function
  - D2CMP/SRC/SpriteCache.cpp: COMPILE_ERROR error C2664: 'FOG_AsyncDataLoadFileEx' : cannot convert parameter 7 from 'D2CmpLoadDescStrc *' to 'AsyncDataLoadFileCall
  - D2Client/Sound/SoundHdr.cpp: COMPILE_ERROR error C2664: 'FOG_CreateBinFile' : cannot convert parameter 1 from 'void *' to 'char *'
  - D2Client/UI/inv_0048DD90.cpp: NOT_ALL_EQUAL 0x0048DD90
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Common/DATATBLS/DataTbls.cpp: COMPILE_ERROR error C2664: 'FOG_CreateBinFile' : cannot convert parameter 1 from 'void *' to 'char *'
  - D2Common/DATATBLS/ItemTbls.cpp: NOT_ALL_EQUAL 0x00633730 0x00633F40
  - D2Common/DATATBLS/ItemTbls_00634DC0.cpp: NOT_ALL_EQUAL 0x00634DC0
  - D2Common/DATATBLS/MissileTbls.cpp: NOT_ALL_EQUAL 0x00661B20
  - D2Common/DATATBLS/TokTbls.cpp: NOT_ALL_EQUAL 0x0065ADC0
  - D2Common/QuestRecord/QuestRecord.cpp: COMPILE_ERROR error C2664: 'FOG_AllocPool' : cannot convert parameter 1 from 'void *' to 'D2PoolSystemStrc *'
  - D2Common/Waypoint/Waypoint.cpp: COMPILE_ERROR error C2664: 'FOG_AllocPool' : cannot convert parameter 1 from 'void *' to 'D2PoolSystemStrc *'
  - D2Direct3D/Src/d3dCore.cpp: NOT_ALL_EQUAL 0x006B42F0 0x006B4C90
  - D2Game/MONSTER/MonsterRegion.cpp: COMPILE_ERROR error C2664: 'FOG_AllocPool' : cannot convert parameter 1 from 'void *' to 'D2PoolSystemStrc *'
  - D2Gfx/SRC/Window.cpp: NOT_ALL_EQUAL 0x004F52E0
  - D2Launch/Src/CharSel.cpp: NOT_ALL_EQUAL 0x00439210
  - D2MCPClient/D2MCPClient.h (via D2MCPClient/Unknown_0044A170.cpp): COMPILE_ERROR error C2664: 'D2QSSOCKET_SendPacket' : cannot convert parameter 1 from 'void *' to 'D2ThreadRecord006BC5A0Strc *'
  - D2MCPClient/Src/McpConnect.cpp: COMPILE_ERROR error C2664: 'D2QSSOCKET_DestroyRecord' : cannot convert parameter 1 from 'void *' to 'D2ThreadRecord006BC5A0Strc *'
  - D2Multi/Unknown_0043C8A0.cpp: COMPILE_ERROR error C2664: 'FOG_ComputeChecksum' : cannot convert parameter 1 from 'const unsigned char *' to 'unsigned char *'
  - D2Win/Src/D2Comp.cpp: COMPILE_ERROR error C2664: 'FOG_CreateBinFile' : cannot convert parameter 1 from 'void *' to 'char *'
  - Fog/Src/D2QSSocket.cpp: COMPILE_ERROR error C2664: 'FOG_SOCKET_Receive' : cannot convert parameter 2 from 'unsigned char *' to 'char *'
  - Fog/Src/ErrorManager.cpp: COMPILE_ERROR error C2228: left of '.bCaptured' must have class/struct/union
  - Fog/Src/Excel/Excel.cpp: COMPILE_ERROR error C2664: 'BITMANIP_SetBitState' : cannot convert parameter 1 from 'char *' to 'unsigned char *'
  - Fog/Src/QServer/QServerNT.cpp: COMPILE_ERROR error C2664: 'QSERVER_CheckRecordThreshold' : cannot convert parameter 2 from 'unsigned long *' to 'const unsigned int *
  - Fog/Unknown_004025F0.cpp: COMPILE_ERROR error C2064: term does not evaluate to a function taking 1 arguments
- **bulk-headers-d2launch reverts (0:44  PT), for lanes 1 and 13**:
  - D2Launch/Src/CharSel.cpp: COMPILE_ERROR error C2664: 'MAINMENUS_DeleteCharFiles' : cannot convert parameter 1 from 'D2LaunchCharEntryStrc *' to 'const char *'
  - D2Launch/Src/MainMenus.cpp: COMPILE_ERROR error C2664: 'MAINMENUS_ConnectToRealm' : cannot convert parameter 1 from 'void *' to 'const char *'
  - D2Launch/Unknown_004370B0.cpp: COMPILE_ERROR error C2660: 'MAINMENUS_SetGatewayFlag' : function does not take 1 arguments
- **bulk-headers-d2gfx reverts (0:30  PT), for lanes 1 and 13**:
  - D2Client/D2Client.h (via D2Client/GAME/Wall2.cpp): COMPILE_ERROR error C2664: 'D2GFX_FloorTileDraw' : cannot convert parameter 1 from 'D2GridInfoStrc *' to 'D2TileLibraryEntryStrc *'
  - D2Client/GAME/Wall2.cpp: COMPILE_ERROR error C2664: 'D2GFX_FloorTileDraw' : cannot convert parameter 1 from 'D2GridInfoStrc *' to 'D2TileLibraryEntryStrc *'
  - D2Client/UI/Hireables.cpp: NOT_ALL_EQUAL 0x00493A00 0x00493B50 0x00493CE0 0x00493E10 0x00493EB0 0x00493F80 0x00494020
  - D2Client/UI/automap.cpp: NOT_ALL_EQUAL 0x0045A7F0
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Client/Unknown_00477620.cpp: COMPILE_ERROR error C2664: 'D2GFX_SetGamma' : cannot convert parameter 1 from 'void *' to 'int'
  - D2Win/Src/D2WinEditBox.cpp: NOT_ALL_EQUAL 0x004FF620
  - D2Win/Src/D2WinPopup.cpp: NOT_ALL_EQUAL 0x005087A0
  - D2Win/Src/D2WinProgressBar.cpp: NOT_ALL_EQUAL 0x00507DC0
- **bulk-headers-storm reverts (0:12  PT), for lanes 1 and 13**:
  - Bnclient/Unknown_0052A240.cpp: COMPILE_ERROR z:\home\claude\wt12x\source\include\stpl.h(247) : error C2660: 'operator new' : function does not take 2 arguments
  - D2BNClient/BnSend.cpp: COMPILE_ERROR error C2664: 'SUniConvertWinToUTF16' : cannot convert parameter 2 from 'const char *' to 'const unsigned char *'
  - D2BNClient/D2BNClient.h (via D2BNClient/BNetGW.cpp): COMPILE_ERROR error C2664: 'SRegLoadData' : cannot convert parameter 6 from 'unsigned int *' to 'unsigned long *'
  - D2Client/D2Client.h (via D2Client/WARDEN/WardenClient.cpp): COMPILE_ERROR error C2664: 'SBigNew' : cannot convert parameter 1 from 'void **' to 'D2StormBigStrc **'
  - D2Common/D2Common.h (via D2Common/DATATBLS/ItemTbls.cpp): NOT_ALL_EQUAL 0x00633730 0x00633F40
  - D2Common/D2Common.h (via D2Common/DATATBLS/ItemTbls_00634DC0.cpp): NOT_ALL_EQUAL 0x00634DC0
  - D2DDraw/Src/ddCore.cpp: COMPILE_ERROR error C2664: 'SRegLoadData' : cannot convert parameter 6 from 'unsigned int *' to 'unsigned long *'
  - D2DDraw/Src/ddSmack.cpp: COMPILE_ERROR error C2664: 'SBmpDecodeImage' : cannot convert parameter 2 from 'void *' to 'const unsigned char *'
  - D2Direct3D/Src/d3dCore.cpp: COMPILE_ERROR error C2664: 'SRegLoadData' : cannot convert parameter 4 from 'unsigned int [4]' to 'unsigned char *'
  - D2Direct3D/Src/d3dSmack.cpp: COMPILE_ERROR error C2664: 'SBmpDecodeImage' : cannot convert parameter 2 from 'void *' to 'const unsigned char *'
  - D2Game/GAME/Game.cpp: COMPILE_ERROR error C2664: 'SBigDel' : cannot convert parameter 1 from 'void *' to 'D2StormBigStrc *'
  - D2Gdi/Src/gdiSmack.cpp: COMPILE_ERROR error C2664: 'SBmpDecodeImage' : cannot convert parameter 2 from 'void *' to 'const unsigned char *'
  - D2Glide/Src/glSmack.cpp: COMPILE_ERROR error C2664: 'SBmpDecodeImage' : cannot convert parameter 2 from 'void *' to 'const unsigned char *'
  - D2Launch/Src/CharSel.cpp: NOT_ALL_EQUAL 0x00439210
  - Fog/Src/ErrorManager.cpp: COMPILE_ERROR error C2664: 'SFileReadFileEx2' : cannot convert parameter 2 from 'void *' to 'unsigned char *'
  - Storm/SOURCE/SBig_00423100.cpp: COMPILE_ERROR error C2011: 'D2StormArrayAStrc' : 'struct' type redefinition
  - Storm/SOURCE/SBig_004242C0.cpp: COMPILE_ERROR error C2011: 'D2StormArrayAStrc' : 'struct' type redefinition
  - Storm/Unknown_00421EA0.cpp: COMPILE_ERROR error C2011: 'D2StormArrayAStrc' : 'struct' type redefinition
  - Storm/zlib/deflate.c: COMPILE_ERROR Source\Include\StormDecls.h(52) : error C2059: syntax error : ')'
  - Storm/zlib/inflate.c: COMPILE_ERROR Source\Include\StormDecls.h(52) : error C2059: syntax error : ')'
- **bulk-headers-d2common reverts (23:48 PT), for lanes 1 and 13**:
  - D2Client/D2Client.h (via D2Client/Unknown_0049BB40.cpp): COMPILE_ERROR error C2664: 'WAYPOINTS_CopyAndValidateWaypointData' : cannot convert parameter 2 from 'unsigned char [16]' to 'D2Waypoi
  - D2Client/ENGINE/Gfx.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/ENGINE/GfxUtil.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/ENGINE/Particle.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/GAME/Game.cpp: COMPILE_ERROR error C2664: 'ENVIRONMENT_GetLightColorFromAct' : cannot convert parameter 1 from 'void *' to 'D2DrlgActStrc *'
  - D2Client/GAME/SCmd.cpp: COMPILE_ERROR error C2664: 'DUNGEON_SetClientIsInSight' : cannot convert parameter 5 from 'void *' to 'D2ActiveRoomStrc *'
  - D2Client/GAME/Select.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/GAME/Wall2.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetWallTilesFromRoom' : cannot convert parameter 2 from 'unsigned int *' to 'int *'
  - D2Client/SKILLS/Skills.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/SKILLS/SkillsBar.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/SKILLS/SkillsMon.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/SKILLS/SkillsPal.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/Hireables.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/UseItem.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/automap.cpp: COMPILE_ERROR error C2556: 'const char *UNITS_GetPlayerName(D2UnitStrc *)' : overloaded function differs only by return type from 'cha
  - D2Client/UI/inv.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/inv_0048BC10.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/inv_0048DD90.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/npcmenu.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/panel.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/showitems.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/text.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'int' to 'D2TextBoxStrc *'
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Client/UI/ui.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UNIT/CUnit.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/UNIT/Item.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UNIT/Missile.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UNIT/Monster.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UNIT/Player.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/UNIT/UnitSnd.cpp: NOT_ALL_EQUAL 0x004CA560
  - D2Client/Unknown_0045AE90.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/Unknown_0046C570.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/Unknown_00482C70.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/Unknown_004E4670.cpp: COMPILE_ERROR error C2664: 'ITEMMODS_AssignProperty' : cannot convert parameter 4 from 'int' to 'const void *'
  - D2Common/DATATBLS/ItemTbls.cpp: NOT_ALL_EQUAL 0x00633F40
  - D2Common/DATATBLS/LvlTbls.cpp: NOT_ALL_EQUAL 0x0061FCF0
  - D2Common/DATATBLS/MissileTbls.cpp: NOT_ALL_EQUAL 0x00661B20
  - D2Common/DATATBLS/MonsterTbls.cpp: NOT_ALL_EQUAL 0x006571A0
  - D2Common/DATATBLS/TokTbls.cpp: NOT_ALL_EQUAL 0x0065ADC0
  - D2Common/DRLG/Drlg.cpp: COMPILE_ERROR error C2036: 'void *' : unknown size
  - ... 41 more in the branch's report
- **bulk-types-d2client reverts (21:47 PT), for lanes 1 and 13**:
  - D2Client/CORE/ARCHIVE.CPP: 0x00601340 CelFileNormalize keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Cursor.cpp: 0x006018C0 CelGetWidth keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004743D0 DLIGHTMAP_ReleaseLight keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x00477680 DLIGHTMAP_GetLocalBloodPalette keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DB050 GFXUTIL_GetCofLayerOverrideTransLvl keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DB140 GFXUTIL_GetCofLayerNewTransLvl keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DB570 GFXUTIL_GetBodyLocItemShift keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DB2E0 GFXUTIL_GetLayerInfo keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DBCF0 GFXUTIL_InitMonsterCelContext keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/GfxUtil.cpp: 0x006280A0 ITEMS_CheckItemFlag keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x004776C0 VIEW_SetGamma keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x0044C990 GAME_DrawGameView keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x0044B7A0 WINMAIN_GetClientInfo keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x00600790 D2CMPLoadProjectRecord keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x0044E400 GAME_LoadingTimerCallback keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x00477CA0 INV_SendPacket67 keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x0061C0B0 ENVIRONMENT_GetLightColorFromAct keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x005173D3 FAULT_ExchangeRecordHandler keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Record.cpp: 0x005173D3 FAULT_ExchangeRecordHandler keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x005022F0 D2Win_10130_DrawFramedTextEx keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004A40D0 QUESTLOG_SetQuestRecord keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004A1600 TEXT_HandleNpcTextPacket keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004D9D70 PLRSKILLS_SetStateStat keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004B2620 NPCMENU_CopyQuestBuffer keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004B90D0 MONSTER_SetValue keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004B8CF0 MONSTER_HandleTradePacket keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x0061A070 DUNGEON_SetClientIsInSight keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x0061A0C0 DUNGEON_UnsetClientIsInSight keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004802E0 WARDENCLIENT_ProcessWardenRequest keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x00466360 CUNIT_AddClientMonster keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Select.cpp: 0x0065A950 UNITFINDS_InitializeUnitFindData keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Select.cpp: 0x00619790 DUNGEON_GetAdjacentRoomsListFromRoom keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x00619C40 DUNGEON_GetRoomClientRect keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x006196A0 DUNGEON_GetWallTilesFromRoom keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x006196E0 DUNGEON_GetRoofTilesFromRoom keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x0061C0E0 ENVIRONMENT_GetIntensityFromAct keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x0061C0B0 ENVIRONMENT_GetLightColorFromAct keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x00472280 SEED_RollInRange keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x00619720 DUNGEON_GetTileDataFromAct keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x004F68E0 D2GFX_FloorTileDraw keeps its own type (the unit changes with the definition's)
  - ... 133 more in the branch's report
- **bulk-types-d2direct3d reverts (21:00 PT), for lanes 1 and 13**:
  - D2Direct3D/Src/d3dCore.cpp: 0x006BBCE0 sub_006BBCE0_Run keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B9710 D3D_SetAmbientColor keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x00414DE0 SRegLoadData keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B42F0 D3DCORE_EnumerateD3DDevices keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B3FD0 D3DCORE_EnumerateDisplayMode keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B1B60 D3D_EnumTextureFormatCallback keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BB3E0 D3DFLOORCACHE_FloorCacheDestroy keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BADC0 D3DSUBTILECACHE_SubtileCacheDestroy keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BADC0 D3DSUBTILECACHE_SubtileCacheDestroy keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BB3E0 D3DFLOORCACHE_FloorCacheDestroy keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BAFC0 D3DFLOORCACHE_FloorCacheInit keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BA9A0 D3DSUBTILECACHE_SubtileCacheInit keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BA420 D3DTEXTURECACHE_InitPool keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dFloorCache.cpp: 0x006B3730 D3DCORE_CreateMemoryTexture keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSmack.cpp: 0x006C6A80 SBmpDecodeImage keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006B3730 D3DCORE_CreateMemoryTexture keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006B5BB0 D3DSPRITE_ClearResourceEntries keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006B38A0 D3DCORE_CopySurface keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006BA760 D3DTEXTURECACHE_MoveToTail keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006BA920 D3DTEXTURECACHE_AllocOrEvict keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006B9780 D3D_SetColorPacked keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7250.cpp: 0x006B58A0 D3DCORE_CreateDeviceTexture keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7250.cpp: 0x006B38A0 D3DCORE_CopySurface keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7FD0.cpp: 0x006B9780 D3D_SetColorPacked keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7FD0.cpp: 0x006B83A0 D3D_TileDrawPerspective keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7FD0.cpp: 0x005FDEA0 D2CMPTileValidate keeps its own type (the unit changes with the definition's)
- **bulk-rename-d2client reverts (20:49 PT), for lanes 1 and 13**:
  - D2Client/D2Client.h (via D2Client/CORE/ARCHIVE.CPP): COMPILE_ERROR Source\D2Client\D2Client.h(341) : error C2146: syntax error : missing ';' before identifier 'gwszImeResult'
  - D2Client/D2Client.h (via D2Client/CORE/WINMAIN.CPP): COMPILE_ERROR Source\Include\D2LangApi.h(12) : error C4430: missing type specifier - int assumed. Note: C++ does not support default-i
  - D2Client/D2Client.h (via D2Client/ENGINE/Cursor.cpp): COMPILE_ERROR Source\D2Client\D2Client.h(341) : error C2146: syntax error : missing ';' before identifier 'gwszImeResult'
  - D2Client/DRAW/dLightMap.cpp: COMPILE_ERROR error C2664: 'D2GFX_DebugDraw' : cannot convert parameter 1 from 'unsigned int [64][64]' to 'unsigned int *'
  - D2Client/ENGINE/GfxUtil.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'D2GfxMotionStrc *' to 'D2BallisticStrc *'
  - D2Client/GAME/Game.cpp: COMPILE_ERROR error C2446: '!=' : no conversion from 'Context *' to 'D2DrlgActStrc *'
  - D2Client/GAME/Lng.cpp: COMPILE_ERROR error C2556: 'Auxiliary *CUNIT_GetPlayerRoom(void)' : overloaded function differs only by return type from 'D2ActiveRoom
  - D2Client/GAME/SCmd.cpp: COMPILE_ERROR error C3861: 'UNITMODE_DispatchUnitCommand': identifier not found
  - D2Client/GAME/View.cpp: NOT_ALL_EQUAL 0x00476BC0
  - D2Client/GAME/Wall2.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'void **' to 'D2TileStrc *'
  - D2Client/SKILLS/Skills.cpp: COMPILE_ERROR error C3861: 'UNITMODE_DispatchUnitCommand': identifier not found
  - D2Client/SKILLS/SkillsEMon.cpp: COMPILE_ERROR error C3861: 'AUTOMAP_RequestAtNearTarget': identifier not found
  - D2Client/SKILLS/SkillsMon.cpp: COMPILE_ERROR error C3861: 'AUTOMAP_RequestAtNearTarget': identifier not found
  - D2Client/Sound/SoundHdr.cpp: COMPILE_ERROR error C2440: 'return' : cannot convert from 'int *' to 'int'
  - D2Client/Sound/SoundInst.cpp: COMPILE_ERROR error C3861: 'SOUNDINST_StopSlot': identifier not found
  - D2Client/UI/Hireables.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'D2HirelingIconRecordStrc *' to 'void **'
  - D2Client/UI/Party.cpp: COMPILE_ERROR error C2440: 'return' : cannot convert from 'void *' to 'int'
  - D2Client/UI/QuestLog.cpp: COMPILE_ERROR error C3861: 'MONSTER_GetGameQuestFlags': identifier not found
  - D2Client/UI/SkillDesc.cpp: COMPILE_ERROR error C3861: 'SKILLDESC_RandomSpread': identifier not found
  - D2Client/UI/SkillDesc_004E1FF0.cpp: COMPILE_ERROR error C3861: 'AUTOMAP_RequestAtNearTarget': identifier not found
  - D2Client/UI/chat.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'Unicode [32]'
  - D2Client/UI/dialog.cpp: COMPILE_ERROR error C2040: 'gpDialogList' : 'int' differs in levels of indirection from 'D2ClientDialogStrc *'
  - D2Client/UI/npcmenu_004B5C60.cpp: NOT_ALL_EQUAL 0x004B5C60
  - D2Client/UI/panel.cpp: COMPILE_ERROR error C2446: '==' : no conversion from 'int' to 'D2UnitStrc *'
  - D2Client/UI/ui.cpp: COMPILE_ERROR error C3861: 'ROSTER_GetNameEx': identifier not found
  - D2Client/UNIT/CUnit.cpp: COMPILE_ERROR error C2440: 'return' : cannot convert from 'const unsigned short *' to 'const Unicode *'
  - D2Client/UNIT/Item.cpp: COMPILE_ERROR error C3861: 'INVENTORY_CanItemBePlaced': identifier not found
  - D2Client/UNIT/Missile.cpp: COMPILE_ERROR error C3861: 'AUTOMAP_RequestAtNearTarget': identifier not found
  - D2Client/UNIT/Monster.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'D2UnitStrc *' to 'int'
  - D2Client/UNIT/Player.cpp: NOT_ALL_EQUAL 0x00461250
  - D2Client/UNIT/UnitMode.cpp: COMPILE_ERROR error C2143: syntax error : missing ';' before '__stdcall'
  - D2Client/Unknown_0044BA20.cpp: COMPILE_ERROR error C3861: 'D2WIN_SetResolution': identifier not found
  - D2Client/Unknown_00460420.cpp: COMPILE_ERROR error C3861: 'PALETTE_LoadActPalette': identifier not found
  - D2Client/Unknown_0046ACE0.cpp: COMPILE_ERROR error C3861: 'SYSTEM_GetSyncTime': identifier not found
  - D2Client/Unknown_0047A980.cpp: COMPILE_ERROR error C2371: 'gdwClientFlags' : redefinition; different basic types
  - D2Client/Unknown_004A43E0.cpp: NOT_ALL_EQUAL 0x004A60B0 0x004A61A0
  - D2Client/Unknown_004A6260.cpp: COMPILE_ERROR error C2065: 'gnMessage' : undeclared identifier
  - D2Client/Unknown_004DCAA0.cpp: COMPILE_ERROR error C2679: binary '=' : no operator found which takes a right-hand operand of type 'int' (or there is no acceptable co
  - D2Common/ITEMS/Items.cpp: COMPILE_ERROR error C2556: 'char ITEMS_GetInventoryPage(D2UnitStrc *)' : overloaded function differs only by return type from 'unsigne
  - D2Launch/Src/MainMenus.cpp: COMPILE_ERROR error C3861: 'D2WIN_SetResolution': identifier not found
- **bulk-headers-d2gfx reverts (20:36 PT), for lanes 1 and 13**:
  - D2Client/D2Client.h (via D2Client/GAME/Wall2.cpp): COMPILE_ERROR error C2664: 'D2GFX_FloorTileDraw' : cannot convert parameter 1 from 'D2GridInfoStrc *' to 'D2TileLibraryEntryStrc *'
  - D2Client/GAME/Wall2.cpp: COMPILE_ERROR error C2664: 'D2GFX_FloorTileDraw' : cannot convert parameter 1 from 'D2GridInfoStrc *' to 'D2TileLibraryEntryStrc *'
  - D2Client/UI/Hireables.cpp: NOT_ALL_EQUAL 0x00493A00 0x00493B50 0x00493CE0 0x00493E10 0x00493EB0 0x00493F80 0x00494020
  - D2Client/UI/automap.cpp: NOT_ALL_EQUAL 0x0045A7F0
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Client/Unknown_00477620.cpp: COMPILE_ERROR error C2664: 'D2GFX_SetGamma' : cannot convert parameter 1 from 'void *' to 'int'
  - D2Win/Src/D2WinEditBox.cpp: NOT_ALL_EQUAL 0x004FF620
  - D2Win/Src/D2WinPopup.cpp: NOT_ALL_EQUAL 0x005087A0
  - D2Win/Src/D2WinProgressBar.cpp: NOT_ALL_EQUAL 0x00507DC0
- **bulk-headers-d2glide reverts (20:20 PT), for lanes 1 and 13**:
  - none
- **bulk-headers-d2lang reverts (20:08 PT), for lanes 1 and 13**:
  - D2Client/UI/inv_0048DD90.cpp: NOT_ALL_EQUAL 0x0048DD90
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Client/UI/ui.cpp: COMPILE_ERROR error C2664: 'Unicode::strcat' : cannot convert parameter 2 from 'const wchar_t *' to 'const Unicode *'
  - D2Common/DATATBLS/DataTbls.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'const wchar_t *' to 'const Unicode *'
  - D2Common/DATATBLS/ItemTbls.cpp: COMPILE_ERROR error C2664: 'STRTABLE_FindString' : cannot convert parameter 2 from 'const Unicode **' to 'const wchar_t **'
  - D2Common/DATATBLS/ItemTbls_00634DC0.cpp: COMPILE_ERROR error C2664: 'STRTABLE_FindString' : cannot convert parameter 2 from 'const Unicode **' to 'const wchar_t **'
  - D2Common/Unknown_0063F690.cpp: COMPILE_ERROR error C2664: 'sub_00526790' : cannot convert parameter 2 from 'const wchar_t *' to 'const unsigned short *'
  - D2Common/Unknown_006634F0.cpp: COMPILE_ERROR error C2371: 'Unicode' : redefinition; different basic types
  - D2Launch/Src/CharSel.cpp: NOT_ALL_EQUAL 0x00439210
  - D2Multi/Src/ChatDlg.cpp: COMPILE_ERROR error C2660: 'STR_GroupUint64DigitsWithSuffix' : function does not take 4 arguments
  - D2Win/Src/D2Comp.cpp: NOT_ALL_EQUAL 0x00504570
  - D2Win/Src/D2WinEditBox.cpp: COMPILE_ERROR error C2664: 'UNICODE_StrLen' : cannot convert parameter 1 from 'unsigned short *' to 'const Unicode *'
  - D2Win/Src/D2WinFont.cpp: COMPILE_ERROR error C2664: 'UNICODE_ToUnicode' : cannot convert parameter 1 from 'wchar_t *' to 'Unicode *'
  - Fog/Src/ErrorManager.cpp: NOT_ALL_EQUAL 0x00407A80
- **bulk-headers-fog reverts (19:52 PT), for lanes 1 and 13**:
  - D2CMP/D2CMP.h (via D2CMP/SRC/SpriteCache.cpp): COMPILE_ERROR error C2668: 'FOG_AsyncDataLoadFileEx' : ambiguous call to overloaded function
  - D2CMP/SRC/SpriteCache.cpp: COMPILE_ERROR error C2664: 'FOG_AsyncDataLoadFileEx' : cannot convert parameter 7 from 'D2CmpLoadDescStrc *' to 'AsyncDataLoadFileCall
  - D2Client/Sound/SoundHdr.cpp: COMPILE_ERROR error C2664: 'FOG_CreateBinFile' : cannot convert parameter 1 from 'void *' to 'char *'
  - D2Client/UI/inv_0048DD90.cpp: NOT_ALL_EQUAL 0x0048DD90
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Common/DATATBLS/DataTbls.cpp: COMPILE_ERROR error C2664: 'FOG_CreateBinFile' : cannot convert parameter 1 from 'void *' to 'char *'
  - D2Common/DATATBLS/ItemTbls.cpp: NOT_ALL_EQUAL 0x00633730 0x00633F40
  - D2Common/DATATBLS/ItemTbls_00634DC0.cpp: NOT_ALL_EQUAL 0x00634DC0
  - D2Common/DATATBLS/MissileTbls.cpp: NOT_ALL_EQUAL 0x00661B20
  - D2Common/DATATBLS/TokTbls.cpp: NOT_ALL_EQUAL 0x0065ADC0
  - D2Common/QuestRecord/QuestRecord.cpp: COMPILE_ERROR error C2664: 'FOG_AllocPool' : cannot convert parameter 1 from 'void *' to 'D2PoolSystemStrc *'
  - D2Common/Waypoint/Waypoint.cpp: COMPILE_ERROR error C2664: 'FOG_AllocPool' : cannot convert parameter 1 from 'void *' to 'D2PoolSystemStrc *'
  - D2Direct3D/Src/d3dCore.cpp: NOT_ALL_EQUAL 0x006B42F0 0x006B4C90
  - D2Game/MONSTER/MonsterRegion.cpp: COMPILE_ERROR error C2664: 'FOG_AllocPool' : cannot convert parameter 1 from 'void *' to 'D2PoolSystemStrc *'
  - D2Gfx/SRC/Window.cpp: NOT_ALL_EQUAL 0x004F52E0
  - D2Launch/Src/CharSel.cpp: NOT_ALL_EQUAL 0x00439210
  - D2MCPClient/D2MCPClient.h (via D2MCPClient/Unknown_0044A170.cpp): COMPILE_ERROR error C2664: 'D2QSSOCKET_SendPacket' : cannot convert parameter 1 from 'void *' to 'D2ThreadRecord006BC5A0Strc *'
  - D2MCPClient/Src/McpConnect.cpp: COMPILE_ERROR error C2664: 'D2QSSOCKET_DestroyRecord' : cannot convert parameter 1 from 'void *' to 'D2ThreadRecord006BC5A0Strc *'
  - D2Multi/Unknown_0043C8A0.cpp: COMPILE_ERROR error C2664: 'FOG_ComputeChecksum' : cannot convert parameter 1 from 'const unsigned char *' to 'unsigned char *'
  - D2Win/Src/D2Comp.cpp: COMPILE_ERROR error C2664: 'FOG_CreateBinFile' : cannot convert parameter 1 from 'void *' to 'char *'
  - Fog/Src/D2QSSocket.cpp: COMPILE_ERROR error C2664: 'FOG_SOCKET_Receive' : cannot convert parameter 2 from 'unsigned char *' to 'char *'
  - Fog/Src/ErrorManager.cpp: COMPILE_ERROR error C2228: left of '.bCaptured' must have class/struct/union
  - Fog/Src/Excel/Excel.cpp: COMPILE_ERROR error C2664: 'BITMANIP_SetBitState' : cannot convert parameter 1 from 'char *' to 'unsigned char *'
  - Fog/Src/QServer/QServerNT.cpp: COMPILE_ERROR error C2664: 'QSERVER_CheckRecordThreshold' : cannot convert parameter 2 from 'unsigned long *' to 'const unsigned int *
  - Fog/Unknown_004025F0.cpp: COMPILE_ERROR error C2064: term does not evaluate to a function taking 1 arguments
- **bulk-headers-storm reverts (19:33 PT), for lanes 1 and 13**:
  - Bnclient/Unknown_0052A240.cpp: COMPILE_ERROR z:\home\claude\wt12x\source\include\stpl.h(247) : error C2660: 'operator new' : function does not take 2 arguments
  - D2BNClient/BnSend.cpp: COMPILE_ERROR error C2664: 'SUniConvertWinToUTF16' : cannot convert parameter 2 from 'const char *' to 'const unsigned char *'
  - D2BNClient/D2BNClient.h (via D2BNClient/BNetGW.cpp): COMPILE_ERROR error C2664: 'SRegLoadData' : cannot convert parameter 6 from 'unsigned int *' to 'unsigned long *'
  - D2Client/D2Client.h (via D2Client/WARDEN/WardenClient.cpp): COMPILE_ERROR error C2664: 'SBigNew' : cannot convert parameter 1 from 'void **' to 'D2StormBigStrc **'
  - D2Common/D2Common.h (via D2Common/DATATBLS/ItemTbls.cpp): NOT_ALL_EQUAL 0x00633730 0x00633F40
  - D2Common/D2Common.h (via D2Common/DATATBLS/ItemTbls_00634DC0.cpp): NOT_ALL_EQUAL 0x00634DC0
  - D2DDraw/Src/ddCore.cpp: COMPILE_ERROR error C2664: 'SRegLoadData' : cannot convert parameter 6 from 'unsigned int *' to 'unsigned long *'
  - D2DDraw/Src/ddSmack.cpp: COMPILE_ERROR error C2664: 'SBmpDecodeImage' : cannot convert parameter 2 from 'void *' to 'const unsigned char *'
  - D2Direct3D/Src/d3dCore.cpp: COMPILE_ERROR error C2664: 'SRegLoadData' : cannot convert parameter 4 from 'unsigned int [4]' to 'unsigned char *'
  - D2Direct3D/Src/d3dSmack.cpp: COMPILE_ERROR error C2664: 'SBmpDecodeImage' : cannot convert parameter 2 from 'void *' to 'const unsigned char *'
  - D2Game/GAME/Game.cpp: COMPILE_ERROR error C2664: 'SBigDel' : cannot convert parameter 1 from 'void *' to 'D2StormBigStrc *'
  - D2Gdi/Src/gdiSmack.cpp: COMPILE_ERROR error C2664: 'SBmpDecodeImage' : cannot convert parameter 2 from 'void *' to 'const unsigned char *'
  - D2Glide/Src/glSmack.cpp: COMPILE_ERROR error C2664: 'SBmpDecodeImage' : cannot convert parameter 2 from 'void *' to 'const unsigned char *'
  - D2Launch/Src/CharSel.cpp: NOT_ALL_EQUAL 0x00439210
  - Fog/Src/ErrorManager.cpp: COMPILE_ERROR error C2664: 'SFileReadFileEx2' : cannot convert parameter 2 from 'void *' to 'unsigned char *'
  - Storm/SOURCE/SBig_00423100.cpp: COMPILE_ERROR error C2011: 'D2StormArrayAStrc' : 'struct' type redefinition
  - Storm/SOURCE/SBig_004242C0.cpp: COMPILE_ERROR error C2011: 'D2StormArrayAStrc' : 'struct' type redefinition
  - Storm/Unknown_00421EA0.cpp: COMPILE_ERROR error C2011: 'D2StormArrayAStrc' : 'struct' type redefinition
  - Storm/zlib/deflate.c: COMPILE_ERROR Source\Include\StormDecls.h(52) : error C2059: syntax error : ')'
  - Storm/zlib/inflate.c: COMPILE_ERROR Source\Include\StormDecls.h(52) : error C2059: syntax error : ')'
- **bulk-headers-d2launch reverts (19:13 PT), for lanes 1 and 13**:
  - D2Launch/Src/CharSel.cpp: COMPILE_ERROR error C2664: 'MAINMENUS_DeleteCharFiles' : cannot convert parameter 1 from 'D2LaunchCharEntryStrc *' to 'const char *'
  - D2Launch/Src/MainMenus.cpp: COMPILE_ERROR error C2664: 'MAINMENUS_ConnectToRealm' : cannot convert parameter 1 from 'void *' to 'const char *'
  - D2Launch/Unknown_004370B0.cpp: COMPILE_ERROR error C2660: 'MAINMENUS_SetGatewayFlag' : function does not take 1 arguments
- **bulk-headers-d2common reverts (18:56 PT), for lanes 1 and 13**:
  - D2Client/D2Client.h (via D2Client/Unknown_0049BB40.cpp): COMPILE_ERROR error C2664: 'WAYPOINTS_CopyAndValidateWaypointData' : cannot convert parameter 2 from 'unsigned char [16]' to 'D2Waypoi
  - D2Client/ENGINE/Gfx.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/ENGINE/GfxUtil.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/ENGINE/Particle.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/GAME/Game.cpp: COMPILE_ERROR error C2664: 'ENVIRONMENT_GetLightColorFromAct' : cannot convert parameter 1 from 'void *' to 'D2DrlgActStrc *'
  - D2Client/GAME/SCmd.cpp: COMPILE_ERROR error C2664: 'DUNGEON_SetClientIsInSight' : cannot convert parameter 5 from 'void *' to 'D2ActiveRoomStrc *'
  - D2Client/GAME/Select.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/GAME/Wall2.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetWallTilesFromRoom' : cannot convert parameter 2 from 'unsigned int *' to 'int *'
  - D2Client/SKILLS/Skills.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/SKILLS/SkillsBar.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/SKILLS/SkillsMon.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/SKILLS/SkillsPal.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/Hireables.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/UseItem.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/automap.cpp: COMPILE_ERROR error C2556: 'const char *UNITS_GetPlayerName(D2UnitStrc *)' : overloaded function differs only by return type from 'cha
  - D2Client/UI/inv.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/inv_0048BC10.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/inv_0048DD90.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/npcmenu.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/panel.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/showitems.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/text.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'int' to 'D2TextBoxStrc *'
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Client/UI/ui.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UNIT/CUnit.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/UNIT/Item.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UNIT/Missile.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UNIT/Monster.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UNIT/Player.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/UNIT/UnitSnd.cpp: NOT_ALL_EQUAL 0x004CA560
  - D2Client/Unknown_0045AE90.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/Unknown_0046C570.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/Unknown_00482C70.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/Unknown_004E4670.cpp: COMPILE_ERROR error C2664: 'ITEMMODS_AssignProperty' : cannot convert parameter 4 from 'int' to 'const void *'
  - D2Common/DATATBLS/AnimTbls.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'int' to 'D2AnimDataTableStrc *'
  - D2Common/DATATBLS/ItemTbls.cpp: NOT_ALL_EQUAL 0x00633F40
  - D2Common/DATATBLS/LvlTbls.cpp: NOT_ALL_EQUAL 0x0061FCF0
  - D2Common/DATATBLS/MissileTbls.cpp: NOT_ALL_EQUAL 0x00661B20
  - D2Common/DATATBLS/MonsterTbls.cpp: NOT_ALL_EQUAL 0x006571A0
  - D2Common/DATATBLS/TokTbls.cpp: NOT_ALL_EQUAL 0x0065ADC0
  - ... 43 more in the branch's report
- **bulk-headers-d2client reverts (18:30 PT), for lanes 1 and 13**:
  - D2Client/CORE/WINMAIN.CPP: COMPILE_ERROR error C2065: 'gnStateStackCount' : undeclared identifier
  - D2Client/ENGINE/Gfx.cpp: COMPILE_ERROR error C2664: 'DLIGHTMAP_ReleaseLight' : cannot convert parameter 1 from 'void *' to 'D2R01LightStrc *'
  - D2Client/GAME/Game.cpp: COMPILE_ERROR error C2664: 'VIEW_SetGamma' : cannot convert parameter 1 from 'int' to 'void *'
  - D2Client/GAME/SCmd.cpp: COMPILE_ERROR error C2664: 'NPCMENU_CopyQuestBuffer' : cannot convert parameter 1 from 'const unsigned char *' to 'unsigned char *'
  - D2Client/GAME/Wall2.cpp: COMPILE_ERROR error C2664: 'SEED_RollInRange' : cannot convert parameter 1 from 'int' to 'D2SeedStrc *'
  - D2Client/SKILLS/Skills.cpp: COMPILE_ERROR error C2664: 'DLIGHTMAP_ReleaseLight' : cannot convert parameter 1 from 'void *' to 'D2R01LightStrc *'
  - D2Client/SKILLS/SkillsAma.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'D2UnitStrc *'
  - D2Client/SKILLS/SkillsBar.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'D2UnitStrc *'
  - D2Client/SKILLS/SkillsMon.cpp: COMPILE_ERROR error C2664: 'SKILLDESC_DrawSkillWeaponLine' : cannot convert parameter 2 from 'void *' to 'D2SkillStrc *'
  - D2Client/Sound/SoundInst.cpp: COMPILE_ERROR error C2664: 'SOUNDINST_IsSlotPlaying' : cannot convert parameter 1 from 'void *' to 'D2SlotStrc *'
  - D2Client/UI/Hireables.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'void *' to 'const int'
  - D2Client/UI/Party.cpp: NOT_ALL_EQUAL 0x0049A690
  - D2Client/UI/QuestLog.cpp: COMPILE_ERROR error C2556: 'unsigned int SEED_RollRandomNumber(D2SeedStrc *)' : overloaded function differs only by return type from '
  - D2Client/UI/SkillDesc.cpp: COMPILE_ERROR error C2556: 'unsigned int SEED_RollRandomNumber(D2SeedStrc *)' : overloaded function differs only by return type from '
  - D2Client/UI/automap.cpp: COMPILE_ERROR error C2065: 'gbAutomapLeftSaved' : undeclared identifier
  - D2Client/UI/dialog.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'void *'
  - D2Client/UI/inv.cpp: COMPILE_ERROR error C2227: left of '->pfnGetVersion' must point to class/struct/union/generic type
  - D2Client/UI/inv_0048DD90.cpp: COMPILE_ERROR error C2065: 'gbTradeCancelClicked' : undeclared identifier
  - D2Client/UI/npcmenu.cpp: COMPILE_ERROR error C2556: 'unsigned int SEED_RollRandomNumber(D2SeedStrc *)' : overloaded function differs only by return type from '
  - D2Client/UI/panel.cpp: COMPILE_ERROR error C2660: 'INV_CheckState' : function does not take 3 arguments
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Client/UI/text_004A10E0.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'void *' to 'D2SoundStrc *'
  - D2Client/UNIT/CUnit.cpp: COMPILE_ERROR error C2664: 'MISSILE_InitMissileUnit' : cannot convert parameter 2 from 'D2ActiveRoomStrc *' to 'int'
  - D2Client/UNIT/Item.cpp: COMPILE_ERROR error C2664: 'NPCMENU_SetInvRequest' : cannot convert parameter 1 from 'D2UnitStrc *' to 'int'
  - D2Client/UNIT/Missile.cpp: COMPILE_ERROR error C3861: 'SEED_RollRandomNumber': identifier not found
  - D2Client/UNIT/MonUnique.cpp: COMPILE_ERROR error C2373: 'DATATBLS_GetMonStatsTxtRecord' : redefinition; different type modifiers
  - D2Client/UNIT/Monster.cpp: COMPILE_ERROR error C2556: 'unsigned int SEED_RollRandomNumber(D2SeedStrc *)' : overloaded function differs only by return type from '
  - D2Client/UNIT/Player.cpp: COMPILE_ERROR error C2664: 'SKILLS_StartSkillOnUnit' : cannot convert parameter 2 from 'D2SkillRefStrc *' to 'D2ClientSkillArgsStrc *'
  - D2Client/UNIT/PlrSkills.cpp: COMPILE_ERROR error C2664: 'SOUNDINST_UpdateUnitHint' : cannot convert parameter 1 from 'void *' to 'D2UnitStrc *'
  - D2Client/UNIT/UnitMode.cpp: COMPILE_ERROR error C2664: 'AUTOMAP_UpdatePathAndMove' : cannot convert parameter 2 from 'D2ActiveRoomStrc *' to 'int'
  - D2Client/UNIT/UnitSnd.cpp: COMPILE_ERROR error C2664: 'SOUNDINST_UpdateUnitHint' : cannot convert parameter 1 from 'D2TimedHintEntryStrc *' to 'D2UnitStrc *'
  - D2Client/Unknown_0044B400.cpp: COMPILE_ERROR error C2664: 'WINMAIN_LauncherRun' : cannot convert parameter 2 from 'D2ClientCharRecordStrc *' to 'D2ConfigStrc *'
  - D2Client/Unknown_0044BA20.cpp: COMPILE_ERROR error C2660: 'UI_ToggleListDialog' : function does not take 1 arguments
  - D2Client/Unknown_0046ACE0.cpp: COMPILE_ERROR error C2556: 'unsigned int SEED_RollRandomNumber(D2SeedStrc *)' : overloaded function differs only by return type from '
  - D2Client/Unknown_00477620.cpp: COMPILE_ERROR error C2373: 'SEED_RollRandomNumber' : redefinition; different type modifiers
  - D2Client/Unknown_0047CC90.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'void *'
  - D2Client/Unknown_004A6260.cpp: COMPILE_ERROR error C2664: 'CMDTBL_QueryKey' : cannot convert parameter 4 from 'int *' to 'unsigned short *'
  - D2Client/Unknown_004C9420.cpp: COMPILE_ERROR error C2664: 'SOUNDINST_StopSound' : cannot convert parameter 1 from 'void *' to 'int'
  - D2Client/Unknown_004C9D50.cpp: COMPILE_ERROR error C2440: 'return' : cannot convert from 'int' to 'D2UnitStrc *'
  - D2Client/Unknown_004DCAA0.cpp: COMPILE_ERROR error C2664: 'SOUNDINST_IsTypeOneSound' : cannot convert parameter 1 from 'void *' to 'int'
  - ... 34 more in the branch's report
- **bulk-types-d2client reverts (16:47 PT), for lanes 1 and 13**:
  - D2Client/CORE/ARCHIVE.CPP: 0x00601340 CelFileNormalize keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Cursor.cpp: 0x006018C0 CelGetWidth keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004743D0 DLIGHTMAP_ReleaseLight keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x00477680 DLIGHTMAP_GetLocalBloodPalette keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DB050 GFXUTIL_GetCofLayerOverrideTransLvl keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DB140 GFXUTIL_GetCofLayerNewTransLvl keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DB570 GFXUTIL_GetBodyLocItemShift keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DB2E0 GFXUTIL_GetLayerInfo keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DBCF0 GFXUTIL_InitMonsterCelContext keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/GfxUtil.cpp: 0x006280A0 ITEMS_CheckItemFlag keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x004776C0 VIEW_SetGamma keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x0044C990 GAME_DrawGameView keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x0044B7A0 WINMAIN_GetClientInfo keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x00600790 D2CMPLoadProjectRecord keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x0044E400 GAME_LoadingTimerCallback keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x00477CA0 INV_SendPacket67 keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x0061C0B0 ENVIRONMENT_GetLightColorFromAct keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x005173D3 FAULT_ExchangeRecordHandler keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Record.cpp: 0x005173D3 FAULT_ExchangeRecordHandler keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x005022F0 D2Win_10130_DrawFramedTextEx keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004A40D0 QUESTLOG_SetQuestRecord keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004A1600 TEXT_HandleNpcTextPacket keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004D9D70 PLRSKILLS_SetStateStat keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004B2620 NPCMENU_CopyQuestBuffer keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004B90D0 MONSTER_SetValue keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004B8CF0 MONSTER_HandleTradePacket keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x0061A070 DUNGEON_SetClientIsInSight keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x0061A0C0 DUNGEON_UnsetClientIsInSight keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004802E0 WARDENCLIENT_ProcessWardenRequest keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x00466360 CUNIT_AddClientMonster keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Select.cpp: 0x0065A950 UNITFINDS_InitializeUnitFindData keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Select.cpp: 0x00619790 DUNGEON_GetAdjacentRoomsListFromRoom keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x00619C40 DUNGEON_GetRoomClientRect keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x006196A0 DUNGEON_GetWallTilesFromRoom keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x006196E0 DUNGEON_GetRoofTilesFromRoom keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x0061C0E0 ENVIRONMENT_GetIntensityFromAct keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x0061C0B0 ENVIRONMENT_GetLightColorFromAct keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x00472280 SEED_RollInRange keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x00619720 DUNGEON_GetTileDataFromAct keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x004F68E0 D2GFX_FloorTileDraw keeps its own type (the unit changes with the definition's)
  - ... 134 more in the branch's report
- **bulk-types-d2client reverts (16:42 PT), for lanes 1 and 13**:
  - D2Client/CORE/ARCHIVE.CPP: 0x00601340 CelFileNormalize keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Cursor.cpp: 0x006018C0 CelGetWidth keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004743D0 DLIGHTMAP_ReleaseLight keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x00477680 DLIGHTMAP_GetLocalBloodPalette keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DB050 GFXUTIL_GetCofLayerOverrideTransLvl keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DB140 GFXUTIL_GetCofLayerNewTransLvl keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DB570 GFXUTIL_GetBodyLocItemShift keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DB2E0 GFXUTIL_GetLayerInfo keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DBCF0 GFXUTIL_InitMonsterCelContext keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/GfxUtil.cpp: 0x006280A0 ITEMS_CheckItemFlag keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x004776C0 VIEW_SetGamma keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x0044C990 GAME_DrawGameView keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x0044B7A0 WINMAIN_GetClientInfo keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x00600790 D2CMPLoadProjectRecord keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x0044E400 GAME_LoadingTimerCallback keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x00477CA0 INV_SendPacket67 keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x0061C0B0 ENVIRONMENT_GetLightColorFromAct keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x005173D3 FAULT_ExchangeRecordHandler keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Record.cpp: 0x005173D3 FAULT_ExchangeRecordHandler keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x005022F0 D2Win_10130_DrawFramedTextEx keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004A40D0 QUESTLOG_SetQuestRecord keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004A1600 TEXT_HandleNpcTextPacket keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004D9D70 PLRSKILLS_SetStateStat keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004B2620 NPCMENU_CopyQuestBuffer keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004B90D0 MONSTER_SetValue keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004B8CF0 MONSTER_HandleTradePacket keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x0061A070 DUNGEON_SetClientIsInSight keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x0061A0C0 DUNGEON_UnsetClientIsInSight keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004802E0 WARDENCLIENT_ProcessWardenRequest keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x00466360 CUNIT_AddClientMonster keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Select.cpp: 0x0065A950 UNITFINDS_InitializeUnitFindData keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Select.cpp: 0x00619790 DUNGEON_GetAdjacentRoomsListFromRoom keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x00619C40 DUNGEON_GetRoomClientRect keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x006196A0 DUNGEON_GetWallTilesFromRoom keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x006196E0 DUNGEON_GetRoofTilesFromRoom keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x0061C0E0 ENVIRONMENT_GetIntensityFromAct keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x0061C0B0 ENVIRONMENT_GetLightColorFromAct keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x00472280 SEED_RollInRange keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x00619720 DUNGEON_GetTileDataFromAct keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x004F68E0 D2GFX_FloorTileDraw keeps its own type (the unit changes with the definition's)
  - ... 134 more in the branch's report
- **bulk-types-d2direct3d reverts (16:11 PT), for lanes 1 and 13**:
  - D2Direct3D/Src/d3dCore.cpp: 0x006BBCE0 sub_006BBCE0_Run keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B9710 D3D_SetAmbientColor keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x00414DE0 SRegLoadData keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B42F0 D3DCORE_EnumerateD3DDevices keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B3FD0 D3DCORE_EnumerateDisplayMode keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B1B60 D3D_EnumTextureFormatCallback keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BB3E0 D3DFLOORCACHE_FloorCacheDestroy keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BADC0 D3DSUBTILECACHE_SubtileCacheDestroy keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BADC0 D3DSUBTILECACHE_SubtileCacheDestroy keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BB3E0 D3DFLOORCACHE_FloorCacheDestroy keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BAFC0 D3DFLOORCACHE_FloorCacheInit keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BA9A0 D3DSUBTILECACHE_SubtileCacheInit keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BA420 D3DTEXTURECACHE_InitPool keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B7F20 D3D_UtilPoint keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B8E60 D3D_TileDrawTrans keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B8E90 D3D_TileDrawLit keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B9170 D3D_FloorTileDraw keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dFloorCache.cpp: 0x006B3730 D3DCORE_CreateMemoryTexture keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSmack.cpp: 0x006C6A80 SBmpDecodeImage keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006B3730 D3DCORE_CreateMemoryTexture keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006B5BB0 D3DSPRITE_ClearResourceEntries keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006B38A0 D3DCORE_CopySurface keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006BA760 D3DTEXTURECACHE_MoveToTail keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006BA920 D3DTEXTURECACHE_AllocOrEvict keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006B9780 D3D_SetColorPacked keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7250.cpp: 0x006B58A0 D3DCORE_CreateDeviceTexture keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7250.cpp: 0x006B38A0 D3DCORE_CopySurface keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7FD0.cpp: 0x006B9780 D3D_SetColorPacked keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7FD0.cpp: 0x006B83A0 D3D_TileDrawPerspective keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7FD0.cpp: 0x005FDEA0 D2CMPTileValidate keeps its own type (the unit changes with the definition's)
- **bulk-types-d2game reverts (15:57 PT), for lanes 1 and 13**:
  - D2Game/Ai/AiThink4.cpp: 0x005EABF0 AITHINK_ShadowMasterCanUseSkill keeps its own type (the unit changes with the definition's)
  - D2Game/Ai/AiThink4.cpp: 0x005DC380 AIUTIL_GetDistanceToCoordinates_FullUnitSize keeps its own type (the unit changes with the definition's)
  - D2Game/Ai/AiThink4.cpp: 0x005DC380 AIUTIL_GetDistanceToCoordinates_FullUnitSize keeps its own type (the unit changes with the definition's)
  - D2Game/Ai/AiThink4.cpp: 0x0058BC40 ACT5Q4_OnNihlathakActivated keeps its own type (the unit changes with the definition's)
  - D2Game/Ai/AiThink4.cpp: 0x005DF850 AITACTICS_UseSkillInRange keeps its own type (the unit changes with the definition's)
  - D2Game/Ai/AiThink4.cpp: 0x0053DFF0 D2GAME_SendPacket0x8A keeps its own type (the unit changes with the definition's)
  - D2Game/Ai/AiThink4.cpp: 0x005A6190 MONSTERMODE_GetAiParamFromUnit keeps its own type (the unit changes with the definition's)
  - D2Game/Ai/AiThink4.cpp: 0x005A6260 MONSTERMODE_SetVelocityParams keeps its own type (the unit changes with the definition's)
  - D2Game/Ai/AiUtil.cpp: 0x00619790 DUNGEON_GetAdjacentRoomsListFromRoom keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/CCmd.cpp: 0x0052B4F0 SERVER_HackListClient keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/CCmd.cpp: 0x0052E9B0 GAME_HandleGameListRequest keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Clients.cpp: 0x00619790 DUNGEON_GetAdjacentRoomsListFromRoom keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Clients.cpp: 0x0053BC50 D2GAME_PACKETS_SendPacket0x07 keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Game.cpp: 0x00424E40 SBigDel keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Game.cpp: 0x0052DFB0 GAME_SendUnitRemovalToClient keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Game.cpp: 0x00539DA0 ClientRemoveFromGame keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Game.cpp: 0x0053B1B0 D2GAME_PACKETS_SendGameListEntry keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Game.cpp: 0x0052B2D0 SERVER_ReadGamePacket keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Game.cpp: 0x0052B2F0 SERVER_ReadSystemPacket keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Game.cpp: 0x0052B310 SERVER_ReadAdminPacket keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Game.cpp: 0x00622E70 UNITS_GetInventoryGoldLimit keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Game.cpp: 0x0052B330 SERVER_SendPacketToClient keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Game.cpp: 0x00619790 DUNGEON_GetAdjacentRoomsListFromRoom keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Game.cpp: 0x00564A00 TASK_QueueGame keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Level.cpp: 0x0053BC50 D2GAME_PACKETS_SendPacket0x07 keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Level.cpp: 0x0053BC90 D2GAME_PACKETS_SendPacket0x08 keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Level.cpp: 0x00619790 DUNGEON_GetAdjacentRoomsListFromRoom keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/SCmd.cpp: 0x0052B330 SERVER_SendPacketToClient keeps its own type (the unit changes with the definition's)
  - D2Game/GAME/Task.cpp: 0x00539DA0 ClientRemoveFromGame keeps its own type (the unit changes with the definition's)
  - D2Game/ITEMS/ItemMode.cpp: 0x0062A360 D2COMMON_11079_Return0 keeps its own type (the unit changes with the definition's)
  - D2Game/ITEMS/ItemMode.cpp: 0x0063C550 D2COMMON_10267_Return keeps its own type (the unit changes with the definition's)
  - D2Game/ITEMS/ItemMode.cpp: 0x00628320 ITEMS_SetItemCell keeps its own type (the unit changes with the definition's)
  - D2Game/ITEMS/ItemMode.cpp: 0x006282D0 ITEMS_SetCellOverlap keeps its own type (the unit changes with the definition's)
  - D2Game/ITEMS/ItemMode.cpp: 0x005608C0 ITEMMODE_MoveExcessBeltItems keeps its own type (the unit changes with the definition's)
  - D2Game/ITEMS/ItemMode.cpp: 0x005458E0 QUESTS_SendLogUpdate keeps its own type (the unit changes with the definition's)
  - D2Game/ITEMS/ItemMode.cpp: 0x0053D010 D2GAME_UpdateClientItem keeps its own type (the unit changes with the definition's)
  - D2Game/ITEMS/ItemMode.cpp: 0x00552F60 SUNIT_GetServerUnit keeps its own type (the unit changes with the definition's)
  - D2Game/ITEMS/ItemMode.cpp: 0x00555DA0 D2GAME_GetFreeSpaceEx keeps its own type (the unit changes with the definition's)
  - D2Game/ITEMS/ItemMode.cpp: 0x00558AA0 D2GAME_DropItem keeps its own type (the unit changes with the definition's)
  - D2Game/ITEMS/ItemMode.cpp: 0x0055BF50 ITEMMODE_ClearTargetingFlags keeps its own type (the unit changes with the definition's)
  - ... 103 more in the branch's report
- **bulk-headers-d2gfx reverts (15:26 PT), for lanes 1 and 13**:
  - D2Client/D2Client.h (via D2Client/UNIT/Item.cpp): NOT_ALL_EQUAL 0x004C4740
  - D2Client/GAME/Wall2.cpp: COMPILE_ERROR error C2665: 'D2GFX_FloorTileDraw' : none of the 2 overloads could convert all the argument types
  - D2Client/UI/Hireables.cpp: NOT_ALL_EQUAL 0x00493A00 0x00493B50 0x00493CE0 0x00493E10 0x00493EB0 0x00493F80 0x00494020
  - D2Client/UI/automap.cpp: NOT_ALL_EQUAL 0x0045A7F0
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Client/Unknown_00477620.cpp: COMPILE_ERROR error C2664: 'D2GFX_SetGamma' : cannot convert parameter 1 from 'void *' to 'int'
  - D2Win/Src/D2WinEditBox.cpp: NOT_ALL_EQUAL 0x004FF620
  - D2Win/Src/D2WinPopup.cpp: NOT_ALL_EQUAL 0x005087A0
  - D2Win/Src/D2WinProgressBar.cpp: NOT_ALL_EQUAL 0x00507DC0
- **bulk-headers-d2ddraw reverts (15:08 PT), for lanes 1 and 13**:
  - D2DDraw/Unknown_00511DF0.cpp: NOT_ALL_EQUAL 0x00512C20 0x00512CE0
  - D2Glide/Unknown_0050BD30.cpp: COMPILE_ERROR error C2036: 'void *' : unknown size
- **bulk-headers-d2mcpclient reverts (14:58 PT), for lanes 1 and 13**:
  - D2Launch/Src/MainMenus.cpp: COMPILE_ERROR error C2664: 'CHATDLG_RequestCharCreate' : cannot convert parameter 1 from 'char [24]' to 'int'
  - D2MCPClient/Src/McpConnect.cpp: COMPILE_ERROR error C2664: 'WINMAIN_SendMcpCharCreate' : cannot convert parameter 1 from 'int' to 'const char *'
  - D2Multi/Src/ChatDlg.cpp: COMPILE_ERROR error C2664: 'WINMAIN_SendMcpCreateGame' : cannot convert parameter 1 from 'D2LaunchLoginStrc *' to 'D2McpCreateGameStrc
- **bulk-headers-d2glide reverts (14:49 PT), for lanes 1 and 13**:
  - D2Gdi/Src/gdiCore.cpp: COMPILE_ERROR ?
  - D2Glide/Src/glCore.cpp: COMPILE_ERROR Z:\home\claude\wt12x\gen/data/Source/D2Glide/Src/glCore.inc(30) : error C2440: 'initializing' : cannot convert from 'voi
- **bulk-headers-d2sound reverts (14:35 PT), for lanes 1 and 13**:
  - D2Client/Sound/SoundHdr.cpp: COMPILE_ERROR error C2664: 'D2SOUNDUTIL_ListRemove' : cannot convert parameter 1 from 'D2ClientCacheNodeStrc **' to 'D2SoundNodeStrc *
  - D2Client/Sound/SoundInst.cpp: COMPILE_ERROR error C2664: 'D2SOUNDUTIL_ListFree' : cannot convert parameter 1 from 'D2SoundUnitNodeStrc **' to 'D2SoundNodeStrc **'
  - D2Client/UNIT/UnitSnd.cpp: COMPILE_ERROR error C2664: 'D2SOUNDUTIL_ListAddHead' : cannot convert parameter 1 from 'D2TimedHintNodeStrc **' to 'D2SoundNodeStrc **
  - D2Sound/Src/D2SoundFast.cpp: COMPILE_ERROR error C2664: 'D2SOUNDSMP_ReadWaveHeader' : cannot convert parameter 1 from 'void *' to 'const unsigned int *'
- **bulk-headers-d2lang reverts (14:21 PT), for lanes 1 and 13**:
  - D2Client/D2Client.h (via D2Client/UNIT/Item.cpp): NOT_ALL_EQUAL 0x004C4740
  - D2Client/UI/inv_0048DD90.cpp: NOT_ALL_EQUAL 0x0048DD90
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Client/UI/ui.cpp: COMPILE_ERROR error C2664: 'Unicode::strcat' : cannot convert parameter 2 from 'const wchar_t *' to 'const Unicode *'
  - D2Common/DATATBLS/DataTbls.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'const wchar_t *' to 'const Unicode *'
  - D2Common/DATATBLS/ItemTbls.cpp: COMPILE_ERROR error C2664: 'STRTABLE_FindString' : cannot convert parameter 2 from 'const Unicode **' to 'const wchar_t **'
  - D2Common/DATATBLS/ItemTbls_00634DC0.cpp: COMPILE_ERROR error C2664: 'STRTABLE_FindString' : cannot convert parameter 2 from 'const Unicode **' to 'const wchar_t **'
  - D2Common/Unknown_0063F690.cpp: COMPILE_ERROR error C2664: 'sub_00526790' : cannot convert parameter 2 from 'const wchar_t *' to 'const unsigned short *'
  - D2Common/Unknown_006634F0.cpp: COMPILE_ERROR error C2371: 'Unicode' : redefinition; different basic types
  - D2Multi/Src/ChatDlg.cpp: COMPILE_ERROR error C2660: 'STR_GroupUint64DigitsWithSuffix' : function does not take 4 arguments
  - D2Win/Src/D2Comp.cpp: NOT_ALL_EQUAL 0x00504570
  - D2Win/Src/D2WinEditBox.cpp: COMPILE_ERROR error C2664: 'UNICODE_StrLen' : cannot convert parameter 1 from 'unsigned short *' to 'const Unicode *'
  - D2Win/Src/D2WinFont.cpp: COMPILE_ERROR error C2664: 'UNICODE_ToUnicode' : cannot convert parameter 1 from 'wchar_t *' to 'Unicode *'
  - Fog/Src/ErrorManager.cpp: NOT_ALL_EQUAL 0x00407A80
- **bulk-headers-d2hell reverts (14:02 PT), for lanes 1 and 13**:
  - D2CMP/SRC/CelCmp.cpp: COMPILE_ERROR error C2664: 'HELL_CopyRect' : cannot convert parameter 1 from 'void *' to 'unsigned char *'
  - D2Client/Sound/SoundHdr.cpp: COMPILE_ERROR error C2664: 'ARCHIVE_AllocateBufferAndReadFile' : cannot convert parameter 3 from 'int *' to 'unsigned int *'
  - D2Common/DATATBLS/FieldTbls.cpp: COMPILE_ERROR error C2664: 'ARCHIVE_AllocateBufferAndReadFile' : cannot convert parameter 3 from 'int *' to 'unsigned int *'
  - D2Common/DATATBLS/ItemTbls.cpp: NOT_ALL_EQUAL 0x00633730 0x00633F40
- **bulk-headers-d2gdi reverts (13:48 PT), for lanes 1 and 13**:
  - D2DDraw/D2DDraw.h (via D2DDraw/Src/ddDebugFont.cpp): COMPILE_ERROR error C2036: 'void *' : unknown size
  - D2DDraw/D2DDraw.h (via D2DDraw/Src/ddSmack.cpp): COMPILE_ERROR error C2036: 'void *' : unknown size
  - D2DDraw/D2DDraw.h (via D2DDraw/Unknown_005125E0.cpp): COMPILE_ERROR error C2036: 'void *' : unknown size
  - D2DDraw/Src/ddCore.cpp: COMPILE_ERROR Source\Include\D2GdiDecls.h(32) : error C2371: 'gpSurfaceBits' : redefinition; different basic types
  - D2DDraw/Unknown_00511DF0.cpp: COMPILE_ERROR Source\Include\D2GdiDecls.h(32) : error C2371: 'gpSurfaceBits' : redefinition; different basic types
  - D2Gdi/Unknown_006C8A60.cpp: NOT_ALL_EQUAL 0x006C8F70 0x006C9030
- **bulk-headers-storm reverts (13:37 PT), for lanes 1 and 13**:
  - Bnclient/Unknown_0052A240.cpp: COMPILE_ERROR z:\home\claude\wt12x\source\include\stpl.h(247) : error C2660: 'operator new' : function does not take 2 arguments
  - D2BNClient/BnDownload.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'const char *' to 'char *'
  - D2BNClient/BnSend.cpp: COMPILE_ERROR error C2664: 'SUniConvertWinToUTF16' : cannot convert parameter 2 from 'const char *' to 'const unsigned char *'
  - D2BNClient/D2BNClient.h (via D2BNClient/BNetGW.cpp): COMPILE_ERROR error C2664: 'SRegLoadData' : cannot convert parameter 6 from 'unsigned int *' to 'unsigned long *'
  - D2Client/D2Client.h (via D2Client/UNIT/Item.cpp): NOT_ALL_EQUAL 0x004C4740
  - D2Client/D2Client.h (via D2Client/WARDEN/WardenClient.cpp): COMPILE_ERROR error C2664: 'SBigNew' : cannot convert parameter 1 from 'void **' to 'D2StormBigStrc **'
  - D2Client/UI/inv_0048BC10.cpp: NOT_ALL_EQUAL 0x0048BC10
  - D2Common/D2Common.h (via D2Common/DATATBLS/ItemTbls.cpp): NOT_ALL_EQUAL 0x00633730 0x00633F40
  - D2Common/D2Common.h (via D2Common/DATATBLS/ItemTbls_00634DC0.cpp): NOT_ALL_EQUAL 0x00634DC0
  - D2DDraw/Src/ddCore.cpp: COMPILE_ERROR error C2664: 'SRegLoadData' : cannot convert parameter 6 from 'unsigned int *' to 'unsigned long *'
  - D2DDraw/Src/ddSmack.cpp: COMPILE_ERROR error C2664: 'SBmpDecodeImage' : cannot convert parameter 2 from 'void *' to 'const unsigned char *'
  - D2Direct3D/Src/d3dCore.cpp: COMPILE_ERROR error C2664: 'SRegLoadData' : cannot convert parameter 4 from 'unsigned int [4]' to 'unsigned char *'
  - D2Direct3D/Src/d3dSmack.cpp: COMPILE_ERROR error C2664: 'SBmpDecodeImage' : cannot convert parameter 2 from 'void *' to 'const unsigned char *'
  - D2Game/GAME/Game.cpp: COMPILE_ERROR error C2664: 'SBigDel' : cannot convert parameter 1 from 'void *' to 'D2StormBigStrc *'
  - D2Gdi/Src/gdiSmack.cpp: COMPILE_ERROR error C2664: 'SBmpDecodeImage' : cannot convert parameter 2 from 'void *' to 'const unsigned char *'
  - D2Glide/Src/glSmack.cpp: COMPILE_ERROR error C2664: 'SBmpDecodeImage' : cannot convert parameter 2 from 'void *' to 'const unsigned char *'
  - D2Hell/D2Hell.h (via D2Hell/SRC/Archive.cpp): COMPILE_ERROR error C2440: '=' : cannot convert from 'const char *' to 'char *'
  - D2Hell/SRC/Archive.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'const char *' to 'char *'
  - D2Launch/Src/CharSel.cpp: NOT_ALL_EQUAL 0x00439210
  - D2Multi/Src/ComCallback.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'const char *' to 'char *'
  - Fog/Src/ErrorManager.cpp: COMPILE_ERROR error C2664: 'SFileReadFileEx2' : cannot convert parameter 2 from 'void *' to 'unsigned char *'
  - Storm/SOURCE/SBig_00423100.cpp: COMPILE_ERROR error C2011: 'D2StormArrayAStrc' : 'struct' type redefinition
  - Storm/SOURCE/SBig_004242C0.cpp: COMPILE_ERROR error C2011: 'D2StormArrayAStrc' : 'struct' type redefinition
  - Storm/Unknown_00421EA0.cpp: COMPILE_ERROR error C2011: 'D2StormArrayAStrc' : 'struct' type redefinition
  - Storm/zlib/deflate.c: COMPILE_ERROR Source\Include\StormDecls.h(52) : error C2059: syntax error : ')'
  - Storm/zlib/inflate.c: COMPILE_ERROR Source\Include\StormDecls.h(52) : error C2059: syntax error : ')'
- **bulk-headers-d2bnclient reverts (13:14 PT), for lanes 1 and 13**:
  - D2BNClient/BnDownload.cpp: COMPILE_ERROR error C2660: 'BNSEND_SendDisplayAd' : function does not take 2 arguments
  - D2BNClient/BnSend.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'int' to 'const char *'
  - D2BNClient/Unknown_00518C00.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'int (__cdecl *)(int,int)' to 'void (__cdecl *)(void)'
  - D2BNClient/Unknown_00521BF0.cpp: COMPILE_ERROR error C2664: 'BNDOWNLOAD_RunCheckRevision' : cannot convert parameter 1 from 'unsigned int *' to 'int *'
  - D2BNClient/grid.cpp: COMPILE_ERROR error C2664: 'BNDOWNLOAD_DecryptData' : cannot convert parameter 3 from 'char [20]' to 'unsigned int'
  - D2Client/D2Client.h (via D2Client/WARDEN/WardenClient.cpp): COMPILE_ERROR error C2440: '=' : cannot convert from 'void *' to 'D2ClientServiceStrc *'
  - D2Client/UI/inv.cpp: COMPILE_ERROR Source\Include\D2BNClientDecls.h(15) : error C2556: 'void *BNCLIENT_GetInterfaceTable(void)' : overloaded function diffe
  - D2Client/UNIT/CUnit.cpp: COMPILE_ERROR Source\Include\D2BNClientDecls.h(15) : error C2556: 'void *BNCLIENT_GetInterfaceTable(void)' : overloaded function diffe
- **bulk-headers-d2cmp reverts (12:53 PT), for lanes 1 and 13**:
  - D2Client/CORE/ARCHIVE.CPP: COMPILE_ERROR error C2664: 'CelFileNormalize' : cannot convert parameter 6 from 'char [260]' to 'int'
  - D2Client/ENGINE/Cursor.cpp: NOT_ALL_EQUAL 0x004684C0 0x004685C0
  - D2Client/GAME/Game.cpp: COMPILE_ERROR error C2664: 'D2CMPLoadProjectRecord' : cannot convert parameter 1 from 'D2TileLibraryHeaderStrc **' to 'D2TileLibraryHa
  - D2Client/Unknown_00477620.cpp: COMPILE_ERROR error C2664: 'D2CMPGetTileCacheHits' : cannot convert parameter 1 from 'unsigned int *' to 'int *'
  - D2Client/Unknown_004BBE10.cpp: NOT_ALL_EQUAL 0x004BC340
  - D2Common/DRLG/Drlg.cpp: COMPILE_ERROR error C2664: 'TileLibraryGetTiles' : cannot convert parameter 1 from 'D2TileLibraryHeaderStrc *[32]' to 'D2TileLibraryHa
  - D2Common/DRLG/DrlgAnim.cpp: COMPILE_ERROR error C2664: 'TileLibraryGetTiles' : cannot convert parameter 1 from 'D2TileLibraryHeaderStrc **' to 'D2TileLibraryHashS
  - D2Common/DRLG/RoomTile.cpp: COMPILE_ERROR error C2664: 'TileLibraryGetTiles' : cannot convert parameter 1 from 'D2TileLibraryHeaderStrc **' to 'D2TileLibraryHashS
  - D2Direct3D/Unknown_006B7FD0.cpp: COMPILE_ERROR error C2664: 'D2CMPTileValidate' : cannot convert parameter 1 from 'void *' to 'D2TileLibraryEntryStrc *'
  - D2Gdi/Src/gdiCore.cpp: COMPILE_ERROR error C2664: 'CelDrawEx' : cannot convert parameter 10 from 'unsigned char *' to 'int'
- **bulk-headers-fog reverts (12:35 PT), for lanes 1 and 13**:
  - D2CMP/D2CMP.h (via D2CMP/SRC/SpriteCache.cpp): COMPILE_ERROR error C2668: 'FOG_AsyncDataLoadFileEx' : ambiguous call to overloaded function
  - D2CMP/SRC/SpriteCache.cpp: COMPILE_ERROR error C2664: 'FOG_AsyncDataLoadFileEx' : cannot convert parameter 7 from 'D2CmpLoadDescStrc *' to 'AsyncDataLoadFileCall
  - D2Client/D2Client.h (via D2Client/UNIT/Item.cpp): NOT_ALL_EQUAL 0x004C4740
  - D2Client/Sound/SoundHdr.cpp: COMPILE_ERROR error C2664: 'FOG_CreateBinFile' : cannot convert parameter 1 from 'void *' to 'char *'
  - D2Client/UI/inv_0048DD90.cpp: NOT_ALL_EQUAL 0x0048DD90
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Common/DATATBLS/DataTbls.cpp: COMPILE_ERROR error C2664: 'FOG_CreateBinFile' : cannot convert parameter 1 from 'void *' to 'char *'
  - D2Common/DATATBLS/ItemTbls_00634DC0.cpp: NOT_ALL_EQUAL 0x00634DC0
  - D2Common/DATATBLS/MissileTbls.cpp: NOT_ALL_EQUAL 0x00661B20
  - D2Common/DATATBLS/TokTbls.cpp: NOT_ALL_EQUAL 0x0065B1B0
  - D2Common/QuestRecord/QuestRecord.cpp: COMPILE_ERROR error C2664: 'FOG_AllocPool' : cannot convert parameter 1 from 'void *' to 'D2PoolSystemStrc *'
  - D2Common/Waypoint/Waypoint.cpp: COMPILE_ERROR error C2664: 'FOG_AllocPool' : cannot convert parameter 1 from 'void *' to 'D2PoolSystemStrc *'
  - D2Direct3D/Src/d3dCore.cpp: NOT_ALL_EQUAL 0x006B42F0 0x006B4C90
  - D2Game/MONSTER/MonsterRegion.cpp: COMPILE_ERROR error C2664: 'FOG_AllocPool' : cannot convert parameter 1 from 'void *' to 'D2PoolSystemStrc *'
  - D2Gfx/SRC/Window.cpp: NOT_ALL_EQUAL 0x004F52E0
  - D2Launch/Src/CharSel.cpp: NOT_ALL_EQUAL 0x00439210
  - D2MCPClient/D2MCPClient.h (via D2MCPClient/Unknown_0044A170.cpp): COMPILE_ERROR error C2664: 'D2QSSOCKET_SendPacket' : cannot convert parameter 1 from 'void *' to 'D2ThreadRecord006BC5A0Strc *'
  - D2MCPClient/Src/McpConnect.cpp: COMPILE_ERROR error C2664: 'D2QSSOCKET_DestroyRecord' : cannot convert parameter 1 from 'void *' to 'D2ThreadRecord006BC5A0Strc *'
  - D2Multi/Unknown_0043C8A0.cpp: COMPILE_ERROR error C2664: 'FOG_ComputeChecksum' : cannot convert parameter 1 from 'const unsigned char *' to 'unsigned char *'
  - D2Win/Src/D2Comp.cpp: COMPILE_ERROR error C2664: 'FOG_CreateBinFile' : cannot convert parameter 1 from 'void *' to 'char *'
  - Fog/Src/D2QSSocket.cpp: COMPILE_ERROR error C2664: 'FOG_SOCKET_Receive' : cannot convert parameter 2 from 'unsigned char *' to 'char *'
  - Fog/Src/ErrorManager.cpp: COMPILE_ERROR error C2228: left of '.bCaptured' must have class/struct/union
  - Fog/Src/Excel/Excel.cpp: COMPILE_ERROR error C2664: 'BITMANIP_SetBitState' : cannot convert parameter 1 from 'char *' to 'unsigned char *'
  - Fog/Src/QServer/QServerNT.cpp: COMPILE_ERROR error C2664: 'QSERVER_CheckRecordThreshold' : cannot convert parameter 2 from 'unsigned long *' to 'const unsigned int *
  - Fog/Unknown_00401DF0.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'void *' to 'SymGetModuleInfo64Fn'
  - Fog/Unknown_00402280.cpp: COMPILE_ERROR error C2064: term does not evaluate to a function taking 2 arguments
  - Fog/Unknown_00402380.cpp: COMPILE_ERROR error C2064: term does not evaluate to a function taking 10 arguments
  - Fog/Unknown_00402530.cpp: COMPILE_ERROR error C2064: term does not evaluate to a function taking 2 arguments
  - Fog/Unknown_004025F0.cpp: COMPILE_ERROR error C2064: term does not evaluate to a function taking 9 arguments
- **bulk-headers-d2multi reverts (12:12 PT), for lanes 1 and 13**:
  - D2Multi/Src/ComCallback.cpp: COMPILE_ERROR Z:\home\claude\wt12x\gen/data/Source/D2Multi/Src/ComCallback.inc(15) : error C2372: 'gpJoinGameClickBoxCelFile' : redefi
- **bulk-headers-d2win reverts (12:07 PT), for lanes 1 and 13**:
  - D2Client/GAME/SCmd.cpp: COMPILE_ERROR error C2660: 'D2Win_10130_DrawFramedTextEx' : function does not take 4 arguments
  - D2Client/UI/chat.cpp: COMPILE_ERROR error C2664: 'D2WINFONT_SplitText' : cannot convert parameter 2 from 'unsigned int *' to 'int *'
  - D2Client/UI/inv_0048BC10.cpp: COMPILE_ERROR error C2664: 'D2Win_10117_DrawText' : cannot convert parameter 1 from 'unsigned short []' to 'const Unicode *'
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Launch/Src/CharSel.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Launch/Src/MainMenus.cpp: COMPILE_ERROR Source\Include\D2WinApi.h(37) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Multi/D2Multi.h (via D2Multi/Src/ChatDlg.cpp): COMPILE_ERROR error C2664: 'BUTTON_Create' : cannot convert parameter 6 from 'int' to 'void *'
  - D2Multi/Src/ChatDlg.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Multi/Src/ComCallback.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/D2WinAnimImage.cpp: COMPILE_ERROR Source\Include\D2WinApi.h(37) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2Comp.cpp: COMPILE_ERROR Source\Include\D2WinApi.h(37) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinAccountList.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinButton.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinEditBox.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinImage.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinList.cpp: COMPILE_ERROR Source\Include\D2WinApi.h(37) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinMain.cpp: COMPILE_ERROR error C2664: 'LIST_Create' : cannot convert parameter 5 from 'int' to 'D2WinListInitStrc *'
  - D2Win/Src/D2WinPopup.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinProgressBar.cpp: COMPILE_ERROR Source\Include\D2WinApi.h(37) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinScrollbar.cpp: COMPILE_ERROR Source\Include\D2WinApi.h(37) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinSmack.cpp: COMPILE_ERROR Source\Include\D2WinApi.h(37) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinTextBox.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinTimer.cpp: COMPILE_ERROR Source\Include\D2WinApi.h(37) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
- **bulk-rename-d2launch reverts (11:04 PT), for lanes 1 and 13**:
  - D2Client/Unknown_0044BA20.cpp: COMPILE_ERROR error C3861: 'D2WIN_SetResolution': identifier not found
  - D2Launch/Src/MainMenus.cpp: COMPILE_ERROR error C2036: 'D2CelFileStrc *' : unknown size
- **bulk-rename-d2game reverts (10:54 PT), for lanes 1 and 13**:
  - D2Client/UNIT/Item.cpp: NOT_ALL_EQUAL 0x004C3C00
  - D2Client/UNIT/Missile.cpp: NOT_ALL_EQUAL 0x004D7880
  - D2Client/UNIT/Player.cpp: NOT_ALL_EQUAL 0x00461250
  - D2Common/ITEMS/Items.cpp: COMPILE_ERROR error C2556: 'char ITEMS_GetInventoryPage(D2UnitStrc *)' : overloaded function differs only by return type from 'unsigne
  - D2Game/Ai/AiBaal.cpp: NOT_ALL_EQUAL 0x005FC630
  - D2Game/Ai/AiThink.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'const D2AiTableStrc *' to 'D2AiStateStrc *'
  - D2Game/Ai/AiThink4.cpp: COMPILE_ERROR error C2556: 'D2AiControlStrc *MONSTERMODE_GetAiParamFromUnit(D2UnitStrc *)' : overloaded function differs only by retur
  - D2Game/DEBUG/Debug.cpp: COMPILE_ERROR error C3861: 'GAME_LockDebugGame': identifier not found
  - D2Game/GAME/Game.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'HGAMEDATA' to 'int'
  - D2Game/ITEMS/ItemMode.cpp: COMPILE_ERROR error C2664: 'ITEMS_GetInventoryPage' : cannot convert parameter 1 from 'Unit *' to 'D2UnitStrc *'
  - D2Game/MONSTER/MonsterMode.cpp: NOT_ALL_EQUAL 0x005A6B70 0x005A7C20
  - D2Game/Quests/QUESTS.CPP: NOT_ALL_EQUAL 0x005440A0
  - D2Game/UNIT/SUNITNPC.CPP: COMPILE_ERROR error C2660: 'ITEMS_Duplicate' : function does not take 2 arguments
  - D2Game/Unknown_0054DAC0.cpp: COMPILE_ERROR error C2664: 'SKILLS_GameTileToSubtileCoords' : cannot convert parameter 1 from 'long *' to 'int *'
- **bulk-rename-d2client reverts (10:43 PT), for lanes 1 and 13**:
  - D2Client/D2Client.h (via D2Client/CORE/ARCHIVE.CPP): COMPILE_ERROR Source\D2Client\D2Client.h(341) : error C2146: syntax error : missing ';' before identifier 'gwszImeResult'
  - D2Client/D2Client.h (via D2Client/CORE/WINMAIN.CPP): COMPILE_ERROR Source\Include\D2LangApi.h(12) : error C4430: missing type specifier - int assumed. Note: C++ does not support default-i
  - D2Client/D2Client.h (via D2Client/ENGINE/Cursor.cpp): COMPILE_ERROR Source\D2Client\D2Client.h(342) : error C2146: syntax error : missing ';' before identifier 'gwszImeComposition'
  - D2Client/DRAW/dLightMap.cpp: COMPILE_ERROR error C2664: 'D2GFX_DebugDraw' : cannot convert parameter 1 from 'unsigned int [64][64]' to 'unsigned int *'
  - D2Client/ENGINE/GfxUtil.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'D2GfxMotionStrc *' to 'D2BallisticStrc *'
  - D2Client/GAME/Game.cpp: COMPILE_ERROR error C2446: '!=' : no conversion from 'Context *' to 'D2DrlgActStrc *'
  - D2Client/GAME/Roster.cpp: COMPILE_ERROR error C2039: 'Squelch' : is not a member of 'D2CommonIgnoreListStrc'
  - D2Client/GAME/View.cpp: NOT_ALL_EQUAL 0x00476BC0
  - D2Client/GAME/Wall2.cpp: COMPILE_ERROR error C3861: 'GFX_CreateSplash': identifier not found
  - D2Client/SKILLS/SkillsEMon.cpp: COMPILE_ERROR error C3861: 'AUTOMAP_RequestAtNearTarget': identifier not found
  - D2Client/SKILLS/SkillsMon.cpp: COMPILE_ERROR error C3861: 'AUTOMAP_RequestAtNearTarget': identifier not found
  - D2Client/Sound/SoundHdr.cpp: COMPILE_ERROR error C2440: 'return' : cannot convert from 'int *' to 'int'
  - D2Client/Sound/SoundInst.cpp: COMPILE_ERROR error C3861: 'SOUNDINST_StopSlot': identifier not found
  - D2Client/UI/Hireables.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'D2HirelingIconRecordStrc *' to 'void **'
  - D2Client/UI/Party.cpp: COMPILE_ERROR error C3861: 'GAME_GetBuySellButtonCells': identifier not found
  - D2Client/UI/QuestLog.cpp: COMPILE_ERROR error C3861: 'MONSTER_GetGameQuestFlags': identifier not found
  - D2Client/UI/SkillDesc.cpp: COMPILE_ERROR error C3861: 'GFX_IsRainLevel': identifier not found
  - D2Client/UI/SkillDesc_004E1FF0.cpp: COMPILE_ERROR error C3861: 'AUTOMAP_RequestAtNearTarget': identifier not found
  - D2Client/UI/chat.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'Unicode [32]'
  - D2Client/UI/dialog.cpp: COMPILE_ERROR error C2040: 'gpDialogList' : 'int' differs in levels of indirection from 'D2ClientDialogStrc *'
  - D2Client/UI/editbox.cpp: COMPILE_ERROR error C2065: 'gszFormatD' : undeclared identifier
  - D2Client/UI/npcmenu_004B5C60.cpp: NOT_ALL_EQUAL 0x004B5C60
  - D2Client/UI/panel.cpp: COMPILE_ERROR error C2446: '==' : no conversion from 'int' to 'D2UnitStrc *'
  - D2Client/UI/text.cpp: COMPILE_ERROR error C2039: 'AddName' : is not a member of 'D2CommonIgnoreListStrc'
  - D2Client/UNIT/CUnit.cpp: COMPILE_ERROR error C2440: 'return' : cannot convert from 'const unsigned short *' to 'const Unicode *'
  - D2Client/UNIT/Item.cpp: COMPILE_ERROR error C3861: 'INVENTORY_PlaceItemInBodyLoc': identifier not found
  - D2Client/UNIT/Missile.cpp: COMPILE_ERROR error C3861: 'AUTOMAP_RequestAtNearTarget': identifier not found
  - D2Client/UNIT/Monster.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'D2UnitStrc *' to 'int'
  - D2Client/UNIT/Player.cpp: NOT_ALL_EQUAL 0x00461250
  - D2Client/UNIT/UnitMode.cpp: COMPILE_ERROR error C3861: 'GAME_GetPing': identifier not found
  - D2Client/Unknown_0044BA20.cpp: COMPILE_ERROR error C3861: 'D2WIN_SetResolution': identifier not found
  - D2Client/Unknown_0045AE90.cpp: COMPILE_ERROR error C2065: 'gszFormatD' : undeclared identifier
  - D2Client/Unknown_0045B5F0.cpp: COMPILE_ERROR error C2065: 'gszFormatD' : undeclared identifier
  - D2Client/Unknown_00460420.cpp: COMPILE_ERROR error C3861: 'PALETTE_LoadActPalette': identifier not found
  - D2Client/Unknown_0046ACE0.cpp: COMPILE_ERROR error C3861: 'SYSTEM_GetSyncTime': identifier not found
  - D2Client/Unknown_00472210.cpp: NOT_ALL_EQUAL 0x00473910
  - D2Client/Unknown_0047A980.cpp: COMPILE_ERROR error C2371: 'gdwClientFlags' : redefinition; different basic types
  - D2Client/Unknown_004A43E0.cpp: NOT_ALL_EQUAL 0x004A60B0 0x004A61A0
  - D2Client/Unknown_004A6260.cpp: COMPILE_ERROR error C2065: 'gnMessage' : undeclared identifier
  - D2Client/Unknown_004DCAA0.cpp: COMPILE_ERROR error C2679: binary '=' : no operator found which takes a right-hand operand of type 'int' (or there is no acceptable co
  - ... 10 more in the branch's report
- **bulk-rename-d2sound reverts (10:25 PT), for lanes 1 and 13**:
  - D2Sound/Src/D2SoundFast.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'D2WaveStrc *' to 'D2SoundWaveStrc *'
  - D2Sound/Src/D2SoundSmp.cpp: COMPILE_ERROR error C3861: 'D2SOUNDSMP_ScaleToDecibels': identifier not found
- **bulk-rename-fog reverts (10:16 PT), for lanes 1 and 13**:
  - Fog/Src/ErrorManager.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'const unsigned char **' to 'Byte **'
  - Fog/Unknown_00401DF0.cpp: COMPILE_ERROR error C2373: 'gpfnSymGetModuleInfo64' : redefinition; different type modifiers
- **bulk-rename-d2cmp reverts (10:07 PT), for lanes 1 and 13**:
  - D2CMP/SRC/Codec.cpp: COMPILE_ERROR error C2369: 'ganDccFieldWidths' : redefinition; different subscripts
- **bulk-headers-d2game reverts (09:42 PT), for lanes 1 and 13**:
  - D2Client/UI/npcmenu.cpp: COMPILE_ERROR error C2373: 'SEED_RollLimitedRandomNumber' : redefinition; different type modifiers
  - D2Client/UI/text.cpp: COMPILE_ERROR error C2371: 'gnVirtualPlayerCount' : redefinition; different basic types
  - D2Client/Unknown_0046ACE0.cpp: COMPILE_ERROR error C2373: 'SEED_RollLimitedRandomNumber' : redefinition; different type modifiers
  - D2Common/DATATBLS/MonsterTbls.cpp: COMPILE_ERROR error C2373: 'DATATBLS_GetMonStatsTxtRecord' : redefinition; different type modifiers
  - D2Common/DRLG/Preset.cpp: COMPILE_ERROR error C2373: 'SEED_RollLimitedRandomNumber' : redefinition; different type modifiers
  - D2Common/ITEMS/ItemMods.cpp: NOT_ALL_EQUAL 0x0065F6A0
  - D2Game/Ai/AiGeneral.cpp: COMPILE_ERROR error C3861: 'AIGENERAL_GetAiControlFromUnit': identifier not found
  - D2Game/Ai/AiTatics.cpp: COMPILE_ERROR error C3861: 'CLIENTS_GetUnitX': identifier not found
  - D2Game/Ai/AiThink4.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'unsigned int' to 'D2AiControlStrc *'
  - D2Game/GAME/CCmd.cpp: COMPILE_ERROR error C2664: 'GAME_HandleGameListRequest' : cannot convert parameter 1 from 'const int' to 'void *'
  - D2Game/GAME/Clients.cpp: NOT_ALL_EQUAL 0x005394A0
  - D2Game/GAME/Game.cpp: COMPILE_ERROR error C2664: 'ClientRemoveFromGame' : cannot convert parameter 2 from 'int' to 'void *'
  - D2Game/GAME/Level.cpp: NOT_ALL_EQUAL 0x0053A8E0 0x0053A9B0
  - D2Game/GAME/SCmd.cpp: NOT_ALL_EQUAL 0x0053E2E0
  - D2Game/GAME/Task.cpp: COMPILE_ERROR error C2664: 'ClientRemoveFromGame' : cannot convert parameter 2 from 'int' to 'void *'
  - D2Game/ITEMS/ItemMode.cpp: COMPILE_ERROR error C2660: 'D2GAME_PACKETS_SendPacket0x22' : function does not take 2 arguments
  - D2Game/ITEMS/Items.cpp: COMPILE_ERROR error C2373: 'CLIENTS_GetUnitX' : redefinition; different type modifiers
  - D2Game/MONSTER/MonsterEval.cpp: NOT_ALL_EQUAL 0x005A5650
  - D2Game/MONSTER/MonsterMode.cpp: NOT_ALL_EQUAL 0x005A6920
  - D2Game/MONSTER/MonsterMsg.cpp: NOT_ALL_EQUAL 0x00597CF0 0x00597E20
  - D2Game/MONSTER/MonsterSpawn.cpp: COMPILE_ERROR error C2664: 'QUESTS_WarrivSpawn' : cannot convert parameter 2 from 'void *' to 'D2UnitStrc *'
  - D2Game/MONSTER/MonsterUnique.cpp: COMPILE_ERROR error C2373: 'SEED_RollRandomNumber' : redefinition; different type modifiers
  - D2Game/OBJECTS/ObjMode.cpp: NOT_ALL_EQUAL 0x00581B50 0x00581BF0 0x00585F60
  - D2Game/OBJECTS/Objects.cpp: COMPILE_ERROR error C2664: 'SCMD_Send0x75_PartyRosterUpdate' : cannot convert parameter 2 from 'int' to 'D2UnitStrc *'
  - D2Game/PLAYER/PlrModes.cpp: COMPILE_ERROR error C2664: 'ITEMMODE_MoveExcessBeltItems' : cannot convert parameter 1 from 'D2GameStrc *' to 'Game *'
  - D2Game/PLAYER/PlrMsg.cpp: NOT_ALL_EQUAL 0x0054C870
  - D2Game/PLAYER/PlrSave.cpp: COMPILE_ERROR error C2664: 'PLAYER_CreateStartItemsFromCharStatsTxt' : cannot convert parameter 3 from 'const unsigned char' to 'void 
  - D2Game/PLAYER/PlrSave2.cpp: COMPILE_ERROR error C2660: 'D2GAME_SAVE_SerializeItem' : function does not take 8 arguments
  - D2Game/Quests/QUESTS.CPP: COMPILE_ERROR error C2660: 'ACT2Q1_OnRadamentCreated' : function does not take 3 arguments
  - D2Game/Quests/QuestsFX.cpp: COMPILE_ERROR error C2373: 'CLIENTS_GetUnitX' : redefinition; different type modifiers
  - D2Game/Quests/a1q4.cpp: NOT_ALL_EQUAL 0x00592250
  - D2Game/Quests/a2q0.cpp: NOT_ALL_EQUAL 0x00598770 0x00598810
  - D2Game/Quests/a2q3.cpp: NOT_ALL_EQUAL 0x00599C10 0x00599CF0 0x00599DF0 0x0059A7E0
  - D2Game/Quests/a2q7.cpp: NOT_ALL_EQUAL 0x0059E2B0 0x0059E330
  - D2Game/Quests/a3q1.cpp: COMPILE_ERROR error C2373: 'QUESTS_GetPlayerQuestRecord' : redefinition; different type modifiers
  - D2Game/Quests/a3q2.cpp: COMPILE_ERROR error C2373: 'AIGENERAL_GetAiControlFromUnit' : redefinition; different type modifiers
  - D2Game/Quests/a3q6.cpp: COMPILE_ERROR error C2373: 'QUESTS_GetPlayerQuestRecord' : redefinition; different type modifiers
  - D2Game/Quests/a3q7.cpp: NOT_ALL_EQUAL 0x005BD0B0 0x005BD300
  - D2Game/Quests/a4q1.cpp: COMPILE_ERROR error C2664: 'QUESTS_WarrivSpawn' : cannot convert parameter 2 from 'void *' to 'D2UnitStrc *'
  - D2Game/Quests/a4q3.cpp: NOT_ALL_EQUAL 0x005B69E0 0x005B6A70
  - ... 16 more in the branch's report
- **bulk-headers-d2client reverts (09:26 PT), for lanes 1 and 13**:
  - D2Client/ENGINE/Gfx.cpp: COMPILE_ERROR error C2664: 'DLIGHTMAP_ReleaseLight' : cannot convert parameter 1 from 'void *' to 'D2R01LightStrc *'
  - D2Client/GAME/Game.cpp: COMPILE_ERROR error C2664: 'VIEW_SetGamma' : cannot convert parameter 1 from 'int' to 'void *'
  - D2Client/GAME/SCmd.cpp: COMPILE_ERROR error C2664: 'NPCMENU_CopyQuestBuffer' : cannot convert parameter 1 from 'const unsigned char *' to 'unsigned char *'
  - D2Client/GAME/Wall2.cpp: COMPILE_ERROR error C2664: 'SEED_RollInRange' : cannot convert parameter 1 from 'int' to 'D2SeedStrc *'
  - D2Client/SKILLS/Skills.cpp: COMPILE_ERROR error C2664: 'DLIGHTMAP_ReleaseLight' : cannot convert parameter 1 from 'void *' to 'D2R01LightStrc *'
  - D2Client/SKILLS/SkillsAma.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'D2UnitStrc *'
  - D2Client/SKILLS/SkillsBar.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'D2UnitStrc *'
  - D2Client/SKILLS/SkillsMon.cpp: COMPILE_ERROR error C2664: 'SKILLDESC_DrawSkillWeaponLine' : cannot convert parameter 2 from 'void *' to 'D2SkillStrc *'
  - D2Client/Sound/SoundInst.cpp: COMPILE_ERROR error C2664: 'SOUNDINST_IsSlotPlaying' : cannot convert parameter 1 from 'void *' to 'D2SlotStrc *'
  - D2Client/UI/Hireables.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'void *' to 'const int'
  - D2Client/UI/Party.cpp: NOT_ALL_EQUAL 0x0049A690
  - D2Client/UI/QuestLog.cpp: COMPILE_ERROR error C2556: 'unsigned int SEED_RollRandomNumber(D2SeedStrc *)' : overloaded function differs only by return type from '
  - D2Client/UI/SkillDesc.cpp: COMPILE_ERROR error C2556: 'unsigned int SEED_RollRandomNumber(D2SeedStrc *)' : overloaded function differs only by return type from '
  - D2Client/UI/automap.cpp: COMPILE_ERROR error C2440: 'return' : cannot convert from 'D2UnitStrc *' to 'int'
  - D2Client/UI/dialog.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'void *'
  - D2Client/UI/inv.cpp: COMPILE_ERROR error C2227: left of '->pfnGetVersion' must point to class/struct/union/generic type
  - D2Client/UI/inv_0048DD90.cpp: NOT_ALL_EQUAL 0x0048DD90
  - D2Client/UI/npcmenu.cpp: COMPILE_ERROR error C2556: 'unsigned int SEED_RollRandomNumber(D2SeedStrc *)' : overloaded function differs only by return type from '
  - D2Client/UI/panel.cpp: COMPILE_ERROR error C2660: 'INV_CheckState' : function does not take 3 arguments
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Client/UI/text_004A10E0.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'void *' to 'D2SoundStrc *'
  - D2Client/UI/ui.cpp: COMPILE_ERROR Z:\home\claude\wt12x\gen/data/Source/D2Client/UI/ui.inc(488) : error C2440: 'type cast' : cannot convert from 'overloade
  - D2Client/UNIT/CUnit.cpp: COMPILE_ERROR error C2664: 'MISSILE_InitMissileUnit' : cannot convert parameter 2 from 'D2ActiveRoomStrc *' to 'int'
  - D2Client/UNIT/Item.cpp: COMPILE_ERROR error C2664: 'NPCMENU_SetInvRequest' : cannot convert parameter 1 from 'D2UnitStrc *' to 'int'
  - D2Client/UNIT/Missile.cpp: COMPILE_ERROR error C3861: 'SEED_RollRandomNumber': identifier not found
  - D2Client/UNIT/MonUnique.cpp: COMPILE_ERROR error C2373: 'DATATBLS_GetMonStatsTxtRecord' : redefinition; different type modifiers
  - D2Client/UNIT/Monster.cpp: COMPILE_ERROR error C2556: 'unsigned int SEED_RollRandomNumber(D2SeedStrc *)' : overloaded function differs only by return type from '
  - D2Client/UNIT/Player.cpp: COMPILE_ERROR error C2664: 'SKILLS_StartSkillOnUnit' : cannot convert parameter 2 from 'D2SkillRefStrc *' to 'D2ClientSkillArgsStrc *'
  - D2Client/UNIT/PlrSkills.cpp: COMPILE_ERROR error C2664: 'SOUNDINST_UpdateUnitHint' : cannot convert parameter 1 from 'void *' to 'D2UnitStrc *'
  - D2Client/UNIT/UnitMode.cpp: COMPILE_ERROR error C2664: 'AUTOMAP_UpdatePathAndMove' : cannot convert parameter 2 from 'D2ActiveRoomStrc *' to 'int'
  - D2Client/UNIT/UnitSnd.cpp: COMPILE_ERROR error C2664: 'SOUNDINST_UpdateUnitHint' : cannot convert parameter 1 from 'D2TimedHintEntryStrc *' to 'D2UnitStrc *'
  - D2Client/Unknown_0044B400.cpp: COMPILE_ERROR error C2664: 'WINMAIN_LauncherRun' : cannot convert parameter 2 from 'D2ClientCharRecordStrc *' to 'D2ConfigStrc *'
  - D2Client/Unknown_0044BA20.cpp: COMPILE_ERROR error C2660: 'UI_ToggleListDialog' : function does not take 1 arguments
  - D2Client/Unknown_0046ACE0.cpp: COMPILE_ERROR error C2556: 'unsigned int SEED_RollRandomNumber(D2SeedStrc *)' : overloaded function differs only by return type from '
  - D2Client/Unknown_00477620.cpp: COMPILE_ERROR error C2373: 'SEED_RollRandomNumber' : redefinition; different type modifiers
  - D2Client/Unknown_0047CC90.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'void *'
  - D2Client/Unknown_004A6260.cpp: COMPILE_ERROR error C2664: 'CMDTBL_QueryKey' : cannot convert parameter 4 from 'int *' to 'unsigned short *'
  - D2Client/Unknown_004C9420.cpp: COMPILE_ERROR error C2664: 'SOUNDINST_StopSound' : cannot convert parameter 1 from 'void *' to 'int'
  - D2Client/Unknown_004C9D50.cpp: COMPILE_ERROR error C2440: 'return' : cannot convert from 'int' to 'D2UnitStrc *'
  - D2Client/Unknown_004DCAA0.cpp: COMPILE_ERROR error C2664: 'SOUNDINST_IsTypeOneSound' : cannot convert parameter 1 from 'void *' to 'int'
  - ... 35 more in the branch's report
- **bulk-types-d2client-2 reverts (07:33 PT), for lanes 1 and 13**:
  - D2Client/CORE/ARCHIVE.CPP: 0x00601340 CelFileNormalize keeps its own type (the unit changes with the definition's)
  - D2Client/CORE/WINMAIN.CPP: 0x004FAC80 D2Win_GetArchive keeps its own type (the unit changes with the definition's)
  - D2Client/CORE/WINMAIN.CPP: 0x00619300 DATATBLS_LoadAllTxts keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Cursor.cpp: 0x006018C0 CelGetWidth keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x00474160 DLIGHTMAP_MakeLightEntry keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x00474290 DLIGHTMAP_SetLightSize keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004743D0 DLIGHTMAP_ReleaseLight keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x00477680 DLIGHTMAP_GetLocalBloodPalette keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DB050 GFXUTIL_GetCofLayerOverrideTransLvl keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DB140 GFXUTIL_GetCofLayerNewTransLvl keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DB570 GFXUTIL_GetBodyLocItemShift keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DB2E0 GFXUTIL_GetLayerInfo keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/Gfx.cpp: 0x004DBCF0 GFXUTIL_InitMonsterCelContext keeps its own type (the unit changes with the definition's)
  - D2Client/ENGINE/GfxUtil.cpp: 0x006280A0 ITEMS_CheckItemFlag keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x004776C0 VIEW_SetGamma keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x0044C990 GAME_DrawGameView keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x0044B7A0 WINMAIN_GetClientInfo keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x00600790 D2CMPLoadProjectRecord keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x0044E400 GAME_LoadingTimerCallback keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x00477CA0 INV_SendPacket67 keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x0061C0B0 ENVIRONMENT_GetLightColorFromAct keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Game.cpp: 0x005173D3 FAULT_ExchangeRecordHandler keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Record.cpp: 0x005173D3 FAULT_ExchangeRecordHandler keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x005022F0 D2Win_10130_DrawFramedTextEx keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004A40D0 QUESTLOG_SetQuestRecord keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004A1600 TEXT_HandleNpcTextPacket keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004D9D70 PLRSKILLS_SetStateStat keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004B2620 NPCMENU_CopyQuestBuffer keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004B90D0 MONSTER_SetValue keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004B8CF0 MONSTER_HandleTradePacket keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x0061A070 DUNGEON_SetClientIsInSight keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x0061A0C0 DUNGEON_UnsetClientIsInSight keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x004802E0 WARDENCLIENT_ProcessWardenRequest keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/SCmd.cpp: 0x00466360 CUNIT_AddClientMonster keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Select.cpp: 0x0065A950 UNITFINDS_InitializeUnitFindData keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Select.cpp: 0x00619790 DUNGEON_GetAdjacentRoomsListFromRoom keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x00619C40 DUNGEON_GetRoomClientRect keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x006196A0 DUNGEON_GetWallTilesFromRoom keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x006196E0 DUNGEON_GetRoofTilesFromRoom keeps its own type (the unit changes with the definition's)
  - D2Client/GAME/Wall2.cpp: 0x0061C0E0 ENVIRONMENT_GetIntensityFromAct keeps its own type (the unit changes with the definition's)
  - ... 160 more in the branch's report
- **bulk-types-d2bnclient reverts (06:50 PT), for lanes 1 and 13**:
  - D2BNClient/BnDownload.cpp: 0x0051B060 BNSEND_SendDisplayAd keeps its own type (the unit changes with the definition's)
  - D2BNClient/BnDownload.cpp: 0x00413490 SStrChr keeps its own type (the unit changes with the definition's)
  - D2BNClient/BnDownload.cpp: 0x0051D860 BNNEWS_ParseNewsInfo keeps its own type (the unit changes with the definition's)
  - D2BNClient/BnSend.cpp: 0x006C7960 SUniConvertWinToUTF16 keeps its own type (the unit changes with the definition's)
  - D2BNClient/BnSend.cpp: 0x00523AA0 GAME_GetExeInfo keeps its own type (the unit changes with the definition's)
  - D2BNClient/Unknown_00518C00.cpp: 0x00518C70 BNDOWNLOAD_ConfigureLog keeps its own type (the unit changes with the definition's)
  - D2BNClient/Unknown_00518C00.cpp: 0x00519DB0 CACHE_WriteCachedFile keeps its own type (the unit changes with the definition's)
  - D2BNClient/Unknown_00518C00.cpp: 0x0051C180 BNSEND_GetGatewayAccess keeps its own type (the unit changes with the definition's)
  - D2BNClient/Unknown_00521BF0.cpp: 0x0051E6D0 BNDOWNLOAD_RunCheckRevision keeps its own type (the unit changes with the definition's)
  - D2BNClient/Unknown_00521BF0.cpp: 0x00523AA0 GAME_GetExeInfo keeps its own type (the unit changes with the definition's)
  - D2BNClient/Unknown_00521BF0.cpp: 0x005241C0 BSHA_GetDigest keeps its own type (the unit changes with the definition's)
  - D2BNClient/Unknown_00521BF0.cpp: 0x00523020 BNDOWNLOAD_GetAlignedData keeps its own type (the unit changes with the definition's)
  - D2BNClient/grid.cpp: 0x00522E10 BNDOWNLOAD_DecryptData keeps its own type (the unit changes with the definition's)
- **bulk-types-d2cmp reverts (06:39 PT), for lanes 1 and 13**:
  - D2CMP/SRC/CelCmp.cpp: 0x005179B3 HELL_CopyRect keeps its own type (the unit changes with the definition's)
  - D2CMP/SRC/Codec.cpp: 0x0060BDB0 CodecEncodeSprite keeps its own type (the unit changes with the definition's)
  - D2CMP/SRC/FastCmp.cpp: 0x00606D10 CelSkipRleLines keeps its own type (the unit changes with the definition's)
  - D2CMP/SRC/FastCmp.cpp: 0x00606D40 CelDrawRleCopy keeps its own type (the unit changes with the definition's)
  - D2CMP/SRC/FastCmp.cpp: 0x00606DA0 CelDrawRleCopyClipped keeps its own type (the unit changes with the definition's)
  - D2CMP/SRC/SpriteCache.cpp: 0x0040A620 FOG_AsyncDataLoadFileEx keeps its own type (the unit changes with the definition's)
  - D2CMP/SRC/SpriteCache.cpp: 0x004068E0 FOG_FOpenFile keeps its own type (the unit changes with the definition's)
- **bulk-types-d2direct3d reverts (06:28 PT), for lanes 1 and 13**:
  - D2Direct3D/Src/d3dCore.cpp: 0x006BBCE0 sub_006BBCE0_Run keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B9710 D3D_SetAmbientColor keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x00414DE0 SRegLoadData keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B42F0 D3DCORE_EnumerateD3DDevices keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B3FD0 D3DCORE_EnumerateDisplayMode keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B1B60 D3D_EnumTextureFormatCallback keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BB3E0 D3DFLOORCACHE_FloorCacheDestroy keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BADC0 D3DSUBTILECACHE_SubtileCacheDestroy keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BADC0 D3DSUBTILECACHE_SubtileCacheDestroy keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BB3E0 D3DFLOORCACHE_FloorCacheDestroy keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BAFC0 D3DFLOORCACHE_FloorCacheInit keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BA9A0 D3DSUBTILECACHE_SubtileCacheInit keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006BA420 D3DTEXTURECACHE_InitPool keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B7F20 D3D_UtilPoint keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B8E60 D3D_TileDrawTrans keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B8E90 D3D_TileDrawLit keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dCore.cpp: 0x006B9170 D3D_FloorTileDraw keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dFloorCache.cpp: 0x006BACB0 D3DSUBTILECACHE_SubtileCacheTouch keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dFloorCache.cpp: 0x006BAF00 D3DSUBTILECACHE_SubtileCacheAdd keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dFloorCache.cpp: 0x006BB390 D3DFLOORCACHE_FloorCacheRelease keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dFloorCache.cpp: 0x006BAD70 D3DSUBTILECACHE_SubtileCacheRelease keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dFloorCache.cpp: 0x006B3730 D3DCORE_CreateMemoryTexture keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSmack.cpp: 0x006C6A80 SBmpDecodeImage keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006B3730 D3DCORE_CreateMemoryTexture keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006B5BB0 D3DSPRITE_ClearResourceEntries keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006B38A0 D3DCORE_CopySurface keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006BA760 D3DTEXTURECACHE_MoveToTail keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006BA920 D3DTEXTURECACHE_AllocOrEvict keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Src/d3dSprite.cpp: 0x006B9780 D3D_SetColorPacked keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7250.cpp: 0x006B58A0 D3DCORE_CreateDeviceTexture keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7250.cpp: 0x006B38A0 D3DCORE_CopySurface keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7250.cpp: 0x006B77B0 D3D_DrawBox keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7FD0.cpp: 0x006BBA00 D3DFLOORCACHE_BindTileTexture keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7FD0.cpp: 0x006BBA00 D3DFLOORCACHE_BindTileTexture keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7FD0.cpp: 0x006B9780 D3D_SetColorPacked keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7FD0.cpp: 0x006BBA00 D3DFLOORCACHE_BindTileTexture keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7FD0.cpp: 0x006B83A0 D3D_TileDrawPerspective keeps its own type (the unit changes with the definition's)
  - D2Direct3D/Unknown_006B7FD0.cpp: 0x005FDEA0 D2CMPTileValidate keeps its own type (the unit changes with the definition's)
- **bulk-types-d2win reverts (06:12 PT), for lanes 1 and 13**:
  - D2Win/D2WinAnimImage.cpp: 0x004F9310 CONTROL_RemoveFromList keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2Comp.cpp: 0x006BD640 FOG_CreateBinFile keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2Comp.cpp: 0x006BD780 FOG_ParseBinFields keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WRegister.cpp: 0x00420BF0 SMsgRegisterCommand keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WRegister.cpp: 0x00420C10 SMsgRegisterKeyDown keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WRegister.cpp: 0x00420C30 SMsgRegisterKeyUp keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WRegister.cpp: 0x00420C50 SMsgRegisterMessage keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WRegister.cpp: 0x00420C70 SMsgUnregisterCommand keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WRegister.cpp: 0x00420C90 SMsgUnregisterKeyDown keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WRegister.cpp: 0x00420CB0 SMsgUnregisterKeyUp keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WRegister.cpp: 0x00420CD0 SMsgUnregisterMessage keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinArchive.cpp: 0x00517332 ARCHIVE_LoadMPQFile keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinEditBox.cpp: 0x00526800 UNICODE_StrLen keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinEditBox.cpp: 0x004F6300 D2GFX_DrawBox keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinFont.cpp: 0x00526320 UNICODE_ToUnicode keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinImage.cpp: 0x004F9310 CONTROL_RemoveFromList keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x004FC7A0 D2Win_10042_TEXTBOX_Create keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x004FD6C0 IMAGE2_Create keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x004FD9D0 TIMER_Create keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x005001D0 D2Win_10070_EDITBOX_Create keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x00500850 ANIMIMAGE_Create keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x00501290 BUTTON_Create keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x00506B70 SMACK_Create keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x005075E0 LIST_Create keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x00507CA0 ACCOUNTLIST_Create keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x00507E50 PROGRESSBAR_Create keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x005084F0 SCROLLBAR_Create keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x004FC960 D2Win_10043_TEXTBOX_Destroy keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x004FDAA0 D2Win_10071_EDITBOX_Destroy keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x00500930 BUTTON_Destroy keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x00505150 D2COMP_GetFirstCompositeUnit keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x00506A40 SMACK_Destroy keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x00506E60 LIST_Destroy keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinMain.cpp: 0x00507AF0 ACCOUNTLIST_Destroy keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinPopup.cpp: 0x004F6300 D2GFX_DrawBox keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinProgressBar.cpp: 0x004F6300 D2GFX_DrawBox keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinProgressBar.cpp: 0x004F9310 CONTROL_RemoveFromList keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinTextBox.cpp: 0x004FB790 D2Win_10058_0 keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinTextBox.cpp: 0x004FF5A0 EDITBOX_SetText keeps its own type (the unit changes with the definition's)
  - D2Win/Src/D2WinTimer.cpp: 0x004F9310 CONTROL_RemoveFromList keeps its own type (the unit changes with the definition's)
- **bulk-types-d2common reverts (05:57 PT), for lanes 1 and 13**:
  - none
- **bulk-types-d2game: declarations left with their own type (the unit changes with the definition's), by unit; typeagree --halve in the module reruns lists them by address**:
  - D2Game/Ai/AiThink4.cpp: 8 of its declarations keep their own type
  - D2Game/Ai/AiUtil.cpp: 1 of its declarations keep their own type
  - D2Game/GAME/CCmd.cpp: 2 of its declarations keep their own type
  - D2Game/GAME/Clients.cpp: 3 of its declarations keep their own type
  - D2Game/GAME/Game.cpp: 11 of its declarations keep their own type
  - D2Game/GAME/Level.cpp: 3 of its declarations keep their own type
  - D2Game/GAME/SCmd.cpp: 1 of its declarations keep their own type
  - D2Game/GAME/Task.cpp: 1 of its declarations keep their own type
  - D2Game/ITEMS/ItemMode.cpp: 29 of its declarations keep their own type
  - D2Game/ITEMS/Items.cpp: 2 of its declarations keep their own type
  - D2Game/ITEMS/ItemsMagic.cpp: 1 of its declarations keep their own type
  - D2Game/MISSILES/MissMode.cpp: 4 of its declarations keep their own type
  - D2Game/MONSTER/MonsterEval.cpp: 1 of its declarations keep their own type
  - D2Game/MONSTER/MonsterRegion.cpp: 1 of its declarations keep their own type
  - D2Game/MONSTER/MonsterSpawn.cpp: 1 of its declarations keep their own type
  - D2Game/OBJECTS/ObjMode.cpp: 6 of its declarations keep their own type
  - D2Game/OBJECTS/Objects.cpp: 2 of its declarations keep their own type
  - D2Game/PLAYER/Player.cpp: 1 of its declarations keep their own type
  - D2Game/PLAYER/PlayerPets.cpp: 1 of its declarations keep their own type
  - D2Game/PLAYER/PlrModes.cpp: 4 of its declarations keep their own type
  - D2Game/PLAYER/PlrMsg.cpp: 3 of its declarations keep their own type
  - D2Game/PLAYER/PlrSave.cpp: 12 of its declarations keep their own type
  - D2Game/PLAYER/PlrSave2.cpp: 4 of its declarations keep their own type
  - D2Game/PLAYER/PlrTrade.cpp: 2 of its declarations keep their own type
  - D2Game/Quests/QUESTS.CPP: 5 of its declarations keep their own type
  - D2Game/Quests/a1q4.cpp: 1 of its declarations keep their own type
  - D2Game/Quests/a3q0.cpp: 1 of its declarations keep their own type
  - D2Game/Quests/a3q1.cpp: 1 of its declarations keep their own type
  - D2Game/Quests/a3q4.cpp: 1 of its declarations keep their own type
  - D2Game/Quests/a4q1.cpp: 1 of its declarations keep their own type
  - D2Game/SKILLS/SkillAss.cpp: 1 of its declarations keep their own type
  - D2Game/SKILLS/SkillBar.cpp: 1 of its declarations keep their own type
  - D2Game/SKILLS/SkillDruid.cpp: 2 of its declarations keep their own type
  - D2Game/SKILLS/SkillItem.cpp: 4 of its declarations keep their own type
  - D2Game/SKILLS/SkillMonst.cpp: 1 of its declarations keep their own type
  - D2Game/SKILLS/SkillNec.cpp: 2 of its declarations keep their own type
  - D2Game/SKILLS/Skills.cpp: 2 of its declarations keep their own type
  - D2Game/UNIT/Party.cpp: 2 of its declarations keep their own type
  - D2Game/UNIT/PlayerList.cpp: 1 of its declarations keep their own type
  - D2Game/UNIT/SUNITNPC.CPP: 3 of its declarations keep their own type
  - D2Game/UNIT/SUnit.cpp: 3 of its declarations keep their own type
  - D2Game/UNIT/SUnitDmg.cpp: 5 of its declarations keep their own type
  - D2Game/UNIT/SUnitInactive.cpp: 2 of its declarations keep their own type
  - D2Game/UNIT/SUnitMsg.cpp: 1 of its declarations keep their own type
  - D2Game/UNIT/sunitproxy.cpp: 1 of its declarations keep their own type
  - D2Game/Unknown_0054DAC0.cpp: 3 of its declarations keep their own type
  - D2Game/Unknown_00570420.cpp: 2 of its declarations keep their own type
  - D2Game/Unknown_005EFB80.cpp: 1 of its declarations keep their own type
- **bulk-types-d2game reverts (05:40 PT), for lanes 1 and 13**:
  - none
- **bulk-types-d2client reverts (05:04 PT), for lanes 1 and 13**:
  - D2Client/CORE/ARCHIVE.CPP: COMPILE_ERROR error C2664: 'CelFileNormalize' : cannot convert parameter 6 from 'char [260]' to 'int'
  - D2Client/CORE/WINMAIN.CPP: COMPILE_ERROR error C2660: 'D2Win_GetArchive' : function does not take 1 arguments
  - D2Client/ENGINE/Cursor.cpp: NOT_ALL_EQUAL 0x004684C0 0x004685C0
  - D2Client/ENGINE/Gfx.cpp: COMPILE_ERROR error C2664: 'GFXUTIL_InitMonsterCelContext' : cannot convert parameter 7 from 'D2HashedFileEntryStrc *' to 'D2CompEntry
  - D2Client/ENGINE/GfxUtil.cpp: COMPILE_ERROR error C2664: 'ITEMS_CheckItemFlag' : cannot convert parameter 4 from 'unsigned int' to 'const char *'
  - D2Client/GAME/Game.cpp: COMPILE_ERROR error C2664: 'ENVIRONMENT_GetLightColorFromAct' : cannot convert parameter 1 from 'void *' to 'D2DrlgActStrc *'
  - D2Client/GAME/Record.cpp: COMPILE_ERROR error C2059: syntax error : ')'
  - D2Client/GAME/SCmd.cpp: COMPILE_ERROR error C2660: 'D2Win_10130_DrawFramedTextEx' : function does not take 4 arguments
  - D2Client/GAME/Select.cpp: COMPILE_ERROR error C2664: 'UNITFINDS_InitializeUnitFindData' : cannot convert parameter 7 from 'D2UnitFindCallback' to 'int (__fastca
  - D2Client/GAME/Wall2.cpp: COMPILE_ERROR error C2664: 'ENVIRONMENT_GetIntensityFromAct' : cannot convert parameter 1 from 'void *' to 'D2DrlgActStrc *'
  - D2Client/SKILLS/Skills.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'D2R01LightStrc *' to 'D2GfxLightStrc *'
  - D2Client/SKILLS/SkillsAma.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'D2UnitStrc *'
  - D2Client/SKILLS/SkillsBar.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'D2UnitStrc *'
  - D2Client/SKILLS/SkillsMon.cpp: COMPILE_ERROR error C2664: 'SKILLDESC_DrawSkillWeaponLine' : cannot convert parameter 2 from 'void *' to 'D2SkillStrc *'
  - D2Client/Sound/SoundHdr.cpp: COMPILE_ERROR error C2664: 'ARCHIVE_AllocateBufferAndReadFile' : cannot convert parameter 3 from 'int *' to 'unsigned int *'
  - D2Client/Sound/SoundInst.cpp: COMPILE_ERROR error C2664: 'UNITSND_RemoveUnitHint' : cannot convert parameter 2 from 'int' to 'D2TimedHintEntryStrc *'
  - D2Client/UI/Hireables.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'void *' to 'const int'
  - D2Client/UI/Party.cpp: NOT_ALL_EQUAL 0x0049A690
  - D2Client/UI/SkillDesc.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'D2UnitStrc *'
  - D2Client/UI/automap.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'int' to 'void *'
  - D2Client/UI/chat.cpp: COMPILE_ERROR error C2664: 'CHAT_ParseChatCommand' : cannot convert parameter 1 from 'char **' to 'const char **'
  - D2Client/UI/dialog.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'void *'
  - D2Client/UI/inv.cpp: COMPILE_ERROR error C2227: left of '->pfnGetVersion' must point to class/struct/union/generic type
  - D2Client/UI/inv_0048BC10.cpp: COMPILE_ERROR error C2664: 'D2Win_10117_DrawText' : cannot convert parameter 1 from 'unsigned short []' to 'const Unicode *'
  - D2Client/UI/inv_0048DD90.cpp: COMPILE_ERROR error C2664: 'UNITS_GetStashGoldLimit' : cannot convert parameter 1 from 'D2UnitStrc *' to 'int'
  - D2Client/UI/npcmenu.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'int' to 'D2TextHeaderStrc *'
  - D2Client/UI/showitems.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/UI/spellsel.cpp: COMPILE_ERROR error C2664: 'SPELLSEL_UpdateSkillButtonHover' : cannot convert parameter 1 from 'D2SkillsTxt *' to 'short *'
  - D2Client/UI/text.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'int' to 'D2TextBoxStrc *'
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Client/UI/text_004A10E0.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'void *' to 'D2SoundStrc *'
  - D2Client/UI/ui.cpp: COMPILE_ERROR error C2664: 'GFX_InitLevelWeather' : cannot convert parameter 1 from 'D2DrlgActStrc *' to 'int'
  - D2Client/UNIT/CUnit.cpp: COMPILE_ERROR error C2660: 'UNITS_InitializeStaticPath' : function does not take 4 arguments
  - D2Client/UNIT/Item.cpp: COMPILE_ERROR error C2061: syntax error : identifier 'D2MonCommandStrc'
  - D2Client/UNIT/Missile.cpp: COMPILE_ERROR error C2664: 'SOUNDINST_UpdateUnitHint' : cannot convert parameter 1 from 'void *' to 'D2UnitStrc *'
  - D2Client/UNIT/MonUnique.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'D2R01LightStrc *' to 'D2GfxLightStrc *'
  - D2Client/UNIT/Monster.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'D2R01LightStrc *' to 'D2GfxLightStrc *'
  - D2Client/UNIT/Object.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'D2R01LightStrc *' to 'D2GfxLightStrc *'
  - D2Client/UNIT/Player.cpp: COMPILE_ERROR error C2664: 'DLIGHTMAP_GetLightSize' : cannot convert parameter 1 from 'D2GfxLightStrc *' to 'D2R01LightStrc *'
  - D2Client/UNIT/PlrSkills.cpp: COMPILE_ERROR error C2664: 'SOUNDINST_UpdateUnitHint' : cannot convert parameter 1 from 'void *' to 'D2UnitStrc *'
  - ... 21 more in the branch's report
- **bulk-headers-d2gfx reverts (04:51 PT), for lanes 1 and 13**:
  - D2Client/D2Client.h (via D2Client/UNIT/Item.cpp): NOT_ALL_EQUAL 0x004C4740
  - D2Client/GAME/Wall2.cpp: COMPILE_ERROR error C2664: 'D2GFX_FloorTileDraw' : cannot convert parameter 1 from 'D2GridInfoStrc *' to 'D2TileLibraryEntryStrc *'
  - D2Client/UI/Hireables.cpp: NOT_ALL_EQUAL 0x00493A00 0x00493B50 0x00493CE0 0x00493E10 0x00493EB0 0x00493F80 0x00494020
  - D2Client/UI/automap.cpp: NOT_ALL_EQUAL 0x0045A7F0
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Client/Unknown_00477620.cpp: COMPILE_ERROR error C2664: 'D2GFX_SetGamma' : cannot convert parameter 1 from 'void *' to 'int'
  - D2Win/Src/D2WinEditBox.cpp: NOT_ALL_EQUAL 0x004FF620
  - D2Win/Src/D2WinPopup.cpp: NOT_ALL_EQUAL 0x005087A0
  - D2Win/Src/D2WinProgressBar.cpp: NOT_ALL_EQUAL 0x00507DC0
- **bulk-headers-d2ddraw reverts (04:33 PT), for lanes 1 and 13**:
  - D2DDraw/Unknown_00511DF0.cpp: NOT_ALL_EQUAL 0x00512C20 0x00512CE0
  - D2Glide/Unknown_0050BD30.cpp: COMPILE_ERROR error C2036: 'void *' : unknown size
- **bulk-headers-d2mcpclient reverts (04:23 PT), for lanes 1 and 13**:
  - D2Launch/Src/MainMenus.cpp: COMPILE_ERROR error C2664: 'CHATDLG_RequestCharCreate' : cannot convert parameter 1 from 'char [24]' to 'int'
  - D2MCPClient/Src/McpConnect.cpp: COMPILE_ERROR error C2664: 'WINMAIN_SendMcpCharCreate' : cannot convert parameter 1 from 'int' to 'const char *'
  - D2Multi/Src/ChatDlg.cpp: COMPILE_ERROR error C2664: 'WINMAIN_SendMcpCreateGame' : cannot convert parameter 1 from 'D2LaunchLoginStrc *' to 'D2McpCreateGameStrc
- **bulk-headers-d2glide reverts (04:12 PT), for lanes 1 and 13**:
  - D2Glide/Src/glCore.cpp: COMPILE_ERROR Z:\home\claude\wt12x\gen/data/Source/D2Glide/Src/glCore.inc(30) : error C2440: 'initializing' : cannot convert from 'voi
- **bulk-headers-d2sound reverts (03:58 PT), for lanes 1 and 13**:
  - D2Client/Sound/SoundHdr.cpp: COMPILE_ERROR error C2664: 'D2SOUNDUTIL_ListRemove' : cannot convert parameter 1 from 'D2ClientCacheNodeStrc **' to 'D2SoundNodeStrc *
  - D2Client/Sound/SoundInst.cpp: COMPILE_ERROR error C2664: 'D2SOUNDUTIL_ListFree' : cannot convert parameter 1 from 'D2SoundUnitNodeStrc **' to 'D2SoundNodeStrc **'
  - D2Client/UNIT/UnitSnd.cpp: COMPILE_ERROR error C2664: 'D2SOUNDUTIL_ListAddHead' : cannot convert parameter 1 from 'D2TimedHintNodeStrc **' to 'D2SoundNodeStrc **
  - D2Sound/Src/D2SoundFast.cpp: COMPILE_ERROR error C2664: 'D2SOUNDSMP_ReadWaveHeader' : cannot convert parameter 1 from 'void *' to 'const unsigned int *'
- **bulk-headers-d2lang reverts (03:44 PT), for lanes 1 and 13**:
  - D2Client/D2Client.h (via D2Client/CORE/WINMAIN.CPP): COMPILE_ERROR error C2660: 'STRTABLE_LoadStringTables' : function does not take 2 arguments
  - D2Client/UI/inv_0048DD90.cpp: NOT_ALL_EQUAL 0x0048DD90
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Client/UI/ui.cpp: COMPILE_ERROR error C2664: 'Unicode::strcat' : cannot convert parameter 2 from 'const wchar_t *' to 'const Unicode *'
  - D2Common/DATATBLS/DataTbls.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'const wchar_t *' to 'const Unicode *'
  - D2Common/DATATBLS/ItemTbls.cpp: COMPILE_ERROR error C2664: 'STRTABLE_FindString' : cannot convert parameter 2 from 'const Unicode **' to 'const wchar_t **'
  - D2Common/DATATBLS/ItemTbls_00634DC0.cpp: COMPILE_ERROR error C2664: 'STRTABLE_FindString' : cannot convert parameter 2 from 'const Unicode **' to 'const wchar_t **'
  - D2Common/Unknown_0063F690.cpp: COMPILE_ERROR error C2664: 'sub_00526790' : cannot convert parameter 2 from 'const wchar_t *' to 'const unsigned short *'
  - D2Common/Unknown_006634F0.cpp: COMPILE_ERROR error C2371: 'Unicode' : redefinition; different basic types
  - D2Launch/D2Launch.h (via D2Launch/Src/MainMenus.cpp): COMPILE_ERROR error C2660: 'STRTABLE_LoadStringTables' : function does not take 2 arguments
  - D2Launch/Src/MainMenus.cpp: COMPILE_ERROR error C2660: 'STRTABLE_LoadStringTables' : function does not take 2 arguments
  - D2Multi/Src/ChatDlg.cpp: COMPILE_ERROR error C2660: 'STR_GroupUint64DigitsWithSuffix' : function does not take 4 arguments
  - D2Win/Src/D2Comp.cpp: NOT_ALL_EQUAL 0x00504570
  - D2Win/Src/D2WinEditBox.cpp: COMPILE_ERROR error C2664: 'UNICODE_StrLen' : cannot convert parameter 1 from 'unsigned short *' to 'const Unicode *'
  - D2Win/Src/D2WinFont.cpp: COMPILE_ERROR error C2664: 'UNICODE_ToUnicode' : cannot convert parameter 1 from 'wchar_t *' to 'Unicode *'
  - Fog/Src/ErrorManager.cpp: NOT_ALL_EQUAL 0x00407A80
- **bulk-headers-d2hell reverts (03:24 PT), for lanes 1 and 13**:
  - D2CMP/SRC/CelCmp.cpp: COMPILE_ERROR error C2664: 'HELL_CopyRect' : cannot convert parameter 1 from 'void *' to 'unsigned char *'
  - D2Client/Sound/SoundHdr.cpp: COMPILE_ERROR error C2664: 'ARCHIVE_AllocateBufferAndReadFile' : cannot convert parameter 3 from 'int *' to 'unsigned int *'
  - D2Common/DATATBLS/FieldTbls.cpp: COMPILE_ERROR error C2664: 'ARCHIVE_AllocateBufferAndReadFile' : cannot convert parameter 3 from 'int *' to 'unsigned int *'
  - D2Common/DATATBLS/ItemTbls.cpp: NOT_ALL_EQUAL 0x00633730 0x00633F40
- **bulk-headers-fog reverts (03:05 PT), for lanes 1 and 13**:
  - D2CMP/D2CMP.h (via D2CMP/SRC/SpriteCache.cpp): COMPILE_ERROR error C2668: 'FOG_AsyncDataLoadFileEx' : ambiguous call to overloaded function
  - D2CMP/SRC/SpriteCache.cpp: COMPILE_ERROR error C2664: 'FOG_AsyncDataLoadFileEx' : cannot convert parameter 7 from 'D2CmpLoadDescStrc *' to 'AsyncDataLoadFileCall
  - D2Client/Sound/SoundHdr.cpp: COMPILE_ERROR error C2664: 'FOG_CreateBinFile' : cannot convert parameter 1 from 'void *' to 'char *'
  - D2Client/UI/inv_0048DD90.cpp: NOT_ALL_EQUAL 0x0048DD90
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Common/DATATBLS/DataTbls.cpp: COMPILE_ERROR error C2664: 'FOG_CreateBinFile' : cannot convert parameter 1 from 'void *' to 'char *'
  - D2Common/DATATBLS/ItemTbls_00634DC0.cpp: NOT_ALL_EQUAL 0x00634DC0
  - D2Common/DATATBLS/LvlTbls.cpp: NOT_ALL_EQUAL 0x0061FCF0
  - D2Common/DATATBLS/MissileTbls.cpp: NOT_ALL_EQUAL 0x00661B20
  - D2Common/DATATBLS/TokTbls.cpp: NOT_ALL_EQUAL 0x0065B1B0
  - D2Common/QuestRecord/QuestRecord.cpp: COMPILE_ERROR error C2664: 'FOG_AllocPool' : cannot convert parameter 1 from 'void *' to 'D2PoolSystemStrc *'
  - D2Common/Waypoint/Waypoint.cpp: COMPILE_ERROR error C2664: 'FOG_AllocPool' : cannot convert parameter 1 from 'void *' to 'D2PoolSystemStrc *'
  - D2Direct3D/Src/d3dCore.cpp: NOT_ALL_EQUAL 0x006B42F0 0x006B4C90
  - D2Game/MONSTER/MonsterRegion.cpp: COMPILE_ERROR error C2664: 'FOG_AllocPool' : cannot convert parameter 1 from 'void *' to 'D2PoolSystemStrc *'
  - D2Gfx/SRC/Window.cpp: NOT_ALL_EQUAL 0x004F52E0
  - D2MCPClient/D2MCPClient.h (via D2MCPClient/Unknown_0044A170.cpp): COMPILE_ERROR error C2664: 'D2QSSOCKET_SendPacket' : cannot convert parameter 1 from 'void *' to 'D2ThreadRecord006BC5A0Strc *'
  - D2MCPClient/Src/McpConnect.cpp: COMPILE_ERROR error C2664: 'D2QSSOCKET_DestroyRecord' : cannot convert parameter 1 from 'void *' to 'D2ThreadRecord006BC5A0Strc *'
  - D2Multi/Unknown_0043C8A0.cpp: COMPILE_ERROR error C2664: 'FOG_ComputeChecksum' : cannot convert parameter 1 from 'const unsigned char *' to 'unsigned char *'
  - D2Win/Src/D2Comp.cpp: COMPILE_ERROR error C2664: 'FOG_CreateBinFile' : cannot convert parameter 1 from 'void *' to 'char *'
  - Fog/Src/D2QSSocket.cpp: COMPILE_ERROR error C2664: 'FOG_SOCKET_Receive' : cannot convert parameter 2 from 'unsigned char *' to 'char *'
  - Fog/Src/ErrorManager.cpp: COMPILE_ERROR error C2228: left of '.bCaptured' must have class/struct/union
  - Fog/Src/Excel/Excel.cpp: COMPILE_ERROR error C2664: 'BITMANIP_SetBitState' : cannot convert parameter 1 from 'char *' to 'unsigned char *'
  - Fog/Src/QServer/QServerNT.cpp: COMPILE_ERROR error C2664: 'QSERVER_CheckRecordThreshold' : cannot convert parameter 2 from 'unsigned long *' to 'const unsigned int *
  - Fog/Unknown_00401DF0.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'void *' to 'SymGetModuleInfo64Fn'
  - Fog/Unknown_00402280.cpp: COMPILE_ERROR error C2064: term does not evaluate to a function taking 2 arguments
  - Fog/Unknown_00402380.cpp: COMPILE_ERROR error C2064: term does not evaluate to a function taking 10 arguments
  - Fog/Unknown_00402530.cpp: COMPILE_ERROR error C2064: term does not evaluate to a function taking 2 arguments
  - Fog/Unknown_004025F0.cpp: COMPILE_ERROR error C2064: term does not evaluate to a function taking 9 arguments
- **bulk-headers-d2bnclient reverts (02:46 PT), for lanes 1 and 13**:
  - D2BNClient/BnDownload.cpp: COMPILE_ERROR error C2660: 'BNSEND_SendDisplayAd' : function does not take 2 arguments
  - D2BNClient/BnSend.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'int' to 'const char *'
  - D2BNClient/Unknown_00518C00.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'int (__cdecl *)(int,int)' to 'void (__cdecl *)(void)'
  - D2BNClient/Unknown_00521BF0.cpp: COMPILE_ERROR error C2664: 'BNDOWNLOAD_RunCheckRevision' : cannot convert parameter 1 from 'unsigned int *' to 'int *'
  - D2BNClient/grid.cpp: COMPILE_ERROR error C2664: 'BNDOWNLOAD_DecryptData' : cannot convert parameter 3 from 'char [20]' to 'unsigned int'
  - D2Client/D2Client.h (via D2Client/WARDEN/WardenClient.cpp): COMPILE_ERROR error C2440: '=' : cannot convert from 'void *' to 'D2ClientServiceStrc *'
  - D2Client/UI/inv.cpp: COMPILE_ERROR Source\Include\D2BNClientDecls.h(15) : error C2556: 'void *BNCLIENT_GetInterfaceTable(void)' : overloaded function diffe
  - D2Client/UNIT/CUnit.cpp: COMPILE_ERROR Source\Include\D2BNClientDecls.h(15) : error C2556: 'void *BNCLIENT_GetInterfaceTable(void)' : overloaded function diffe
- **bulk-headers-d2gdi reverts (02:28 PT), for lanes 1 and 13**:
  - D2DDraw/D2DDraw.h (via D2DDraw/Src/ddDebugFont.cpp): COMPILE_ERROR error C2036: 'void *' : unknown size
  - D2DDraw/D2DDraw.h (via D2DDraw/Src/ddSmack.cpp): COMPILE_ERROR error C2036: 'void *' : unknown size
  - D2DDraw/D2DDraw.h (via D2DDraw/Unknown_005125E0.cpp): COMPILE_ERROR error C2036: 'void *' : unknown size
  - D2DDraw/Src/ddCore.cpp: COMPILE_ERROR error C2036: 'void *' : unknown size
  - D2DDraw/Unknown_00511DF0.cpp: COMPILE_ERROR error C2664: 'CelDrawEx' : cannot convert parameter 6 from 'void *' to 'unsigned char *'
  - D2Gdi/Unknown_006C8A60.cpp: NOT_ALL_EQUAL 0x006C8F70 0x006C9030
- **bulk-headers-d2cmp reverts (02:13 PT), for lanes 1 and 13**:
  - D2Client/CORE/ARCHIVE.CPP: COMPILE_ERROR error C2664: 'CelFileNormalize' : cannot convert parameter 6 from 'char [260]' to 'int'
  - D2Client/ENGINE/Cursor.cpp: NOT_ALL_EQUAL 0x004684C0 0x004685C0
  - D2Client/GAME/Game.cpp: COMPILE_ERROR error C2664: 'D2CMPLoadProjectRecord' : cannot convert parameter 1 from 'D2TileLibraryHeaderStrc **' to 'D2TileLibraryHa
  - D2Client/Unknown_00477620.cpp: COMPILE_ERROR error C2664: 'D2CMPGetTileCacheHits' : cannot convert parameter 1 from 'unsigned int *' to 'int *'
  - D2Client/Unknown_004BBE10.cpp: NOT_ALL_EQUAL 0x004BC340
  - D2Common/DRLG/Drlg.cpp: COMPILE_ERROR error C2664: 'TileLibraryGetTiles' : cannot convert parameter 1 from 'D2TileLibraryHeaderStrc *[32]' to 'D2TileLibraryHa
  - D2Common/DRLG/DrlgAnim.cpp: COMPILE_ERROR error C2664: 'TileLibraryGetTiles' : cannot convert parameter 1 from 'D2TileLibraryHeaderStrc **' to 'D2TileLibraryHashS
  - D2Common/DRLG/RoomTile.cpp: COMPILE_ERROR error C2664: 'TileLibraryGetTiles' : cannot convert parameter 1 from 'D2TileLibraryHeaderStrc **' to 'D2TileLibraryHashS
  - D2Direct3D/Unknown_006B7FD0.cpp: COMPILE_ERROR error C2664: 'D2CMPTileValidate' : cannot convert parameter 1 from 'void *' to 'D2TileLibraryEntryStrc *'
  - D2Gdi/Src/gdiCore.cpp: COMPILE_ERROR error C2664: 'CelDrawEx' : cannot convert parameter 10 from 'unsigned char *' to 'int'
- **bulk-headers-storm reverts (01:56 PT), for lanes 1 and 13**:
  - Bnclient/Unknown_0052A240.cpp: COMPILE_ERROR z:\home\claude\wt12x\source\include\stpl.h(247) : error C2660: 'operator new' : function does not take 2 arguments
  - D2BNClient/BnDownload.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'const char *' to 'char *'
  - D2BNClient/BnSend.cpp: COMPILE_ERROR error C2664: 'SUniConvertWinToUTF16' : cannot convert parameter 2 from 'const char *' to 'const unsigned char *'
  - D2BNClient/D2BNClient.h (via D2BNClient/BNetGW.cpp): COMPILE_ERROR error C2664: 'SRegLoadData' : cannot convert parameter 6 from 'unsigned int *' to 'unsigned long *'
  - D2Client/D2Client.h (via D2Client/WARDEN/WardenClient.cpp): COMPILE_ERROR error C2664: 'SBigNew' : cannot convert parameter 1 from 'void **' to 'D2StormBigStrc **'
  - D2Common/D2Common.h (via D2Common/DATATBLS/ItemTbls.cpp): NOT_ALL_EQUAL 0x00633730 0x00633F40
  - D2Common/D2Common.h (via D2Common/DATATBLS/ItemTbls_00634DC0.cpp): NOT_ALL_EQUAL 0x00634DC0
  - D2Common/D2Common.h (via D2Common/DATATBLS/LvlTbls.cpp): NOT_ALL_EQUAL 0x0061FCF0
  - D2DDraw/Src/ddCore.cpp: COMPILE_ERROR error C2664: 'SRegLoadData' : cannot convert parameter 6 from 'unsigned int *' to 'unsigned long *'
  - D2DDraw/Src/ddSmack.cpp: COMPILE_ERROR error C2664: 'SBmpDecodeImage' : cannot convert parameter 2 from 'void *' to 'const unsigned char *'
  - D2Direct3D/Src/d3dCore.cpp: COMPILE_ERROR error C2664: 'SRegLoadData' : cannot convert parameter 4 from 'unsigned int [4]' to 'unsigned char *'
  - D2Direct3D/Src/d3dSmack.cpp: COMPILE_ERROR error C2664: 'SBmpDecodeImage' : cannot convert parameter 2 from 'void *' to 'const unsigned char *'
  - D2Game/GAME/Game.cpp: COMPILE_ERROR error C2664: 'SBigDel' : cannot convert parameter 1 from 'void *' to 'D2StormBigStrc *'
  - D2Gdi/Src/gdiSmack.cpp: COMPILE_ERROR error C2664: 'SBmpDecodeImage' : cannot convert parameter 2 from 'void *' to 'const unsigned char *'
  - D2Glide/Src/glSmack.cpp: COMPILE_ERROR error C2664: 'SBmpDecodeImage' : cannot convert parameter 2 from 'void *' to 'const unsigned char *'
  - D2Hell/D2Hell.h (via D2Hell/SRC/Archive.cpp): COMPILE_ERROR error C2440: '=' : cannot convert from 'const char *' to 'char *'
  - D2Hell/SRC/Archive.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'const char *' to 'char *'
  - D2Launch/Src/CharSel.cpp: NOT_ALL_EQUAL 0x00439210
  - D2Multi/Src/ComCallback.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'const char *' to 'char *'
  - Fog/Src/ErrorManager.cpp: COMPILE_ERROR error C2664: 'SFileReadFileEx2' : cannot convert parameter 2 from 'void *' to 'unsigned char *'
  - Storm/SOURCE/SBig_00423100.cpp: COMPILE_ERROR error C2011: 'D2StormArrayAStrc' : 'struct' type redefinition
  - Storm/SOURCE/SBig_004242C0.cpp: COMPILE_ERROR error C2011: 'D2StormArrayAStrc' : 'struct' type redefinition
  - Storm/Unknown_00421EA0.cpp: COMPILE_ERROR error C2011: 'D2StormArrayAStrc' : 'struct' type redefinition
  - Storm/zlib/deflate.c: COMPILE_ERROR Source\Include\StormDecls.h(52) : error C2059: syntax error : ')'
  - Storm/zlib/inflate.c: COMPILE_ERROR Source\Include\StormDecls.h(52) : error C2059: syntax error : ')'
- **bulk-headers-d2win reverts (01:35 PT), for lanes 1 and 13**:
  - D2Client/CORE/WINMAIN.CPP: COMPILE_ERROR error C2660: 'D2Win_GetArchive' : function does not take 1 arguments
  - D2Client/GAME/SCmd.cpp: COMPILE_ERROR error C2660: 'D2Win_10130_DrawFramedTextEx' : function does not take 4 arguments
  - D2Client/UI/chat.cpp: COMPILE_ERROR error C2664: 'D2WINFONT_SplitText' : cannot convert parameter 2 from 'unsigned int *' to 'int *'
  - D2Client/UI/inv_0048BC10.cpp: COMPILE_ERROR error C2664: 'D2Win_10117_DrawText' : cannot convert parameter 1 from 'unsigned short []' to 'const Unicode *'
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Launch/Src/CharSel.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Launch/Src/MainMenus.cpp: COMPILE_ERROR Source\Include\D2WinApi.h(37) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Multi/D2Multi.h (via D2Multi/Src/ChatDlg.cpp): COMPILE_ERROR error C2664: 'BUTTON_Create' : cannot convert parameter 6 from 'int' to 'void *'
  - D2Multi/Src/ChatDlg.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Multi/Src/ComCallback.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/D2WinAnimImage.cpp: COMPILE_ERROR Source\Include\D2WinApi.h(37) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2Comp.cpp: COMPILE_ERROR Source\Include\D2WinApi.h(37) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinAccountList.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinButton.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinEditBox.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinImage.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinList.cpp: COMPILE_ERROR Source\Include\D2WinApi.h(37) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinMain.cpp: COMPILE_ERROR error C2664: 'LIST_Create' : cannot convert parameter 5 from 'int' to 'D2WinListInitStrc *'
  - D2Win/Src/D2WinPopup.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinProgressBar.cpp: COMPILE_ERROR Source\Include\D2WinApi.h(37) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinScrollbar.cpp: COMPILE_ERROR Source\Include\D2WinApi.h(37) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinSmack.cpp: COMPILE_ERROR Source\Include\D2WinApi.h(37) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinTextBox.cpp: COMPILE_ERROR Source\Include\D2WinDecls.h(26) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
  - D2Win/Src/D2WinTimer.cpp: COMPILE_ERROR Source\Include\D2WinApi.h(37) : error C2733: second C linkage of overloaded function 'CONTROL_GetType' not allowed
- **bulk-headers-d2direct3d reverts (01:33 PT), for lanes 1 and 13**:
  - D2Direct3D/Src/d3dCore.cpp: COMPILE_ERROR rce/D2Direct3D/Src/d3dCore.inc(35) : error C2440: 'initializing' : cannot convert from 'void (__fastcall *)(D2GfxDataStr
  - D2Direct3D/Src/d3dFloorCache.cpp: COMPILE_ERROR error C2664: 'D3DCORE_CreateMemoryTexture' : cannot convert parameter 1 from 'void **' to 'D2DDSurfaceStrc **'
  - D2Direct3D/Src/d3dSprite.cpp: COMPILE_ERROR error C2664: 'D3DTEXTURECACHE_MoveToTail' : cannot convert parameter 1 from 'D2TexturePoolStrc *' to 'D2TexPoolStrc *'
  - D2Direct3D/Unknown_006B7250.cpp: COMPILE_ERROR error C2664: 'D3DCORE_CreateDeviceTexture' : cannot convert parameter 1 from 'void **' to 'D2DDSurfaceStrc **'
  - D2Direct3D/Unknown_006B7FD0.cpp: COMPILE_ERROR error C2664: 'D3DFLOORCACHE_BindTileTexture' : cannot convert parameter 1 from 'D2TilePartStrc *' to 'D2CacheBindingStrc
- **bulk-headers-d2multi reverts (01:04 PT), for lanes 1 and 13**:
  - D2Multi/Src/ComCallback.cpp: COMPILE_ERROR Z:\home\claude\wt12x\gen/data/Source/D2Multi/Src/ComCallback.inc(15) : error C2372: 'gpJoinGameClickBoxCelFile' : redefi
- **bulk-headers-d2launch reverts (00:50 PT), for lanes 1 and 13**:
  - D2Launch/Src/CharSel.cpp: COMPILE_ERROR error C2664: 'MAINMENUS_DeleteCharFiles' : cannot convert parameter 1 from 'D2LaunchCharEntryStrc *' to 'const char *'
  - D2Launch/Src/MainMenus.cpp: COMPILE_ERROR Z:\home\claude\wt12x\gen/data/Source/D2Launch/Src/MainMenus.inc(661) : error C2440: 'type cast' : cannot convert from 'o
  - D2Launch/Unknown_0042E590.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'int (__fastcall *)(D2ConfigStrc *)' to 'void (__cdecl *)(void)'
  - D2Launch/Unknown_004370B0.cpp: COMPILE_ERROR error C2660: 'MAINMENUS_SetGatewayFlag' : function does not take 1 arguments
- **bulk-headers-d2common reverts (00:35 PT), for lanes 1 and 13**:
  - D2Client/CORE/WINMAIN.CPP: COMPILE_ERROR error C2660: 'DATATBLS_LoadAllTxts' : function does not take 2 arguments
  - D2Client/D2Client.h (via D2Client/Unknown_0049BB40.cpp): COMPILE_ERROR error C2664: 'WAYPOINTS_CopyAndValidateWaypointData' : cannot convert parameter 2 from 'unsigned char [16]' to 'D2Waypoi
  - D2Client/ENGINE/Gfx.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'unsigned char *' to 'const int'
  - D2Client/ENGINE/GfxUtil.cpp: COMPILE_ERROR error C2664: 'ITEMS_CheckItemFlag' : cannot convert parameter 4 from 'unsigned int' to 'const char *'
  - D2Client/ENGINE/Particle.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/GAME/Game.cpp: COMPILE_ERROR error C2664: 'ENVIRONMENT_GetLightColorFromAct' : cannot convert parameter 1 from 'void *' to 'D2DrlgActStrc *'
  - D2Client/GAME/SCmd.cpp: COMPILE_ERROR error C2664: 'DUNGEON_SetClientIsInSight' : cannot convert parameter 5 from 'void *' to 'D2ActiveRoomStrc *'
  - D2Client/GAME/Select.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/GAME/Wall2.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetWallTilesFromRoom' : cannot convert parameter 2 from 'unsigned int *' to 'int *'
  - D2Client/SKILLS/Skills.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/SKILLS/SkillsBar.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/SKILLS/SkillsMon.cpp: COMPILE_ERROR error C2556: 'int PATH_GetDirection(D2DynamicPathStrc *)' : overloaded function differs only by return type from 'unsign
  - D2Client/SKILLS/SkillsPal.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/Hireables.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/UseItem.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/automap.cpp: COMPILE_ERROR error C2556: 'const char *UNITS_GetPlayerName(D2UnitStrc *)' : overloaded function differs only by return type from 'cha
  - D2Client/UI/inv.cpp: COMPILE_ERROR error C2373: 'UNITS_GetWeaponClass' : redefinition; different type modifiers
  - D2Client/UI/inv_0048BC10.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UI/inv_0048DD90.cpp: COMPILE_ERROR error C2373: 'UNITS_GetWeaponClass' : redefinition; different type modifiers
  - D2Client/UI/npcmenu.cpp: COMPILE_ERROR error C2664: 'D2COMMON_10251_Return' : cannot convert parameter 1 from 'D2InventoryStrc *' to 'int'
  - D2Client/UI/panel.cpp: COMPILE_ERROR error C2664: 'INVENTORY_GetUseableItemFromBeltSlot' : cannot convert parameter 4 from 'int *' to 'D2UnitStrc **'
  - D2Client/UI/showitems.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/UI/text.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'int' to 'D2TextBoxStrc *'
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Client/UI/ui.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/UNIT/CUnit.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/UNIT/Item.cpp: COMPILE_ERROR error C2664: 'ITEMS_CheckItemFlag' : cannot convert parameter 4 from 'unsigned int' to 'const char *'
  - D2Client/UNIT/Missile.cpp: COMPILE_ERROR error C2664: 'PATH_AllocDynamicPath' : cannot convert parameter 2 from 'int' to 'D2ActiveRoomStrc *'
  - D2Client/UNIT/Monster.cpp: COMPILE_ERROR error C2664: 'PATH_SetDirection' : cannot convert parameter 2 from 'D2DirectionArgStrc' to 'unsigned char'
  - D2Client/UNIT/Player.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/UNIT/UnitSnd.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetFloorTilesFromRoom' : cannot convert parameter 2 from 'unsigned int *' to 'int *'
  - D2Client/Unknown_0045AE90.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/Unknown_0046C570.cpp: COMPILE_ERROR error C2664: 'DUNGEON_GetAdjacentRoomsListFromRoom' : cannot convert parameter 3 from 'unsigned int *' to 'int *'
  - D2Client/Unknown_00482C70.cpp: COMPILE_ERROR Source\Include\D2CommonDecls.h(112) : error C2556: 'unsigned char *ITEMS_GetColor(D2UnitStrc *,D2UnitStrc *,unsigned cha
  - D2Client/Unknown_004E4670.cpp: COMPILE_ERROR error C2664: 'ITEMMODS_AssignProperty' : cannot convert parameter 4 from 'int' to 'const void *'
  - D2Common/COMPOSIT/Composit.cpp: COMPILE_ERROR error C2027: use of undefined type 'D2TokRecord'
  - D2Common/DATATBLS/AnimTbls.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'int' to 'D2AnimDataTableStrc *'
  - D2Common/DATATBLS/ItemTbls.cpp: NOT_ALL_EQUAL 0x00633F40
  - D2Common/DATATBLS/MissileTbls.cpp: NOT_ALL_EQUAL 0x00661B20
  - D2Common/DATATBLS/TokTbls.cpp: NOT_ALL_EQUAL 0x0065ADC0
  - ... 62 more in the branch's report
- **bulk-headers-d2game reverts (00:01 PT), for lanes 1 and 13**:
  - D2Client/UI/npcmenu.cpp: COMPILE_ERROR error C2373: 'SEED_RollLimitedRandomNumber' : redefinition; different type modifiers
  - D2Client/UI/text.cpp: COMPILE_ERROR error C2371: 'gnVirtualPlayerCount' : redefinition; different basic types
  - D2Client/Unknown_0046ACE0.cpp: COMPILE_ERROR error C2373: 'SEED_RollLimitedRandomNumber' : redefinition; different type modifiers
  - D2Common/DATATBLS/MonsterTbls.cpp: COMPILE_ERROR error C2373: 'DATATBLS_GetMonStatsTxtRecord' : redefinition; different type modifiers
  - D2Common/DRLG/Preset.cpp: COMPILE_ERROR error C2373: 'SEED_RollLimitedRandomNumber' : redefinition; different type modifiers
  - D2Common/ITEMS/ItemMods.cpp: NOT_ALL_EQUAL 0x0065F6A0
  - D2Game/Ai/AiGeneral.cpp: COMPILE_ERROR error C3861: 'AIGENERAL_GetAiControlFromUnit': identifier not found
  - D2Game/Ai/AiTatics.cpp: COMPILE_ERROR error C3861: 'CLIENTS_GetUnitX': identifier not found
  - D2Game/Ai/AiThink4.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'unsigned int' to 'D2AiControlStrc *'
  - D2Game/GAME/CCmd.cpp: COMPILE_ERROR error C2664: 'GAME_HandleGameListRequest' : cannot convert parameter 1 from 'const int' to 'void *'
  - D2Game/GAME/Clients.cpp: NOT_ALL_EQUAL 0x005394A0
  - D2Game/GAME/Game.cpp: COMPILE_ERROR error C2664: 'ClientRemoveFromGame' : cannot convert parameter 2 from 'int' to 'void *'
  - D2Game/GAME/Level.cpp: NOT_ALL_EQUAL 0x0053A8E0 0x0053A9B0
  - D2Game/GAME/SCmd.cpp: NOT_ALL_EQUAL 0x0053E2E0
  - D2Game/GAME/Task.cpp: COMPILE_ERROR error C2664: 'ClientRemoveFromGame' : cannot convert parameter 2 from 'int' to 'void *'
  - D2Game/ITEMS/ItemMode.cpp: COMPILE_ERROR error C2660: 'D2GAME_PACKETS_SendPacket0x22' : function does not take 2 arguments
  - D2Game/ITEMS/Items.cpp: COMPILE_ERROR error C2373: 'CLIENTS_GetUnitX' : redefinition; different type modifiers
  - D2Game/MONSTER/MonsterEval.cpp: NOT_ALL_EQUAL 0x005A5650
  - D2Game/MONSTER/MonsterMode.cpp: NOT_ALL_EQUAL 0x005A6920
  - D2Game/MONSTER/MonsterMsg.cpp: NOT_ALL_EQUAL 0x00597CF0 0x00597E20
  - D2Game/MONSTER/MonsterSpawn.cpp: COMPILE_ERROR error C2664: 'QUESTS_WarrivSpawn' : cannot convert parameter 2 from 'void *' to 'D2UnitStrc *'
  - D2Game/MONSTER/MonsterUnique.cpp: COMPILE_ERROR error C2373: 'DATATBLS_GetMonStatsTxtRecord' : redefinition; different type modifiers
  - D2Game/OBJECTS/ObjMode.cpp: NOT_ALL_EQUAL 0x00581B50 0x00581BF0 0x00585F60
  - D2Game/OBJECTS/Objects.cpp: COMPILE_ERROR error C2664: 'SCMD_Send0x75_PartyRosterUpdate' : cannot convert parameter 2 from 'int' to 'D2UnitStrc *'
  - D2Game/PLAYER/PlrModes.cpp: COMPILE_ERROR error C2664: 'ITEMMODE_MoveExcessBeltItems' : cannot convert parameter 1 from 'D2GameStrc *' to 'Game *'
  - D2Game/PLAYER/PlrMsg.cpp: NOT_ALL_EQUAL 0x0054C870
  - D2Game/PLAYER/PlrSave.cpp: COMPILE_ERROR error C2664: 'PLAYER_CreateStartItemsFromCharStatsTxt' : cannot convert parameter 3 from 'const unsigned char' to 'void 
  - D2Game/PLAYER/PlrSave2.cpp: COMPILE_ERROR error C2660: 'D2GAME_SAVE_SerializeItem' : function does not take 8 arguments
  - D2Game/Quests/QUESTS.CPP: COMPILE_ERROR error C2660: 'ACT2Q1_OnRadamentCreated' : function does not take 3 arguments
  - D2Game/Quests/QuestsFX.cpp: COMPILE_ERROR error C2373: 'CLIENTS_GetUnitX' : redefinition; different type modifiers
  - D2Game/Quests/a1q4.cpp: NOT_ALL_EQUAL 0x00592250
  - D2Game/Quests/a2q0.cpp: NOT_ALL_EQUAL 0x00598770 0x00598810
  - D2Game/Quests/a2q3.cpp: NOT_ALL_EQUAL 0x00599C10 0x00599CF0 0x00599DF0 0x0059A7E0
  - D2Game/Quests/a2q7.cpp: NOT_ALL_EQUAL 0x0059E2B0 0x0059E330
  - D2Game/Quests/a3q1.cpp: COMPILE_ERROR error C2373: 'QUESTS_GetPlayerQuestRecord' : redefinition; different type modifiers
  - D2Game/Quests/a3q2.cpp: COMPILE_ERROR error C2373: 'AIGENERAL_GetAiControlFromUnit' : redefinition; different type modifiers
  - D2Game/Quests/a3q6.cpp: COMPILE_ERROR error C2373: 'QUESTS_GetPlayerQuestRecord' : redefinition; different type modifiers
  - D2Game/Quests/a3q7.cpp: NOT_ALL_EQUAL 0x005BD0B0 0x005BD300
  - D2Game/Quests/a4q1.cpp: COMPILE_ERROR error C2664: 'QUESTS_WarrivSpawn' : cannot convert parameter 2 from 'void *' to 'D2UnitStrc *'
  - D2Game/Quests/a4q3.cpp: NOT_ALL_EQUAL 0x005B69E0 0x005B6A70
  - ... 16 more in the branch's report
- **bulk-headers-d2client reverts (23:41 PT), for lanes 1 and 13**:
  - D2Client/ENGINE/Gfx.cpp: COMPILE_ERROR error C2664: 'GFXUTIL_InitMonsterCelContext' : cannot convert parameter 7 from 'D2HashedFileEntryStrc *' to 'D2CompEntry
  - D2Client/GAME/Game.cpp: COMPILE_ERROR error C2664: 'VIEW_SetGamma' : cannot convert parameter 1 from 'int' to 'void *'
  - D2Client/GAME/Msg.cpp: NOT_ALL_EQUAL 0x00478350
  - D2Client/GAME/SCmd.cpp: COMPILE_ERROR error C2664: 'NPCMENU_CopyQuestBuffer' : cannot convert parameter 1 from 'const unsigned char *' to 'unsigned char *'
  - D2Client/GAME/Wall2.cpp: COMPILE_ERROR error C2664: 'SEED_RollInRange' : cannot convert parameter 1 from 'int' to 'D2SeedStrc *'
  - D2Client/SKILLS/Skills.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'D2R01LightStrc *' to 'D2GfxLightStrc *'
  - D2Client/SKILLS/SkillsAma.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'D2UnitStrc *'
  - D2Client/SKILLS/SkillsBar.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'D2UnitStrc *'
  - D2Client/SKILLS/SkillsMon.cpp: COMPILE_ERROR error C2664: 'SKILLDESC_DrawSkillWeaponLine' : cannot convert parameter 2 from 'void *' to 'D2SkillStrc *'
  - D2Client/Sound/SoundInst.cpp: COMPILE_ERROR error C2664: 'SOUNDINST_IsSlotPlaying' : cannot convert parameter 1 from 'void *' to 'D2SlotStrc *'
  - D2Client/UI/Hireables.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'void *' to 'const int'
  - D2Client/UI/Party.cpp: NOT_ALL_EQUAL 0x0049A690
  - D2Client/UI/QuestLog.cpp: COMPILE_ERROR error C2556: 'unsigned int SEED_RollRandomNumber(D2SeedStrc *)' : overloaded function differs only by return type from '
  - D2Client/UI/SkillDesc.cpp: COMPILE_ERROR error C2556: 'unsigned int SEED_RollRandomNumber(D2SeedStrc *)' : overloaded function differs only by return type from '
  - D2Client/UI/automap.cpp: COMPILE_ERROR error C2664: 'DLIGHTMAP_ResetLightSize' : cannot convert parameter 1 from 'D2GfxLightStrc *' to 'D2R01LightStrc *'
  - D2Client/UI/dialog.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'void *'
  - D2Client/UI/inv.cpp: COMPILE_ERROR error C2227: left of '->pfnGetVersion' must point to class/struct/union/generic type
  - D2Client/UI/inv_0048DD90.cpp: NOT_ALL_EQUAL 0x0048DD90
  - D2Client/UI/npcmenu.cpp: COMPILE_ERROR error C2556: 'unsigned int SEED_RollRandomNumber(D2SeedStrc *)' : overloaded function differs only by return type from '
  - D2Client/UI/panel.cpp: COMPILE_ERROR error C2660: 'INV_CheckState' : function does not take 3 arguments
  - D2Client/UI/text_0049C9C0.cpp: NOT_ALL_EQUAL 0x0049C9C0
  - D2Client/UI/text_004A10E0.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'void *' to 'D2SoundStrc *'
  - D2Client/UI/ui.cpp: COMPILE_ERROR Z:\home\claude\wt12x\gen/data/Source/D2Client/UI/ui.inc(488) : error C2440: 'type cast' : cannot convert from 'overloade
  - D2Client/UNIT/CUnit.cpp: COMPILE_ERROR error C2664: 'DLIGHTMAP_ReleaseLight' : cannot convert parameter 1 from 'D2GfxLightStrc *' to 'D2R01LightStrc *'
  - D2Client/UNIT/Item.cpp: COMPILE_ERROR error C2664: 'NPCMENU_SetInvRequest' : cannot convert parameter 1 from 'D2UnitStrc *' to 'int'
  - D2Client/UNIT/Missile.cpp: COMPILE_ERROR error C3861: 'SEED_RollRandomNumber': identifier not found
  - D2Client/UNIT/MonUnique.cpp: COMPILE_ERROR error C2373: 'DATATBLS_GetMonStatsTxtRecord' : redefinition; different type modifiers
  - D2Client/UNIT/Monster.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'D2R01LightStrc *' to 'D2GfxLightStrc *'
  - D2Client/UNIT/Object.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'D2R01LightStrc *' to 'D2GfxLightStrc *'
  - D2Client/UNIT/Player.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'D2R01LightStrc *' to 'D2GfxLightStrc *'
  - D2Client/UNIT/PlrSkills.cpp: COMPILE_ERROR error C2664: 'SOUNDINST_UpdateUnitHint' : cannot convert parameter 1 from 'void *' to 'D2UnitStrc *'
  - D2Client/UNIT/UnitMode.cpp: COMPILE_ERROR error C2664: 'AUTOMAP_UpdatePathAndMove' : cannot convert parameter 2 from 'D2ActiveRoomStrc *' to 'int'
  - D2Client/UNIT/UnitSnd.cpp: COMPILE_ERROR error C2664: 'SOUNDINST_UpdateUnitHint' : cannot convert parameter 1 from 'D2TimedHintEntryStrc *' to 'D2UnitStrc *'
  - D2Client/Unknown_0044B400.cpp: COMPILE_ERROR error C2664: 'WINMAIN_LauncherRun' : cannot convert parameter 2 from 'D2ClientCharRecordStrc *' to 'D2ConfigStrc *'
  - D2Client/Unknown_0044BA20.cpp: COMPILE_ERROR error C2660: 'UI_ToggleListDialog' : function does not take 1 arguments
  - D2Client/Unknown_0046ACE0.cpp: COMPILE_ERROR error C2556: 'unsigned int SEED_RollRandomNumber(D2SeedStrc *)' : overloaded function differs only by return type from '
  - D2Client/Unknown_00477620.cpp: COMPILE_ERROR error C2373: 'SEED_RollRandomNumber' : redefinition; different type modifiers
  - D2Client/Unknown_0047CC90.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'void *'
  - D2Client/Unknown_004A6260.cpp: COMPILE_ERROR error C2664: 'CMDTBL_QueryKey' : cannot convert parameter 4 from 'int *' to 'unsigned short *'
  - D2Client/Unknown_004C9420.cpp: COMPILE_ERROR error C2664: 'SOUNDINST_StopSound' : cannot convert parameter 1 from 'void *' to 'int'
  - ... 36 more in the branch's report
- **bulk-rename-d2mcpclient reverts (23:19 PT), for lanes 1 and 13**:
  - D2MCPClient/Unknown_0044A170.cpp: COMPILE_ERROR error C2373: 'gSlotFirst' : redefinition; different type modifiers
- **bulk-rename-d2lang reverts (23:13 PT), for lanes 1 and 13**:
  - none
- **bulk-rename-fog reverts (23:13 PT), for lanes 1 and 13**:
  - D2Client/Unknown_0046ACE0.cpp: COMPILE_ERROR error C3861: 'SYSTEM_GetSyncTime': identifier not found
  - Fog/Src/ErrorManager.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'const unsigned char **' to 'Byte **'
  - Fog/Unknown_00401DF0.cpp: COMPILE_ERROR error C2373: 'gpfnSymGetModuleInfo64' : redefinition; different type modifiers
- **bulk-rename-d2bnclient reverts (23:13 PT), for lanes 1 and 13**:
  - D2BNClient/BnMessQueue.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'D2BnMessageStrc *' to 'D2BnMessage00520440Strc *'
  - D2BNClient/grid.cpp: COMPILE_ERROR error C2040: 'gpClhFileData' : 'int' differs in levels of indirection from 'void *'
- **bulk-rename-d2direct3d: every file sent back, no branch** (for lanes 1 and 13):
  - D2Direct3D/Src/d3dCore.cpp: COMPILE_ERROR error C2086: 'int gMediumPool' : redefinition
  - D2Direct3D/Src/d3dFloorCache.cpp: COMPILE_ERROR error C3861: 'D3DCORE_CreateDeviceTexture': identifier not found
  - D2Direct3D/Src/d3dSprite.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'void *' to 'int *'
  - D2Direct3D/Src/d3dSubtileCache.cpp: COMPILE_ERROR error C3861: 'D3DCORE_CreateDeviceTexture': identifier not found
  - D2Direct3D/Src/d3dTextureCache.cpp: COMPILE_ERROR error C3861: 'D3DCORE_CreateDeviceTexture': identifier not found
  - D2Direct3D/Unknown_006B7250.cpp: COMPILE_ERROR error C2664: 'D3DCORE_CreateDeviceTexture' : cannot convert parameter 2 from 'D2Unknown006B7250Strc **' to 'D2D3DTexture
  - D2Direct3D/Unknown_006B7FD0.cpp: COMPILE_ERROR error C2664: 'D3D_DrawTileParts' : cannot convert parameter 1 from 'void *' to 'D2TileContextStrc *'
- **bulk-rename-d2cmp: every file sent back, no branch** (for lanes 1 and 13):
  - D2CMP/SRC/Codec.cpp: COMPILE_ERROR error C2369: 'ganDccFieldWidths' : redefinition; different subscripts
  - D2CMP/SRC/SpriteCache.cpp: COMPILE_ERROR error C3861: 'FindTileCreateTable': identifier not found
  - D2CMP/SRC/Tilecmp.cpp: COMPILE_ERROR error C3861: 'FindTileCreateTable': identifier not found
- **bulk-rename-d2gdi: every file sent back, no branch** (for lanes 1 and 13):
  - D2Gdi/Src/gdiCore.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'void *' to 'unsigned char *'
  - D2Gdi/Src/gdiSmack.cpp: COMPILE_ERROR error C2036: 'void *' : unknown size
  - D2Gdi/Unknown_006C8A60.cpp: COMPILE_ERROR error C2065: 'gpSurfaceBits' : undeclared identifier
  - D2Gdi/Unknown_006C8DA0.cpp: COMPILE_ERROR error C2036: 'void *' : unknown size
- **bulk-rename-d2win reverts (22:42 PT), for lanes 1 and 13**:
  - D2Win/Src/D2Comp.cpp: COMPILE_ERROR error C2440: 'return' : cannot convert from 'D2CompositeUnitStrc *' to 'int'
  - D2Win/Src/D2WinEditBox.cpp: COMPILE_ERROR error C2039: 'strcpy' : is not a member of 'Unicode'
  - D2Win/Src/D2WinMain.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'tagPOINT' to 'int'
- **bulk-rename-d2multi reverts (22:32 PT), for lanes 1 and 13**:
  - D2Client/GAME/Roster.cpp: COMPILE_ERROR error C2039: 'Squelch' : is not a member of 'D2CommonIgnoreListStrc'
  - D2Client/UI/chat.cpp: COMPILE_ERROR error C2039: 'IsSquelched' : is not a member of 'D2CommonIgnoreListStrc'
  - D2Client/UI/text.cpp: COMPILE_ERROR error C2039: 'AddName' : is not a member of 'D2CommonIgnoreListStrc'
  - D2Launch/Src/CharSel.cpp: COMPILE_ERROR error C2664: 'TEXTBOX_AddLine' : cannot convert parameter 1 from 'D2WinControlStrc *' to 'D2WinTextBoxStrc *'
  - D2Launch/Src/MainMenus.cpp: COMPILE_ERROR error C2664: 'TEXTBOX_AddLine' : cannot convert parameter 1 from 'D2WinControlStrc *' to 'D2WinTextBoxStrc *'
  - D2Launch/Unknown_004370B0.cpp: COMPILE_ERROR error C2664: 'TEXTBOX_ClearLines' : cannot convert parameter 1 from 'D2WinControlStrc *' to 'D2WinTextBoxStrc *'
  - D2Multi/Src/ChatDlg.cpp: COMPILE_ERROR error C3861: 'IGNORELIST_GetOrCreateIgnoreList': identifier not found
  - D2Multi/Src/ComCallback.cpp: COMPILE_ERROR error C2664: 'D2Win_10077_EDITBOX_GetText' : cannot convert parameter 1 from 'D2WinControlStrc *' to 'D2WinEditBoxStrc *
  - D2Multi/Unknown_004450D0.cpp: COMPILE_ERROR error C2664: 'TEXTBOX_ClearLines' : cannot convert parameter 1 from 'D2WinControlStrc *' to 'D2WinTextBoxStrc *'
  - D2Multi/Unknown_004456D0.cpp: COMPILE_ERROR error C2664: 'BUTTON_IsPressed' : cannot convert parameter 1 from 'D2WinControlStrc *' to 'D2WinButtonStrc *'
- **bulk-rename-d2launch reverts (22:25 PT), for lanes 1 and 13**:
  - D2Launch/Src/CharSel.cpp: COMPILE_ERROR error C2065: 'D2WinTextBoxStrc' : undeclared identifier
  - D2Launch/Unknown_0043B7A0.cpp: COMPILE_ERROR error C2143: syntax error : missing ';' before '*'
- **bulk-rename-d2common reverts (22:08 PT), for lanes 1 and 13**:
  - D2Client/UNIT/Missile.cpp: COMPILE_ERROR error C2373: 'CLIENTS_GetUnitX' : redefinition; different type modifiers
  - D2Client/Unknown_004F42E0.cpp: COMPILE_ERROR error C2373: 'CLIENTS_GetUnitX' : redefinition; different type modifiers
  - D2Client/Unknown_004F4450.cpp: COMPILE_ERROR error C2373: 'CLIENTS_GetUnitX' : redefinition; different type modifiers
  - D2Common/COLLISN/Collisn.cpp: COMPILE_ERROR error C3861: 'FOG_FreePool': identifier not found
  - D2Common/DATATBLS/AnimTbls.cpp: NOT_ALL_EQUAL 0x0066A8F0
  - D2Common/DATATBLS/InvTbls.cpp: COMPILE_ERROR error C2143: syntax error : missing ';' before '*'
  - D2Common/DRLG/Drlg.cpp: NOT_ALL_EQUAL 0x00641530
  - D2Common/DRLG/DrlgWarp.cpp: COMPILE_ERROR error C2664: 'STRING_GetLength' : cannot convert parameter 1 from 'const char *' to 'char *'
  - D2Common/DRLG/OutDesr.cpp: COMPILE_ERROR error C3861: 'DRLGOUTDOORS_TestGridCellSpawnValid': identifier not found
  - D2Common/DRLG/Outdoors.cpp: COMPILE_ERROR error C2373: 'ITEMS_RollLimitedRandomNumber' : redefinition; different type modifiers
  - D2Common/DRLG/Preset.cpp: COMPILE_ERROR error C2664: 'STRING_GetLength' : cannot convert parameter 1 from 'const char *' to 'char *'
  - D2Common/INVENTORY/Inventory.cpp: COMPILE_ERROR error C2373: 'gszInventorySourceFile' : redefinition; different type modifiers
  - D2Common/ITEMS/ItemMods.cpp: NOT_ALL_EQUAL 0x0065DBC0
  - D2Common/ITEMS/Items.cpp: COMPILE_ERROR error C2373: 'gszInventorySourceFile' : redefinition; different type modifiers
  - D2Common/QuestRecord/QuestRecord.cpp: COMPILE_ERROR error C2664: 'FOG_FreePool' : cannot convert parameter 1 from 'void *' to 'D2PoolSystemStrc *'
  - D2Common/SKILLS/Skills.cpp: NOT_ALL_EQUAL 0x00646D60
  - D2Common/Stats/StatsEx.cpp: COMPILE_ERROR error C2556: 'int STATLIST_SetStatIfListIsValid(D2StatListStrc *,int,int,int)' : overloaded function differs only by ret
  - D2Common/Unknown_0063F690.cpp: COMPILE_ERROR error C2653: 'Unicode' : is not a class or namespace name
  - D2Game/PLAYER/PlrMsg.cpp: COMPILE_ERROR error C2373: 'CLIENTS_GetUnitX' : redefinition; different type modifiers
- **bulk-rename-d2game reverts (21:38), for lanes 1 and 13**:
  - D2Client/D2Client.h: 24 units changed with it (e.g. D2Client/ENGINE/Gfx.cpp COMPILE_ERROR error C2371: 'gdwBitMasks' : redefinition; different basic types)
  - D2Client/SKILLS/Skills.cpp: COMPILE_ERROR error C2371: 'gdwBitMasks' : redefinition; different basic types
  - D2Client/SKILLS/SkillsBar.cpp: COMPILE_ERROR error C2371: 'gdwBitMasks' : redefinition; different basic types
  - D2Client/SKILLS/SkillsMon.cpp: COMPILE_ERROR error C2065: 'gdwBitMasks' : undeclared identifier
  - D2Client/UI/SkillDesc.cpp: COMPILE_ERROR error C2369: 'gdwBitMasks' : redefinition; different subscripts
  - D2Client/UI/SkillDesc_004E1FF0.cpp: COMPILE_ERROR error C2065: 'gdwBitMasks' : undeclared identifier
  - D2Client/UI/inv.cpp: NOT_ALL_EQUAL 0x00483FF0
  - D2Client/UNIT/Item.cpp: NOT_ALL_EQUAL 0x004C3C00
  - D2Client/UNIT/Missile.cpp: COMPILE_ERROR error C2369: 'gdwBitMasks' : redefinition; different subscripts
  - D2Client/UNIT/Player.cpp: COMPILE_ERROR error C2371: 'gdwBitMasks' : redefinition; different basic types
  - D2Client/Unknown_004C9D50.cpp: COMPILE_ERROR error C2065: 'gdwBitMasks' : undeclared identifier
  - D2Common/COLLISN/Collisn.cpp: COMPILE_ERROR error C3861: 'FOG_FreePool': identifier not found
  - D2Common/DRLG/Outdoors.cpp: COMPILE_ERROR error C3861: 'FOG_FreePool': identifier not found
  - D2Common/ITEMS/Items.cpp: COMPILE_ERROR error C3861: 'FOG_FreePool': identifier not found
  - D2Common/PATH/Path.cpp: COMPILE_ERROR error C2556: 'int PATH_GetFootprintCollisionMaskExported(D2DynamicPathStrc *)' : overloaded function differs only by ret
  - D2Common/SKILLS/Skills.cpp: NOT_ALL_EQUAL 0x00646D60
  - D2Common/Stats/StatsEx.cpp: COMPILE_ERROR error C2556: 'int STATLIST_SetStatIfListIsValid(D2StatListStrc *,int,int,int)' : overloaded function differs only by ret
  - D2Game/Ai/AiBaal.cpp: COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*'
  - D2Game/Ai/AiGeneral.cpp: COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*'
  - D2Game/Ai/AiThink.cpp: COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*'
  - D2Game/Ai/AiThink4.cpp: COMPILE_ERROR Source\Include\D2CommonApi.h(65) : error C4430: missing type specifier - int assumed. Note: C++ does not support default
  - D2Game/D2Game.h: 90 units changed with it (e.g. D2Game/Ai/AiTatics.cpp COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*')
  - D2Game/DEBUG/Debug.cpp: COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*'
  - D2Game/GAME/Arena.cpp: COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*'
  - D2Game/GAME/Clients.cpp: COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*'
  - D2Game/GAME/Game.cpp: COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*'
  - D2Game/GAME/Task.cpp: COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*'
  - D2Game/ITEMS/ItemMode.cpp: COMPILE_ERROR error C2664: 'ITEMS_GetInventoryPage' : cannot convert parameter 1 from 'Unit *' to 'D2UnitStrc *'
  - D2Game/MONSTER/MonsterMode.cpp: COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*'
  - D2Game/MONSTER/MonsterRegion.cpp: COMPILE_ERROR error C2373: 'gdwBitMasks' : redefinition; different type modifiers
  - D2Game/OBJECTS/objrgn.cpp: COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*'
  - D2Game/Quests/QUESTS.CPP: COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*'
  - D2Game/Quests/a5q3.cpp: COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*'
  - D2Game/SKILLS/SkillBar.cpp: COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*'
  - D2Game/SKILLS/Skills.cpp: COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*'
  - D2Game/UNIT/SUNITNPC.CPP: COMPILE_ERROR error C2227: left of '->dwUltraCode' must point to class/struct/union/generic type
  - D2Game/Unknown_0054DAC0.cpp: COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*'
  - D2Game/Unknown_005FD850.cpp: COMPILE_ERROR Source\D2Game\D2Game.h(134) : error C2143: syntax error : missing ';' before '*'
- **bulk-rename-d2client reverts (21:05 PT), hand work for lanes 1 and 13**: the D2Client renames the full build sent back, by file (COMPILE_ERROR = a type lane 1 can fix; NOT_ALL_EQUAL = count-sensitive or compiler-shaped, lane 13):
  - D2Client/DRAW/dLightMap.cpp: COMPILE_ERROR error C2664: 'D2GFX_DebugDraw' : cannot convert parameter 1 from 'unsigned int [64][64]' to 'unsigned int *'
  - D2Client/ENGINE/GfxUtil.cpp: COMPILE_ERROR error C2556: 'int CUNIT_GetPathTargetUnit(D2UnitStrc *)' : overloaded function differs only by return type from 'D2UnitStrc *CUNIT_GetPathTa
  - D2Client/GAME/Game.cpp: COMPILE_ERROR error C2446: '!=' : no conversion from 'Context *' to 'D2DrlgActStrc *'
  - D2Client/GAME/PalShift.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'void *' to 'const unsigned char *'
  - D2Client/GAME/View.cpp: COMPILE_ERROR error C2371: 'gpSummitCel' : redefinition; different basic types
  - D2Client/GAME/Wall2.cpp: COMPILE_ERROR error C2440: 'initializing' : cannot convert from 'void **' to 'D2TileStrc *'
  - D2Client/SKILLS/Skills.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'int' to 'D2UnitStrc *'
  - D2Client/Sound/SoundHdr.cpp: COMPILE_ERROR error C2440: 'return' : cannot convert from 'int *' to 'int'
  - D2Client/UI/Hireables.cpp: COMPILE_ERROR error C2440: '=' : cannot convert from 'D2HirelingIconRecordStrc *' to 'void **'
  - D2Client/UI/Party.cpp: COMPILE_ERROR error C2440: 'return' : cannot convert from 'void *' to 'int'
  - D2Client/UI/QuestLog.cpp: NOT_ALL_EQUAL 0x004A4110
  - D2Client/UI/SkillDesc.cpp: COMPILE_ERROR error C2664: 'SKILLDESC_ThrowDamageCallback' : cannot convert parameter 7 from 'int' to 'D2SkillStrc *'
  - D2Client/UI/dialog.cpp: COMPILE_ERROR error C2040: 'gpDialogList' : 'int' differs in levels of indirection from 'D2ClientDialogStrc *'
  - D2Client/UI/npcmenu.cpp: COMPILE_ERROR error C2371: 'gnHirelingName' : redefinition; different basic types
  - D2Client/UI/npcmenu_004B5C60.cpp: NOT_ALL_EQUAL 0x004B5C60
  - D2Client/UI/panel.cpp: NOT_ALL_EQUAL 0x00497A40 0x00497E00
  - D2Client/UI/text.cpp: COMPILE_ERROR error C2664: 'TEXT_DrawTextBoxAt' : cannot convert parameter 2 from 'int *' to 'D2RectStrc *'
  - D2Client/UNIT/Item.cpp: NOT_ALL_EQUAL 0x004C3C00
  - D2Client/UNIT/Player.cpp: NOT_ALL_EQUAL 0x00461250
  - D2Client/UNIT/UnitMode.cpp: COMPILE_ERROR error C2732: linkage specification contradicts earlier specification for 'STATES_CheckState'
  - D2Client/Unknown_0047A980.cpp: COMPILE_ERROR error C2371: 'gdwClientFlags' : redefinition; different basic types
  - D2Client/Unknown_004DCAA0.cpp: COMPILE_ERROR error C2679: binary '=' : no operator found which takes a right-hand operand of type 'int' (or there is no acceptable conversion)
  - D2Client/Unknown_004E4670.cpp: COMPILE_ERROR error C2373: 'gaSetMaskToBonusMappingTable' : redefinition; different type modifiers
  - D2Common/ITEMS/Items.cpp: COMPILE_ERROR error C2556: 'char ITEMS_GetInventoryPage(D2UnitStrc *)' : overloaded function differs only by return type from 'unsigned char ITEMS_GetInve
  - D2Common/Unknown_0063F690.cpp: COMPILE_ERROR error C2653: 'Unicode' : is not a class or namespace name
  - D2Game/ITEMS/ItemMode.cpp: NOT_ALL_EQUAL 0x00563470
  - D2Game/MONSTER/MonsterMode.cpp: NOT_ALL_EQUAL 0x005A6B70 0x005A7C20
  - D2Game/Quests/QUESTS.CPP: NOT_ALL_EQUAL 0x005440A0
  - D2Game/UNIT/SUNITNPC.CPP: NOT_ALL_EQUAL 0x00579510
- Sun Nov 29 3:14 PST 2026, **for lanes 8 and 1 (type_disagreement): renames bulkrename put back because a type differs in use.** Each is a reference whose definition's name is known, but whose declared type the unit uses differently; renaming needs the use typed first. Module, file, old name, the compiler's complaint with the definition's prototype:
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
