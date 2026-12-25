# Open questions and hypotheses

Numbered; never renumber. When one is answered, mark it **RESOLVED** with a
pointer to the finding, and leave it here so the number stays valid.

## Questions

1. **RESOLVED (service pack)**: VS97 SP3, compiler and LIBC
   (`findings/executables.md`). Options still open. Which Visual C++ 5.0 service pack, and which `cl` options? Linker 5.10
   with cvtomf build 7303 points at a VC5 service pack; the CD has 11.00.7022
   / link 5.00.7022. Its `LIBC.LIB` start code matches the game's, so the
   CRT at least is unchanged. What would settle it: compile zlib 1.0.4's
   `adler32.c` with candidate options under 7022 and compare with its copy
   in `Battery.exe`; if nothing matches, try VS97 SP3's compiler.
2. What are the two MASM objects (Rich `Cvtomf510` x2)? Blitters, the
   GALAXY mixer, or CRT assembler? Settle: find code with no VC prologue
   shape and non-VC register use; compare with the CRT's own .asm modules.
3. Does the menu take the mouse? Clicks on the buttons under Wine did
   nothing, the keyboard works. Settle: the window procedure's
   `WM_LBUTTONDOWN` handling.
4. How much of retail JJ2's code is in here, and how close? Settle: compare
   function lists with a JJ2 1.20 `Jazz2.exe` (if one is available) by
   strings and shapes. Matters for how much existing JJ2 knowledge applies.
5. What compression does the installer's `DiDi` overlay use? Not needed
   for the game (the installer was run), only for documenting the CD.

6. How was the game's zlib 1.0.4 built? (No public release matches: `findings/executables.md`; it is a locally edited 1.0.x.) Functions of other files are
   inlined (VC5 has no cross-object inlining), so several files were
   compiled as one unit with automatic inlining (`/Ob2`), but 1.0.4's files
   cannot be included together unchanged (no include guards, `infcodes.c`
   redefines `inflate_codes_state`). Settle: edit a copy until one unit
   compiles and see whether `inflate_blocks_reset` 0x439db0 then matches;
   compare `adler32` 0x42b790's `& 0xffff` with other 1.0.x releases.

7. Why do some behaviours keep 0 in a callee-saved register (`xor ebx, ebx`
   at the top, then `push ebx`, `cmp ..., ebx`, `mov [..], ebx` for every
   0) when our source gets `push 0` / `test`? Seen in obj_water 0x404c60
   (ebx), obj_405310 0x405310 (ebp), and the large 0x401f50; our
   output leaves that register unused, so it is not register pressure.
   (0x404250 left this list on 2026-11-22: our build now makes its `xor ebx, ebx` too;
   obj_401f50's note now blames a fourth callee-saved register, `push ebp`.)
   New data point (2026-11-18): in obj_403580 the game keeps the constant 3 in ebx
   too, for a `push 3` and a compare, so the rule may be "a constant used repeatedly
   across calls", not zero as such (LIKELY the same mechanism; test with a repeated 3).
   The experiments cited below lived in `.work/src/zr2`, `zr4`, `.work/q7/` (scratch,
   not committed; their variants files are gone).
   Ruled out (same or worse): `/O1`, `/Ox /Os`, `/Ogisyb1 /Gs`, `/G5`,
   `/GB`, `/Oy-`, `/Oa`, `/Ow`, `/Ob0`, `/Ob2`, `/Op`, the pre-SP3 compiler,
   a local `zero` variable (constant-propagated away), locals initialised
   to 0, resetting fields before the `if` that overwrites them.
   Known (experiment, 2026-11-18, `.work/src/zr2`, `zr4`): VC5 /O2 does
   make a zero register once a function has enough uses of 0; a synthetic
   function with ~11 gets `xor ebx, ebx`, and our obj_water gets it after
   two more `o->f = 0;` stores. The game's water uses ebx as zero at
   exactly the places our source has a 0 (listed by disassembly), so the
   original had more uses of 0 that left no code of their own.
   More (2026-11-18, `.work/q7/`, harness now
   `tools/vc5/variants.py FUNC ADDR VARIANTS.py`): no single kind of zero use triggers it, even 5 of one
   kind; it takes zeros both before and after a call (a constant can only
   survive a call in a callee-saved register). Nesting in ifs does not
   change it. Our water is one use short: any one extra visible
   `o->f = 0` flips it (then 28 rows remain: the extra store, the bubble
   call's argument order, one register). Zeros the optimiser removes do
   not count: dead stores (`x = 0; x = ...`), `= 0` locals, `+ 0`,
   `!= 0` spelled out, merged else/then stores, a ternary. Still open:
   which construct adds a counted use and no code. Next: compare with a
   matched function whose zero count is near the threshold.
   Control group (2026-12-08): matched obj_4061c0 and obj_406530 both carry
   a hoisted `xor ebx, ebx`; matched obj_401e10 carries none.
   **RESOLVED for obj_water (2026-12-25):** obj_water was NOT missing a
   mysterious zero-cost construct — our port was missing the `else` block at
   0x404f22..0x404f42 (`if (players[0].in_water == n) players[0].in_water = 0;
   if (players[0].near_water == n) players[0].near_water = 0;`), which added
   the two real zero stores that crossed VC5's threshold for `xor ebx, ebx`.
   With that `else` block and `tx`/`ty` reused for `water_bubble`'s x/y,
   obj_water is now a 100% MATCH (60 -> 0 rows). obj_404250 and obj_401f50
   are also 100% MATCH. Only obj_405310 (ebp vs ebx) remains.

8. **Where are obj_4029f0's 2-row form and obj_405db0's 5-row form?** Commit c37b596
   (2026-11-20, the obj_401f50 port) moved three near misses without anyone noticing:
   obj_4029f0 2 -> 6, obj_405db0 5 -> 105, obj_406890 22 -> 28 (`git show c37b596 --
   src/nearmiss.txt`; obj_406890 was back at 22 on 2026-11-22). The 2- and 5-row sources
   are in `git show 6b6a515:src/battery.c`. Settle: find which declaration or position
   change in c37b596 moved them, then declsweep and placesweep both at HEAD. CONFIRMED
   that the old forms exist in git.

## Hypotheses

- CONFIRMED (was LIKELY): the C was compiled with Visual C++ 5.0 SP3:
  `inflate` matches byte for byte only with SP3's compiler (question 1).
