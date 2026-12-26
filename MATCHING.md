# MATCHING: rebuilding Battery.exe's code byte for byte

The pattern is the one fnv_decomp (github.com/momusdigital/fnv_decomp) used and
sam-re and wacky-re worked through for Turbo Pascal and Watcom C. Here it is
adapted to a 1998 Win32 game built with Visual C++ 5.0:

1. pin one exact binary;
2. recover the exact toolchain;
3. match the libraries first (they are free matches);
4. keep one list of every function: the plan and the progress meter;
5. one check nobody can argue with: a function is byte-identical or it is not;
6. rewrite functions one at a time in C until each compiles to the same bytes;
7. name things with their evidence, and say what is known about every near miss.

This file is the workflow. The traps and levers it points at live in
`GOTCHAS.md` ("VC5 matching levers that worked", "This project's traps"); the
numbers live in `PROGRESS.md` and `STATUS.md`. Do not copy them here.

## 0. The target (CONFIRMED)

`original/game/Battery.exe`, checksum in `original/SHA256SUMS`: a PE32 GUI
program, linked by Microsoft's linker 5.10, image base 0x400000 and **no
relocation table**, so it always loads at the same addresses. Every address in
this project is the image's own virtual address: the same in Ghidra, objdump,
a debugger and the notes. Layout of `.text` (`findings/executables.md`):

| Range | What | Rebuilt from |
|---|---|---|
| 0x401000-0x42AEDF | **the game's own code**, about 430 functions | `src/*.c` (this file's subject) |
| 0x42AEE0-0x440710 | zlib 1.0.4, with the GALAXY Music System 4.00b at 0x42BA40-0x439DAF | zlib from its source; GALAXY: no source |
| 0x440720-0x445C2B | the C runtime, VC5 SP3 `LIBC.LIB` | the library itself |

## 1. The toolchain

