# Per-file compiler options

Most units build with their module's options (`build/config.json`: `flags`, or `module_flags`
for a module built with other options). `build/units.json` records options for a unit only
where they differ. This page goes through those differences, says whether the evidence makes each
the original's own setting, and gives that evidence. It was written against #513 (2026-11-28); the
changes it led to are in main since #515 and #516 and are marked "(done)".

How each was tested: the unit is rebuilt with the option added or removed and every function
is compared with the original; a module-wide reading is tested by rebuilding every unit of the
module that does not record the option with it added.

## The original's own settings

Two things about `/Ob2` come up below. An ordinary function it expands at every use still has its
out-of-line copy in the image, which nothing calls; `/Ob1` with `inline` leaves no copy. And whether
it expands a call inside a loop can depend on where the loop's step is written: in D2WinMain.cpp
the call is expanded with the step in a `for` header's third expression and left alone with the
step as the last statement of the body.

| Units | Option | Evidence |
|---|---|---|
| Storm/zlib/*.c (9 files) | `/TC` | zlib is a C library. inflate.c, inffast.c and inftrees.c were C++ units only while they included Storm.h. |
| Storm/zlib/*.c (9 files) | `/Ob2` in an `/Ob1` module | With `/Ob1` deflate.c loses 8 of 25 functions, crc32.c 4, inflate.c 3, trees.c 2: the option shows in most files of the library, which was built with options of its own. |
| Storm/Unknown_00425720.cpp (SHA-1, RSA) | `/Ob2` in an `/Ob1` module | Eleven helpers (Rotl, the four round functions, LoadBE32, PutBE64, PutBE32, BigNum's PowMod, ToBinary, FromBinary) are taken inline at every use and still have an out-of-line copy that nothing in the image calls. That is what `/Ob2` does to an ordinary function; `/Ob1` with `inline` leaves no copy. 7 of the 17 functions differ under `/Ob1`. SBig.cpp before it loses 26 functions under `/Ob2` and SCOMP.CPP 5, so the setting is this file's and not Storm's. |
| Fog: ErrorManager.cpp, LogManager.cpp, QServer.cpp | `/EHa` | The module's option, recorded per file: the other 25 ordinary Fog units give the same bytes with `/EHa` added, and these three differ under `/EHsc` as well as under no handling model (LogManager.cpp 13 functions, ErrorManager.cpp 2, QServer.cpp 1). (done: `module_flags` for Fog.) |
| Fog: the five link-time units (Unknown_00401DF0, 00402280, 00402380, 00402530, 004025F0) | `/GL`, `/EHsc` | The crash-report library, built with link-time code generation (ruled original). 13 of its 17 functions differ under `/EHa`, so its handling model is its own. |
| D2Client: 83 units | `/GS-` | The module's option, recorded per file: the other 45 D2Client units give the same bytes with `/GS-` added. D2Win, D2Gfx, D2Sound and the other client-side modules carry `/GS-` as their default already. (done: `module_flags` for D2Client.) |
| D2CMP/SRC/CelCmp.cpp, D2Common/Chat/Ignorelist.cpp, D2Direct3D/Src/d3dCore.cpp | `/EHsc` | The module's option in each case, recorded for the one file where it shows: every other unit of D2CMP (17), D2Common (81) and D2Direct3D (9) gives the same bytes with `/EHsc` added. (done.) |
| Storm/SOURCE/SSignature.cpp | no `/EHsc` in an `/EHsc` module | Storm is built `/EHsc`: with it on every C++ file, two functions of the module's 26 files change, both here. SSignatureGenerate (0x41D590) and SSignatureVerifyStream_Finish (0x41D6D0) hold a Crypt::RSA across calls and have no unwind frame. The compiler leaves a frame out only when it knows nothing called in between can throw (an `extern "C"` function, a function whose body it has already seen in the file, or one declared `throw()`); here that would take `throw()` on Crypt::RSA's constructor, destructor, Prepare and Process and `extern "C"` on SMemCmp and SMemCopy. With those the file builds equal under `/EHsc` (measured), but nothing shows the class was declared so, so the file keeps its own setting and Crypt::RSA's constructor and destructor, which do unwind, stay in SSignature_0041D4D0.cpp. SCOMP.CPP was the same case and is solved: its two Huffman wrappers have no frame because everything they call is in the file or `extern "C"`. |
| Fog/Unknown_00408090.cpp | `/Oy` in an `/Oy-` module | The return-address helper every assert passes: `mov eax,[esp]; ret`. A function that reads its return address and has no frame is what `/Oy` on one file gives; with the module's `/Oy-` the `_ReturnAddress()` form gets a frame. It lies inside ErrorManager.cpp's addresses, but in that file the same form is also taken inline into 8 callers, so it is a file of its own (ruled a genuine per-file setting, 2026-11-28). |

Buffer checks are real outside D2Client. With `/GS-` added, functions change in 19 of Fog's 25
ordinary units, 13 of Storm's 30, 34 of D2Game's 120, 15 of D2Common's 73, 5 of D2BNClient's 10,
6 of D2Lang's 7, 5 of D2CMP's 17, 4 of Bnclient's 6, all 3 of Main's, 2 of D2Hell's 6, 2 of
D2Net's 5 and both of SRP's.

## Options that stand for a source shape

One function needs the option, or the evidence points at something other than a file setting.

| Unit | Option | What the bytes say |
|---|---|---|
| D2CMP/Unknown_006009C0.cpp | `/Od /Oi` | One unoptimised function (D2CMP_LoadItemPalShift, 0x6009C0) between optimised functions of Unknown_006008D0.cpp: `#pragma optimize("", off)` around one function, as D2Client's PalShift.cpp has at 0x477170. (done: the function is in Unknown_006008D0.cpp under the pragma, ruled original.) |
| Fog/Unknown_00404330.cpp, Unknown_00404AB0.cpp | `/Oy` (with `__declspec(align(8))` locals) | The four functions open with `push ebp; mov ebp,esp; and esp,-8`. Built as part of a link-time unit with plain locals, 0x404330, 0x404AB0, 0x404C60 and 0x404E60 come out equal: link-time code generation aligns the frame itself. Not landed: five helpers of that code have out-of-line copies that nothing calls, each with a register convention the link-time unit chose, and the build cannot yet leave such a function unrooted. |
| D2Gdi/Src/gdiCore.cpp | `/Ob1` in an `/Ob2` module | 2 of 53 functions need it, and both are calls across 0x6C8930 (0x6C7CF0 calls 0x6C8960; 0x6C8970 calls 0x6C8020): caller and callee were in different files. With the five functions from 0x6C8930 in a file of their own, both files are equal with the module's options. (done: Unknown_006C8930.cpp.) |
| D2Win/Src/D2WinMain.cpp | `/Ob1` in an `/Ob2` module | 1 of 61 functions needs it: CONTROL_RemoveFromList (0x4F9310) calls CONTROL_AppendToDeadList (0x4F9250) from a search loop, and `/Ob2` takes that call inline when the loop is a `for` with its step in the header. With the step as the last statement of the body (`while`) the call stays a call and the file is equal with the module's options. Not a file boundary: the callee's global (0x7D55C0) lies between globals of the caller's file. (done.) |
| D2BNClient/BNNews.cpp | `/Ob1` in an `/Ob2` module | 1 of 28 functions needs it: BNNEWS_ParseNewsInfo (0x51D860) calls the news array's SetCount (0x51D810), and `/Ob2` takes it inline. Open: writing the loops as `while`, or raising the count through an inline member, does not keep the call. The module is `/Ob2` all the same: the array's New (0x51D7A0) and Grow (0x51D7F0) have out-of-line copies nothing calls, and module-wide `/Ob1` would need `inline` on 13 helpers elsewhere (4 in D2Win). |
| D2Hell/Unknown_00517623.cpp, Unknown_005176D3.cpp | `/O2` in an `/O1` module | The module is `/O1` (55 of its 70 functions differ under `/O2`). The two units hold the same 20-byte list constructor (0x517628, 0x5176E4), each between `/O1` functions of Unknown_00516D8B.cpp, built for speed with memset expanded inline. Equal under `/O1` with `#pragma optimize("t", on)` and `#pragma intrinsic(memset)` ahead of it, so the cause is at function level, most likely in the list template's header. Left as it is: two pragmas would replace two recorded options. |

## Recorded options that changed nothing

Fifteen recorded options had no effect on any function and are gone: `/GS-` on nine D2Common
units (DrlgLogic.cpp, the four PATH files, four Unknown_ files), D2CMP/SRC/SubTile.cpp,
D2Net/Unknown_0052B920.cpp and Bnclient/Unknown_00523AF0.cpp, and `/EHsc` on three D2Client
units (Unknown_004A6460.cpp, Unknown_004A43E0.cpp, Unknown_004BC1B0_004BE770.cpp). Seven more
units listed exactly their module's options (Storm's Unknown_0041EBC0.cpp, since joined to SCOMP.CPP, and four SBig_ pieces,
Fog's Unknown_004047D0.cpp and Unknown_004049A0.cpp).

## Open

- **D2Client's handling model: solved, the module is `/EHsc`.** Eight units carried `/EHsc` per file
  (24 functions needing it: GAME/Game.cpp, UI/ui.cpp, UI/text.cpp, UI/editbox.cpp,
  UI/npcmenu_004B5C60.cpp, Unknown_004BABF0.cpp, Unknown_004BBE10.cpp, Unknown_004BC1B0.cpp), and with
  it on every unit one function changed the other way: sub_0045BF00_DumpMemory (Unknown_0045B5F0.cpp)
  holds a TSList across calls and has no unwind frame. The compiler leaves the frame out when nothing
  called in between can throw, and takes an `extern "C"` function as unable to. The three Storm
  functions it calls there (SMemFindNextHeap, SMemFindNextBlock, SMemGetHeapByCaller) were declared
  as C++ functions; declared `extern "C"`, like SMemAlloc and SMemFree beside them, the function
  comes out as the original has it and all 123 units build with the one option.
- **D2Game/GAME/Task.cpp** needs `/EHsc` in 2 of 28 functions; with it on every D2Game unit one
  function of GAME/Game.cpp and one of ITEMS/Items.cpp change the other way.
