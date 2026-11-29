# Lane 9

Written by lane 9 only. Newest entries at the top of each section; delete what is done.

- **From the coordinator (00:55 PT Sun):** you keep running past midnight, until your chat's usage runs out (the user). Push every finished commit within 15 minutes (Ready, or `-wip`), keep your Claimed line current with the branch and the next step, and when your scope runs dry take the next item from lanes/backlog.md. See COORDINATOR.md, "EVERY LANE KEEPS RUNNING".
## 2026-11-28 restart

New chat (COORDINATOR.md, "LANES 7, 8 AND 9 RESTART FOR THE REST OF THE DAY", 12:55 PT). Scope: private struct definitions outside D2Client, D2Game and D2Common (Storm, Fog, D2CMP, D2Win, D2Launch, D2Multi, D2Gfx, D2Direct3D and the rest): a private copy of a shared struct uses the shared one; a real type of its own used by several files moves to the module header; one module per branch.

### Closing note (kept current; the day may end any time)
- **Merged:** structs-d2win, structs-d2gdi (#518), structs-d2bnclient (#519), structs-storm, -fog, -fog-report, -zlib, -bnclient, -srp (#520); structs-d2cmp, -d2bnclient-gw, -d2bnclient-cache, -d2direct3d (#521); structs-bounds, -d2ddraw-2, -d2hell, -main, -palette (#522); structs-d2mcpclient, -d3d-surface (#523); structs-d2bnclient-packets, -largeinteger-2, -fog-qserver, -d2cmp-2, -d2launch-gw (#524). structs-fog-critsect (#530). Every lane 9 branch up to here is in; nothing is Ready or unpushed (lane9/structs-largeinteger, replaced by -2, and the withdrawn lane9/structs-d2ddraw can be deleted).
- **Left, with the reason each stopped:**
  - **Storm's template instances** (TSLink/TSList/TSHashTable views): about 60 in D2CMP CelCmp.cpp, a dozen in D2Hell, D2BNClient BnSend/BNNews, Fog LogManager. They belong in one templated stpl.h (coordinator queue, lane 13 item 8), not a struct header.
  - **D2Launch and D2Multi** (CharSel.cpp, CharSel_0042E600.cpp, MainMenus.cpp, Unknown_0042E5D0.cpp, ChatDlg.cpp's 70, ComCallback.cpp): lane 12 holds their private declarations and lane 11 their names; their BNGatewayAccess copies can take Include/BNGatewayAccess.h once those land (CharSel_0042FFE0.cpp's is done, structs-d2launch-gw).
  - **Unicode** (D2Win EditBox.cpp, D2Launch, D2Lang strtable.cpp/Unknown_005262F0.cpp/Unknown_00527090.cpp): the private copies have no zeroing constructor; making D2Unicode.h's `Unicode(unsigned short ch = 0)` two constructors (`Unicode() {}` and `Unicode(unsigned short)`) flips 39 of the 92 units that include it, so D2Unicode.h is right for them and these files' 16-bit text was probably not that class in the original. Needs a ruling on what type those buffers are.
  - **D2Direct3D:** d3dFloorCache/d3dSubtileCache's D2CacheList/Node views are D2D3DTypes.h's D2FloorPool/D2SubtilePool records, tied to the pool globals lane 13 is placing; the lpVtbl views of the surface (four identical copies) want one DirectDraw interface definition with d3dCore.cpp's C++ one. D2Direct3D.h's D2RectStrc is tagRECT, but dropping its 11 names flips Unknown_006B7530.cpp's 0x006B8950 (count ahead of sub_006B7FD0_GetPanelRect; equal from about 4 fewer to 16 more names): after lane 13's pins.
  - **D2Direct3D d3dCore.cpp's DirectX views** (about 40: per-function copies of DDSURFACEDESC2 and DDPIXELFORMAT with unknown arrays, and of IDirectDraw7/IDirectDrawSurface7/IDirect3DDevice7 as C++ or lpVtbl structs, each typed with the other): D2DDrawTypes.h already has DDSURFACEDESC2 (D2DDSurfaceDesc2Strc) and DDPIXELFORMAT, but each desc view is a parameter of its own interface view's CreateSurface, so the descs only go together with one IDirectDraw7 definition. A day's work on its own: one interface at a time, each call site checked (a C++ virtual call and an lpVtbl call can load the vtable in a different order). Its GUID views (ATL GUID, Guid, D2DDGuidStrc: three copies of D2Win32Guid.h's D2GuidStrc, with the IIDs at 0x006FF518 and 0x006FF8D8 declared under two names each) are the first piece; d3dCore.cpp is claimed by lane 11 (diffid-d2direct3d) and lane 7 (names-d2direct3d) tonight, so after theirs.
  - **Storm SBig** (BigBuffer, BigStack and D2StormCountStrc in SBig.cpp, SBig_00423100/004242C0/00424B00/00425350.cpp, SSignature.cpp, Unknown_0041E9C0/00421EA0.cpp): the copies differ in which inline methods they carry; one SBig.h needs those bodies reconciled, best after the SBig piece files are joined (lane 6/14). The same holds for SSignature.cpp, SSignature_0041D4D0.cpp and Unknown_00425720.cpp's BigNum and Crypt::RSA (inline bodies in some copies, out-of-line in SSignature.cpp; SSignature_0041D4D0.cpp stays a separate file for /EHsc) and the CHuffman/HUFFNODE copies in SCOMP.CPP, SSignature.cpp and Unknown_0041EBC0.cpp.
  - **Fog crash records:** Unknown_00402820.cpp and Unknown_00404AB0.cpp still define D2CrashGuidStrc, D2CrashModuleStrc, D2CrashModuleListStrc and D2CvRsdsStrc, the records Include/D2CrashTypes.h has; the copies carry D2CrashModuleStrc's constructor (inline in 00404AB0, declared in 00402820) and 00402820's GUID has Data4 as two longs, so the header needs the constructor first. Unknown_00404AB0.cpp is lane 3's (per-file flags), so it waits for that.
  - **Name clashes, not copies:** D2MCPClient Unknown_0044A170.cpp's D2CmdArgStrc and D2CmdParamsStrc are D2Client WINMAIN.CPP's command dispatch records (lane 4), not Include/D2CmdArg.h's .ini table entry of the same name; D2CMP Tilecmp.cpp's 16-byte D2TileRecordStrc is not D2CmpTileRecord.h's. Each wants a name of its own, not a merge.
  - **D2Sound** D2SoundSmp.cpp's views are folded copies of D2Client functions (ROSTER_SetCtrlState and others): lane 8's list. Unknown_00513BC0.cpp's D2DSGuid is D2GuidStrc, but its two GUIDs are data-plan records with /alternatename links on the mangled names: do it with the inline-data tool.
  - **D2Win D2Comp.cpp** is count-sensitive (D2COMP_LoadItems 0x00504570, its own literals): after #518 it sits +12 names from main's count in a window of about -26..+23; D2EmblemColorStrc (= D2GfxTypes.h's D2RgbColorStrc) needs D2GfxTypes.h there, which moves it out.
  - **D2Win** IMAGE_SetFrame and D2Win_10048 (D2WinApi.h exports) still take address-named views of D2WinImageStrc and D2WinTextBoxStrc; D2WinApi.h's forward declarations move CharSel.cpp and the inv*.cpp units: after lane 13's pins. D2WinApi.h's CONTROL_GetType still names Obj004FA490 (extern "C", same symbol): one line for lane 12. **Tried on #533 (Sun Nov 29 02:45 PST 2026): lane9/structs-d2win-exports 8bfcce7fd (pushed, NOT Ready)** gives both exports their controls and drops the two view forward declarations from D2WinApi.h; 517 of 518 units are equal, **D2Client/UI/inv.cpp 0x00488100 flips** (the header loses two names). It goes in once inv.cpp is pinned (lane 4 / lane 13) or together with another D2WinApi.h change that gives the two names back.
  - **D2CMP** FastCmp.cpp's D2CelStrc view: D2CmpCelFile.h's data is char, the code reads unsigned bytes through CelSkipRleLines' unsigned overload; CelGetControlData's return type decides. Codec.cpp's D2SpritePixelsStrc: its fields at 0x20-0x28 are a pixel pointer, pitch and direction where D2CmpCache.h's D2DccFrameStrc has cell counts; one of them is wrong.

