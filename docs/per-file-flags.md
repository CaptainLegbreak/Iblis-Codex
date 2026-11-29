# Per-file compiler options

Most units build with their module's options (`build/config.json`: `flags`, or `module_flags`
for a module built with other options). `build/units.json` records options for a unit only
where they differ. This page lists every such unit, says whether the evidence makes its option
the original's own setting, and gives that evidence. It describes the tree after #532 with
lane 3's seven-branch stack of 2026-11-29 on top; 24 units carry a list of their own.

How each was tested: the unit is rebuilt with the option added or removed and every function
is compared with the original; a module-wide reading is tested by rebuilding every unit of the
module that does not record the option with it added.

## What the modules are built with

| Option | Modules | Evidence |
|---|---|---|
| `/Ob1` | every module | Under `/Ob1` only functions that say `inline` (or are defined in a class) are expanded. Module by module, a few functions changed when `/Ob2` was replaced, each because a helper the original expands was being expanded by `/Ob2`'s own choice; those helpers say `inline` now. D2Hell needed nothing. All but one `__declspec(noinline)` in the tree existed to hold `/Ob2` back and are gone. |
| `/EHsc` | Storm, D2Client, D2Common, D2CMP, D2Direct3D | With it on every unit of the module, the functions that need it match and (after the two fixes below) none changes the other way. |
| `/EHa` | Fog | ErrorManager.cpp, LogManager.cpp and QServer.cpp differ under `/EHsc` and under no handling model; the other ordinary Fog units are the same with it. |
| `/GS-` | D2Client and the other client-side modules | The buffer check is absent throughout them. It is real elsewhere: with `/GS-` added, functions change in most units of Fog, Storm, D2Game, D2Common and the rest. |
| `/O1` | D2Hell | 55 of its 70 functions differ under `/O2`. |

Two things the compiler does decide what `/EHsc` leaves in a function, and both came up as
"this file must have been built without it":

- A function holding an object with a destructor across a call gets an unwind frame only if
  the callee might throw. The compiler takes a callee as unable to throw when it is `extern "C"`,
  when it is declared `throw()`, or when its body came earlier in the same file and calls only
  such functions. Storm's SMemZero, SMemFindNextHeap, SMemFindNextBlock and SMemGetHeapByCaller are
  `extern "C"` for this reason (SMemAlloc and SMemFree already were): with them, SCOMP.CPP's two
  Huffman wrappers and D2Client's memory report (0x45BF00) have no frame, as in the original.
- So a function that "needs the file built without `/EHsc`" usually has a callee that belongs in
  the same file and is somewhere else, or calls an API function declared as C++.

## Units with options of their own: the original's settings

