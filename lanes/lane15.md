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

- Sat Nov 28 17:55 PST 2026: **lane15/decls-root** (67fc4ef82, on main ee449d564 = #522; merge-tree clean on #522). D2Client's root
  folder, the nine unclaimed units (Unknown_0044B400, 0044BA20, 0045C370, 0045FB80, 00482C70, 004A9BD0, 004D9FC0, 004E1320,
  004E4670): 69 private `// 0x` declarations go. Other modules' symbols through tools/genheaders.py (missing lines appended to
  D2CommonApi.h, D2GameApi.h, D2MCPClientApi.h with the definition's type); D2Client's own: where D2Client.h/D2ClientFuncs.h
  already declares the address the copy just goes, otherwise the definition's prototype is appended to D2ClientFuncs.h (34
  lines). Left in place (56 addresses): a copy whose header line would clash with another unit's own declaration or with the
  generated data's `extern "C"` placeholder (those are type_disagreement items in claimed files), static/duplicated
  definitions, copies under another name, Unknown_00482C70.cpp's D2Common copies (it defines a static UNITS_GetWeaponClass),
  and anything above a unit's first #include (pins). All 253 touched units and includers compile equal before the full build.
  VERIFIED tree 4f48de918e97b22d664e581c5e6fa044490fa6bd; Game.exe identical. Audit guard vs main: no count rose (pointer
  casts 4,476 -> 4,476). Linkdebt: 12,960 -> 12,960, no module changed (the copies removed already agreed with their
  definitions' names and types).

### Claimed

- Sat Nov 28 17:25 PST 2026: **lane15/decls-root** (Ready): the private declarations in Source/D2Client/Unknown_0044B400.cpp,
  Unknown_0044BA20.cpp, Unknown_0045C370.cpp, Unknown_0045FB80.cpp, Unknown_00482C70.cpp, Unknown_004A9BD0.cpp,
  Unknown_004D9FC0.cpp, Unknown_004E1320.cpp, Unknown_004E4670.cpp (declaration lines only; lane 4: no function moved);
  lines appended at the end of D2Client/D2ClientFuncs.h, Include/D2CommonApi.h, D2GameApi.h, D2LangApi.h, D2MCPClientApi.h.

### Status

- Sat Nov 28 17:20 PST 2026: set up (toolchain, Wine, baseline full build running). Read COORDINATOR.md, docs/declaration-order.md,
  genheaders.py and lane 12's notes. There is no AGENTS.md or CONTRIBUTING.md on main or coord; README's Building section is
  what I followed. D2Client today: ~6,300 private `// 0x` declarations in 123 units; most D2Client files are touched by
  open branches (lane2/d2client-ob1, lane4/run-islands-*, lane12/decls-13, lane8), so I pick folders by what no open
  branch from the last few hours touches and post the file list here first.