- **Compiler: Visual C++ 5.0 with Visual Studio 97 Service Pack 3** (`cl`
  11.00.7022 with SP3's C1/C2). CONFIRMED: zlib's `inflate` is byte-identical
  only with SP3's compiler, and 12 LIBC functions occur only in SP3's
  `LIBC.LIB` (`findings/executables.md`).
- **Options: `/O2`** for the game's code so far (`/Ox` gives the same bytes);
  one source file, the event templates at 0x407170, was built with **`/Od
  /Oi`**. Options were set per file. A file pins its own with a line
  `/* cflags: ... */`, which `src/check.sh` reads.
- **Install:** `harness/vc5-install.sh <CD image> <SP3>` lays the CD out in
  `.work/toolchains/VC5`, SP3 over a copy in `.work/toolchains/VC5SP3`, and
  makes the Wine prefix `.work/wine-vc5`.
- **Driver:** `tools/vc5/cl.sh` runs `cl` headless under Wine (`--link`,
  `--lib`, `--dumpbin` for the other tools). `MSVC5_DIR` selects another
  toolchain (the CD's original, for comparisons).

## 2. Libraries first

`tools/vc5/libmatch.py [-l|-m] LIB...` searches the game for every function
of a static library, relocated fields masked. LIBC (SP3) and zlib 1.0.4
(compiled from its source with the game's options) match as they are; their
names are in `analysis/battery_names.txt` and they need no rewriting. GALAXY
has no source available, so its code is named by role only.

## 3. The list of work

- `analysis/battery_names.txt`: every function and global by address,
  `0xADDR name  # LEVEL: why`. Placeholder names carry the address
  (`fn_40fa70`).
- `tools/vc5/todo.py [MAXSIZE]` lists the game functions without a name,
  smallest first; `todo.py -d 0xADDR` disassembles one with names and strings
  annotated. A start counts when Ghidra found it or a call or stored pointer
  reaches it: a 16-aligned address after padding alone can be mid-function.
- `analysis/battery_subsystems.txt`: the grouping of the game's functions.
- `src/nearmiss.txt`: every function that compiles but differs, ranked by
  instruction rows (`tools/vc5/nearmiss.py` regenerates the numbers and keeps
  the status column, which is written by hand). Status: empty = open,
  `MATCH`, `SKIP: <causes, what was tried>`, `LAYOUT: <why it is not fixable
  in C>`. Take the first open line.
- `PROGRESS.md` and `docs/BATTERYPROGRESS.HTML`: written by
  `tools/progress.py` from a fresh build, never by hand.

## 4. The check: `src/check.sh`

```sh
src/check.sh                          # compile every src/*.c, compare every function
.work/venv/bin/python tools/vc5/objmatch.py --diff .work/src/BATTERY.OBJ NAME 0xADDR
.work/venv/bin/python tools/progress.py   # PROGRESS.md, docs/BATTERYPROGRESS.*
```

Each `src/*.c` is one translation unit, as the game's own files were. The
script copies it to `.work/src`, compiles it with its options, and runs
`tools/vc5/objmatch.py` on every function whose definition follows an address
comment (`/* 0xADDR: ... */`). Relocated fields are masked in the byte
compare; then every masked field is checked against the names file (and each
string literal against the game's string): `REFS WRONG` names a function whose
bytes match but whose addresses do not. The last line is the count, with the
number of wrong references.

**Run the whole check after any change, including a change to declarations.**
VC5's code for a function depends on what came before it in the same file
(section 5, GOTCHAS).

## 5. Matching one function

1. **Write the C** in `src/battery.c`, after the functions already there,
   with the address comment above it. Declare new globals and prototypes
   right before the function that first uses them, not at the top of the file.
2. **Run `src/check.sh`.** MATCH: update the findings, the names and
   `STATUS.md`, run `tools/vc5/nearmiss.py --no-build`, and commit.
3. **Otherwise read the diff before changing anything:**
   `objmatch.py --diff`. OURS is the LEFT column, the game the RIGHT, and the
   last line is the row count. Relocated fields print as `@` on both sides.
4. **Classify the rows** against GOTCHAS, "VC5 matching levers that worked".
   The ones that recur:
   - a value held across a call: a local keeps one callee-saved register for
     the whole function; a temporary of one expression gets a stack slot or a
     register a later variable reuses. Pick the C form from the code;
   - `xor ebx, ebx` at the top with that register used for every 0: VC5 does
     this past a count of zero uses (QUESTIONS.md 7);
   - two calls in `f() + g()` in the other order: a tie-break that moves with
     the number of declarations before the function, with period 8.
     `tools/vc5/declsweep.py FUNC 0xADDR` shows it; one more real declaration
     (the function's own prototype) fixes it. Only new symbols count;
   - registers or operand order that no spelling moves: the function's
     position in the file. `tools/vc5/placesweep.py FUNC 0xADDR` moves it
     after each earlier function; after moving one, run the whole check and
     repair the functions after it with declsweep;
   - store order, signedness (`unsigned` for `jae`), a `switch` case
     tail-merged with its default.
5. **Probe spellings in bulk:** `tools/vc5/variants.py FUNC 0xADDR FILE.py`
   compiles every copy of `battery.c` that FILE.py puts in `V` and prints each
   one's row count. Apply the winner to `src/` and run the whole check.
   For several functions, or alternatives in several places, use
   `tools/vc5/cart.py [--apply] SPEC.py`: it tries every combination, packed
   as renamed copies into a few compiles (1,000 spellings in about ten
   seconds). Its files are cut down, so a score of 0 there can still be a
   near miss in the full file (0x426560): only check.sh counts. `FULL=1`
   keeps the other functions whole; `tools/vc5/fullcart.py` builds the
   unchanged file once per spelling and names the matches each one loses.
   A function that stays a few rows off can match at another place in the
   file (0x426560, 0x42a620, 0x40dec0, 0x40edf0): moving it is cheap to try.
6. **Write down what you learned.** A near miss keeps a `differs:` note in
   its comment in `src/battery.c` with the causes and the spellings tried,
   and its `src/nearmiss.txt` line the count and the status. A
   new lever goes into GOTCHAS, and into `../DREA/harness/TRAPS.md` when it
   is about VC5 rather than this game. Commit after each function.
7. **Read `git diff src/nearmiss.txt` after every change.** check.sh guards only the MATCH
   count: commit c37b596 made three near misses worse (2 -> 6, 5 -> 105, 22 -> 28) and
   nearmiss.py wrote the new numbers without a warning. A count that went up is a
   regression of the change, like a lost MATCH.

Traps of a VARIANTS.py (2026-11-17/18):
- Assert that each `src.replace` target occurs exactly once: a missed anchor silently
  yields the control, a non-unique one edits an earlier function (`int d;` hit another
  function: C2065; a definition anchor hit the prototype; a wrong `../` depth to cl.sh
  compiled nothing; "every variant gives exactly 6"). When all variants score the same,
  read the variants and the build logs first.
- variants.py reuses `.work/variants/<file>/<name>/` and does not check cl's exit status,
  so a variant that fails to compile could be scored from an earlier run's object (LIKELY,
  from the code). Name each run's variants file uniquely.
- A near miss can hide a real C bug: obj_405890 had 16 px where the game has 32 (0x200000),
  and the diff showed it; obj_401f50 left case 5 early, which only the hybrid showed. Read
  the diff for wrong constants before blaming registers.

Levers found on 2026-12-26 (each one moved a function here to a match, or most of the way):
- `LOWORD(x)` and `x & 0xffff` differ: `EndDialog(hwnd, wParam & 0xffff)` and a `switch
  (wParam & 0xffff)` share one register (0x423bf0). The same for `(unsigned char)x` and
  `x & 0xff` in a product: the cast swaps the operands (0x420dc0, 220 rows to 0).
- Late register saves in reverse order after an early return: the rest of the body is an
  inlined function (0x41f810).
- Two equal bodies in an if/else are merged in the output, but raise the register priority
  of the variables in them (0x41dc90).
- `cond ? 1 : 0` assigned, then tested, puts the "0" block after the epilogue; an if/else
  leaves it in line (0x41cfb0).
- Buffers in separate blocks share stack: a big `char cmd[512]` that starts below the others
  but overlaps them is in its own block (0x41cfb0).
- A jump from `__asm` to a C label outside the block turns the optimizer off for the whole
  function, without a pragma (0x40c9d0, tested both ways). **In such /Od code the stack slot of a
  local depends on its name**: 16 hash buckets, in bucket order from ebp down, last declared first inside a
  bucket; an inner scope comes after the outer one; unused locals get a slot too. A single
  letter is in bucket `c & 15`. Choose names by bucket (0x40c9d0).
- Nested or anonymous structs and unions add symbols, plain bitfields do not.
- `tools/vc5/permute.py` is the last step: it rewrites one function at random (statement
  order, declarations, commuted operands, casts) and keeps what lowers the row count; it
  parses C with `cparse.py`, which needs unknown Windows types added to its list.
  Its runs before 2026-12-26 04:35 say nothing: `cart.py` cached object files by path, so every
  batch after the first was scored on the first build and no gain could show. CONFIRMED (same
  9 bodies: 1 scored before the fix, 9 after). `log.txt` with a `start` and an `end` line only,
  over many runs, was the sign. It
  scores several copies in one file; a gain is checked again at the function's own place, because
  a later copy can compile differently (obj_4029f0: 2 rows as the 8th copy, 6 in place).
  `tools/vc5/permmin.py 0xADDR [--apply]` takes out what the score does not need.

Levers found later on 2026-12-26 (the evidence is the match or the drop in rows named):
- **Judge a big near miss by structure first**: `tools/vc5/shape.py` masks registers and stack
  slots. fn_407cc0 had 340 rows but 80 structural ones, and those named the cause.
- **Copy the tail into each branch.** An early `clamp; return;` or `y += vy;` that looks shared may
  be written once per branch: VC5 merges the copies, but each one counts as a use and moves a
  register. fn_401000 lost its `goto` and went from 65 rows to 21, fn_416fa0 from 128 to 108. The
  same with `a += c ? x : y` written as an if/else (fn_416fa0, 46 to 33 structural rows).
- **Stores that do not mix with the loads after them** mean an inlined helper with a pointer
  parameter: `any_key(&input bits)` in player_input_anim (43 rows to 29).
- A value compared at the end from the register it was loaded in at the start is a local
  (`k = p->field_060`, player_input_anim, 29 to 13).
- A loop count that goes down before the call that uses it: `f(i--, ...)` with an empty third part
  in the `for` (fn_4115a0).
- `jg` against `ja` on a counter: the counter is unsigned (fn_407cc0).
- One more jump table entry than ours: two cases with the same text, written twice
  (player_input_anim, cases 0x20 and 0x21).
- An argument that is changed at the top may be a new local (fn_40b800) or an expression repeated
  at each use (fn_41aa50). A compare against the global itself, not a saved copy, frees a register
  (fn_41ad70).
- An inlined helper called with `min(...)` arguments: they are evaluated right to left (fn_411180).
- A caller that uses eax after the call: the function returns a value (fn_4110b0).
- **A sum whose terms come out in another order than written**: VC5 sorts the terms of one `+`/`-`
  tree, also across locals. `x - w * 0x8000 - v` in the game's order came only with a volatile read
  of `v` (fn_401000, a match). That is a stand-in: what stopped the sort in the original is not known.
- A field set to 0 right before a sum may still be in the sum: the 0 is folded away, but the order
  of the store shows it (fn_401000, `field_19c`).
- Statement order can be read from the listing when the stores are to globals (WinMain 0x41cfb0).
- **Try the plainest source before copying the compiler's pointers.** Row and column pointers in the
  listing can be strength reduction: `buf[k * 32 + x + y * stride]` with no pointer locals took
  fn_4150c0 from 29 rows to 5. Not always: fn_4110b0 and fn_414f80 got worse by it.
- The same for values: no local copy of what is read. `buf[i]` three times in one expression matched
  fn_4150c0 where a local `c` and a byte pointer left 5 rows; `surfaces_454910[i]` written out in
  every line matched fn_429c40; `m >>= 1` and `1 << bits` again matched event_param after a month.
  `tools/vc5/aliasclimb.py` flips single references between `o->` and `objects[n].`.
- **Test every spelling in several symbol bands** (0, 64, 128, 192 dummy declarations), not only at 0.
  A form thrown out at 0 can be the right one: fn_407cc0 stood at 25 rows with the right source, and
  its 16 other spellings of two sums all gave the same code; 128 more symbols gave the match. In a
  test file of its own VC5 always subtracts first; only the place in battery.c turned it round.
- Or the pointers are real, but set elsewhere: fn_415230 (236 rows to a match) takes its row pointers
  at the top of the layer loop, before the visibility test, and steps them in the `for`.
- A stack slot that two values share is one variable: in fn_407cc0 the width lies in the slot of the
  right edge, so it is `right -= left;` and not `w = right - left;` (308 rows to 62).
- The reverse: a value that gets a register of its own is a variable of its own. fn_4187f0: separate
  inverse sine and cosine, not `c = (c << 8) / scale`.
- In an inline helper, index a table with the parameter, not with the field it was just stored in.
- **Rank big near misses by structure, not by rows**: `tools/vc5/shape.py` compares with registers and
  slots masked. fn_4187f0 went 127, 133, 91, 82 rows while its structure went 104, 50, 45, 26; by rows
  the first right step looked worse.
- A changed number of locals can lose a match further down the file (fn_40fc80, twice). Move as many
  `extern`s past that function, or before the change, and check that their first use is still after them.

## 6. A near miss is not a proof: the hybrid

A MATCH proves the C does what the game's code does; a near miss does not.
`tools/vc5/hybrid.py` links every function of the last check into a new
section of the original exe and jumps there from each original start, so the
game runs with our code (`tools/winrun.py start --exe .work/hybrid/Battery.exe`).
Before writing, it checks that every relocated field of each matched function
resolves to what the original has there. That catches wrong names-file
entries. Layout (STRONGLY SUPPORTED, 2026-11-18 build output "107 functions redirected ...
15232 bytes in .hybrid at 0x4e4000"): a `.hybrid` section at 0x4e4000, flags 0xE0000060;
symbols resolve from our objects, then the names file, then `fn_XXXXXX` placeholders
parsed from the hex, then the IAT for `__imp__`; functions under 5 bytes are not
redirected (no room for `E9 rel32`); the self-check translates jump tables and function
pointers to our copies back to the original addresses. A behaviour comparison against the original needs input replayed per
game frame: two runs of the original with wall-clock key holds already differ.

**The diff masks addresses, so a near miss can use a wrong global and show nothing.** Run
`tools/vc5/nearrefs.py` after writing or changing one: it lists the addresses and strings the
game's function does not use (fn_4106a0, 2026-12-26: every level "damaged" in the hybrid).
What it lists for a strength-reduced loop (an end address) is not an error.

**A last row that no spelling moves can be two causes at once.** `tools/vc5/symshift.py` shows which
near misses change with the number of symbols before them (2026-12-26: 6 of 39; the pattern has a
period of 8 for some and wide bands of about 250 for others). For those, test spellings under the
best shift (`permute.py 0xADDR+N`): obj_4029f0 had 6 rows for a month, 2 under a shift of 192, and
then 0 with the counter in a local; at shift 0 the same local still left 4. After the match, move the
function to where the count is right. A new local or declaration shifts all that follows: use an
existing local, or move one `extern` down to its first use to balance it. CONFIRMED by the byte
matches of obj_405db0 (one more declaration before it) and obj_4029f0.

## 7. Names, after the match, with their evidence

Names go in `analysis/battery_names.txt` with an evidence level (CONFIRMED,
STRONGLY SUPPORTED, LIKELY, SPECULATIVE; `METHOD.md` section 2) and the reason.
Behaviours keep `obj_XXXXXX` and fields keep `field_XXX` until there is
evidence for a better name. A match proves the code, not the name: the
game's own strings (in Dutch) are the best evidence for one.

## 8. What is left

- The remaining object behaviours (`STATUS.md`, "Next") and the open near
  misses in `src/nearmiss.txt`.
- The rest of the game's code: the player, level loading, the renderer, the
  menus, the sound glue. Mostly unread so far (`PROGRESS.md`, "unsorted").
- The GALAXY music library: no source; port it by behaviour or keep the
  original's code in the hybrid.
- A link of `src/`, zlib and LIBC that reproduces `Battery.exe`'s layout:
  the step that turns per-function matches into a shipped file. Until then
  the hybrid is the playable build.
