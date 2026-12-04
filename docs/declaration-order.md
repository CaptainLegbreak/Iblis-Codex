# Declaration order and code generation

Some functions compile to the original's bytes only while the declarations ahead of them stay where they are.
This page says what that dependence is, how to find it and how to fix a unit that has stopped matching.

## The rule

A function's code can depend on **how many names are declared before a global it references, modulo 64**.

- Move that global's declaration past a multiple of 64 names and nothing changes.
- Move it by any other amount and the function may come out different.
- Names declared after the global never matter. That includes the function's own prototype, its callees and
  its locals.

The global is usually a string the function passes, such as `gszEmptyAssertText` in an assert. It can also be a
buffer, or a function whose address is taken. A function can depend on two globals at once. It can also depend on
the string literals written inside it; those are created where the function is, so for them only the count
ahead of the function can change.

## What counts as a name

| Declaration | Names |
|---|---|
| a variable (`extern`, definition, `static`, `const`), used or not | 1 |
| a typedef | 1; a function-pointer typedef adds 1 per parameter |
| a `D2_CHECK_SIZE` line | 2 |
| a `D2_CHECK_OFFSET` line | 3 |
| an enum | 1, plus 1 per enumerator |
| a prototype | 1, plus 1 per parameter (named or not), and the same again for every redeclaration; a function-pointer parameter also adds 1 per parameter of its own |
| a struct, class or union definition | 7, plus 1 per data member; a declared method adds 1, an inline one 3 |
| an unnamed struct or union inside a struct | 7, plus 1 per member, like a named one |
| a forward declaration of a struct not yet declared | 1 |
| a forward declaration of a struct already declared | 0 |
| a struct defined after its forward declaration | the definition's count, less the 1 already counted |
| a function definition | 2, plus 1 per parameter, per local and per string literal in it |
| a cast or a `sizeof(type)` in a function body | 1 each, of any type. Removing a redundant cast moves every name declared after that function by one |
| a variable declared a second time | 0 (a prototype counts again every time; a variable does not) |
| a file included for the first time in the unit | 1 (a repeated include: 0) |
| a `#define`, a rename, a change of type, a comment | 0 |

## What changes in the code

Only small orderings: which of two register reloads comes first after a call, which stack slot a local gets,
which register is the base and which the index in a `lea`. The function's length and every other instruction
stay the same, so the checker reports the unit `NOT_ALL_EQUAL` with a handful of differing bytes.

## The tool

`tools/namecount.py` counts names the way the table above does.

- `python tools/namecount.py --diff origin/main` lists the units your tree moves against `origin/main` and by how
  many names, and names the known functions (the table at the end of this page) whose symbol moved.
- `python tools/namecount.py --known` prints each known function's symbol and the count ahead of it.
- `python tools/namecount.py --unit Source/X.cpp [--symbol NAME]` prints the running count through one unit, or the
  count ahead of one symbol.

Methods, templates and function bodies are approximated, so treat a difference of one or two in a unit marked `~`
as a reason to compile that unit, not as proof.

## Changing a header

Count the names the change adds or removes (`tools/namecount.py --diff origin/main` does it for every unit). If the
total is a multiple of 64, no includer can change.

If it isn't, bring it to one where that is natural: split one more placeholder into its fields, or add or drop a
`D2_CHECK_OFFSET` line. A forward declaration is the awkward case, because it counts 1 only in the units that
have not seen the type yet, so it cannot be balanced for every unit at once.

## Fixing a unit that has flipped

1. Find the function: the unit's build record lists the functions that are not equal.
2. Find the global. Insert a few unused `extern int` lines near the top of the unit so that the function matches
   again (try 1 to 63), then move them down the file. The function stops matching when they pass the declaration
   of the global it depends on.
3. Move that one declaration up or down past as many names as the header change added, modulo 64. Prefer a place
   that leaves room on both sides: test a few names more and a few fewer.
4. If the symbol is created inside the function (a string literal), change the count ahead of the function
   instead. A forward prototype of a function that is defined before its first use is a name that can go.

Leave a one-line comment at a declaration placed this way, so nobody sorts it back.

## Pinning: making a function immune