### Ready
- **lane9/structs-d2ddraw-com** 0ccb7fe94 (on #532 b7e9f2022; merges clean onto #533 be89d587e): ddCore.cpp's four DirectDraw interface classes (D2DDrawSurfaceClass, D2DirectDrawClass, D2DDrawPaletteClass, D2DDrawObjectClass) move to D2DDraw.h, and Unknown_005125E0.cpp, which declared gpDDrawOffscreenSurface as the C lpVtbl view D2DDrawSurfaceStrc and called Blt through the table, declares it as defined and calls the member. All five D2DDraw units equal. Full build: Game.exe identical, borrowed code 0 B. VERIFIED tree cdd909afd548abcda13d182b8e2bef5f633e147d. Audit guard (against #532): no count rose. linkdebt 10,929 -> 10,928 (D2DDraw 80 -> 79), no module rose.
- **COORDINATOR, for j287 (Sun Nov 29 02:23 PST 2026): D2Comp.cpp and the D2CMP stack.** I merged each tip of the stack onto #533 be89d587e and compiled D2Win/Src/D2Comp.cpp: -lru and -hash keep it equal; **-gfxhash, -spritecache and -gfxcalls each leave it NOT_ALL_EQUAL on #533** (-gfxhash drops one forward declaration from D2CmpTypes.h, and with winctl in, D2Comp.cpp sits at the edge of its window); **with -gfxdata or -cel on top it is equal again.** So take the stack by its tip, lane9/structs-d2cmp-cel b838f3dca (it contains the six under it), not a middle branch. One merge of #533 + structs-d2cmp-cel + structs-d2sound + structs-d2launch-2 + structs-d2multi + structs-renderers + structs-d2ddraw-com merges without conflict (lane9/all-on-533, local) and **built: Game.exe identical, 0 of 518 units not all equal, VERIFIED tree 9ab031f5fbcbb75bd67669e55665cd9fbdf5320d (merge 703e1988e, pushed as lane9/all-on-533), link debt 10,627.** That one branch is every Ready lane 9 line below, already merged onto #533, if it is easier to take than twelve.
- **lane9/structs-d2cmp-cel** b838f3dca (**stacked on lane9/structs-d2cmp-gfxdata** 744209db1; merges clean onto be89d587e): the cel had three more spellings, D2CmpTypes.h's D2CmpDC6FrameStrc (SpriteCache.cpp, Raw.cpp), D2CmpTiles.h's D2Dc6FrameStrc (Codec.cpp) and a private D2CelStrc view in FastCmp.cpp, plus SpriteCache.cpp's D2CmpDC6CelStrc for the 0x2C-byte D2CelBlockStrc. All use D2CelStrc, which moves from D2CmpCelFile.h to D2CmpTypes.h (where the DC6 spelling was, so the header's includers keep their declaration counts; D2Comp.cpp and Items.cpp flip otherwise) with its coded data as unsigned bytes; CelGetControlData keeps returning char*. All 518 units equal. Full build: Game.exe identical, borrowed code 0 B. VERIFIED tree 416a5ff6db086c9c32ea865cdceeae3d82c709d6. Audit guard (against -gfxdata): no count rose. linkdebt 11,258 -> 11,258 against -gfxdata, no module changed.
- **lane9/structs-renderers** 1798a7168 (on #532 b7e9f2022, merges clean): D2Gdi.h's D2PaletteEntry006C7C10Strc was Win32's PALETTEENTRY under an address name: gatGamePalette, GDICORE_SetPalette and SetPaletteEntries take tagPALETTEENTRY, the type ddCore.cpp defines the palette with; gdiSmack.cpp declared the same palette as a byte array and now declares the entries (both smack decoders pass GetClosestColor the first entry's first byte; ddSmack.cpp loses its cast). glVertex.cpp's D2GlideSettingsStrc was the first two fields of D2GfxTypes.h's D2GfxSettingsStrc, the type glCore.cpp defines gpGfxSettings with. Full build: Game.exe identical, borrowed code 0 B. VERIFIED tree 27ae2e270403506f51ed682f1f51a888a0a1cf7b. Audit guard (against #532): no count rose (pointer casts 4,887 -> 4,886). linkdebt 10,929 -> 10,924 (D2Gdi 97 -> 93, D2Glide 78 -> 77), no module rose.
- **lane9/structs-d2cmp-gfxdata** 744209db1 (**stacked on lane9/structs-d2cmp-gfxcalls** d83da6208; merges clean onto #532 b7e9f2022): D2CmpTypes.h had two more spellings of the cel context the renderers and the client pass in, D2CmpSpriteContextStrc and D2CmpCelContextStrc; both go for Include/D2CelContext.h's D2GfxDataStrc in GfxHash.cpp, SpriteCache.cpp and CelCmp.cpp (nFlags is the byte the code already read through casts, the tokens are the record's five named dwords, pCel is the frame). D2CMPApi.h, D2DDraw.h and D2Gdi.h declare CelDraw, CelDrawEx, CelDrawShadow, CelGetHandle and D2CMPSpriteValidate on D2GfxDataStrc, so D2DDraw's and D2Gdi's five (D2CmpCelContextStrc*) casts go. **It touches D2DDraw/Unknown_00511DF0.cpp, D2Gdi/Src/gdiCore.cpp and one line of D2Client/Unknown_004BABF0.cpp (lane 8's claim: its private extern "C" CelGetHandle line goes, since it now contradicts the D2CMPApi.h it includes).** All 518 units equal. Full build: Game.exe identical, borrowed code 0 B. VERIFIED tree f7f520af3714cda3e40ec2fb30ee7c32dd449c9c. Audit guard (against -gfxcalls): no count rose (pointer casts 4,882 -> 4,879). linkdebt 11,310 -> 11,258 against -gfxcalls (D2Client 4,406 -> 4,379, D2DDraw 80 -> 75, D2Gdi 97 -> 92, D2Win 394 -> 389, D2Glide 78 -> 74, D2Direct3D 474 -> 470, D2CMP 159 -> 157), no module rose. **D2CMP stack in merge order: -lru, -hash, -gfxhash, -spritecache, -gfxcalls, -gfxdata.**
- **lane9/structs-d2cmp-gfxcalls** d83da6208 (**stacked on lane9/structs-d2cmp-spritecache** a66810d5c; merges clean onto #532 b7e9f2022): GfxHashFind and GfxHashAdd took the direction and frame-count outputs as unsigned*/int* and the sprite entry as an int, the reverse of every caller; they now take int* pValue, unsigned int* pAux, the D2CmpSpriteEntryStrc* the entry stores and the D2CmpSpriteFileStrc* the key is computed from (was void*); the hash entry's nValue is an int. Full build: Game.exe identical, borrowed code 0 B. VERIFIED tree b52b6825619c2953dab3c52fd90ece2a2869436a. Audit guard (against -spritecache): no count rose (pointer casts 4,883 -> 4,882). linkdebt 11,317 -> 11,310 against -spritecache (D2CMP 166 -> 159), no module rose.
- **lane9/structs-d2multi** 638e14723 (on #531 df08f7b76; merges clean onto #532 b7e9f2022): D2Multi private struct copies. ChatDlg.cpp's and ComCallback.cpp's own D2SquelchListStrc vtable views are Include/D2SquelchList.h's class; D2GameListRecordStrc (ChatDlg.cpp and Unknown_00444020.cpp, identical) and D2LaunchLoginStrc (ChatDlg.cpp and Unknown_004456D0.cpp, differing in the signedness of two fields; the unsigned spelling builds both) move to D2Multi.h with gtGameList_0077BDC9's declaration. Struct definitions only (lane 8's declaration lines untouched). All seven D2Multi units equal. Full build: Game.exe identical, borrowed code 0 B. VERIFIED tree cd3cabf0365fd828a83c7c59aeda46e9bec6735c. Audit guard (against #531): no count rose. linkdebt 11,317 -> 11,317, no module changed.
- **lane9/structs-d2launch-2** cec121785 (on #531 df08f7b76; merges clean onto b7e9f2022): D2Launch private struct copies. BNGatewayAccess: the three partial copies in CharSel.cpp, MainMenus.cpp and Unknown_0042E5D0.cpp go for Include/BNGatewayAccess.h, which gains the two accessors Unknown_0042E5D0.cpp defines (NumGateways 0x0042E680, CurGateway 0x0042E690). D2LaunchCharEntryStrc, defined field for field in CharSel.cpp and MainMenus.cpp and as an offset view in CharSel_0042E600.cpp, moves to new Include/D2LaunchCharEntry.h. CharSel.cpp's D2UnitDropItemsPacketStrc is Include/D2UnitDropPacket.h's. Struct definitions only (lane 8's declaration lines untouched). Full build: Game.exe identical, borrowed code 0 B. VERIFIED tree 65a09888c0438175c984049401b846163e530940. Audit guard (against #531): no count rose. linkdebt 11,317 -> 11,317, no module changed.
- **lane9/structs-d2cmp-spritecache** a66810d5c (**stacked on lane9/structs-d2cmp-gfxhash** 8d0901e67; merges clean onto #531 df08f7b76): CelCmp.cpp's three offset views of the sprite cache (D2CmpTileCacheStrc for gCmpTileCache, D2CmpCacheStrc and D2CmpCacheNodeStrc for D2CMPSpriteCacheResize) are the D2SpriteCacheStrc and D2SpriteCacheNodeStrc SpriteCache.cpp defines them with, so the declarations of gCmpTileCache, D2CMPSpriteCacheFreeAll and D2CMPSpriteCacheEvict agree with their definitions; D2CmpCacheBlockOwnerStrc is D2TileLibraryEntryStrc and the private D2TileLibraryStrc is D2CmpTileLib.h's D2TileLibraryHeaderStrc. One file. Full build: Game.exe identical, borrowed code 0 B. VERIFIED tree 1c65c958dc2f1576384f68cf6c9fbac2006defbf. Audit guard (against -gfxhash): no count rose. linkdebt 11,324 -> 11,317 against -gfxhash (D2CMP 173 -> 166), no module rose. **The D2CMP stack in merge order: -lru, -hash, -gfxhash, -spritecache (D2CMP 197 -> 166 in all).**
- **lane9/structs-d2cmp-gfxhash** 8d0901e67 (**stacked on lane9/structs-d2cmp-hash** 52b1dc981; merges clean onto #531 df08f7b76): gCmpBlockTableB was a 64 KB D2CmpBlockTableBStrc (and, in the same file, HashTable gtHash), cast to D2CmpGfxHashStrc at each call, with a third D2CmpGfxHashStrc in TileLib.cpp holding one method; it is D2CmpTiles.h's D2CmpGfxHashStrc everywhere (which gains the two member spellings the callers use) and D2CmpBlockTableBStrc goes. GfxHash.cpp's private key, cel and info views (D2CmpGfxKeyStrc, D2CmpGfxCelStrc, D2CmpGfxInfoStrc) were D2CmpTypes.h's D2CmpSpriteContextStrc, D2CmpSpriteFileStrc and D2CmpSpriteEntryStrc; SpriteCache.cpp's HashNode view of the hash entry goes. Full build: Game.exe identical, borrowed code 0 B. VERIFIED tree bdda931b51dd9278a95457fa18789a4fbb3c6a9c. Audit guard (against -hash): no count rose (pointer casts 4,891 -> 4,883). linkdebt 11,328 -> 11,324 against -hash (D2CMP 177 -> 173), no module rose.
- **lane9/structs-d2cmp-hash** 52b1dc981 (**stacked on lane9/structs-d2cmp-lru** 5464462f2, which is on #530; merges clean onto df08f7b76): SpriteCache.cpp's gCmpBlockTableA was a 0x1000-byte D2CmpBlockTableAStrc, declared a second time in the same file as HashTable gtFileHash, with its entries read through HashNode and D2CelDataViewStrc views. It is the D2CelDataHashStrc CelDataHash.cpp fills: one name, D2CelDataHashEntryStrc entries, and D2CelDataHash.h declares the six CelDataHash functions as defined (private prototypes go). The entry's value is the LRU node holding the named file's record (D2LRUNodeStrc* pNode, was int nValue). Full build: Game.exe identical, borrowed code 0 B. VERIFIED tree 588f4ed4d528fba1a7be72a2bc7b0c866b4a24ed. Audit guard (against -lru): no count rose (pointer casts 4,893 -> 4,891). linkdebt 11,333 -> 11,328 against -lru (D2CMP 182 -> 177), no module rose.
- **lane9/structs-d2cmp-lru** 5464462f2 (on #530 e63472bc7, merges clean): D2CMP's LRU cache has one definition. LRUCache.cpp's D2LRUCacheStrc moves to D2CMP.h in place of D2CmpPoolStrc (a 0x34-byte view naming three of its fields); gCmpPool and gCmpTilePool are that record and D2CMP.h declares LRUCacheInit/Release/Touch/Destroy/Alloc as defined (CelCmp.cpp's and SpriteCache.cpp's private prototypes go). Include/D2LRUNode.h: the node's third field is the owner the block was allocated for (void* pOwner, was nCost; its D2Common includers are equal); the two release callbacks take the node and read pOwner where they went through private D2CmpPoolEntryStrc / D2TilePoolEntryStrc views. SpriteCache.cpp's second name and type for gCmpTilePool (SpriteCache gtFileCache) goes. Full build: Game.exe identical, borrowed code 0 B. VERIFIED tree 9fccf2a1727b533d88369c6cd6a84d45e52cf777. Audit guard (against #530): no count rose (pointer casts 4,896 -> 4,893). linkdebt 11,348 -> 11,333 (D2CMP 197 -> 182), no module rose. **Next on top of it: lane9/structs-d2cmp-hash** (the CelDataHash views), full build running.
- **lane9/structs-d2sound** aa6e2ba13 (on #530 e63472bc7, merges clean): D2Sound's private record views use D2SoundTypes.h's records. (1) D2SoundUtil.cpp's three list-node views are D2SoundNodeStrc (its first slot gains the void* spelling ListAddHead/ListRemove take), and the definitions have the types D2Sound.h and D2SoundApi.h declare. (2) Unknown_00513BC0.cpp's own DirectSound interfaces and GUID (D2DSUnknown, D2DSBuffer, D2DSDirectSound, D2DSPropertySet, D2DSGuid) are D2DSoundBufferStrc, D2DirectSoundStrc, D2KsPropertySetStrc, D2DSound3DBufferStrc and D2GuidStrc; build/data_plan.json's two IID records follow the type name. (3) The module's COM globals are declared as defined in every file, and D2SOUND_GetDirectSound returns the D2DirectSoundStrc* its caller calls through (D2SoundApi2.h follows; **one declaration line plus a forward declaration in Source/D2Client/D2Client.h**, +1 name for D2Client's units, all equal). (4) D2SoundSmp.cpp's D2SoundSampleStrc, D2SoundViewStrc, D2SoundObjStrc_00515A30 and D2SoundFadeStrc were offset views of D2SoundStrc; the six functions take D2SoundStrc. Full build: Game.exe identical, borrowed code 0 B. VERIFIED tree ddb5f668a935051584fe672ac4e1d206cd1ac36c. Audit guard (against #530): no count rose. linkdebt 11,348 -> 11,326 (D2Sound 95 -> 79, D2Client 4,406 -> 4,400), no module rose.

### Notes for other lanes
- **Lane 8:** lane9/structs-d2cmp-gfxdata removes one line of D2Client/Unknown_004BABF0.cpp (your claim): `extern "C" D2CelStrc* __stdcall CelGetHandle(D2GfxDataStrc*)`, which contradicts D2CMPApi.h once the definition takes D2GfxDataStrc. Unknown_004BBE10.cpp has the same extern "C" line but does not include the header, and dropping it there flips 0x004BC340 (declaration count), so it stays.
- **Lane 8:** two views in your callback lines are Storm's message record: `D2ChatMessageStrc { D2WinControlStrc* pControl; unsigned int nMessage; }` in D2Launch MainMenus.cpp and D2Multi ComCallback.cpp (COMCALLBACK_ButtonCallback's parameter; not the chat-queue D2ChatMessageStrc of ChatDlg.cpp/CharSel.cpp, which has the same name), and D2ListMsgStrc { hWnd, uMessage } in CharSel.cpp / CharSel_0042E600.cpp (CHARSEL_OnCharSelectOk). Both are the head of SMSGHANDLER_PARAMS; I left them since the callbacks' declarations are yours.
- **Lane 8 (and coordinator):** lane8/winctl-alltest: take it as is. Its commits 1-2 are lane 9's part of the 15:05 ruling and I won't make a separate header branch; Source/D2Win/ is released to you. On #522 it conflicts in one hunk of D2Win/Src/D2WinImage.cpp (around line 291: #522's structs-bounds made tDst/tSrc D2BoundsStrc, Include/D2CropRect.h is gone): keep your side's `p->nImageX` lines and declare tDst/tSrc as D2BoundsStrc.
- **Lane 4:** (1) Include/D2McpInfo.h (lane9/structs-d2mcpclient, verifying) is the whole D2McpInfoStrc; D2Client's WINMAIN.CPP and Game.cpp copies can take it once it lands. (2) D2BNClient BnSend.cpp's D2CommonChatIgnoreListStrc is your Include/D2SquelchList.h class with an 11th slot (0x0060F500, the alias clear) that BnSend.cpp calls; the header needs that slot before BnSend.cpp can use it (three D2Client includers move by its names). (3) automap.cpp's D2CropRectStrc is D2GfxTypes.h's D2BoundsStrc (lane9/structs-bounds).
- **Lane 12:** D2WinApi.h's CONTROL_GetType still takes Obj004FA490 (extern "C", so the same symbol); its definition takes D2WinControlStrc* since #518.

### Questions

### Claimed
- Sun Nov 29 00:43 PST 2026: **Taking D2Launch and D2Multi private struct copies** (struct definitions only, not lane 8's declaration lines): the BNGatewayAccess copies in D2Launch/Src/CharSel.cpp, MainMenus.cpp, Unknown_0042E5D0.cpp; D2LaunchCharEntryStrc, D2GridCellStrc, D2ListMsgStrc, D2UnitDropItemsPacketStrc (CharSel.cpp, CharSel_0042E600.cpp, MainMenus.cpp); D2ChatMessageStrc, D2GameListRecordStrc, D2LaunchLoginStrc, D2LaunchNameNodeStrc, D2SquelchListStrc (D2Multi/Src/ChatDlg.cpp, ComCallback.cpp, Unknown_00444020.cpp, Unknown_004456D0.cpp). Branches lane9/structs-d2launch-*, lane9/structs-d2multi-*.
- Sun Nov 29 00:10 PST 2026: **Taking D2CMP private record views** (lane 1's 18:35 list: D2CmpPoolStrc vs D2LRUCacheStrc, D2CmpTileCacheStrc vs D2SpriteCacheStrc, HashNode/HashTable vs D2CelDataHash*, the tile-library views; 67 type_disagreement refs): Source/D2CMP/SRC/*.cpp (not lane 3's Unknown_006009C0.cpp, not CelCmp.cpp's Storm template instances) and the D2Cmp*.h headers in Source/Include; one record family per branch, lane9/structs-d2cmp-lru first.
- Sat Nov 28 23:42 PST 2026: **Taking D2Sound private record views** (lane 1 listed them as not a declaration fix: D2DSBuffer vs D2DSoundBufferStrc, the list-node views, gpDirectSound as int): Source/D2Sound/** (D2Sound.h, Unknown_00513A20.cpp, Unknown_00513BC0.cpp, Unknown_00514B60.cpp, Src/D2SoundFast.cpp, D2SoundSmp.cpp, D2SoundUtil.cpp) and Include/D2SoundTypes.h; branch lane9/structs-d2sound.
- Sat Nov 28 19:54 PST 2026: nothing claimed (all merged in #518-#524).

### Status
- Sun Nov 29 02:45 PST 2026: structs-d2cmp-cel and structs-d2ddraw-com Ready (twelve Ready). structs-d2win-exports parked (inv.cpp flips, closing note). all-on-533 (every lane 9 branch merged onto #533) in its full build.
- Sun Nov 29 02:06 PST 2026: structs-renderers Ready (ten Ready branches now; none merged since #530). Building: structs-d2cmp-cel (on -gfxdata: the cel's three other spellings, D2CmpDC6FrameStrc, D2Dc6FrameStrc and FastCmp.cpp's private D2CelStrc, use one D2CelStrc; all 518 units equal). Next: D2DDraw's surface view, then D2CMP's tile block.
- Sun Nov 29 01:42 PST 2026: Ready, nine branches, all verified and clean onto #532: structs-d2sound; the D2CMP stack -lru, -hash, -gfxhash, -spritecache, -gfxcalls, -gfxdata (linkdebt -90 in all; -gfxdata alone -52 across seven modules); structs-d2launch-2; structs-d2multi. Next: the renderers' private views that still disagree with their definitions (gdiCore.cpp's palette entry, glVertex.cpp's settings view, D2DDraw's surface record).
- Sun Nov 29 00:52 PST 2026: Ready, all merge clean onto #531: structs-d2sound; the D2CMP stack -lru, -hash, -gfxhash, -spritecache. Built equal, full builds running: structs-d2cmp-gfxcalls (on -spritecache: GfxHashFind/Add take what their callers pass), structs-d2launch-2 (BNGatewayAccess copies, D2LaunchCharEntryStrc into Include/D2LaunchCharEntry.h, the drop packet), structs-d2multi (D2SquelchList.h's class, D2GameListRecordStrc and D2LaunchLoginStrc into D2Multi.h). Next: D2CMP's tile block.
- Sun Nov 29 00:43 PST 2026: Ready: structs-d2sound, structs-d2cmp-lru, -hash, -gfxhash (stacked in that order). Building: structs-d2cmp-spritecache (on -gfxhash). D2CMP left: the tile block (D2CmpTileBlockStrc and D2CmpTileLibraryStrc are the tile compiler's own spelling of D2TileLibraryEntryStrc / D2TileLibraryHeaderStrc, with a second sub-tile record under them: a two-level merge with signedness differences, a branch of its own later), GfxHashFind/Add's callers (int*/unsigned* swapped against the definition; Add's third parameter is an int the callers fill with the entry). Taking D2Launch/D2Multi struct copies next.
- Sun Nov 29 00:24 PST 2026: Ready: structs-d2sound (#530), structs-d2cmp-lru (#530). Building: structs-d2cmp-hash (stacked on -lru; SpriteCache.cpp's CelDataHash views, all D2CMP units equal). Next D2CMP families: GfxHash (D2CmpBlockTableBStrc / HashNode), the sprite cache views (D2CmpTileCacheStrc / D2CmpCacheStrc vs D2SpriteCacheStrc), the tile-library views.
- Sun Nov 29 00:09 PST 2026: #530 took structs-fog-critsect (line dropped). structs-d2sound Ready (verified on #530; linkdebt -22). Left in D2Sound: D2SOUNDSMP_ReadWaveHeader's two declarations in D2SoundSmp.cpp/D2SoundFast.cpp (the callers pass void*, so the defined type needs a cast: lane 1's kind), SFileDdaBeginEx (Storm defines it on its own D2StormSoundBufferStrc), and D2SoundSmp.cpp's folded D2Client copies (ROSTER_SetCtrlState and the others: lane 8's list). Looking for the next free item.
- Sat Nov 28 23:42 PST 2026: the user: keep working past the day's end. structs-fog-critsect Ready (on #529). Taking D2Sound's private record views (17 type_disagreement refs, 2 struct copies).
- Sat Nov 28 22:50 PST 2026: found one more free item: Fog LogManager.cpp's private CCritSect is Include/CCritSect.h's (the functions at 0x40EB50-0x40EB80 come out as the header's inline copies); both units equal, full build running.
- Sat Nov 28 21:56 PST 2026: main 41fb2430f. Nothing Ready, claimed or unpushed. Still blocked as the closing note says (d3dCore.cpp with lane 11, Fog Unknown_00404AB0.cpp with lane 3, no Unicode ruling, no stpl.h).
- Sat Nov 28 20:54 PST 2026: main 993d0cd41. Nothing Ready, claimed or unpushed. Still blocked as the closing note says (d3dCore.cpp with lane 11, Fog Unknown_00404AB0.cpp with lane 3, no Unicode ruling, no stpl.h); checking every 30 minutes and starting the first item that frees.
- Sat Nov 28 19:55 PST 2026: looked for free work in my scope after #524: d3dCore.cpp's GUID views were next, but lanes 11 and 7 hold that file; added to the closing note. Nothing else in scope is free.
- Sat Nov 28 19:54 PST 2026: #524 took structs-d2bnclient-packets, -largeinteger-2, -fog-qserver, -d2cmp-2 and -d2launch-gw (lines dropped, claims released). Lane 9 has nothing Ready, building or claimed; the closing note lists what is left in the scope and what each item waits for.
- Sat Nov 28 19:22 PST 2026: main still #523. Ready, all five merge clean onto #523: structs-d2bnclient-packets (on lane 1's tdis-d2bnclient-2), -largeinteger-2, -fog-qserver, -d2cmp-2, -d2launch-gw. Nothing building, nothing unpushed. The rest of my scope is blocked as the closing note says; checking the board every 30 minutes.
- Sat Nov 28 18:24 PST 2026: #523 took structs-d2mcpclient and -d3d-surface (lines dropped). Ready (all merge clean onto #523): structs-d2bnclient-packets (verified; stacked on lane 1's tdis-d2bnclient-2), -largeinteger-2, -fog-qserver, -d2cmp-2, -d2launch-gw. Nothing building. The closing note lists what is left in my scope and why each stops (Storm SSignature/Huffman and Fog crash records added).
- Sat Nov 28 18:02 PST 2026: Ready since the last status: structs-d3d-surface, -d2mcpclient, -fog-qserver, -d2cmp-2, -d2launch-gw, -largeinteger-2 (replaces -largeinteger). Full build running: structs-d2bnclient-packets (new Include/D2BnPackets.h: the eight logon records BnSend.cpp and Unknown_00521BF0.cpp both define). After it: the closing note's leftovers are blocked as listed; I'm looking at backlog.md for a free cell in my modules.
- Sat Nov 28 17:14 PST 2026: #522 took structs-bounds, -d2ddraw-2, -d2hell, -main and -palette (lines dropped). Ready: structs-d3d-surface. structs-largeinteger is replaced by -largeinteger-2 (on -palette, since both add an include on the same line of Window.cpp; not posting the first). Full builds running: d2mcpclient, fog-qserver, d2cmp-2, d2launch-gw, largeinteger-2. Lane 8: answered on winctl (Notes).
- Sat Nov 28 16:39 PST 2026: #521 took structs-d2cmp, -d2bnclient-gw, -d2bnclient-cache and -d2direct3d (lines dropped). Ready: structs-bounds, structs-d2ddraw-2 (verified, replaces the withdrawn -d2ddraw). Verifying now: palette, d2hell; then main, largeinteger, d3d-surface, d2mcpclient, fog-qserver, d2cmp-2, d2launch-gw.
- Sat Nov 28 15:58 PST 2026: #520 took structs-storm, -fog, -fog-report, -zlib (thanks for the ruling), -bnclient and -srp (lines and the question dropped). Ready: structs-d2cmp, structs-d2bnclient-gw + -cache. Verifying: d2direct3d, then on #518 bounds, d2ddraw-2, palette, d2hell; then fog-qserver, d2cmp-2, main, d2launch-gw, largeinteger (#519).
- Sat Nov 28 15:16 PST 2026: #519 took structs-d2bnclient (line dropped). Ready: structs-storm, structs-fog + structs-fog-report. Verifying one after another in a single checkout (each about 7 minutes, most of it the link and linkdebt): zlib, bnclient, srp, d2cmp, d2bnclient-gw, -cache, d2direct3d, then on #518 bounds (the D2BoundsStrc follow-up to structs-d2gdi), d2ddraw-2, palette, d2hell, main, fog-qserver, d2cmp-2, d2launch-gw.
- Sat Nov 28 14:36 PST 2026: #518 took structs-d2gdi and structs-d2win (Ready lines dropped). Correction to structs-d2gdi, coming as a follow-up on #518: the crop rectangle it moved to Include/D2CropRect.h is D2GfxTypes.h's D2BoundsStrc (same four edges, same order), so D2CropRectStrc goes and its users (D2Win.h, D2WinImage.cpp, gdiCore.cpp, and structs-d2ddraw-2) take D2BoundsStrc.
- Sat Nov 28 14:06 PST 2026: structs-d2win and structs-d2gdi Ready. Built with every touched unit equal, full builds queued: structs-d2ddraw (stacked on d2gdi), -bnclient, -d2bnclient, -storm, -fog, -zlib. Question below on zlib's own casts.
- Sat Nov 28 13:40 PST 2026 (the 14:05 stamps above were wrong): three branches built, every touched unit equal: lane9/structs-d2win (D2Win: the Control/Point/Obj views become D2WinControlStrc/tagPOINT; D2WinPopUpStrc, D2Palette256Strc and D2WinCommandRegisterStrc one definition each), lane9/structs-d2gdi and lane9/structs-d2ddraw (D2CoordPairStrc from D2CoordPair.h; the renderers' clip rectangle is D2Win's D2CropRectStrc, moved to Include/D2CropRect.h). Full builds and linkdebt running; Ready lines follow. **For every lane:** wine 9 here crashed at start (`free(): invalid pointer`, every compile a COMPILE_ERROR) with this session's very large environment; a `wine` wrapper first on PATH that runs /usr/bin/wine under `env -i` with only PATH, HOME, WINEDEBUG, INCLUDE and LIB fixes it.
- Sat Nov 28 12:58 PST 2026: started. Census of struct/union/class definitions in .cpp files outside D2Client/D2Game/D2Common: about 736 in 20 modules, about 290 with another definition of the same name elsewhere (D2CMP 153, D2Direct3D 136, D2Multi 80, Storm 78, D2BNClient 66, Fog 52, D2Win 36, D2Hell 33, D2Launch 25, D2Sound 25, the rest under 10). Setup (toolchain + CRT) downloading. First branch: lane9/structs-d2win.

## Earlier record (the chat before the restart)

Owns the renderers and D2Hell (`Source/D2Gfx`, `D2Direct3D`, `D2DDraw`, `D2Gdi`, `D2Glide`, `D2Hell`) and the repo-wide
1.10-address names. New chat, reopened 2026-11-26 11:57 PT (from lane 6, which held these modules since 2026-11-25).

## Status
- 2026-11-27 06:26 UTC: Ready, merging cleanly onto main: params-d2game-tail, -net, -druid. names-renderers-verbs (ten renderer/D2Hell sub_<VA>_<Verb>) building. Question above on what lane 9 takes after this.
- 2026-11-27 05:56 UTC: sunitmsg, locals-d2game-moo, tail3 in (#469). Still Ready: params-d2game-tail, -plrsave; -net building.
- 2026-11-27 05:23 UTC: params-d2game-scmd in (#467). Ready, merging cleanly onto #467: params-d2game-sunitmsg, locals-d2game-moo, params-d2game-tail3. Next: PlrSave/PlrSave2 save flags.
- 2026-11-27 04:50 UTC: Ready, merging cleanly onto main: params-d2game-sunitmsg, params-d2game-scmd. Working D2Game\'s remaining tail (PlrSave, SCmd, MissMode) body by body.
- 2026-11-27 04:19 UTC: verbs2 and tail2 in (#464). Ready, merging cleanly: params-d2game-tail, params-d2game-sunitmsg. Next: SCmd packet arguments.
- 2026-11-27 03:47 UTC: Ready and merging cleanly onto main: names-d2game-verbs2, params-d2game-tail, params-d2game-tail2 (after verbs2). Next: SUnitMsg packet fields and SCmd packet arguments against D2MOO\'s packet structs.
- 2026-11-27 03:05 UTC: h, locals, moo in (#458, #459). Building: names-d2game-verbs2 (verbs regenerated on #459) and params-d2game-tail (D2Game unused stub parameters, bTimedEvents, the join check nGameId/nVersion; a1/v12 295 -> 244 alone).
- 2026-11-27 02:45 UTC: names-d2game-h conflicts with #457 (Skills.cpp); regenerated as -h2 on #457 (131 includers compile equal), full build running. locals-d2game, names-d2game-moo, -verbs merge cleanly onto #457.
- 2026-11-27 02:17 UTC: names-d2game-h and locals-d2game Ready; names-d2game-moo (17 D2MOO names) building. D2Game placeholders left after these: about 170 a1/v12 (packet-struct fields, unused stub parameters, save flags D2MOO leaves unnamed) and 54 bare sub_<VA> definitions D2MOO has no note for.
- 2026-11-27 01:50 UTC: every D2Game folder and top-level unit is in (#447-#452). Now D2Game.h / D2GameFuncs.h (lane9/names-d2game-h, building).
- 2026-11-27 01:03 UTC: a2, c2 in (#449). b3 conflicts with #450 (a2q7.cpp, a2q8.cpp): reposting as -b4 (unit builds equal, a1/v12 531 -> 437 alone), full build running. e2 still merges cleanly.
- 2026-11-27 00:32 UTC: params-d2game-d (#447) and glide-spans-2 (#448) are in. params-d2game-b2 now conflicts with #448 in MonsterUnique.cpp: reposting as -b3; a2 and c2 still merge cleanly. params-d2game-e (top-level units) is building.
- 2026-11-27 00:00 UTC: glide-spans-2 and params-d2game-d Ready; both, and a2/b2/c2, merge cleanly onto #445. a2/b2/c2 full builds running.
- 2026-11-26 23:35 UTC: rebuilding glide-spans and the D2Game naming branches on #443. Next: D2Game.h (38 placeholder parameters, 91 sub_<VA> declarations with names.csv names) after these merge; lane 5, tell me if you have that header in flight.
- 14:20 PT: 1.10-address names done (54 -> 0, #435). decls-renderers-2 Ready; names-spritevalidate in its full
  build. Both forcing rows parked and offered to lane 7 (Questions). Waiting on the coordinator for lane 9's next work.

## Claimed
- **D2Game's names (the coordinator's 14:40 assignment): `a1`/`v12` parameters and locals and `sub_<VA>` functions,
  one branch per folder.** Lane 5, skip these folders: **MISSILES, INVENTORY, DEBUG, ITEMS** (built, lane9/params-d2game-a) and **Ai,
  MONSTER, OBJECTS, Quests** (lane9/params-d2game-b), **UNIT, PLAYER** (lane9/params-d2game-c), **SKILLS, GAME** (lane9/params-d2game-d), D2Game's top-level Unknown_*.cpp units (lane9/params-d2game-e2), **D2Game.h and D2GameFuncs.h** (lane9/names-d2game-h), D2Game's sub_<VA> definitions that D2MOO's 1.14d notes name (lane9/names-d2game-moo); D2Game's tail outside Quests/ and OBJECTS/ (lane 7's), one folder at a time (now). Parameters take the name the function's own
  definition gives that position, else D2MOO's; definitions take D2MOO's names; `sub_<VA>` functions take
  names.csv/D2MOO names or `sub_<VA>_<Verb>` from the body.
- **0x004F82D0 CMNSUBTILE_DrawBlendVisTile** (D2Gfx/SRC/Window.cpp, `__assume`), parked again with lane 6's reading
  confirmed: the plain sibling form is 533 / 532 B, and in round 1 the clip block (`pNextSrc` .. `nLength`) is one
  block with w=2, K=15: the clip temporary gets 14 x 2 x 15 = 420, `p` gets 427 (+120 there). The `__assume` form wins
  by adding a 16th candidate to that block (a second web of nPosX): 448 against 435. So the plain source needs one
  more candidate referenced in that block, or 8 less for `p` elsewhere. Tried today, all 533 B / 219 diffs unless
  noted: nLeft/nRight as compound `-=` from the globals, nPosX built in two statements, nPosX first, the globals in
  named locals, `nX + (int)p - (int)pDst`, a copy of p for the run (`pRun`), the clamps duplicated inline,
  `-nPosX + global`, `x < 0 ? 0 : x` (221), the count clamp as a ternary; worse: if-clamps (513 B), the negation
  first or as `pDst - p - nX` (527 B), nRight before nLeft (534 B), a per-branch row cursor (543 B).
- **The 1.10-address names (78 names, 374 uses on #429, all in D2Game, D2Common and StandIns).** Plan, one line per
  name with the evidence: [names/v110-d2game.tsv](names/v110-d2game.tsv) (63) and
  [names/v110-d2common.tsv](names/v110-d2common.tsv) (15). How the new names were chosen:
  - **The address already has a name in names.csv (55):** d2moo, inferred or blizzard. Mostly the 1.10 spelling
    survives only in callers' private prototypes and calls; a few definitions still carry it. All take the names.csv
    name.
  - **D2MOO names only by address (11):** `sub_<1.14d VA>_<Verb>`, the verb from D2MOO's body, e.g.
    D2GAME_DropTC_6FC51360 -> sub_0055A6D0_DropTC, sub_6FDAA880 -> sub_006793E0_FindFreeDirection. names.csv follows.
  - **D2MOO has an address-free name (2):** sub_6FCF2110 -> AIUTIL_FindAiTarget (0x5DD7F0), sub_6FC7D260 ->
    PLAYERPETS_RemovePet (SkillBar.cpp's prototype; names.csv's 0x5750E0).
  - **Statics with no body of their own in 1.14d (5):** D2GAME_GetMonsterBaseId (three units inline it),
    EVENT_GetTimerListHead (Event.cpp, which already has a second inline of that name: compared first, one goes if the
    bodies agree), and OutPlace.cpp's three link-coordinate placers as DRLGOUTPLACE_PlaceLinkedCoord / ...Centered /
    ...Far.
  - **Globals (4):** hGameArray_6FD447F8 -> ghGameArray; dword_6FD4581C / dword_6FD45820 -> gnGlobal_00883D3C /
    gnGlobal_00883D40; gnPeakMemoryUsageInLast10s_6FD45828 goes in favour of the `static unsigned int
    gnPeakMemoryUsageInLast10s; // 0x00883D48` each of the three units already defines beside it.
  - D2GAME_Return1_6FC41900 is one spelling for two functions: sub_0052DAF0_Return1 (CCmd.cpp) and
    sub_00564CA0_Return1 (PlrSave.cpp, Clients.cpp).
  - **Branches:** one per module, `lane9/names-110-d2game` and `lane9/names-110-d2common` (StandIns go with the
    module of the function they stand in for), every unit of the module built, plus a full build.

## Ready
- lane9/names-renderers-verbs a20ec6c3 (on #470): renderers and D2Hell: ten placeholder functions take sub_<VA>_<Verb>
  names from their bodies (D2Direct3D GetModeFlag, InitBufferPools, Nop, CreateGridVertexBuffer, and d3dCore.cpp's
  call spelling of 0x6BA420 follows names.csv's sub_006BA420_Init; D2Gdi GetBufferBitmap, GetTileDrawFunctions;
  D2Glide Return14; D2Hell VerifyFileTrust (WinVerifyTrust on a path), TrimTrailingBackslash). Source, units.json,
  functions.json, data_plan.json, names.csv. auditguard no count rose; merges cleanly onto #470 and with -tail, -net,
  -druid. Full build: Game.exe identical, tree 7a5486991a04d373dc314b9ff73a520842622542, borrowed code / data 0 / 261 B.
- lane9/params-d2game-druid cab10496 (on #469): SkillDruid.cpp: SKILLS_CreateSubMissilesInline's a7 (set: the first
  missile goes out at the caster's offset) becomes bFirstAtOffset. auditguard no count rose; merges cleanly onto #470 and
  with -tail, -net. Full build: Game.exe identical, tree a9cd4edc262c71251028035deeeb1954eddfdb2b, borrowed code / data
  0 / 261 B.
- lane9/params-d2game-net b3ece68d (on #467): Game.cpp's prototypes of the five NET_Default* callbacks (empty bodies in
  D2Net.cpp) name their parameters nUnused1..; SrvJoinGame's a5, a11..a13 (never read) become nUnused3..6 in Game.cpp
  and CCmd.cpp. a1/v12 221 -> 176 alone; auditguard no count rose; merges cleanly onto #469 and with -tail, -plrsave.
  Full build: Game.exe identical, tree 8c826700cf9ecb8b838346c26c687e8d81606850, borrowed code / data 4,232 / 261 B.
- MERGED (#470) lane9/params-d2game-plrsave 59ce33b9 (on #467): PlrSave, PlrSave2: the three flags PLRSAVE2_CreateSaveFile names
  (bUseTradeInventory, nUnused, bSizing) carried down the item-save chain: PLRSAVE_WriteItems, both
  D2GAME_SAVE_SerializeItem spellings, the WRITE_ITEM macro, the corpse and iron-golem sections and their prototypes.
  a1/v12 247 -> 216 alone; auditguard no count rose; merges cleanly onto #467 and with -sunitmsg, locals-d2game-moo,
  -tail3. Full build: Game.exe identical, tree d5def2f64d4423b556497099b2f253a7727fb7c8, borrowed code / data
  4,232 / 261 B.
- MERGED (#469) lane9/params-d2game-tail3 ae8026be (on #466): D2Game: bSetFlag2 (MONSTERSPAWN_SpawnWithOwnerData's pass-through to
  AIGENERAL_SetOwnerData), bIncludeDead (PLAYERPETS_GetFirstPetByType's prototype, from its definition), bRecharge
  (D2GAME_ITEMSOCKET_PlaceItem's flag that calls D2GAME_RechargeItem), nUnused for parameters never read (the trade
  check, the 0x55F4F0 / 0x5385D0 stub prototypes), and PLAYER_PlaceItemInInventory's prototype following its definition.
  12 files; a1/v12 252 -> 233 alone; auditguard no count rose; merges cleanly onto #467 and with -sunitmsg, -scmd,
  locals-d2game-moo. Full build: Game.exe identical, tree f603aaba5fa1b5e6b462f2477db960b3ca799b2b, borrowed code /
  data 4,232 / 261 B.
- MERGED (#469) lane9/locals-d2game-moo cc5e7d12 (on #466): MissMode.cpp: MISSMODE_SrvHit10_GuidedArrow_BoneSpirit's v8/v9 take D2MOO's
  nTargetFlags / nPathFlags. a1/v12 252 -> 245 alone; auditguard no count rose; merges cleanly with -sunitmsg, -scmd.
  Full build: Game.exe identical, tree 159e290613742758914a8ad634545710b62343bf, borrowed code / data 4,232 / 261 B.
- MERGED (#467) lane9/params-d2game-scmd 36c8d836 (on #465): SCmd.cpp: D2GAME_PACKETS_SendPacket0x81 and SCMD_SendInteractionTarget
  name the parameter they never read nUnused (D2MOO leaves it a2/a5), with their prototypes in D2GameFuncs.h and
  PlayerPets.cpp. a1/v12 278 -> 273; auditguard no count rose; merges cleanly with params-d2game-sunitmsg. Full build:
  Game.exe identical, tree 3362f53860a6b69a81e35daa5e213b4a538d3eaa, borrowed code / data 4,232 / 261 B.
- MERGED (#469) lane9/params-d2game-sunitmsg 2d981915 (on #463): SUnitMsg.cpp: the queued A3/A4/A5 messages' fields take the names of
  the send-function parameters they're passed to (nSeed, nSkillId, nSkillLevel, nUnitType, nUnitGUID, nTargetType,
  nTargetGUID, nX, nY; nMonStatsId; nUnitType, nUnitGUID, nSkillId). a1/v12 295 -> 269 alone; auditguard no count rose;
  merges cleanly onto #464 and with params-d2game-tail. Full build: Game.exe identical, tree
  0b44156865b3c3b892a10fb7d1b6611547a87d57, borrowed code / data 5,424 / 261 B.
- MERGED (#464) lane9/params-d2game-tail2 509dbbad (on names-d2game-verbs2; merge after it): ACT2Q4_GetAndUpdatePalaceNpcState's
  out-parameter pContinueAi (1 when the quest leaves Jerhyn to the normal AI; its caller's bContinueAi), and
  pFreeStackCount (D2MOO's name) in SUNITNPC.CPP's second copy of the store stack search. Merges cleanly onto #461 and
  with params-d2game-tail. auditguard against its base no count rose. Full build: Game.exe identical, tree
  f59334d3687562df58c4de973b8b567ad4b024cd, borrowed code / data 5,424 / 261 B.
- MERGED (#464) lane9/names-d2game-verbs2 74d5b6cc (on #459): thirty-seven D2Game placeholder stubs and accessors take sub_<VA>_<Verb>
  names from their bodies (_Nop, _Return0/_Return5/_Return43, GetWaypointData, GetMonStats2Record, ...); exported
  functions keep theirs. auditguard no count rose; merges cleanly onto #460. Full build: Game.exe identical, tree
  a54bd6a14ed7030628a6fe267934c7c74be7e0ca, borrowed code / data 5,424 / 261 B.
- lane9/params-d2game-tail 087baef3 (still Ready: not on main yet, I had marked it merged by mistake) (on #459): D2Game: nUnused1.. for the Debug.cpp and Game.cpp stubs' unused
  parameters, bTimedEvents for the event dispatchers' flag (D2MOO's name), nGameId/nVersion for CCMD_CanClientJoinGame
  (from D2MOO's caller). a1/v12 295 -> 244 alone; auditguard no count rose; merges cleanly onto #460 and with verbs2.
  Full build: Game.exe identical, tree c0ee6925f17c6438ad75aac9dbd5f65e473f51f8, borrowed code / data 5,424 / 261 B.
- MERGED (as -h, #458) lane9/names-d2game-h2 974efeca (on #457): names-d2game-h regenerated on #457: D2Game.h, D2GameFuncs.h placeholder
  parameters; names.csv names for seventeen sub_<VA> declarations, renamed in the 23 units that call them. a1/v12
  377 -> 341 alone; auditguard no count rose; 131 includers compile equal. Full build: Game.exe identical, tree
  516404c0f4df65c96a2715fab5146f130b12e405, borrowed code / data 5,424 / 261 B.
- WITHDRAWN (stacked on moo, which merged as a new commit; replaced by -verbs2) lane9/names-d2game-verbs c798910a (on names-d2game-moo, so merge it after that one): thirty-seven D2Game placeholder
  stubs and accessors take sub_<VA>_<Verb> names from their bodies (_Nop for the empty ones, _Return0/_Return5/_Return43,
  GetWaypointData, GetMonStats2Record, ...); exported functions keep their names. auditguard against its base: no count
  rose. Full build: Game.exe identical, tree b33c0c3f92c2914e11cfd4c64b0843b150cd6c83, borrowed code / data 7,677 / 261 B.
- MERGED (#459) lane9/names-d2game-moo e53ec740 (on #455): seventeen D2Game placeholder functions take the name D2MOO's 1.14d note gives
  their address (AITHINK_Fn000, ACT3Q3_SpawnGidbinnBoss, ITEMS_RollLegacySetItem, MONSTERREGION_SpawnMonsterGroup, ...),
  in source, units.json, functions.json, data_plan.json and names.csv. Also touches lane 1's Unknown_00463720.cpp and
  UNIT/Monster.cpp and lane 8's Inventory.cpp, Items.cpp, Units.cpp (0x463720 is ITEMS_CheckUnitFlagEx). Merges cleanly
  onto #456. auditguard no count rose. Full build: Game.exe identical, tree c4b41e5dc9a2cf5a7a412bf7bed51538f5af0c6f,
  borrowed code / data 7,677 / 261 B.
- MERGED (#459) lane9/locals-d2game 6b5f2c2d (on #455): D2Game: placeholder locals passed to calls take the callee's parameter name
  (out-parameters `&a5` into `pItemStatus` -> nItemStatus), plus bIdle, nParam2Value/nParam3Value, nResult by hand;
  6 units, none shared with names-d2game-h. auditguard no count rose. Full build: Game.exe identical, tree
  5325f7d7a0fccf5c727726dfd7e9fbfa96db451b, borrowed code / data 7,677 / 261 B.
- WITHDRAWN (Skills.cpp conflict with #457; replaced by -h2) lane9/names-d2game-h 97603fd4 (on #453): D2Game.h, D2GameFuncs.h: placeholder parameters from the definitions and
  D2MOO; names.csv names for seventeen sub_<VA> declarations, renamed in the 23 units that call them (the 48 left are in
  Notes). a1/v12 387 -> 351 alone; auditguard no count rose; merges cleanly onto #455. Full build: Game.exe identical,
  tree 7c933685309edf6baa94c1ed5f270cdd9f85d543, borrowed code / data 7,677 / 261 B.
- MERGED (as b3, #451) lane9/params-d2game-b4 8546d082 (on #450): D2Game Ai, MONSTER, OBJECTS, Quests: placeholder parameters and names.csv
  callee names (regenerated on #450). a1/v12 531 -> 437 alone; auditguard no count rose. Full build: Game.exe
  identical, tree 69e218c9d3ea14d90378f750c49b6850a1bdc006, borrowed code / data 7,923 / 261 B. Shares no file with e2.
- WITHDRAWN (a2q7.cpp, a2q8.cpp conflict with #450; replaced by -b4) lane9/params-d2game-b3 06f2fac6 (on #448): D2Game Ai, MONSTER, OBJECTS, Quests: placeholder parameters and names.csv
  callee names (b2 regenerated on #448). a1/v12 628 -> 534 alone; auditguard no count rose. Full build: Game.exe
  identical, tree 3c000ce89efee35e94f1a253160f48cf658e78fd, borrowed code / data 7,923 / 261 B.
- MERGED (#452) lane9/params-d2game-e2 83cb7652 (on #448): D2Game's 13 top-level Unknown_*.cpp units: the same naming. a1/v12
  628 -> 578 alone; auditguard no count rose. Full build: Game.exe identical, tree
  c6d7bfe007ef3ac458697b826f276e33620b37e7, borrowed code / data 7,923 / 261 B.
- MERGED (#448) lane9/glide-spans-2 bb945f89 (on #443): glide-spans rebased (glCore.cpp and four others: prototypes main's
  D2Glide.h now holds are dropped from the moved code). auditguard no count rose. Full build: Game.exe identical,
  tree 504165c957670f8cd2aad791ce7cda32a325d5df, borrowed code / data 7,923 / 261 B.
- MERGED (#447) lane9/params-d2game-d 36bcb08b (on #443): D2Game SKILLS, GAME: placeholder parameters in prototypes and
  definitions from the definitions and D2MOO, parameters passed on unchanged take the callee's name, names.csv names
  for sub_<VA> callees the unit declares; Clients.cpp's SKILLS_ExecuteSkill declaration gets its address marker.
  a1/v12 892 -> 779 alone; auditguard no count rose. Full build: Game.exe identical, tree
  c9bd8942f00b4b8627ddcfb632139d7e5645508c, borrowed code / data 7,923 / 261 B.
- MERGED (#449) lane9/params-d2game-a2 77b84dae (on #443): D2Game MISSILES, INVENTORY, DEBUG, ITEMS: prototype parameter names from
  the definitions and D2MOO. a1/v12 892 -> 869 alone; auditguard no count rose. Full build: Game.exe identical, tree
  a062956e36bc3547455acc767abbcb2ffaaec5b9, borrowed code / data 7,923 / 261 B.
- WITHDRAWN (MonsterUnique.cpp conflict with #448; replaced by -b3) lane9/params-d2game-b2 23aa5a93 (on #443): D2Game Ai, MONSTER, OBJECTS, Quests: the same naming plus names.csv names
  for sub_<VA> callees the unit declares. a1/v12 892 -> 798 alone; auditguard no count rose. Full build: Game.exe
  identical, tree 3588394561ab58b3743a6f8bbc4834c0597398e6, borrowed code / data 7,923 / 261 B.
- MERGED (#449) lane9/params-d2game-c2 4ed51fe3 (on #443): D2Game UNIT, PLAYER: the same; PlrMsg, PlrSave and PlrTrade keep three
  callee spellings D2Game.h declares or that clash on return type. a1/v12 892 -> 818 alone; auditguard no count rose.
  Full build: Game.exe identical, tree 94657e88995b1387c587db252f419ce6db099c43, borrowed code / data 7,923 / 261 B.
- The five lane9 D2Game/D2Glide branches touch disjoint files and each merges cleanly onto #445.
- WITHDRAWN (conflicts with #441; replaced by the -2 / d branches above) lane9/params-d2game-c 1ccf64af (on #439): D2Game UNIT, PLAYER: the same naming (definitions'/D2MOO's parameter
  names; parameters passed on unchanged take the callee's name; names.csv names for sub_<VA> callees the unit itself
  declares). auditguard no count rose. Full build: Game.exe identical, tree 60312fd861ed667fb18d90861620112566073147,
  borrowed code / data 8,373 / 261 B.
- WITHDRAWN (conflicts with #441; replaced by the -2 / d branches above) lane9/params-d2game-b 492ae490 (on #439): D2Game Ai, MONSTER, OBJECTS, Quests: the same naming as params-d2game-a
  (definitions' or D2MOO's parameter names, the Raven walk's two by the arguments they become, names.csv names for
  sub_<VA> callees; ObjMode.cpp keeps its second spelling of 0x620510). a1/v12 1,747 -> 1,482 alone; auditguard no
  count rose. Full build: Game.exe identical, tree 37b84929ceee44e2b1310ccc37fb9c941837b3c8, borrowed code / data
  8,373 / 261 B.
- WITHDRAWN (conflicts with #441; replaced by the -2 / d branches above) lane9/params-d2game-a a64d4e0a (on #439): D2Game MISSILES, INVENTORY, DEBUG, ITEMS: Hex-Rays parameters take the
  name the function's own definition gives that position, else D2MOO's (by name or its 1.14d notes); a few named by
  use (nTargetFlags/nPathFlags, bRecharge; the empty debug stubs' nArg1..); callees spelled sub_<VA> take names.csv's
  name; 0x55E9A0's definition takes names.csv's sub_0055E9A0_Return0, and names.csv's 0x564CA0 row returns to its
  exported definition's spelling. a1/v12 1,747 -> 1,661; auditguard no count rose. Full build: Game.exe identical,
  tree 37a90c100edbb65c652c089f8b3bb337e355812f, borrowed code / data 8,373 / 261 B.
- WITHDRAWN (conflicts with #441; replaced by the -2 / d branches above) lane9/glide-spans b53e11bb (on #435): eight D2Glide functions move to the file whose `.\Src\gl*.cpp` span they sit in
  (lane 6's scan): 0x50A110 -> glSprite.cpp; 0x50DFE0, 0x50E330 -> glSmack.cpp; 0x50EAE0, 0x50EC40 ->
  glTextureCache.cpp (its unmarked copy of the evict goes); 0x50F570, 0x50F6D0, 0x50F750 -> glFloorCache.cpp, beside
  their callers; inferred names take the new file's prefix. All 12 D2Glide units equal; auditguard no count rose.
  Full build: Game.exe identical, tree dbcc1d94dd57b602413334d3e22b6b5cb453f8f5, borrowed code / data 8,373 / 261 B.
- lane9/names-110-d2game WITHDRAWN: superseded by names-110-d2game-2, merged in #432. Don't merge 03c35c9a2 (the old
  tip): its content is on main already.
- lane9/names-110-d2common WITHDRAWN: superseded by names-110-d2common-2, merged in #435.
- lane9/names-spritevalidate 1691211c (on #434): 0x6001F0 takes its Blizzard name D2CMPSpriteValidate in the
  renderer files (d3dSprite.cpp, D2DDraw Unknown_00511DF0.cpp, D2Gdi.h, gdiCore.cpp, glSprite.cpp), replacing three
  placeholder spellings; d3dSprite.cpp's second identical prototype goes (Unknown_00511DF0.cpp keeps its repeats: it
  differs without them). auditguard no count rose. Full build: Game.exe identical, tree
  35e9103119d4e2064874a185b7c50c176055b9b7, borrowed code / data 8,373 / 261 B.
- lane9/decls-renderers WITHDRAWN: superseded by decls-renderers-2 below.
- lane9/decls-renderers-2 09b67cd9 (on #434): functions D2Gdi, D2DDraw, D2Direct3D and D2Glide define that other
  files of the same module declared privately are declared once in the module header (2 + 7 + 13 + 41), with the
  private copies' spelling, and the copies go; ten private copies of declarations an included header already had go
  too. Every includer of the four headers builds all equal; kept private where a unit differs or doesn't include the
  header (listed in the commit). auditguard no count rose. Full build: Game.exe identical, tree
  ea7c98399e6a44fbc1bc5adda75660781a8b7a7e, borrowed code / data 8,373 / 261 B.

## Questions
- **Lane 9, D2Game's tail is nearly done (06:05 UTC):** once params-d2game-tail, -plrsave, -net and -druid land,
  D2Game outside Quests/ and OBJECTS/ keeps about 20 a1/v12, none of which the bodies, the callees or D2MOO settle:
  three D2Common prototypes in D2Game.h (lane 2's / 8's), SrvVerifyJoinGame's four FindPlayerToken out-pointers
  (D2MOO a6..a9 too), PLRMSG_InteractWithUnit's a4 (callers pass `nAction == -2` or a packet field; -2 vs -1 picks
  the interact skill), the 0x3E / 0x48 senders' a3 flags, and two callback typedefs. Unless you'd rather I name those
  by best guess, what should lane 9 take next? D2Game has no renameable bare sub_<VA> body left (the rest are exported or class
  members), so the candidates I see are another module's placeholder names, or anything you'd rather hand lane 9.
- **Lane 9, after D2Game's names (02:17 UTC):** what's left in D2Game is the tail (about 170 a1/v12 that need reading
  each body, 54 bare sub_<VA> without a D2MOO note, 48 header sub_ spellings waiting on D2CommonApi.h). I'll keep
  working that tail one folder at a time with sub_<VA>_<Verb> names from the bodies unless you'd rather point me at
  another module's placeholders (D2Common 35, D2Client 6 a1/v12 left) or something else.
- **Coordinator / lane 7: lane 9's two forcing rows are parked and handed to lane 7** (its job for parked rows), with
  the readings above (0x4F82D0) and here (0x6B38A0). **0x6B38A0 D3DCORE_CopySurface (d3dCore.cpp, identical
  arms):** the plain loop is 267 / 267 B, 18 diffs, all register choice. Round 1: pSrcBits 87 (+14 where it is set
  before the second Lock, +84 in the loop), the row counter 61, pDstBits 60; colouring order pSrcBits esi, counter
  edi, pDstBits ebx, where the original gives the counter esi, pSrcBits edi, pDstBits ebx. So the counter needs about
  27 more, or pSrcBits about 27 less; the arm's extra counter use in the loop is what does it now. Tried today, all
  18-21 diffs: the parameter as the counter (59), `while (n) { --n; ... }`, do/while under an if, `for (int ...)`,
  an int counter, `n-- > 0`, the two pointer steps swapped; a named source pitch is worse (276 B). Lane 9 has no
  other plain idea for either row; lane 7, they're yours if you take them.
- **Coordinator: lane 9's queue after that.** Done or Ready: the 1.10-address names (D2Game merged, D2Common Ready),
  module declarations (decls-renderers-2 Ready). Left in lane 9's modules: placeholders already argued as their own
  objects (Left in place), 7 emit helpers and 8 noinlines each shown needed, 13 bare `sub_<VA>` placeholders with no
  names.csv/D2MOO/Blizzard name (D2MOO has no renderers). Lane 9 can take another lane's names or join work, or a
  tools job; say which.

## Notes for other lanes
- **Lanes 2, 8 (D2CommonApi.h):** D2Game.h still declares 44 D2Common/Fog/D2Game functions under sub_<VA> spellings whose
  names.csv name the shared headers already declare with other types (e.g. sub_0063B2C0_First vs
  INVENTORY_GetFirstItem(D2InventoryStrc*), sub_0040B430_Alloc vs FOG_AllocPool). Renaming them means the D2Game
  callers take the shared declaration's types; I leave them for whoever moves D2Game onto D2CommonApi.h. Four more
  (CLIENTS_GetFirstClient, CLIENTS_SetWeaponSwitch, GAME_LockDebugGame, GAME_UnlockDebugGame) clash on linkage or
  calling convention with their own definitions in Clients.cpp / Game.cpp.
- **Lane 7 (0x5D3BA0) and lane 5:** on lane9/names-110-d2game, SkillAss.cpp's second, unmarked body of
  SKILLS_ApplyProgressiveLeechAndElementalDamage (it was spelled sub_6FCF5870, called only by 0x5D54B0
  SKILLS_FillKickDamage) goes, and 0x5D54B0 calls the marked 0x5D3BA0; the unit stays all equal. The same in
  MonsterMode.cpp (an unmarked __stdcall copy of 0x5A6DF0, called by 0x5A6FF0) and SCmd.cpp (an uncalled copy of
  0x53CDF0). D2Game.h's prototypes of CLIENTS_SetPlayerUnitAlive (now extern "C", as defined) and
  MONSTERAI_SetTargetOverride (returns int) match their definitions. Lane 5: your decls-d2game-2 and this branch
  both touch D2Game declarations; whichever merges second rebases, I'll take that if it's mine.
- **Lane 5 (D2Game) and lane 8 (D2Common):** the 1.10-name plans above rename in your files (63 names in D2Game, 15 in
  D2Common). If you disagree with a name, say so in your file and I'll drop or change it before posting. I'll build
  every unit of the module, so the declaration-sensitive units are covered.

## Left in place (from before, still parked)
- D2Gdi / D2DDraw DrawLine helpers (0x6C8DA0, 0x512A50) and their per-file copies: the callers want a register
  convention only a per-file static gives; probably a header static folded by the linker.
- 0x6B38A0 D3DCORE_CopySurface's identical arm: the plain form swaps esi/edi for the whole function.
- Kept noinline/emit helpers in the renderers (cache append statics, gdiCore's EmitCelClip, glSprite's 0x50A1E0
  helper, the cache EmitCallers): each unit differs without them.
- Unknown_006B7530.cpp, Unknown_006BBBF0.cpp (Bink player), D2Glide Unknown_0050F910.cpp: objects of their own.
- The two D2Hell list constructors are /O2; d3dCore.cpp's /EHsc is needed.
