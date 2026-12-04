# Split globals

A split global is one 1.14d variable that the source defines more than once: two names at one address, the same
`static` in two files, or a variable that is really a slot of an array. In 1.14d there is one variable at each such
address. The byte-exact build doesn't notice, because the relink places every definition at its address. The
ordinary build (and so Iblis-Engine and Iblis-64) gets two variables, so code that writes one and code that reads
the other never meet. Iblis-64 found these (its `tools/split_globals.py`, copied here as `tools/split_globals.py`).

    python3 tools/split_globals.py Source

## Fixed (#575)

- 0x0074F0D8, 0x0074F0DC: Fog's `gbExpansionMpq` / `gbExpansionChecked` (ErrorManager.cpp keeps them, Safesock.cpp
  declares them).
- 0x0070CC00: D2Launch `gnSelected` (the data plan defines it; CharSel_0042E600.cpp declares it).
- 0x007A6AD8: Cursor.cpp's `gpCursorCel` is `gapCursorCels[6]`.
- 0x00731D90: the urn cluster count (`gnUrnClusterIdCount = 5`, was a zero static beside the plan's value).
- 0x0070F7A0: Record.cpp's message-record chunk pointer (one static with the plan's initialiser).
- 0x00731010: Game.cpp's frame rate (the plan's unused second definition dropped).

## Joined

- inv_0048BC10.cpp into inv.cpp: its one function, `INV_DrawRecipeScroll` (0x0048BC10), is now the last function of
  inv.cpp, which already held the statics it shares. inv_0048BC10.cpp's copies of the inventory, stash, trade and
  cube button statics went with the file (17 addresses; 0x007BCE18, 0x007BCE38, 0x007BCE40 and 0x007BCE48 still
  have a copy in inv_0048DD90.cpp).

- inv_0048DD90.cpp into inv.cpp: its five placed functions (0x0048DD90 INV_DrawItemTooltip, 0x0048EDF0
  INV_DrawInventoryPanel, 0x004922A0, 0x00492310, 0x004929F0) are in inv.cpp in address order, on the static
  helpers and statics inv.cpp already had; the piece's copies of them and of the inventory statics went with the
  file.

- Unused copies dropped (sg-join-3): a file that defined one of these and never used it loses its definition,
  and the copy the code uses is the only one left. Gfx.cpp's weather statics (`gpWeatherParticles`,
  `gbLightningEnabled`, `gbSnowWeather`; Unknown_00472210.cpp has the code), Unknown_0044B400.cpp's
  `gnChunkPosition`/`gnChunkExpected`, RosterPets.cpp's `gbPopupMouseDown`/`gbPopupDismissed`/`gnImeState`,
  View.cpp's `gpRosterPets`/`gnPetIconPopupState`/`gnPopupX`, WardenClient.cpp's `gnPetIconPopupState`, text.cpp's
  four dialog statics (dialog.cpp has the code) and SCmd.cpp's three `gnViewEffect*` (View.cpp has the code).

