# Assembly in the build

The 46 game objects in `config/lain/SLPS.LNK` come from 39 C files and seven assembly files. The seven
assembly files contain data, not game instructions. Their placement and exported labels matter:

- `src/kana_data.s` keeps the four romaji tables together in `.data`, between the kana and speech objects.
  They occupy 8, 8, 4 and 8 bytes. Compiling them as separate C arrays at `-G8` puts them in `.sdata` instead.
- `src/tim_data.s`, `src/tim_data_3.s`, `src/tim_data_5.s` and `src/tim_data_6.s` export seven, one, two
  and two `Flags` aliases respectively. Each points four bytes past a TIM's magic word. `UploadTim` takes
  the beginning of a TIM; direct `GsGetTimInfo` calls take the flags word. The aliases do not allocate storage.
- `src/tim_data_4.s` and `src/level_label_tmd.s` remain assembly data objects because their callers address
  4-byte and 8-byte header externs under `-G8` (`extern u_long`, `extern struct TmdIdFlags`, `extern u_long[2]`).
  Defining full-size C arrays contradicts those header-sized externs and shifts `$gp`-relative addressing.

The startup (`src/lib/obj/2MBYTE.s`) and NITR-BS decoder (`src/lib/nitrbs/DECODE.s`) contain instructions.
Of the 445 Sony library modules, 137 are in assembly. The reverb tables (`spu/S_RMP0.c`, `spu/S_RMP2.c`),
GTE tables (`gte/sqrtbl.c`, `gte/cstbl.c`, `gte/sincos.c`) and graphics globals (`libgs/GLOBAL.c`) are
C data definitions under `src/lib/`. See [building.md](building.md) for the distinction between the
library source checks and the public build using the kit's archives.
