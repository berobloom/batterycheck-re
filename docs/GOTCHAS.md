# GOTCHAS: read every session

The traps that cost the most time, in one screen. DREA's full list, by topic,
is `docs/reference/TRAPS.md` (mostly DOS; its process traps hold here too): grep it
when something looks impossible.

Rules for this file: one line or two per trap; harness, tool and process traps
only (game traps go in the findings file's `## Traps`); delete an entry when it
stops being true. Mark an entry `[generic]` when it is not about this game, so
it can be copied back into DREA.

## The ones that waste whole sessions

1. **Addresses are VAs, image base 0x400000**, and the game has no
   relocations: Ghidra, objdump, a debugger and the notes all use the same
   number. A file offset is not an address: convert with
   `tools/pe.py --va2off`. Compute with `python3 -c`, never in your head.
2. **A breakpoint that never fires** is far more often a wrong address than
   code that never runs. Recompute before concluding anything.
3. **Ghidra's first pass misses functions** reached only through pointer
   tables (window procedures, callbacks, object handlers): 581 found at
   first. A "never called" function may be in a table; search `.rdata` and
   `.data` for its address before calling it dead.
4. **JJ2 knowledge is outside documentation.** Battery Check is an
   earlier build of the engine; formats and structures may differ. Check
   every borrowed fact against `Battery.exe`.
5. **Notes are not proof, and a check that cannot fail proves nothing.**
   Re-check a claim against the code before building on it; put the bug back
   and watch the check fail.
6. **One agent per worktree and per harness display.** Commit each
   deliverable with explicit paths as soon as it exists; never end with a
   dirty tree.
7. **The same call failed twice with the same message: stop repeating it.**
   Change the approach, or mark the item BLOCKED and work offline.

## VC5 matching levers that worked (src/battery.c)

- Two calls the compiler merged (both paths push the same arguments, then `jmp` to one
  `call`): write the call twice, once per branch (event_spawn 0x408a30).
- Globals loaded into registers up front: copy them into locals first (near_player 0x408360;
  slots_advance 0x4160b0 needs `n = slot_next`).
- A pointer the game forms only for the second field: index the array directly, no pointer
  local (object_nearest_player 0x408da0).
- A literal `mov [g], 0` after `rep stosd` (instead of reusing eax): the assignment comes
  before the memset in the source (slots_clear 0x416090).
- A loop variable in eax: the function returns it.
- `mov al, [g]` / `and eax, 0xff` / `cmp eax, esi` instead of a byte compare: the global is
  `volatile` (music_4252b0 0x4252b0 waits on a byte another thread changes; 13 -> 0 rows).
- A value stored and then re-read through a second pointer (`mov [ecx+edx*4+4], esi`,
  `cmp [eax], 0x20`): an inlined helper given the array element's address, not the caller's
  own pointer local (fn_42aa40 0x42aa40: `helper(&pool[idx], slot)`, 23 -> 0 rows).
- Reusing the parameter (`x >>= 16`) and a new local (`px = x >> 16`) pick different
  callee-saved registers (fn_407990 0x407990, 16 -> 0 rows).
- A `push ebp` frame plus a store/reload of the result in a leaf: an `__asm` block (fixmul 0x40d290).
- Operands of `a->k - b->k` loaded in the other order: VC5's choice depends on what
  came before the function in the same file. compare_byte_0d 0x411090 matches only
  as the first function of a file, with no header that has function bodies
  (`<windows.h>`, `<stdio.h>` and even three empty functions ahead of it flip it;
  `<stdlib.h>`, `<string.h>` and 3000 extern declarations do not). It lives in
  `src/f411090.c`. A function that matches alone but not in battery.c: try it as
  the first function of its own file. That is evidence of a file boundary.
- `push edx; push ecx; call` in a `__fastcall` function: its callees are cdecl
  (fn_40c9a0 0x40c9a0); fastcall callees would become tail jumps.
- `cmp; sete al; inc eax` with the compare hoisted above other code: an if/else of two
  constants, not `(x == 4) + 1` or a ternary (video_set_default_mode 0x40ed70).
- Code that reloads a local from `[ebp-4]` before every store was built with `/Od`
  (event_info_setup 0x407170; `/Od /Oi` keeps memset as `rep stosd`). Give the file
  a `/* cflags: /Od /Oi */` line; src/check.sh uses it for that file only.
- A loop with no test before its first pass (`dec; test; jg` only at the bottom):
  `do ... while (--k > 0)`, not `for` (obj_401e10 0x401e10).
- An inlined helper (the game's `rnd()`): `__inline` function that copies the global
  into a local first; a macro or direct global arithmetic schedules differently.
- A matched function broke when declarations were added *above* it: VC5's
  order for `f() + g()` (which call first) in obj_4061c0 flips with the
  number of declarations before the function (fine with 0, 2-8, 10-12 extra
  `extern`s, wrong with 1 and 9; names do not matter). Declare new globals
  next to the function that first uses them, and run all of `src/check.sh`
  after any declaration change. It repeats with period 8 (obj_4061c0 wrong
  at +1 and +9, obj_406530 at +0 and +8). When a new function has the
  calls in the wrong order, a prototype of the function itself right above
  it (one more declaration) fixes it (obj_406530). Sweep: `tools/vc5/declsweep.py FUNC ADDR` (no
  other near miss moved, 2026-11-18). [generic VC5]
- The inline rnd() needs the new index in its own variable
  (`j = (u8)(i + 4); ... rnd_index = j; table[j] ^= r`): re-reading
  rnd_index matched four functions but put the index in esi instead of ecx
  in 0x405890.
- A `switch`'s case bodies come out in source order while the jump table's
  slots are in value order; with sparse values VC5 adds a byte table mapping
  value to slot. Read that table to get the original case order (obj_401f50
  0x401f50: 1386 -> 324 rows once its cases were written 0, 0x24, 0x13, 5, 6,
  0x1d, 0x20, 0x1c, 0x14, 3). [generic VC5]
- A `switch` whose default sits right after the compare chain while ours
  lands at the end: a case ending in the same store as the default was
  tail-merged with it; the order of that case's last two stores decides
  (obj_4056e0: `state = 0x1c; y = ...`, not the reverse).
- A value kept across a call (`event_difficulty(..) + event_param(..)`): a
  temporary of one expression lives only for that expression, so it gets a
  stack slot (`push ecx`, 0x4061c0) or a callee-saved register that a later
  variable reuses (ebx = the sum, then pointer b: 0x405100). A local `d`
  keeps its register for the whole function and pushes other variables to
  other registers. A register that holds the value and nothing else later
  points to a local (0x405310, 0x406d40).
- The other way round: an expression used twice that the game computes
  once, into a scratch register, right after reusing a load it already had
  (`mov ecx, [5c]; ... sub ecx, edi`), was written twice in the source.
  A local for it (`k = o->field_5c - t`) took a register of its own and
  moved two other variables: 36 rows; written twice, VC5's CSE gave the
  game's code exactly (0x405aa0). When registers of unrelated variables
  differ, try removing a small local before reordering declarations.
- MSVC puts a switch's jump table (and its byte index table) in `.text`
  right after the function. `objmatch.py --diff` used to disassemble them
  as code, which inflated the row count (obj_403580: 30 of 51 rows); it now
  stops at the first table and compares the tables as words.
- `(a + K) << 7` was distributed by VC5 into `(a << 7) + (K << 7)`; the
  game kept the sum: write `(a + K) * 128` (0x406890).
- A value stored to a field in several branches and then used once
  (`frame = ...` in each branch, `o->frame = frame` after) gives other
  registers than storing `o->frame` in each branch: 69 rows to 6
  (0x4029f0). A call whose argument is a ternary that the game evaluates
  with a branch (`test; je; push A; jmp; push B`) was two calls VC5
  tail-merged, not a ternary (`neg; sbb; and; add`).
- The operand order of a commutative sum (`lea r, [a + b - c]`) did not
  follow any spelling, grouping, cast or the declaration count (0x4029f0,
  6 rows). But it can follow the function's **position in the file**:
  obj_405db0 placed after each of the last 20 functions gave 105, 9 or 5
  rows, and after obj_404fd0 its field_6c sum came out as the game's. Only
  *new* symbols count as declarations (re-declaring six functions it calls
  changed nothing; a block-scope prototype inside the function keeps the
  file-scope count of the functions after it). Moving a function moves the
  count of every function after it: run the whole check, then fix the
  ones that broke with `tools/vc5/declsweep.py` (obj_405aa0 needed one more
  declaration, so fn_402940's prototype moved up above it).
  `tools/vc5/placesweep.py FUNC 0xADDR` tries the last 20 positions;
  obj_4029f0 went from 6 rows at the end of the file to 2 after
  obj_403e40. The declaration count also matters beyond its period of 8:
  obj_406f10 gives 103 rows with 0 or 8n extra declarations, 62 with 8-10.
- `xor ebx, ebx` (or ebp) at the top and that register used for every 0: VC5 does this
  past a count of zero uses. If ours stays below it, the original had more zeros
  (open-questions.md 7, open); every other difference in such a function is downstream.
- The schedule follows the source order of independent stores: four stores
  at the end of a case matched only with `o->anim = ...` first (1 of 24
  orders, obj_404250). Search it: `tools/vc5/ordersweep.py FUNC 0xADDR
  [--apply]` tries the dependency-keeping orders of every run of one-line
  stores, greedily (obj_404250 219 -> 201 rows). [generic VC5]
- Two copies of a switch's common tail in the game (count the tail's calls on
  both sides first): the copy after case A, reached by A and one more case,
  is a `goto` label on a copy written at the end of case A; the rest
  `break` to the end (obj_404250 284 -> 225, obj_401f50 324 -> 284). And a
  case ending `if (done) { ...; return; } break;` instead of
  `if (!done) break; ...` puts the block before the tail as the game does.
- Adding a `goto` label to one function moved two later functions'
  declaration-count tie-breaks in opposite directions: obj_406530 needed one
  declaration fewer (its own prototype removed), obj_4029f0, further down,
  one more (its own prototype added). It is not "a label counts as one".
  After any change, run the whole check and `declsweep.py` each function
  that moved. [generic VC5]
- `cmp; setge al; dec eax; and al, 0xfe; inc eax` for a +-1 direction is
  `if (a < b) d = -1; else d = 1;`; with the `>=` branch written first, or as
  any ternary, VC5 gives `setl; dec; and eax, 2; dec` (obj_404250, obj_401f50).
- Signed compares against a global with unsigned parameters elsewhere: the global is `int`,
  the parameters are `unsigned` (event map accessors and events_init).
- **`(unsigned)`, not `(unsigned char)`, for the game's `jae`:** the game loads the dword,
  masks and compares unsigned; an `unsigned char` cast makes VC5 load a byte.
  `(unsigned)(game_ticks & 0x1f) < 0xf` matched obj_406530 0x406530. CONFIRMED (2026-11-18)
- **A local kept across a call can take the zero register's ebx** (and push it to ebp): in
  obj_4061c0 a local `d` holding the difficulty did; writing the value inline gave the
  game's `xor ebx, ebx`, 54 -> 4 rows. Before concluding "one zero short" (open-questions.md 7),
  check whether one of our locals holds the game's zero register. CONFIRMED (2026-11-18)
- **A variable left unset on some path gets the parameter `n` loaded into it** by VC5 /O2,
  which moves register homes (obj_406f10: tx/ty unset for other events). STRONGLY
  SUPPORTED (one function, 2026-11-18)
- **Negative results:** a `switch` over sparse states was worse than the game's if/else chain
  (obj_406f10); separate locals per case did not move registers (obj_403580). LIKELY
- **A register-only near miss VC5 will not move by spelling** (obj_405890, 6 rows):
  `imul`'s destination register ignores the source's operand order, product-first
  grouping and holding the multiplicand in a local; with placesweep also out (externs)
  it is terminal. When two spellings give the identical row count, suspect the
  scheduler, not the expression (2026-12-08)

## This project's traps

- **`pkill -f '<pattern>'` kills your own shell** when the pattern is also in
  the command line of the shell that runs it (`pkill -f 'Xvfb :93'` ended the
  tool call with exit 144). Stop what you started by PID
  (`tools/winrun.py stop` does). [battery] [generic]
- **The game window's title changes** from `Battery Check` in the menu to
  `Battery Check - <level name>` in a level; search for both
  (`tools/winrun.py` does). [battery]
- **VC5's `link.exe` fails silently under Wine** (cl: `D2027 cannot execute link.exe`) without
  `MSPDB50.DLL` and `MSDIS100.DLL` from `SHAREDIDE\BIN` and `MSVCP50.DLL` from `VC\REDIST`
  next to it; `tools/vc5-install.sh` copies all three. `WINEDEBUG=warn+module` names the missing
  DLL. [battery] [generic]
- **A byte match of a short function is not a name.** With relocated fields masked, 10-24 byte
  CRT functions (`srand`, `__scalb`, an exec wrapper) also "matched" game functions at 0x40fc60,
  0x41c1c0, 0x42e050, far below the CRT (which starts near 0x440720). Under ~32 bytes, require
  the right region or the right call/global targets before naming. [battery] [generic]
- **VC5 register choice depends on declarations in headers.** zlib's `pqdownheap` compiles with
  `esi`/`ebp` swapped under 1.0.4's headers and matches under 1.0.2's `zlib.h` + `deflate.h`
  (`z_stream *` vs `z_streamp`, same meaning). A near miss with only swapped registers may need
  the declarations, not the function, changed. [battery] [generic]
- **Ghidra refuses project paths with a dot-directory**: do not set TMPDIR
  under `.work/`. [generic] (DREA)
- **`todo.py`'s size column is the distance to the next start, and switch case targets
  count as starts,** so large switch behaviours list as tiny (obj_403580 showed ~80 bytes,
  is ~2.2 KB; 0x401f50 and 0x404250 too). The 2026-11-22 fix changed only `-d`; `size_of()`
  (`tools/vc5/todo.py:43`, `st[i+1] - va`) is unchanged: check the end with `-d`. [battery]
- **A struct-layout mistake shows up as REFS WRONG and lost matches, not a compile error:**
  replacing the 8-byte `pad_14c` by one int shifted every later Player field (two matches
  broke, three REFS WRONG); `anim_sets` holds 4-byte entries, so 0x4a775c is
  `anim_sets[7]`, not `[0xe]`. After touching `Player`/`Object`, run the whole check and
  read the REFS count. [battery]
- **Parallel compiles in one Wine prefix: a worry, not an observed failure.** 2026-11-18
  serialised them for fear of collisions; 2026-11-22's `ordersweep.py -j N` reported none.
  SPECULATIVE: settle by running ordersweep with `-j 1` and `-j N` on one function. [battery]

## Working with agents

Lessons from the chat history (2026-11-17..22) and the memory notes.

- **No `rm -rf` on a variable, and none in a loop, even under `.work/`:** the user stopped
  one and chose a version without deletes. Write each run to a fresh folder
  (`.work/<tool>/run<N>/`); if a delete is really needed, use a literal path and say so
  first. CONFIRMED (2026-11-17)
- **Writes into `../DREA` need the user's explicit OK; an ambiguous reply is not one.** On
  2026-11-18 a "sure go" sent in reply to a status report was taken as approval. Ask a
  yes/no question that names DREA; never push DREA unasked. CONFIRMED
- **Other sessions commit and push to DREA too:** before each DREA commit run
  `git -C ../DREA status --short`, commit only your own lines of its `harness/TRAPS.md`, and
  leave files you did not write alone. CONFIRMED (2026-11-18, 2026-11-22)
- **Mirror the sibling projects' whole layout from day one** (docs/progress/PROGRESS.md,
  `docs/<GAME>PROGRESS.*`, `tools/progress.py`, docs/MATCHING.md, `src/nearmiss.txt`, a README
  with cover, GIF and badge): the user asked for it after the fact. CONFIRMED (2026-11-18)
- **Give progress against the whole program:** "100 of 107 match" was ~6% of the game's
  code by bytes. LIKELY (2026-11-18)
- **A hybrid "runs fine" counts only after the same steps on the original and a screenshot
  that was opened and looked at** (the 2026-11-19/20 claim was wrong: obj_401f50 crashed
  Binnen). CONFIRMED (2026-11-22)