| Units | Option | Evidence |
|---|---|---|
| Storm/zlib/*.c (9 files) | `/TC` | zlib is a C library. |
| Storm/zlib/*.c (9 files) | `/Ob2` | With `/Ob1` deflate.c loses 8 of 25 functions, crc32.c 4, inflate.c 3, trees.c 2: the option shows in most files of the library, which was built with options of its own. |
| Storm/Unknown_00425720.cpp (SHA-1, RSA) | `/Ob2` | Eleven helpers (Rotl, the four round functions, LoadBE32, PutBE64, PutBE32, BigNum's PowMod, ToBinary, FromBinary) are expanded at every use and still have an out-of-line copy that nothing in the image calls. That is what `/Ob2` does to an ordinary function; `/Ob1` with `inline` leaves no copy. 7 of the 17 functions differ under `/Ob1`. |
| Fog: Unknown_00401DF0, 00402280, 00402380, 00402530, 004025F0 | `/GL`, `/EHsc` | The crash-report library, built with link-time code generation (ruled original). 13 of its 17 functions differ under Fog's `/EHa`. |
| Fog/Unknown_00408090.cpp | `/Oy`, no `/EHa` | The return-address helper every assert passes: `mov eax,[esp]; ret`. A function that reads its return address and has no frame is what `/Oy` on one file gives; with the module's `/Oy-` the `_ReturnAddress()` form gets a frame. |
| D2Game/GAME/Task.cpp | `/EHsc` | 2 of its 28 functions need it. It is not D2Game's option: with it on every D2Game unit, Game.cpp's 0x52FF20 (the game table's GrowListArray, which holds a list across a call that can throw) and Items.cpp's 0x556240 (a function-local static initialised by a call) gain frames the original does not have. |

## Units with options of their own: standing for a source shape nobody has found

One function needs the option, or the evidence points at something other than a file setting.

| Unit | Option | What the bytes say |
|---|---|---|
| Storm/SOURCE/SSignature.cpp | no `/EHsc` | 2 of its 14 functions, SSignatureGenerate (0x41D590) and SSignatureVerifyStream_Finish (0x41D6D0), hold a Crypt::RSA across calls and have no unwind frame. They build equal under `/EHsc` if Crypt::RSA's constructor, destructor, Prepare and Process are declared `throw()` and SMemCmp and SMemCopy are `extern "C"` (measured), but nothing shows the class was declared so. Crypt::RSA's constructor and destructor, which do unwind, are in SSignature_0041D4D0.cpp for the same reason. |
| D2Game/ITEMS/ItemMode.cpp | `/Ob2` | Read again on #544; the evidence now leans to the file's own setting, because three things in it are what `/Ob2` does by its own budget and `/Ob1` does not give. (1) ITEMS_HandleGoldTransaction (0x55B060) expands ITEMS_DropGoldPile (0x55B030) twice and keeps the expansion's `nCount` in the dead slot of its own stack argument `nValue` (`lea eax,[ebp+8]`), which only an expansion gives: written out by hand the count gets a slot of its own. D2GAME_PickupGold (0x55C850) calls the same function out of line. At `/Ob1` with `inline` both expand; the tree keeps the call through a second name, ITEMS_DropGoldPileExt, and needs it at `/Ob2` too. (2) ITEMMODE_HasConflictingQuestOrUniqueItem (0x55CA40) expands five of its nine OBJECTS_MatchFieldPair calls and calls four. At `/Ob1` it is equal with the five written out as comparisons (`a == x && b == y \|\| a == y && b == x`), so this one alone proves nothing. (3) Three statics with one caller each, a second copy of 0x55E0D0 (sub_0055E0D0_DecrementBook), SEED_RollLimitedRandomNumberInline and the 450-byte PlaceIntoInventory (`__forceinline` already), are expanded and leave no copy at `/Ob2`; at `/Ob1` the callers come out equal but a copy of each is emitted besides. At `/Ob1` with ITEMMODE_DetachItemAndUpdate, ITEMS_DropGoldPile and sub_0044BE50 `inline` and the five comparisons written out, every function's bytes match, but those copies are emitted besides, and the checker rejects them as second forms of 13 functions. The tree's last `__declspec(noinline)` is in this file (ITEMMODE_IsSkillUsable; `/Ob1` does not need it). |
| Fog/Unknown_004049A0.cpp | `/Ob2` | ERRORMANAGER_ReadImageInfo (0x4049A0) is not equal at `/Ob1` even with all ten of its helpers `inline`. It lies in the crash-report code (0x401DF0 to 0x404FFF), whose other units have options of their own. |
| Fog/Unknown_00404330.cpp, Unknown_00404AB0.cpp | `/Oy` (with `__declspec(align(8))` locals) | The four functions open with `push ebp; mov ebp,esp; and esp,-8`. Built as part of a link-time unit with plain locals, 0x404330, 0x404AB0, 0x404C60 and 0x404E60 come out equal: link-time code generation aligns the frame itself. Not landed: the lifter's rule for link-time units would have to keep five uncalled helpers. |
| D2Hell/Unknown_00517623.cpp, Unknown_005176D3.cpp | `/O2` in an `/O1` module | The two units hold the same 20-byte list constructor (0x517628, 0x5176E4), each between `/O1` functions of Unknown_00516D8B.cpp, built for speed with memset expanded inline. Equal under `/O1` with `#pragma optimize("t", on)` and `#pragma intrinsic(memset)` ahead of the function. |

## Settled and gone

- Per-file `/EHsc` on Storm's SFILE.CPP, SCOMP.CPP and SBig.cpp, on eight D2Client units, and on
  one unit each of D2CMP, D2Common and D2Direct3D: the module's option in every case.
- Per-file `/EHa` on three Fog units and `/GS-` on 83 D2Client units: the module's options.
- Per-file `/Ob1` on D2Gdi's gdiCore.cpp (two calls cross a file boundary at 0x6C8930: the five
  functions from there are Unknown_006C8930.cpp), on D2Win's D2WinMain.cpp and on D2BNClient's
  BNNews.cpp: all three were the first sight of the modules being `/Ob1`.
- Per-file `/Ob2` on D2Game's Task_005645E0.cpp (four small helpers say `inline`) and on
  D2Client's inv.cpp and npcmenu.cpp.
- D2CMP's `/Od /Oi` unit: `#pragma optimize("", off)` around D2CMP_LoadItemPalShift (0x6009C0), as
  D2Client's PalShift.cpp has at 0x477170 (ruled original).
- Fifteen recorded options that changed no function (`/GS-` on nine D2Common units and three
  others, `/EHsc` on three D2Client units).