A header change moves every name declared after it, in the headers and in the unit alike. A sensitive function
stops caring once each name it depends on is declared **in the unit's own file, above the first `#include`**:
the only names ahead of it are then the few the unit puts there itself.

The count that works is not zero. Each name has a range of counts at which its function is equal, and above the
includes that range has to be reached with real declarations. A pin is built like this:

1. Above the first `#include`, move up the unit's own forward declarations (`struct X;`, 1 name each) and
   prototypes (1 name plus 1 per parameter), in the order they have below the includes, until the count is inside
   the range. Nothing new is declared; the declarations only change place.
2. Then the sensitive declaration, under a comment that names the function, the range and the count.
3. A function that depends on several names gets them one after another, each at its own count.

To find what a function depends on, and the range:

- **Is the unit immune?** Add 1, 5, 13, 21, ... 61 unused `extern int` lines after the first include and build
  each. A unit that stays equal nine times is immune.
- **Which name?** Put 32 unused lines at a file-scope position and build. The function flips while the position
  is ahead of the name it depends on, so halving the positions finds the declaration. If it still flips with the
  lines directly ahead of the function, it depends on its own string literals, and no pin can help: only a count
  kept at a multiple of 64 does.
- **Which counts?** Declare the name above the includes behind k unused lines, with 64 minus k more after the
  last include so that nothing else moves, for k from 0 to 63. The equal ones are the range.
- Repeat until the unit is immune. A function usually depends on more than one name, and the strings it passes
  are the first suspects.
- When the 63 shifts are clean, add names before each of the unit's includes in turn as well (a real header
  change moves only what comes after it). A unit is immune when that is clean too.
- The halving only works while one name is left. With two or more out of place the flips are not in one stretch
  of positions, and the search can point at a name that does not matter (in inv.cpp it pointed at
  `gszEmptyAssertText`, which is equal at every count).

`python tools/namecount.py --unpinned` lists every symbol of the table below that a header can still move, and
exits with status 1 if there is one. `--known` shows each pin and whether its count is still inside its range.
Run it after any edit above a unit's includes.

Do not add, remove or reorder anything above a pinned declaration. A rename or a type change there is free, as
everywhere.

## When it is not the count

Before moving anything, shift the count through all 64 values (unused `extern int` lines after the unit's last
`#include`, 0 to 63 of them). If no value makes the function equal, the count is not the cause and the code is.

The case that showed this: with `gbCompileTxt` as the last member of `D2DataTablesStrc`,
`DATATBLS_LoadSkills_SkillDescTxt` (0x00613F80) loaded two fields in the other order at every count. Converting the
function's globals to fields one at a time found the cause: it is equal when `gbCompileTxt` is a global of its own,
which is what the game has. A flip that survives all 64 counts is evidence about the source, not noise.

## When it is a callee's declaration

Before counting names for a function that is equal in one file and not in another with the same text, compare how
the two files declare what it calls.

- **The calling convention is part of a callee's decorated name, and the caller's code can depend on that name**, even
  where the callee takes no arguments and its own bytes are the same either way. `INV_DrawInventoryPanel`
  (0x0048EDF0) pushed one argument an instruction late for as long as inv.cpp declared `INV_GetPanelY` `__cdecl`;
  the piece file it came from said `__stdcall`. No count moves this: it was unequal at all 22 shifts probed.
- **An `inline` function is expanded only while the caller's budget lasts.** Call it by name at every site and the
  compiler expands the first sites and calls the rest, as the original did. A copy written out by hand is not
  counted, so a later call is then expanded where the image calls it (`INV_OnStashButtonUp`, 0x00492310).
- **A definition that is not `inline` tells the caller which registers the callee leaves alone**; an `inline` one
  does not. `INV_HandlePanelClick` (0x004912A0) reuses ecx and edx after calling 0x00483AB0.

## Known cases

The Pinned column is what `tools/namecount.py --unpinned` checks. `` `name` N of LO-HI `` means the name is declared
above its unit's includes with N names ahead of it, and its function was measured equal from LO to HI names. A cell
that starts with "no" marks a function no pin can protect.

