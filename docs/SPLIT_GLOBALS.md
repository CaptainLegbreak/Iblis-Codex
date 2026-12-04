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

## Remaining (72)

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
| 0x0079930C | defined 2 times | `gnChunkPosition` D2Client/Unknown_0044B400.cpp:156 (static)<br>`gnChunkPosition` D2MCPClient/Unknown_0044A170.cpp:187 (static) |
| 0x00799310 | defined 2 times | `gnChunkExpected` D2Client/Unknown_0044B400.cpp:158 (static)<br>`gnChunkExpected` D2MCPClient/Unknown_0044A170.cpp:189 (static) |
| 0x007A519C | defined 2 times | `gnAutomapOffsetY` D2Client/UI/automap.cpp:1294<br>`gnAutomapOffsetY` D2Client/UNIT/Object.cpp:31 (static) |
| 0x007A5228 | defined 2 times | `gnSaveBufferSize` D2Client/GAME/Game.cpp:1508<br>`gnSaveBufferSize` D2Client/GAME/SCmd.cpp:591 (static) |
| 0x007A5248 | defined 2 times | `gbPopupMouseDown` D2Client/GAME/RosterPets.cpp:69 (static)<br>`gbPopupMouseDown` D2Client/Unknown_00460420.cpp:146 (static) |
| 0x007A5254 | defined 2 times | `gbPopupDismissed` D2Client/GAME/RosterPets.cpp:71 (static)<br>`gbPopupDismissed` D2Client/Unknown_00460420.cpp:29 (static) |
| 0x007A8A04 | defined 2 times | `gpWeatherParticles` D2Client/ENGINE/Gfx.cpp:543 (static)<br>`gpWeatherParticles` D2Client/Unknown_00472210.cpp:77 (static) |
| 0x007A8A08 | defined 2 times | `gbLightningEnabled` D2Client/ENGINE/Gfx.cpp:553 (static)<br>`gbLightningEnabled` D2Client/Unknown_00472210.cpp:87 (static) |
| 0x007A8A18 | defined 2 times | `gbSnowWeather` D2Client/ENGINE/Gfx.cpp:568 (static)<br>`gbSnowWeather` D2Client/Unknown_00472210.cpp:102 (static) |
| 0x007B8D14 | defined 2 times | `gnViewEffectFadeIn` D2Client/GAME/SCmd.cpp:610<br>`gnViewEffectFadeIn` D2Client/GAME/View.cpp:142 (static) |
| 0x007B8D18 | defined 2 times | `gnViewEffectHold` D2Client/GAME/SCmd.cpp:612<br>`gnViewEffectHold` D2Client/GAME/View.cpp:144 (static) |
| 0x007B8D1C | defined 2 times | `gnViewEffectFadeOut` D2Client/GAME/SCmd.cpp:614<br>`gnViewEffectFadeOut` D2Client/GAME/View.cpp:146 (static) |
| 0x007BB5BC | defined 2 times | `gpRosterPets` D2Client/GAME/RosterPets.cpp:74 (static)<br>`gpRosterPets` D2Client/GAME/View.cpp:226 (static) |
| 0x007BB5F0 | defined 2 times | `gnImeState` D2Client/GAME/RosterPets.cpp:76 (static)<br>`gnImeState` D2Client/UI/chat.cpp:402 (static) |
| 0x007BCA4C | defined 3 times | `gnInvMouseX` D2Client/GAME/RosterPets.cpp:78 (static)<br>`gnInvMouseX` D2Client/UI/inv.cpp:241<br>`gnInvMouseX` D2Client/UI/inv_0048DD90.cpp:493 (static) |
| 0x007BCBD8 | defined 3 times | `gnInvMouseY` D2Client/GAME/RosterPets.cpp:80 (static)<br>`gnInvMouseY` D2Client/UI/inv.cpp:243<br>`gnInvMouseY` D2Client/UI/inv_0048DD90.cpp:498 (static) |
| 0x007BCBE4 | defined 2 times | `gbHoverInGrid` D2Client/UI/inv.cpp:178 (static)<br>`gbHoverInGrid` D2Client/UI/inv_0048DD90.cpp:244 |
| 0x007BCBE8 | defined 2 times | `gbHoverInBodyLoc` D2Client/UI/inv.cpp:245 (static)<br>`gbHoverInBodyLoc` D2Client/UI/inv_0048BC10.cpp:126 (static) |
| 0x007BCBF4 | defined 2 times | `gpHoverItem` D2Client/UI/inv.cpp:94 (static)<br>`gpHoverItem` D2Client/UI/inv_0048DD90.cpp:250 |
| 0x007BCBF8 | defined 2 times | `gpLastHoverItem` D2Client/UI/inv.cpp:247 (static)<br>`gpLastHoverItem` D2Client/UI/inv_0048BC10.cpp:128 (static) |
| 0x007BCC20 | defined 2 times | `gnHoverBodyLoc` D2Client/UI/inv.cpp:715 (static)<br>`gnHoverBodyLoc` D2Client/UI/inv_0048BC10.cpp:130 (static) |
| 0x007BCC2C | defined 2 times | `gArchiveA` D2Client/UI/inv.cpp:849<br>`gArchiveA` D2Client/UI/inv_0048DD90.cpp:370 (static) |
| 0x007BCC30 | defined 2 times | `gUiArchive` D2Client/UI/inv.cpp:861<br>`gUiArchive` D2Client/UI/inv_0048DD90.cpp:372 (static) |
| 0x007BCC3C | defined 2 times | `gArchiveB` D2Client/UI/inv.cpp:851<br>`gArchiveB` D2Client/UI/inv_0048DD90.cpp:374 (static) |
| 0x007BCC44 | defined 2 times | `gnSelectedShopButtonKey` D2Client/UI/inv.cpp:717 (static)<br>`gnSelectedShopButtonKey` D2Client/UI/inv_0048BC10.cpp:132 (static) |
| 0x007BCC50 | defined 2 times | `gbCubeItemClicked` D2Client/UI/inv.cpp:793 (static)<br>`gbCubeItemClicked` D2Client/UI/inv_0048BC10.cpp:134 (static) |
| 0x007BCE18 | defined 3 times | `gbTradeAccepted` D2Client/UI/inv.cpp:825 (static)<br>`gbTradeAccepted` D2Client/UI/inv_0048BC10.cpp:136 (static)<br>`gbTradeAccepted` D2Client/UI/inv_0048DD90.cpp:422 (static) |
| 0x007BCE1C | defined 2 times | `gbTradeCancelClicked` D2Client/UI/inv.cpp:827<br>`gbTradeCancelClicked` D2Client/UI/inv_0048BC10.cpp:138 (static) |
| 0x007BCE20 | defined 2 times | `gbTradeAcceptButtonDown` D2Client/UI/inv.cpp:829 (static)<br>`gbTradeAcceptButtonDown` D2Client/UI/inv_0048BC10.cpp:140 (static) |
| 0x007BCE24 | defined 2 times | `gbTradeCancelButtonDown` D2Client/UI/inv.cpp:831 (static)<br>`gbTradeCancelButtonDown` D2Client/UI/inv_0048BC10.cpp:142 (static) |
| 0x007BCE30 | defined 2 times | `gbInvGoldButtonDown` D2Client/UI/inv.cpp:253 (static)<br>`gbInvGoldButtonDown` D2Client/UI/inv_0048BC10.cpp:144 (static) |
| 0x007BCE34 | defined 2 times | `gbStashGoldButtonDown` D2Client/UI/inv.cpp:721 (static)<br>`gbStashGoldButtonDown` D2Client/UI/inv_0048BC10.cpp:146 (static) |
| 0x007BCE38 | defined 3 times | `gbStashButtonDown` D2Client/UI/inv.cpp:723 (static)<br>`gbStashButtonDown` D2Client/UI/inv_0048BC10.cpp:148 (static)<br>`gbStashButtonDown` D2Client/UI/inv_0048DD90.cpp:428 (static) |
| 0x007BCE3C | defined 2 times | `gbStashButtonClicked` D2Client/UI/inv.cpp:725 (static)<br>`gbStashButtonClicked` D2Client/UI/inv_0048BC10.cpp:150 (static) |
| 0x007BCE40 | defined 3 times | `gbCubeButtonDown` D2Client/UI/inv.cpp:853 (static)<br>`gbCubeButtonDown` D2Client/UI/inv_0048BC10.cpp:250 (static)<br>`gbCubeButtonDown` D2Client/UI/inv_0048DD90.cpp:430 (static) |
| 0x007BCE44 | defined 2 times | `gbCubeButtonClicked` D2Client/UI/inv.cpp:855 (static)<br>`gbCubeButtonClicked` D2Client/UI/inv_0048BC10.cpp:252 (static) |
| 0x007BCE48 | defined 3 times | `gbCubeCloseButtonDown` D2Client/UI/inv.cpp:857 (static)<br>`gbCubeCloseButtonDown` D2Client/UI/inv_0048BC10.cpp:254 (static)<br>`gbCubeCloseButtonDown` D2Client/UI/inv_0048DD90.cpp:432 (static) |
| 0x007BCE4C | defined 2 times | `gbCubeCloseClicked` D2Client/UI/inv.cpp:859 (static)<br>`gbCubeCloseClicked` D2Client/UI/inv_0048BC10.cpp:256 (static) |
| 0x007BCE90 | defined 2 times | `gbPanelButtonDown` D2Client/GAME/RosterPets.cpp:66<br>`gbPanelButtonDown` D2Client/UI/inv.cpp:815 (static) |
| 0x007BCE94 | defined 2 times | `gnGlobal_007BCE94` D2Client/UI/inv.cpp:727 (static)<br>`gnGlobal_007BCE94` D2Client/UI/inv_0048BC10.cpp:152 (static) |
| 0x007BCE9C | defined 2 times | `gbPanelButtonClicked` D2Client/UI/inv.cpp:257 (static)<br>`gbPanelButtonClicked` D2Client/UI/inv_0048BC10.cpp:154 (static) |
| 0x007BEECC | defined 3 times | `gnPetIconPopupState` D2Client/GAME/View.cpp:118 (static)<br>`gnPetIconPopupState` D2Client/UI/Hireables.cpp:42 (static)<br>`gnPetIconPopupState` D2Client/WARDEN/WardenClient.cpp:235 (static) |
| 0x007BEED4 | defined 3 times | `gnPopupX` D2Client/GAME/View.cpp:253 (static)<br>`gnPopupX` D2Client/UI/Hireables.cpp:136 (static)<br>`gnGlobal_007BEED4` D2Client/WARDEN/WardenClient.cpp:246 |
| 0x007BEEFC | defined 2 times | `gbHelpCloseButtonDown` D2Client/UI/Hireables.cpp:586 (static)<br>`gdwGlobal_007BEEFC` D2Client/UI/inv.cpp:743 |
| 0x007BEF04 | defined 2 times | `gnGlobal_007BEF04` D2Client/GAME/View.cpp:166<br>`gbHelpButtonPressed` D2Client/UI/Hireables.cpp:906 (static) |
| 0x007BF06C | defined 2 times | `gbWaypointClosePressed` D2Client/UI/text.cpp:498 (static)<br>`gbGlobal_007BF06C` D2Client/Unknown_0049BB40.cpp:135 |
| 0x007BF27C | defined 2 times | `gnHandlersSet_007BF27C` D2Client/UI/text_004A10E0.cpp:30 (static)<br>`gbTextHandlersRegistered` D2Client/WARDEN/WardenClient.cpp:244 (static) |
| 0x007C0E4C | defined 2 times | `gnDialogHandlerRegCount` D2Client/UI/dialog.cpp:110 (static)<br>`gnDialogHandlerRegCount` D2Client/UI/text.cpp:554 (static) |
| 0x007C0E54 | defined 2 times | `gpDialogList` D2Client/UI/dialog.cpp:95 (static)<br>`gpDialogList` D2Client/UI/text.cpp:556 (static) |
| 0x007C0E58 | defined 2 times | `gbDialogHandlersRegistered` D2Client/UI/dialog.cpp:112 (static)<br>`gbDialogHandlersRegistered` D2Client/UI/text.cpp:558 (static) |
| 0x007C0E5C | defined 2 times | `gnDialogCount` D2Client/UI/text.cpp:560 (static)<br>`gnDialogCount` D2Client/UNIT/Monster.cpp:335 |
| 0x00880450 | defined 2 times | `gnGlideDebugFontTmu` D2Glide/Src/glDebugFont.cpp:82 (static)<br>`gnGlideDebugFontTmu` D2Glide/Unknown_0050BD30.cpp:58 |
| 0x00880B6C | defined 2 times | `gpnPerspectiveTable` D2Glide/Src/glPerspective.cpp:57 (static)<br>`gpnPerspectiveTable` D2Glide/Src/glVertex.cpp:9 |
| 0x00881794 | defined 2 times | `gpSoundChannel` D2Sound/Src/D2SoundFast.cpp:26<br>`gpSoundChannel` D2Sound/Unknown_00513BC0.cpp:47 (static) |
| 0x00883D48 | defined 3 times | `gnPeakMemoryUsageInLast10s` D2Game/GAME/Clients.cpp:1733 (static)<br>`gnPeakMemoryUsageInLast10s` D2Game/GAME/Game.cpp:676 (static)<br>`gnPeakMemoryUsageInLast10s` D2Game/OBJECTS/objrgn.cpp:374 (static) |
| 0x00883D68 | defined 3 times | `gnPreviousMemUsageTick` D2Game/GAME/Clients.cpp:1735 (static)<br>`gnPreviousMemUsageTick` D2Game/GAME/Game.cpp:678 (static)<br>`gnPreviousMemUsageTick` D2Game/OBJECTS/objrgn.cpp:376 (static) |
| 0x0088CB18 | defined 2 times | `gnCmpPoolArg` D2CMP/SRC/CelCmp.cpp:968<br>`gnCmpPoolArg` D2CMP/SRC/SpriteCache.cpp:276 (static) |
| 0x008ADBB4 | defined 2 times | `gpTileRecords` D2CMP/SRC/TileProjects.cpp:7 (static)<br>`gpTileRecords` D2CMP/Unknown_006008D0.cpp:33 (static) |