- Hireables.cpp's two names for one address (sg-join-4): `gnPopupX` (0x007BEED4) and `gbHelpButtonPressed`
  (0x007BEF04) are the only names and definitions. Hireables.cpp had also read each through an `extern` to an unused
  global of another name in WardenClient.cpp and View.cpp. 0x007BEEFC keeps both: ROSTERPETS_HandleHelpButtonDown
  (0x00494F30) is equal only with `gbHelpCloseButtonDown` static, and the two functions that read it as
  `gdwGlobal_007BEEFC` (inv.cpp's global) were not tried with the static.

- 0x007BF06C (sg-join-5): Unknown_0049BB40.cpp's `char gbGlobal_007BF06C` is now `bool gbWaypointClosePressed`, the
  name it and text_0049C9C0.cpp already declared `extern`, so those externs have a definition. text.cpp keeps its own
  static copy: 0x0049D010 is equal only with it static.
- Tried in sg-join-5 and left split, because every unit flips whichever copy is made the one definition:
  - `gnAutomapOffsetY` 0x007A519C: Object.cpp's static, extern or non-static, flips 0x00457830.
  - `gnSaveBufferSize` 0x007A5228: SCmd.cpp's static, extern or non-static, flips 0x0045C620.
  - `gbPanelButtonDown` 0x007BCE90: inv.cpp's static, extern or non-static, flips 0x00489190, 0x004912A0, 0x00491D20.
  - 0x007BF27C (`gbTextHandlersRegistered` / `gnHandlersSet_007BF27C`): non-static in WardenClient.cpp flips
    0x004A1320; non-static or extern in text_004A10E0.cpp flips 0x004A10E0. text.cpp's extern still has no definition.

## Why the rest can't be fixed by declaration alone

Every other address needs the variable `static` in each unit that uses it: making it `extern` in any one of them
changes that unit's code (28 of 28 units flipped when tried, on #574). The compiler keeps a `static` in a register
across calls, since nothing outside the unit can change it; 1.14d's code has exactly that. So in the original each
of these variables was static in one translation unit that held all the functions using it. The fix is to join
those functions into one file, which is the piece-file and `Unknown_` work: inv.cpp with inv_0048BC10.cpp and
inv_0048DD90.cpp; CharSel.cpp with CharSel_0042E600.cpp; Gfx.cpp with Unknown_00472210.cpp; dialog.cpp, text.cpp
and text_004A10E0.cpp; and so on. Pairs across modules (D2Launch and D2Multi, D2Client and D2MCPClient, D2Game's
Clients.cpp, Game.cpp and objrgn.cpp) say the same functions are in the wrong file. Until a pair is joined, the
ordinary build has to bind the copies itself (Iblis-64 does, in its patches).

## Remaining (29)

| Address | Finding | Definitions in Source/ |
|---|---|---|
| 0x0077995C | defined 2 times | `gpList_0077995C` D2Launch/Src/CharSel.cpp:260<br>`gpCreditsLeftList` D2Launch/Src/MainMenus.cpp:2582 |
| 0x00779960 | defined 2 times | `gpList_00779960` D2Launch/Src/CharSel.cpp:262<br>`gpCreditsRightList` D2Launch/Src/MainMenus.cpp:2584 |
| 0x00779964 | defined 2 times | `gpList_00779964` D2Launch/Src/CharSel.cpp:264<br>`gpCreditsList` D2Launch/Src/MainMenus.cpp:2497 |
| 0x00779988 | defined 2 times | `gppSlots` D2Launch/Src/CharSel.cpp:85<br>`gppSlots` D2Launch/Src/MainMenus.cpp:152 (static) |
| 0x00779C6C | defined 2 times | `gbFlag_00779C6C` D2Launch/Src/CharSel.cpp:92 (static)<br>`gbFlag_00779C6C` D2Launch/Src/CharSel_0042E600.cpp:58 (static) |
| 0x00779DC4 | defined 2 times | `gnCharEntryCount` D2Launch/Src/CharSel.cpp:76 (static)<br>`gnCharEntryCount` D2Launch/Src/CharSel_0042E600.cpp:47 (static) |
| 0x00779DC8 | defined 2 times | `gnTopRow` D2Launch/Src/CharSel.cpp:139 (static)<br>`gnTopRow` D2Launch/Src/CharSel_0042E600.cpp:80 (static) |
| 0x00779DCC | defined 2 times | `gnLastValue` D2Launch/Src/CharSel.cpp:184 (static)<br>`gnLastValue` D2Launch/Src/CharSel_0042E600.cpp:98 (static) |
| 0x00779DD0 | defined 2 times | `gpControl_00779DD0` D2Launch/Src/CharSel.cpp:182 (static)<br>`gpControl_00779DD0` D2Launch/Src/CharSel_0042E600.cpp:97 (static) |
| 0x00779DD4 | defined 2 times | `gpCharSelectText` D2Launch/Src/CharSel.cpp:180 (static)<br>`gpCharSelectText` D2Multi/Src/ComCallback.cpp:213 |
| 0x00779DDC | defined 2 times | `gnCounter_00779DDC` D2Launch/Src/CharSel.cpp:1651<br>`gnCounter` D2Multi/Src/ComCallback.cpp:217 |
| 0x0077AC08 | defined 2 times | `gbBattleNetConnected` D2Client/GAME/Game.cpp:1029<br>`gbBattleNetConnected` D2Launch/Unknown_0043B7A0.cpp:53 (static) |
| 0x0077AC0C | defined 2 times | `gbConnecting` D2Launch/Src/CharSel.cpp:2633 (static)<br>`gbConnecting` D2Launch/Unknown_0043B7A0.cpp:55 (static) |
| 0x0077BDB0 | defined 2 times | `gpChatQueueTail` D2Launch/Src/CharSel.cpp:319<br>`gpChatQueueTail` D2Multi/Src/ChatDlg.cpp:462 (static) |
| 0x007A519C | defined 2 times | `gnAutomapOffsetY` D2Client/UI/automap.cpp:1294<br>`gnAutomapOffsetY` D2Client/UNIT/Object.cpp:31 (static) |
| 0x007A5228 | defined 2 times | `gnSaveBufferSize` D2Client/GAME/Game.cpp:1508<br>`gnSaveBufferSize` D2Client/GAME/SCmd.cpp:591 (static) |
| 0x007BCA4C | defined 2 times | `gnInvMouseX` D2Client/GAME/RosterPets.cpp:75 (static)<br>`gnInvMouseX` D2Client/UI/inv.cpp:245 (static) |
| 0x007BCBD8 | defined 2 times | `gnInvMouseY` D2Client/GAME/RosterPets.cpp:77 (static)<br>`gnInvMouseY` D2Client/UI/inv.cpp:247 (static) |
| 0x007BCE90 | defined 2 times | `gbPanelButtonDown` D2Client/GAME/RosterPets.cpp:66<br>`gbPanelButtonDown` D2Client/UI/inv.cpp:818 (static) |
| 0x007BEEFC | defined 2 times | `gbHelpCloseButtonDown` D2Client/UI/Hireables.cpp:586 (static)<br>`gdwGlobal_007BEEFC` D2Client/UI/inv.cpp:754 |
| 0x007BF06C | defined 2 times | `gbWaypointClosePressed` D2Client/UI/text.cpp:498 (static)<br>`gbWaypointClosePressed` D2Client/Unknown_0049BB40.cpp:135 |
| 0x007BF27C | defined 2 times | `gnHandlersSet_007BF27C` D2Client/UI/text_004A10E0.cpp:30 (static)<br>`gbTextHandlersRegistered` D2Client/WARDEN/WardenClient.cpp:243 (static) |
| 0x00880450 | defined 2 times | `gnGlideDebugFontTmu` D2Glide/Src/glDebugFont.cpp:82 (static)<br>`gnGlideDebugFontTmu` D2Glide/Unknown_0050BD30.cpp:58 |
| 0x00880B6C | defined 2 times | `gpnPerspectiveTable` D2Glide/Src/glPerspective.cpp:57 (static)<br>`gpnPerspectiveTable` D2Glide/Src/glVertex.cpp:9 |
| 0x00881794 | defined 2 times | `gpSoundChannel` D2Sound/Src/D2SoundFast.cpp:26<br>`gpSoundChannel` D2Sound/Unknown_00513BC0.cpp:47 (static) |
| 0x00883D48 | defined 3 times | `gnPeakMemoryUsageInLast10s` D2Game/GAME/Clients.cpp:1733 (static)<br>`gnPeakMemoryUsageInLast10s` D2Game/GAME/Game.cpp:676 (static)<br>`gnPeakMemoryUsageInLast10s` D2Game/OBJECTS/objrgn.cpp:374 (static) |
| 0x00883D68 | defined 3 times | `gnPreviousMemUsageTick` D2Game/GAME/Clients.cpp:1735 (static)<br>`gnPreviousMemUsageTick` D2Game/GAME/Game.cpp:678 (static)<br>`gnPreviousMemUsageTick` D2Game/OBJECTS/objrgn.cpp:376 (static) |
| 0x0088CB18 | defined 2 times | `gnCmpPoolArg` D2CMP/SRC/CelCmp.cpp:968<br>`gnCmpPoolArg` D2CMP/SRC/SpriteCache.cpp:276 (static) |
| 0x008ADBB4 | defined 2 times | `gpTileRecords` D2CMP/SRC/TileProjects.cpp:7 (static)<br>`gpTileRecords` D2CMP/Unknown_006008D0.cpp:33 (static) |