| Function | Unit | Depends on | Pinned | Still flips |
|---|---|---|---|---|
| `UNITSND_GetHitSounds` (0x004CA560) | D2Client/UNIT/UnitSnd.cpp | `gszEmptyAssertText` | `gszEmptyAssertText` 48 of 34-55 | never |
| `CHARSEL_Redraw` (0x00439210) | D2Launch/Src/CharSel.cpp | `gszLevelFormat`, `gszEmptyAssertText`, `gszNameTagFormat` | `gszLevelFormat` 26 of 16-33; `gszEmptyAssertText` 43 of 34-58; `gszNameTagFormat` 56 of 51-58 | never |
| `INV_DrawItemTooltip` (0x0048DD90) | D2Client/UI/inv.cpp | `gszEmptyAssertText`, and the count ahead of `INV_GetClassNameText`'s definition (0x00484A70, a few hundred lines below its forward declaration): 1 or 3 names added above it went unequal at 23 ahead of `gszEmptyAssertText`, 2 to 8 went equal | `gszEmptyAssertText` 23 of 17-33; `INV_GetClassNameText`'s forward declaration among the static prototypes (sg-join-2) | 2 to 8 names added ahead of the first include or of 0x00484A70 equal; added after line ~2400 or ahead of the function itself, unequal |
| 0x004E89A0 | D2Client/UI/SkillDesc.cpp | `gaElemDamageStats` and `gaElemDamageColors` together (lane 2's finding) | `gaElemDamageStats` 2 of 1-5; `gaElemDamageColors` 3 of 2-6 | at 0 of 9 shifts probed (1, 5, 13 ... 61) |
| `SFileReadFileEx2` (0x0041AAD0) | Storm/SOURCE/SFILE.CPP | something created when `Storm::SFile::ARCHIVEREC` (D2SFileTypes.h) is completed, most likely the `"delete"` literal of its in-class `operator delete`: names added inside the class, even after its last member, move it; names after the class do not | no: the literal cannot be pinned. Equal from 17 names fewer to 6 more ahead of it (measured against lane15/storm-source; lane15/storm-small adds 4, Storm.h being the only header ahead of D2SFileTypes.h) | at 17 of 64 shifts, at the class end |
| 0x0048BC10 | D2Client/UI/inv.cpp (its last function; it was inv_0048BC10.cpp until sg-join-1) | `gwszRecipeScrollText` and its own string literals | no: the literals cannot be pinned. At the end of inv.cpp it is equal as it stands | not re-probed since the join |
| 0x00488100, 0x00488B00 | D2Client/UI/inv.cpp | `gszFormatD` for the first (unequal with 32 to 40 names ahead, mod 64); `gaNpcButtons` for the second (equal only with 2 to 33 ahead) | `gszFormatD` 10 of 0-31; `gaNpcButtons` 16 of 2-33 | at 0 of 22 shifts probed (1, 5, 9 ... 63, after the first include and after the last); before the pin, at 10 of 16 |
| 0x006571A0 | D2Common/DATATBLS/MonsterTbls.cpp | `gszTxtField_mS1`, `sgtDataTables`, the `sub_00555C90_GetItemTypesTxtRecord` prototype | no: the prototype is D2Common.h's, and pinning it above the includes did not hold | at 3 of 16 shifts probed |
| `DATATBLS_LoadRareSuffix_PrefixTxt` (0x00633F40) | D2Common/DATATBLS/ItemTbls.cpp | `sgtRareItemModsDataTblDesc` and its own string literals | no: the literals cannot be pinned. A cast removed from an earlier function in the file can flip it too | at 7 of 9 shifts probed |
| `DATATBLS_LoadMissilesTxt` (0x00661B20) | D2Common/DATATBLS/MissileTbls.cpp | the 147 gszTxtField_ strings of its table together, and the three names after them (`gszMissilesTxtName`, `gszMissCodeName`, `gszMissileTblsSourceFile`): 32 unused names placed anywhere inside the string block flip it | `gszTxtField_Missile` 30 of 30-30; `gszMissilesTxtName` 184 of 184-184; `gszMissCodeName` 185 of 185-185; `gszMissileTblsSourceFile` 186 of 186-186 (the whole block moved above the includes, 2026-11-29; shifting the block by k from 53 ahead was equal only at 3, 4, 6, 30 and 32 mod 64) | never (63 shifts after the first include, 9 before each include) |
| 0x0065ADC0, 0x0065B1B0 | D2Common/DATATBLS/TokTbls.cpp | their own string literals | no: the literals cannot be pinned | at 12 of 16 shifts probed |
| 0x0061FCF0 | D2Common/DATATBLS/LvlTbls.cpp | `gszEmptyAssertText`, `gaAutomapIndex` and its own string literals | no: the literals cannot be pinned, and pinning the two names made it flip more often | at 22 of 63 shifts |
| 0x00594960 | D2Game/Quests/a1q5.cpp | the `ACT1Q5_UnitIterate_UpdateQuestStateFlags` prototype (D2GameFuncs.h:683; the function passes its address): 17 names added just ahead of it flip the function, just after it they don't | no: a prototype a header declares. Declared above the includes as well, it still flips at 2 of 63 shifts (19, 20); with the header's copy removed too, the same (2 of 63) | at 2 of 63 shifts (17, 18 names added after its first include; measured 2026-11-29) |
| 0x00571F90 | D2Game/UNIT/SUnitMsg.cpp | the `D2GAME_MERCS_SendStat` prototype | no: the prototype is D2GameFuncs.h's | at 1 of 16 shifts probed |
| 0x005E0490 | D2Game/Ai/AiThink4.cpp | the `AITHINK_TargetCallback_HighPriest` prototype | no: a prototype a header declares | at 1 of 16 shifts probed |
| `DRLG_GenerateJungles` (0x00677880) | D2Common/DRLG/OutPlace.cpp | its own `""` literals (its D2_ASSERTs): 48 names added directly ahead of the function still flip it | no: the literals are made at the function. D2LanguageNames.h stays included after the unit's code for the same reason | at 14 of 64 shifts (48-61 after the first include; measured 2026-11-29) |
| `WALL2_VisitRoom` (0x004DD7C0) | D2Client/GAME/Wall2.cpp | the `""` literal of the D2_ASSERTs, first made in `WALL2_PrepareWallCells` (0x004DDB70), which comes ahead of it in the file: 56 names added before that function flip 0x004DD7C0, after it they don't | no: a literal is made at the function that first uses it | at 6 of 64 shifts (54-59 after the first include; measured 2026-11-29) |
| `ITEM_HandleItemFromBody` (0x004C3760) | D2Client/UNIT/Item.cpp | its `".\\UNIT\\Item.cpp"` literal, so the count ahead of the function: equal with 53 to 56 names fewer than #556 had ahead of it (measured 2026-11-29 when lane 4's item-gfx-context took the private D2PanelGfxStrc out, -10); 54 dead declarations went (22 prototypes and externs nothing in the unit uses) | no: the literal is made at the function, so no pin protects it; a change ahead of it moves it |
| `USEITEM_DrawUseItemPanel` (0x004BFDD0) | D2Client/UI/UseItem.cpp | `gaUseItemHotspots`, needs 18-59 names ahead of it beyond the top of the declarations | no: placed among the unit's declarations where the count is 35, with a comment; the includes still count | 22 of 63 shifts after the first include (36-57); found when D2Client.h lost 22 names |

"Still flips" is the number of header shifts (unused names added after the unit's first include) at which the unit
came out unequal, out of the shifts tried. "never" was tested at every shift from 1 to 63 and again with names added
before each of the unit's includes in turn. A header change that adds or removes a multiple of 64 names moves
nothing in any of these.

### What cannot be pinned

- **A function that depends on its own string literals or local tables.** Those get their place where the function
  is defined, below every header, so they move with every header change. Pinning the function's other names does
  not make it immune.
- **A prototype a header declares.** Pinned above the includes it did not hold (measured on MonsterTbls.cpp). A
  prototype counts again at every redeclaration, so the header's copy, which moves, is the likely reason. A
  prototype only the unit declares can be pinned (`NPCMENU_ClearUnicode` above).
- **A function that depends on several names at once, some of them out of reach.** Pinning only the ones in reach
  can make it flip more often, not less (LvlTbls.cpp) or far less often (inv_0048BC10.cpp). Count the flips over
  all 63 shifts before and after, and keep the pin only if the count goes down.

For the units of such functions the multiple-of-64 rule is still the only protection.
