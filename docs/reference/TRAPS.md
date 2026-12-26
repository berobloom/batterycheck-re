# TRAPS: the full reference

Grep this file when a symptom appears (`grep -n -i 'screenshot' harness/TRAPS.md`);
do not read it whole every session. The must-know subset is `GOTCHAS.md`.

Every entry cost a real session in an earlier project: [cold] = Cold Dreams
(16-bit real mode, local models through pi), [redcat] = RedCat's Razende
Rekenrace (32-bit Watcom/DOS/4GW, Claude Code). New generic traps found in a
project go here too (see "Feeding lessons back" in `README.md`).

## Address arithmetic

- Real-mode linear = seg * 16 + off: **one** hex digit, not two
  (0x824 * 16 = 0x8240). A linear address above 0xFFFFF or an offset above
  0xFFFF means the arithmetic is wrong, not that the emulator is odd. Compute
  with `python3 -c`, never in your head. [cold]
- A breakpoint on a wrong but valid address never fires and never errors: it
  looks exactly like "this code never runs". Recompute the address before you
  conclude anything from a breakpoint that did not hit. [cold]
- gdb `eip` is always linear, for every kind of stop: the stub returns
  SegPhys(cs) + eip. Never add CS*16; offset = eip − CS*16. [cold] believed
  "an offset after an interrupt"; that guess is harmless only while the code
  sits above linear 0x10000. [dave] (code at 0x8240) disproved it.
- The load segment depends on the DOS environment block, so on the launch
  method, the `.conf` and `memsize`. Never carry an absolute segment across
  boots; derive it at run time (`PSP = first segment - 0x10`, entry CS from
  the MZ header). A dump "displaced by a small constant" is this. [cold]
- `E8 rel16` is a 3-byte instruction: target = (site + 3 + rel16) & 0xFFFF.
  For a scanned pattern like `b8 id 00 e8 lo hi` the call is at a+3, so the
  target is a + 6 + rel. Using +5 makes every call scan return "0 callers".
  [cold]
- capstone 16-bit masks branch targets to 0xFFFF and gdb's real-mode
  disassembly truncates: correct both (`tools/real/disasm16.py` does). [cold]
- ndisasm on some distros has no `-l count` option (dave-re, Oct 2025:
  "unrecognised option"); capstone's linear range or `dd | ndisasm -b16`
  with byte math works instead. [cold]
- MZ: entry CS:IP is at 0x14/0x16, relative to the load segment. The entry
  segment's offset = file offset − (header paras × 16 + e_cs × 16)
  (`tools/mz.py` prints it). An absurd header means wrong offsets. [cold]
- DOS/4GW (LE): code and data objects move by **different** deltas from the
  image's own addresses, and the deltas change with `memsize` and with what
  ran first. Record image addresses in notes; get the deltas per boot
  (`tools/dosrun.py locate <prog>`) before setting a breakpoint. [redcat]
- A DS-relative table read (`mov bx,[0x93A5+bp*2]`) gives a DS **offset**:
  the bytes sit at file offset (DSoffset − the segment's base in the file),
  not at the DS offset inside the data file. [cold]

## GDB stub / QMP (dos-re-suite harness)

- pi's MCP comes from pi-mcp-adapter (7.0.1 checked), and it does **not**
  read `.pi/mcp.json` ("Pi mcp.json files are not read by the adapter").
  Per project it reads `.mcp.json`, then `.pi/mcp-adapter.json`. One
  `.mcp.json` serves Claude Code and pi. [digger]
- The stub has **no watchpoints**: `Z2` (write) gets an empty reply. To find
  who writes a pixel or variable, probe candidate routines with breakpoints
  and read their arguments, or let Ghidra/REA give the callers. [dave]
- The BIOS tick (0x46C) does not advance across a chain of breakpoint stops
  (60 passes of a 70 Hz loop, 0 ticks). Measure rates with the guest running
  freely: sample a game counter through QMP at a few times its rate. [dave]
- A breakpoint every pass also freezes `time()`: a game that seeds rand()
  from the clock between rounds (attract-mode demo choice) then picks the
  same thing every round. Arm only the event you trace (the instruction
  that starts it), let the rest run free. [dave]
- A breakpoint wait that times out may only mean the program never ran:
  `dosrun.py start` leaves DOSBox-X at the DOS prompt (600 s lost waiting
  for a demo that could not start). Take a screenshot before a long wait.
  [dave]
- An event chosen by rand() (which demo plays) need not be waited for:
  break right after the pick stores its result and overwrite it, then
  trace. One run instead of a dozen boots hoping chance picks it. [dave]
- No watchpoints: to find who writes a variable, break at the candidate
  routines and log the value at each hit (`dosrun.py watch`); the write
  lies between the last hit with the old value and the first with the new.
  [dave]
- **Continuing from a breakpoint re-hits it at once**: the stub does not step
  over the breakpoint at eip. A trace loop of continue/wait then spins on one
  instruction forever, the screen frozen. Remove it, `step_nowait` +
  `wait_for_stop`, re-insert, continue (`dosrun.resume_over`). [dave]
- A breakpoint on a function's entry hits once if the function is `main()`:
  for "once per pass" break on the loop head inside it (the `call` of the
  pass's first routine). If a breakpoint never hits, read the stack for
  return addresses before assuming the address is wrong: the game may be in
  a wait loop elsewhere (a "press a key" pause). [dave]
- **RSP round trips cost ~80 ms** without TCP_NODELAY (Nagle waits for the
  peer's delayed ACK after each tiny packet). dos-re-suite sets it on both
  sides since 4511afa; a hand-rolled client must set it too. Even then a
  breakpoint-per-pass trace is ~0.25 s per pass: trace short stretches, or
  compare against the port in bulk. [dave]
- A killed tracer (timeout, TaskStop) leaves its breakpoint in the stub and
  the guest halted on it: reconnect, `remove_breakpoint`, continue. [dave]

- GDB 2159 and QMP 4444 take **one client each**. A failed tool can leak a
  gdb client and every later call times out: `pkill -x gdb` (never
  `pkill -f gdb`: it matches your own shell), then re-attach. [cold]
- Diagnose "STARTED BUT NOT ANSWERING" before guessing:
  `grep 0A /proc/net/tcp | grep -E ':086F|:115C'` (2159/4444 listening).
  If absent, kill that dosbox-x and any stale gdb and start it by hand. [cold]
- The GDB stub holds the machine at boot until a client sends continue. [redcat]
- `gdb_command` answers **one call behind** (you get the previous result) and
  runs only the first line of multi-line input. Flush with a throwaway call,
  or prefer the dedicated tools. [cold]
- QMP (screenshot, save/load state, restart) needs a **running** target: a
  GDB halt starves it. Memory reads through gdb need a halted one. Working
  loop: interrupt → read → continue → save_state. [cold]
- Keys sent while halted are **queued**, not delivered; screenshots of a
  halted machine are frozen. Two identical screenshots = check you continued.
  [cold]
- No hardware breakpoints or watchpoints in this build (`hbreak`,
  `watch_memory` fail). Use `find /b`, conditional breakpoints
  (`break *0x9114 if $bx==0xa000`) and traces. [cold]
- The stub keeps its own breakpoint list: a trap can fire with
  `info breakpoints` empty. `restart_dosbox(relaunch=false)` clears it. [cold]
- `break_capture keep=true` adds a breakpoint on every call; it cannot arm
  while running; timeouts above ~60 s exceed the MCP request timeout (use
  break + `wait_for_stop` in ≤20 s chunks; re-wait once before declaring a
  trace finished). [cold]
- Counting breakpoints (`commands` / `silent` / `continue` / `end`, then
  `info break` "already hit N times") are the cheapest rate measurement. Any
  memory read that re-attaches gdb drops them and their logging: count first,
  read memory after. [cold]
- Two QMP-touching calls in parallel (two dumps) time out: issue them serially.
  [cold]
- Right after `continue_execution` QMP can answer with a stale response
  (`{'data': 'Ew==', 'size': 1}`) or time out once: retry once or twice, do
  not restart over it. [cold]
- `dump_memory("0","0",655360)` stops at 0x9FFFF: the A000 framebuffer is not
  in it. Segment/offset arguments are hex strings without 0x; `write_linear`
  wants a 0x prefix. Read the returned `Linear =` line. [cold]
- A SIGTERM makes DOSBox-X open a "quit anyway?" dialog that inherits the
  QMP/GDB ports. Set `quit warning=false` and stop it with SIGKILL. [redcat]
- QMP `screendump` looks for `dosbox-x_NNN.png`, but captures are named after
  the running program (`game_000.png`): take the newest file in the capture
  directory. [redcat]
- `screenshot` captures graphics modes only: a DOS text prompt comes back
  black or "NOTHING TO CAPTURE". Use `read_screen_text` (B8000) there. [cold]
- `load_state` clobbers the BIOS mode byte (0x449): screenshots then claim
  text mode while the game is in 13h. `write_linear 0x449 13`. [cold]
- `load_state` works only into a session where the game has already started
  and set its video mode / allocated its memory; into a bare DOS prompt it
  gives a dead black frame. Boot the game first, then load. [cold]
- A loaded state keeps running from mid-action globals; it is a starting
  scene, not fixture data. Never mix a fresh boot's dumps with a loaded
  state's in one comparison: each boot can re-roll random tables. [cold]
- A second emulator needs its own ports: other `gdbserver port` /
  `qmpserver port` in its `.conf`, the same in `DOS_RE_GDB_PORT` /
  `DOS_RE_QMP_PORT`, and stop it by its own pid. Two agents on one harness
  fight over the ports. [redcat, cold]

- dos-re-suite's checkout may have been configured in a container (paths
  under `/build/...` in every Makefile): a host `make` then fails on
  `SDL_video.h`, and `build.sh --reconfigure` needs autotools (aclocal).
  Without them: rewrite `/build/.work/dosbox-x-remotedebug` to the real path
  in the Makefiles, config.status and config.h (`find`, not `grep -r
  --include`), then `make`. A running emulator keeps its old binary. [dave]

## Input

- QMP `send-key` ignores `hold-time`: the release follows 120 passes of
  DOSBox-X's main loop, and every PIC event (Sound Blaster DMA) ends a pass.
  A game with its own INT 9 handler that polls a held-key table never sees
  the key. Send `input-send-event` down, wait, up (`dosrun.py key`). [redcat]
- A key you send to leave one wait can be taken by the next one: the BIOS
  buffer keeps it until something reads it, and many loops only peek
  (`kbhit`). Halt right after the first wait and empty the buffer (word at
  0x41C = word at 0x41A). [dave]
- Hold keys ≥ 0.08–0.3 s: a 0.15 s tap can be shorter than a game frame. [cold]
- A game that polls a key table checks it once per frame or per wait loop: a
  key counts only while it is down at a poll. [redcat]
- QMP pointer moves do not move the game's mouse: DOSBox-X counts mickeys only
  while its window has grabbed the mouse. Working route: `int33=false`, load
  the game's own mouse driver, grab with real X input on the Xvfb display
  (`xdotool key ctrl+F10`), move with `xdotool mousemove_relative`. Save
  states made without the driver do not carry it. [redcat]
- A held key can sometimes be forced by writing the game's key-state byte
  directly: useful for long walks; still tap with real key events. [cold]

## Timing

- `cycles = fixed N` is not real time when the host is busy: the BIOS tick
  came every 76–88 ms instead of 55. Time animations in BIOS ticks (read
  0x46C next to the memory you poll), never by the wall clock. [redcat]
- Delays built on `clock()` / INT 21h AH=2Ch / the BIOS tick end on a tick
  (18.2 Hz, 54.9 ms): delay(5) and delay(40) both last to the next tick,
  delay(1000) is 19 ticks. Port them in whole ticks. [redcat]
- Many games have no frame cap: the speed was whatever the PC gave. Measure
  frames per BIOS tick at a stated `cycles`, and say in the port what rate you
  chose. [redcat]
- eip sampling cannot find a main loop that spends its time in a vsync spin:
  break on the spin call's return address and count there. [cold]
- `in al,0x40/0x41` (the PIT) used as a random source makes a routine's
  result boot-dependent: replay and search the count, never calibrate. [cold]

## Save states and dumps offline

- A dump at a packed program's unpacked entry still holds the previous
  run's variables (BSS is zeroed later, by the C startup): do not read
  start values from it. A trace that stops when a mode flag changes misses
  that last pass, whose writes then look like they come from nowhere in the
  next run. [dave]
- A restore that does not stick: the code put a value back, and the rest of
  the same pass (or frame) changed it again (Dangerous Dave: a demo's end
  restores the map, then the same pass's item pickup takes the item Dave
  stands on). A watch shows the right value after the restore and the wrong
  one at the next hit; look at what runs after the restore before blaming
  the restore. [dave]
- A tool that prints progress to a redirected stdout shows nothing until
  it exits (block buffering): flush after each line in any long-running
  logger, or run Python with `-u`. [dave]
- Linear disassembly of a 16-bit image desyncs on data and misses calls:
  to list a routine's callers, scan for E8 rel16 whose target is the
  routine and decode the bytes just before it (B8 imm16 50 = the pushed
  argument). [dave]
- Wall-clock rates measured through QMP lag while the guest draws heavily
  (emulated time falls behind): measure timer-driven things during light
  load, or compare against the guest's own tick count. [dave]
- A port's string printer that treats \n and \r as controls cannot draw
  glyphs 9-13 that the original puts on screen one character at a time
  (cursors, frames): port the single-character routine too. [dave]
- To test a game-over path, poke the score and the game-over flag in RAM
  instead of playing there; restore any file the original then writes
  (high scores) from a copy, or later screen checks drift. [dave]
- Driving a menu in the original by keys alone goes wrong quietly (a
  cursor that keeps its column landed on another option, and Enter chose
  it): take a screenshot after each key, and put back any setting changed
  by mistake before the next experiment. [dave]
- The emulator has hardware the port lacks (DOSBox's mouse, Sound Blaster):
  screens that show what was detected differ there by design; mask those
  cells in a pixel check and say so in the check's name. [dave]

- A DOSBox-X `.state` is a ZIP; its member **`Memory`** (exact name;
  `Memory_Size` also matches a substring test) is a 136-byte header plus
  linear RAM from 0. Every state is a full RAM dump readable without the
  emulator (`tools/real/statedump.py`). It carries CS too. [cold]
- The VGA framebuffer is **not** in a state (A000 reads 0xFF). Compare the
  game's back buffer, or dump A000 live. [cold]
- Cross-time dumps lie: a back-buffer-vs-screen comparison needs both dumps
  taken while halted at the same instant. Dumps minutes apart with the same
  md5 mean the guest was not advancing. Screenshot the scene first. [cold]
- A dumped data file never equals the on-disk one where the game writes into
  it after loading: compare the regions it does not write, by file offset.
  [cold]
- Stale code dumps produce garbage call graphs: re-dump (or read the state's
  own copy) and diff the bytes you care about before trusting an old blob.
  [cold]
- An offline caller scan of zero is expected for code reached through
  function-pointer tables, and games self-patch segment immediates. [cold]

## Static analysis tools

- **Python difflib's autojunk misaligns long instruction listings** [wacky]. When scoring a
  near miss by aligning two disassemblies with `difflib.SequenceMatcher`, the default
  `autojunk=True` treats any line making up over 1% of a 200+ line list (`call @`, `mov eax,@`)
  as junk, and whole blocks then fail to line up: wacky-re's fn_17928 counted 171 differing
  rows with it and 35 without, race_run 697 vs 213, and a harmless edit read 80 -> 192.
  `autojunk=False` is not always better (a 52-instruction function went 29 -> 48). Both are
  real alignments, so each count is an upper bound: compute both and keep the smaller
  (wacky-re `tools/wc/fndiff.py` `align()`).

- Ghidra (also through REA) loads a DOS MZ in real mode at segment 0x1000,
  so rel SSSS:OOOO is 0x10000 + SSSS*16 + OOOO. Feed it the unpacked image
  as an MZ (`tools/real/unlzexe.py` for LZEXE), not a raw blob: a raw x86
  load is not 16-bit. Function list, callers, xrefs to DS globals
  (DGROUP*16 + 0x10000 + offset) and decompiles then work. [dave]

- Capstone's `disasm()` stops **silently** at the first invalid byte: a start
  address in the middle of an instruction printed nothing at all. The DREA
  disassemblers now set `skipdata` and print `.byte`. [dave]
- A decoder you write from the code can be cleaner than the original. A
  16-bit decoder that renormalises a far pointer may drop or repeat bytes
  (Dave's RLE lost one byte at offset 0xFF00). Compare your output with the
  game's buffer in RAM, byte for byte, and reproduce the original's bug in
  the port when the game draws from the result. [dave]
- A RAM dump taken after start-up holds the game's own changes to its data.
  For a byte-exact reference of an unpacked image (e.g. to test an LZEXE
  unpacker), break at the unpacked entry and dump there. [dave]

- Ghidra has no Watcom register convention: register arguments show as
  `in_EAX` / `extraout_ECX` and calls lose their arguments. Read call sites in
  the disassembly. Watcom: first four args in EAX, EDX, EBX, ECX, the rest on
  the stack; variadic functions take everything on the stack. [redcat]
- When reading a callee's stack arguments, count its own pushes and `sub esp`
  before the first `[esp+N]`: the first stack argument is at
  esp + 4 × pushes + locals + 4. [redcat]
- Ghidra refuses project paths that contain a dot-directory (`.work`): give it
  a TMPDIR without one. REA does not open LE directly: use the ELF wrapper
  from `tools/le/leparse.py`. [redcat]
- REA's big results are written to a file: parse the file, do not call the tool
  again to "see it again". [cold]
- Do not name a local script `dis.py` (capstone imports `inspect`, which
  imports `dis`). A local `mcp/` directory shadows the `mcp` package: run the
  server with its venv python. [cold]
- A probe script with a wrong table offset can make a 15 × 31 sprite look
  50 × 69: verify every offset a probe uses against the file, not the port.
  [cold]
- `zip()` over a range that runs past the end yields nothing and fakes
  "0 differences". Size buffers to the blob and assert you read it all. [cold]
- Every scan loop must advance its index and cap its output (`| head -80`):
  unbounded output gets an unattended run killed. [cold]

- **NASM `.OBJ` for Turbo Pascal `{$L}`**: give the segment no class
  (`segment CODE public align=1`) and upper-case public names. With
  `class=CODE`, TP 5.0 rejects the file with "Error 51: Invalid PUBLIC
  definition". [SAM2]
- **Turbo Pascal puts all `{$L}` code after the unit's Pascal routines and
  init**, whatever the declaration order, so linked asm cannot sit between
  Pascal routines. A matching rebuild needs size-exact Pascal stubs instead
  (SAM2 `MATCHING.md` section 4). [SAM2, TP 5.0]
- **Turbo Pascal smart linking drops unused routines AND data in units**
  (typed constants and variables, public or private), and runtime routines
  nothing calls. A stub or filler build shrinks unless every stub is called
  and every variable is named (`Inline(>Var)` keeps a variable; `Inline`
  cannot name a routine: Error 143). Program-level variables are kept.
  [SAM2, TP 5.0]

## Old compilers: installing and pinning

- **Watcom C/C++ 9.5 floppies (WinWorld "Watcom CPP 9.5b")**: the files are
  packed (`.WPK`, packed `.LIB`), so run the original `INSTALL.EXE` under
  DOSBox. Copy all W9532 disks into one folder (no name clashes) mounted as
  `A:`. Answers piped through stdin drift: a y/n confirmation comes before
  the script, and every "insert disk" prompt eats a line. Instead edit
  `INSTALL.SCR`: every `ask VAR ...` becomes `set VAR y|n`, and the `enter`
  lines (disk changes) go. Then only the first `y` comes from stdin:
  `INSTALL A: C:\WC95\ < ANS.TXT > C:\INST.LOG`. About 10 minutes in
  stock DOSBox. [wacky]
- **The 9.5a/9.5b patches** (`Patch32.zip`): `cd \A`, `call APPLYA C:\WC95A
  -p -b`, then the same with `\B` and `APPLYB` (`-p` no prompts, `-b` no
  .BAK). Keep a copy per patch level: pinning the version needs all of them
  side by side. About 10 minutes per pass. [wacky]
- **DOSBox output redirected to a file is written in 4 KB blocks**, so the
  log looks stalled for minutes. Watch the target folder's file count or
  mtimes instead. After a `call`ed batch, stock DOSBox 0.74 did not run the
  following `-c exit`: the process stays alive and idle. Check that the last
  file the batch writes exists, then close DOSBox. [wacky]
- **Pin a library version by its modules, not its strings**:
  `tools/wc/libmatch.py PROG LIB...` searches every OMF module's code
  (fixup bytes masked) in the LE program. Run it on the same library from
  each patch level; the level with modules nobody else has is the one that
  linked. Wacky Wheels: CLIB3R 72 / 84 / 93 modules for 9.5 / 9.5a / 9.5b.
  The copyright year in the run-time string only narrows it to a range. [wacky]
- **Pin compiler options flag by flag, with probes that each flag changes.**
  Write C for small game functions (`tools/wc/wcc.sh` compiles in about 2 s;
  `tools/wc/objmatch.py PROG FILE.OBJ ADDR...` compares each function at its
  address), then drop one flag at a time: a flag is pinned only when some
  probe stops matching without it. A function with a loop pins `-ol`
  (counter replaced by a byte offset), one with `strlen` pins `-oi` (inline
  `repne scasb`), one with a hoisted constant pins `-ot` vs `-os`. Most
  short functions are equal under every `-o` letter and prove nothing.
  Whole-program checks help too: no game call to clib `strlen`/`memcpy`/`inp`
  means intrinsics were on. Wacky Wheels: `-s -3r -oilrt`. Re-check every
  pinned letter in the FULL build before trusting it: probe files change
  the optimiser's context, and there `-oi`, `-ol`, `-or` turned out to
  break other game functions (com_open) while the probe functions matched
  without them. [wacky]
- **Probe one function per file until it matches**: Watcom gives functions
  with identical code one body (two publics at one offset) and jumps into an
  identical tail of a neighbour, so variants in one file change each other's
  bytes. [wacky]
- **A variant's register choice is file context, not its own spelling** [wacky]:
  the same source line (`err = dx >> 1`) compiled into EDX in a 10-variant probe
  and through EAX (one extra `mov edx,eax`) in the real file, because the OTHER
  branch's spelling decided the homing. A probe ranks spellings to shortlist them;
  only the full build scores them.
- **Score a candidate only after checking which value it reads** [wacky]: a
  variant can match the game's instruction text at the game's addresses while
  computing something else. line_draw 0x21f04 wants `movsx edx,cx` *before* the
  `mov eax,ebx; mov ebx,ecx; mov ecx,eax` dx/dy rotation; writing the rotation
  first and the read after it kept the same `movsx edx,cx` text but read the
  swapped (wrong) value. Trace the def's source register against the game's.
- **Module boundaries in a WLINK-linked program**: a module compiled by
  `wcc386` has a paragraph-aligned `_TEXT` and no padding after its last
  function, so WLINK leaves `ret`/`jmp` followed by 1-15 zero bytes before
  the next compiled module (functions inside a module are padded to 4 with
  `90`, `8b c0`, `8d 40 00` instead). clib modules are byte-aligned and
  leave no gap, and neither does byte-aligned assembler. Initialised `const`
  arrays sit at the start of the module's `_TEXT`, so a block of tables
  inside the code object marks a module start. Wacky Wheels: no gap in
  150 KB of game C, i.e. one module (a unity build). [wacky]
- **What Watcom 9.5 code says about the source** (each confirmed by a
  byte match in Wacky Wheels):
  - a global re-read before every use, with a dead load before `inc`/`dec`
    in memory, is `volatile` (ring-buffer indexes shared with an ISR);
  - a small user function's body appearing inside another function is
    `-oe` inlining, not duplicated source;
  - a `static` local or global kept in a register through a loop and
    stored once at the end needs `-oa`;
  - a block of data at the start of a module's `_TEXT`, copied with
    `rep movsd` into a stack frame, is the initialiser of a local array;
  - 16-bit compares after `xor ah,ah` or `movzbw` point at `short`/`char`
    locals; `movswl` then 32-bit compares at an `int` local;
  - `mov $4,%edx; add %eax,%edx` is `4 + x`; `x + 4` gives `add $4`.
    Operand order survives, so try both;
  - a value in a register before a loop, compared inside it, is a local
    copy in the source (`s = cars[0].score;`), not a compiler hoist;
  - one store fed by two branches is `a[i] = c ? x : y`; an `if`/`else`
    with the store in each branch gives two stores;
  - `add %dx,mem` where the source surely says `++` is the compiler
    reusing a register known to hold 1 after `cmp $1`. Don't chase it;
  - a function B that A reaches by falling through, with B's blocks placed
    before A, is defined before A in the source;
  - `-oe` also inlines functions defined LATER in the file (Watcom 9.5
    sees the whole file): a library call whose arguments load in an odd
    order (pointer before the `FILE *`) is often a small wrapper from
    further down, such as `readdat(p, n)` for `fread(p, n, 1, datfile)`.
    Find the wrapper by its own copy at its address, and call it.
  - the optinfo grammar and letters are visible in the compiler binary's
    usage text (`strings WCC386.EXE`): 9.5b accepts `a,c,d,e,f[+],i,l,m,
    n,o,p,r,s,t,u,x`; `e[=<num>]` = inline user functions, `<num>` caps
    the inlined size. Beware: the game may keep calls to a wrapper your
    build insists on inlining (Wacky Wheels readdat: 24 call sites);
    every 9.5b option/pragma/declaration probe failed to stop it while
    keeping the rest of `e`'s effects, so treat such callers as near
    misses and keep looking for a source-level cause;
  - Watcom 9.5b has NO inline assembly (`asm`/`_asm` are not keywords),
    and `#pragma aux` strings never emit a body for a C-defined
    function (they are interface descriptors, not code). [wacky]
- **Stack slots of spilled parameters depend on identifier names and on
  the order the locals are declared in**, not on statement order or
  parameter types (Wacky Wheels' com_open). A function equal except for
  permuted `[esp+n]` offsets is a near miss to set aside, not a wrong
  decompile. Exception worth one try: a parameter that is only stored
  to a 16-bit global may be `short` in the source, and that type moved
  the slots of Wacky Wheels' print_at where names did nothing. [wacky]
- **The module's `_TEXT` base check finds functions the finder missed**:
  `objmatch.py` derives one base per segment from all matched functions;
  when it splits into two bases, the difference is the size of code
  missing between them (Wacky Wheels: six prologue-less functions in 0xAC
  bytes). It also catches functions written in the wrong order. [wacky]
- **String literals without `-zc` go to CONST, dword-aligned, and the
  padding between them is not always zero** (Wacky Wheels: leftover bytes
  of the previous string). Code matches regardless, but a data-segment
  rebuild must reproduce the padding bytes or mask them. [wacky]
- **A register-allocation mismatch can survive every option and every
  rewrite of the expression** (Wacky Wheels' CRC step: ~30 forms tried).
  Time-box it, record it as a question and move on; the module's other
  functions or the original source shape may settle it later. [wacky]
  Budget for it up front: in one unattended night, slot/register probing
  on four near misses won 2 matches in 4 passes while coverage passes
  each added a function or two. Cap it per function (time or variant
  count), commit the near miss with its `differs:` causes, and gather
  the open slot questions for one dedicated probing session. [wacky]
- **Nothing in the C moves a Watcom home-register tie-break, not even the order of the `extern`
  global declarations** (wacky pcx_load 0x27060, iter 18): the game homes the incoming screen index
  in ESI (`mov esi,edx` 0x2706a) and the byte count in EDI, ours the other way round; 24 spellings
  (both locals' types, separate/last/split declarations, `register`, the index copied into a fresh
  local, pointer temps at the definition and the use, struct-pointer and index temps, a
  two-statement count, the `sub` at the use, `SEEK_SET` written 0, unsigned/long index, and the
  externs reordered) all compiled to the same five rows, and the control variant in the probe scored
  exactly what the whole file does - so one probe compile is enough to call it. Nor does the order of
  the initializers in a comma `for`: `for (i = 0, k = 0; ...)` and `for (k = 0, i = 0; ...)` home i in
  EBX and k in EDX both ways, only the emission order of the two `xor`s moves (wacky fade_in 0x32cf8
  init loop, iter 25). [wacky]
- **A chained assignment computes the value in a scratch register; writing the two statements lets
  the load land in the local's home register** (wacky demo_play 0x2e348, iter 18): `k = g = buf[i]`
  gave `mov al,byte [...]; mov byte [g],al; mov bl,al`, while `k = buf[i]; g = k;` gave
  `mov bl,byte [eax+0x7d9a2]; mov byte [g],bl` - the game's form, and it also changed the store's
  encoding (a byte store from BL is 6 bytes, AL's short `a2 disp32` form 5), which restored the
  game's function length. [wacky]
- **Watcom 9.5b defers stores to globals; declaring the global `volatile` pins the store to its
  statement** (wacky demo_play, iter 18): a byte store written second slid ~80 bytes down to just
  before the function's last store, and every source position between the following stores gave the
  same result. `extern volatile unsigned char g_v; #pragma aux g_v "_g"` pins it without changing the
  fixup target or disturbing other functions that use the plain name. It does not move an adjacent
  register copy (46 spellings left `store,copy,and` where the game has `copy,store,and`). [wacky]
- **A local's type decides whether Watcom 9.5b keeps it in a register**:
  an `int` temporary got a stack slot (frame 4 bytes too big, every
  displacement off by 4) where `short` stayed in EAX and produced the
  game's `cwde`; the reverse happened for a loop counter (`short k` took
  a slot, `int k` stayed in ECX like the game). Try the type of a local
  before restructuring the function. The type also decides the operand
  width, so it is not a free knob: an `int` shared-tail local stayed in a
  stack slot while `short` won EDX but turned every test/store 16-bit and
  swapped two other locals' slots (wacky engines_menu 0x167d8, 25
  spellings). [wacky]
- **A loop-invariant literal argument stays an immediate in the loop body; a local gets it into a
  callee-saved register** [wacky]. `f(i, 0x104, r)` inside a loop emits `mov edx,0x104` per iteration;
  holding the value in an `int` local (`c = 0x104;` before the loop) makes Watcom materialise it once
  (`mov edi,0x104` at function entry, EDI pushed in the prologue) and emit `mov edx,edi` per call -
  wacky fn_16f24 0x16f24, 16 diff rows -> 2. Assigning the local after the loop that precedes it loses
  the hoist again (5 source positions probed).

- **Declaration order moves the local slots but does not pick their
  permutation**: frame size, buffer placement and which parameter spills
  where all follow the declaration order, but 43 probed orders never
  reproduced the game's slot permutation of seven scalars. Ask which
  variable lives in which register or slot, and vary types, before
  trying more orders. [wacky] The spill pattern is not parameter-local
  either: wacky com_open 0x102f4 jumped from `+4/0/+8` to the game's
  `+8/+4/0` when an unrelated `char` temp was added in the middle of the
  body; 17 spellings of the parameters themselves did nothing.
- **Two spilled values share one stack slot only if the C writes them as one
  variable**: 9.5b merges its own temporaries but gives each named local a slot
  of its own. wacky kart_state 0x224ec had frame 8 where the game has 4; routing
  both spills through the existing `t` (`t = curkart->f32`, later
  `t = curkart->f1a * 8`) gave the game's frame and `[esp]` spill. [wacky]
- **A port read-modify-write the game does in 8 bits plus a late `cwde` was a
  `char` temp in a register** (wacky com_open, iter 33): `mcr = inp(p) & 0xe4;
  outp(p, mcr | 0xb);` gives `and al,0xe4` / `or al,0xb` / `cwde` (0x1044f,
  0x10458, 0x1045d); the same value as one nested int expression gave
  `and eax,0xe4` + `movzx eax,al`. `signed char` compiles the same as `char`
  there. 5 rows, and the temp re-flowed the frame (see the slot entry). [wacky]
- **A gap between two arrays in the game's frame is an array declared
  larger than its code uses**: only four dwords were written below a
  buffer at `esp+0x28`; `long sc[4]` put both buffers 0x18 too low,
  `long sc[10]` (still indexed 0..3) landed every array on the game's
  slot. Size a local array from the frame, not from the largest index
  seen. (Unused locals are still dropped, see GOTCHAS.) [wacky]
- **A conditional store to a global: write `if`/`else`, not a ternary**.
  `g = g ? 0 : K;` compiles to a register select (`xor eax,eax` / `mov
  eax,K` / one store); the game's `cmp / jne / mov word [g],K / jmp /
  mov word [g],0` comes from `if (g == 0) g = K; else g = 0;`. Check
  with a byte scan: the game had 55 `mov word [mem],K` sites and zero
  `mov eax,K`, so it never wrote the ternary. [wacky]
- **Watcom does materialise a constant in a register when the store's value is an `int` local
  assigned in that same arm**: `if (y == 0) { row = 0x5c; spr_y = row; } else spr_y = y;` compiles
  to `mov eax,0x5c` inside the arm plus `mov word [spr_y],ax`, where `spr_y = 0x5c;` gives the
  7-byte immediate store and a `short row` folds too. So a game `mov r32,K` + `mov word [g],r16`
  is reachable (wacky msgbox 0x2a45c MATCHed this way); move the assignment above the `if` and
  the load is hoisted before the test, so keep it inside the arm. [wacky]
- **When only a local's home register differs, widening it usually costs more than it buys**:
  a `short` accumulator stuck in EAX/EDX where the game has ECX stayed put through 21 spellings
  (statement order, temps, loop forms, casts, declaration order); declaring it `int` did move the
  home to ECX but made Watcom zero-extend on assignment and at each argument, adding the moves the
  game does not have (wacky net_recv 0x2db00, 4 diff rows -> 5). Some home choices are 9.5b
  tie-breaks that no C spelling reaches. [wacky]
- **Watcom keeps redundant reloads when the value is a second local**: a loop that
  `push reg` / `pop reg` + `mov reg,home` / and `mov reg,home` on the back edge (three loads, none
  at the head) comes from `p = x; while (1) { strcat(p, src); ...; src = " "; p = x; }` with the
  length test still on `x`. Written with one local the copies fold and a single `mov reg,home` is
  hoisted to the loop head. Probing 7 shapes in one compile found it; score the probe with the range
  cut before the shared epilogue. [wacky]
- **`-oe` tail-merges an identical statement that ends both arms of an
  if/else, and the register the constant lands in decides it**: with
  the value in EAX/AL the arms share one store after the join (and AL
  takes the 5-byte `a0`/`a2` forms); with EDX each arm keeps its copy. A
  near miss that is one load plus N stores shorter, AL where the game
  has DL, is this merge, not a wrong expression. Moving one arm's copy
  to the head of that arm un-merges without flipping the branch; the
  register choice (AL here, EDX in the game) was not reachable from C. [wacky]
- **A variant probe file must carry the real file's includes and
  prototypes**: without `<string.h>` Watcom emits real `strcat`/
  `strlen` calls instead of its inlines, and the probe compiled to 332
  bytes against 514 inside the real source, so its rankings were
  meaningless. Confirm the probe's size is within a few bytes of the
  real one before believing a score. Keep probe filenames <= 8 chars. [wacky]
- **`MATCH` with fixup bytes masked can hide a wrong global order**: a
  store sequence that assigns the same values in a different order
  still matches when only the fixup bytes differ. Read the `WRONG
  sym@addr` lines `objmatch.py` prints after MATCH. Watcom's store order
  follows statement order loosely, so permute the statements. [wacky]
- **A candidate start with no caller can still be a function**: Watcom
  keeps dead functions in the module. Decide with the prologue, the own
  `ret` and the alignment padding (`starts.py`'s `after-ret` guesses),
  not with the caller count; a jump target inside a function has none
  of the three. Measure a function's extent from its own `ret`. [wacky]
- **Watcom: an expression computed in EAX and then `mov`ed to its home
  register was assigned through a temp variable** (`t = dx >> 1; err =
  t;`); the direct `err = dx >> 1` computes in the home register. Also:
  `mov esi,-1` does not mean an int local, a short gets the same
  instruction. Wacky kart_line 0x21de0. A lever, not a rule: in the
  sibling line_draw 0x21f04 the direct form is the one through EAX. [wacky]
- **Watcom -oe inlines a small user function the original build called:
  call it through an aux alias**. Declare it again under another C name
  with `#pragma aux name_x "name_"` (the real object symbol) and call
  `name_x()` where the original has a `call`; the inliner never sees
  the alias's body and the relocation names the real symbol. For a
  function called everywhere, `#define name name_x` after its
  definition. Thresholds (`-oe=N`) did not give this. Wacky: four near
  misses became byte-identical (com_getc, kart_anim2), readdat and
  seekdat/telldat/datsize at 24+34 sites. [wacky]
- **Watcom 9.5b (-oneatx) peels and unrolls short constant-count loops**:
  an unrolled-by-3 loop over a byte offset with the first pass peeled
  came from a plain `for (i = 0; i < 7; i++)`. Do not hand-unroll the
  source to match it. Wacky crack_draw 0x22034. [wacky]
- **Watcom duplicates a shared `store; return` tail into each branch**:
  several identical `mov [g],N; pop...; ret` sequences usually come from
  one common tail the branches fall into. Writing the store and return
  in every branch looks the same, but lets the scheduler hoist the store
  above the branch's last store. Wacky shot_hit 0x218a4. [wacky]
- **A mid-function `ret` makes an "after-ret" start that is not a
  function**: Watcom emits an epilogue per `return`, so the bytes after
  one can be the same function. A start heuristic that splits there gives
  a truncated function whose register use (callee-saved pushes it never
  needs) looks like an unexplained near miss. Check the candidate with
  an xref: only a jump from above, no call, means keep going. Wacky
  kart_hit 0x216a0 matched once extended past 0x2175e. [wacky]
- **Watcom: `movsx r,word [mem]; cmp r,N` means the source read the
  short field into an int local first**; comparing the field directly
  gives `cmp word ptr [mem],N`, and the freed register moves other
  locals. Wacky ents_flags 0x213f0 matched only with `k = a.kind; if
  (k >= 2)`. [wacky]
- **Diff near misses by aligned instructions, not bytes**: one 1-byte
  drift makes a byte diff mark the rest of a 1900-byte function. An
  instruction-aligned diff found 5 real shape differences in 119 marked
  lines. Also report instruction counts per side: an aligner that only
  pairs `min(len)` rows counts the shorter side's cut-off epilogue as
  differences. [wacky]
- **`mov r,N*stride` + `add r,sym` means the array starts at `sym`**: a
  strength-reduced loop pointer starts at `i0*stride` plus the array base,
  so the immediate in the `add` is the true base and `N` is the first
  index. Wacky's track rows used `add ebp,0x7bc00` with `mov ebp,0x3c`,
  one row *before* the named `mnames` 0x7bc3c: the source was
  `&rows[i][0]` for i = 1..5 over a 2-D array at 0x7bc00. Writing
  `&mnames[(i-1)*0x3c]` folds to one `mov ebp,mnames` (38 diffs), and only
  the 2-D spelling at the real base matched. [wacky]
- **Callee uses a `short` argument, callers pass it unextended: no
  prototype**: with a `short` in the prototype Watcom sign-extends at every
  call site. If the game's callers just load the register, declare the
  function `void f();` and keep `short` in the definition: the callers then
  pass the value as it is, and the callee still does its 16-bit compares. [wacky]
- **Many copies of one function in one probe module share a tail**:
  Watcom merges identical epilogues across functions, so every copy after
  the first jumps into the first copy's tail and comes out shorter, with a
  wrong score. Score only the range before the common tail, or give each
  copy a different last statement. [wacky]
- **A slot that is incremented and never read is a modified parameter**:
  Watcom keeps the stores to a parameter's stack home even when nothing
  reads them. A frame that is 4 bytes larger with a dead `inc [esp+N]`
  means the source counted with the parameter itself (`first++`), not
  a copy. [wacky]

- **Watcom: a byte-loop strcpy from a constant address is still a literal**
  (wacky-re): Watcom 9.5b inlines `strcpy(buf, "LIT")` with movsd/movsw/movsb
  (the length is known). A `mov al,[esi]` copy loop with `esi = <const addr>`
  looks like a char array, but declaring one moves the string out of CONST and
  shifts every later literal (check the CONST layout, not only the function
  bytes). `strcpy(buf, &"LIT"[0])` hides the length: same loop, literal stays
  in CONST.

- **Watcom `-oe` sinks a zero inline-argument constant, not a non-zero one**
  [wacky]: an inlined call `f(song, 0)` materialises its second argument in
  EDX, but 9.5b moves `xor edx,edx` down to the last point that still
  dominates the use (just before the first branch of the inlined body), while
  `f(song, 1)`'s `mov edx,1` stays where the call was written. Same C, same
  size, one moved instruction at every such site. A local for the argument
  (`int lp = 0`), `register`, `short`, an extra unused parameter, hand-spelling
  the inline, swapping two stores in the callee and `#pragma aux f parm [eax]
  [edx]` all compile byte-identical to each other, so do not burn a session on
  it: log it as LAYOUT-ish and move on unless a new trigger turns up.
  Checked once so far (wacky-re `track_setup`): a moved pair of 6-byte absolute loads, and there the
  same dead ends plus `-3` instead of `-3r` (no `r`): the whole object file was byte-identical, so the
  CPU-reorder letter does not move these either.
  Scoring spellings: compare the candidates with each other at equal byte size. A comparison range
  that ends at the next symbol excludes the game's alignment filler (`mov eax,eax`), so a variant
  that carries one reads as one instruction worse while its instructions are identical.
  Cut **both** sides at the comparison END: cutting only the reference side (the easy mistake) makes
  every candidate's whole tail count as a difference and buries the ranking. And the same
  moved/dead-copy shape occurs at a function entry, not only inside an inlined call: the game can
  open with a dead `mov esi,ebx` copy of an incoming register right before overwriting it
  (`imul esi,ebx,3`); Watcom folds that copy in every spelling tried (12 of them), so log it as
  LAYOUT-ish too.
- **A `for` tail with two increments is rescheduled; source order is ignored** [wacky]. Watcom 9.5b
  emits a loop tail that steps the pointer and the counter in *its* own order, whatever the header
  says: `p++, i++`, `i++, p++`, `++p, ++i`, a body-end `p++`, `while`, `do` and a cast step
  (`p = (T *)((char *)p + 12)`) all compile byte-identical to each other. When the game has
  `add reg,STRIDE; inc ctr` and ours has the pair swapped, invert the test into a guard clause and
  put the step at the end of the body:
  `for (i = 0; i < n; i++) { if (p->f == -1) { p++; continue; } ...body...; p++; }`
  Then the step sits at the branch target (the game's `je` lands on the `add`) and only the counter
  increment stays in the tail. Matched wacky-re `anim_tick` 0x261fc that way after nine header
  spellings failed.
- **One local used in two switch arms gets ONE home register; two locals get two** [wacky]. Watcom
  allocates per variable, so a local written in one arm and read in another forces both arms to the
  same register, and the arm with fewer free registers decides which. wacky-re `com_isr` 0x106c8
  keeps the receive byte in EDX (`mov edx,eax`, store from DL) and the transmit byte in EDX too
  (`movzx dx, byte [eax+buf]`, then `movsx eax,dx` before the port goes back into EDX), so the dead
  counter load takes AX; our two separate locals put the transmit byte in EAX (`movzx ax` + `cwde`)
  and swapped AX/DX at three instructions - every type of the local (short/unsigned/int/char) left
  it there. One `short b;` written by the receive arm (`b = inp(port); buf[head++] = b;`) and read by
  the transmit arm matched, and its 16550 variant `com_isr_fifo` 0x10810 (a separate `short out`
  plus the implicit receive temp -> one `short b`) MATCHed the same way minutes later. Before
  logging an EAX/EDX pair as an unpinnable tie-break, look for a value both arms touch and give it
  one name.
- **Watcom has no explicit register variables, and a lone byte local always lands in EAX** [wacky].
  `register unsigned char c @ edx;` is E1009 ("Expecting ';' but found '@'") in 9.5b - a local's
  register cannot be pinned from the declaration, only won from the allocator. When a function has
  exactly one local and no other pseudo, 9.5b homes it in EAX and emits no prologue (`xor al,al`),
  while an original that reserved EAX for scratch keeps it in EDX and saves it (`push edx` ... `pop
  edx`): every register row of the diff plus the two pushes. wacky-re `netkeys_out` 0x2d9e4 (and its
  siblings `netkeys_pack` 0x2da28, `netkeys_in` 0x2d94c, c in DL with AL as the mask temp): 21
  spellings - local type (char/signed char/short/int), `register`, an unused second local (int and
  char, both declaration orders), an unused parameter, a non-void return type with no `return`
  (W107), `return c`, an `unsigned char ca[1]`, `|=` vs `+=`, `c = c + N`, store order - score the
  same 10, and Watcom 9.5, 9.5a and 9.5b compile the control shape to byte-identical code. No scope
  helps: at file scope `register unsigned char grc @ edx;` is E1059 ("Invalid storage class for
  non-local variable") and dropping the keyword is E1009 + E1011, so WCC386 has no explicit register
  variables anywhere. A DL home also explains the whole **size** gap, check the encodings before
  hunting a missing statement: AL owns the short forms, so `add dl,imm8` is 3 bytes where ours is 2
  (`netkeys_pack` 0x2da45/0x2da52/0x2da5f/0x2da6c/0x2da79/0x2da85, six of its 13 rows) and
  `mov [disp32],dl` is 6 where AL's A2 is 5 (0x2da2b, 0x2da88) - the game's 104 bytes = our 94 +
  push/pop + 6 + 2. Single-pseudo case of the EAX tie-break: mark it `differs:` and stop after one
  probe compile.
- **A shift the original does on the whole register means the shifted value stayed in its own
  local** [wacky]. Watcom keeps only what the store needs: `*p++ = v << 2` shifts the byte only
  (`shl bl,2`) and re-homes the two locals involved, so a counter/temp register swap appears next
  to it and reads like an unpinnable tie-break. `v = *p; v <<= 2; *p++ = v;` keeps the value live in
  the local's home, emits the 32-bit shift (`movzx dx, byte [eax]` then `shl edx,2`) and gives the
  original's registers. wacky-re `pal_shift` 0x114a8 went 6 diff rows -> 0 that way (14 spellings
  probed in one compile; only the operator-assignment forms scored 0).
- **The same split wins the register a global is sign-extended into** [wacky]. Watcom refuses to
  `movsx` into the register it then decrements: `f(t + (g - 1) * K)` becomes `movsx eax,[g]` +
  `lea ecx,[eax-1]` where the original has `movsx ecx,[g]` + `dec ecx` (2 bytes and a whole branch
  displacement apart). Writing the arithmetic as statements on a local - `int m;` first in the
  declaration list, then `m = g - 1; m *= K; f(t + m);` - homes m in ECX and keeps it live through
  the strength-reduced multiply chain the original emits, and the function matches. Types and casts
  on the inline form, the reversed operand order, and `t + g*K - K` (which does get ECX but
  re-shapes the chain) all keep EAX. wacky-re `track_load` 0x279e8, 7 diff rows -> 0 (12 spellings
  in one probe compile; only the `m *= K` forms scored).
- **A 0/1 assignment written as `if (cond) { x = 1; } else { x = 0; }` codes as the original's
  `sete` + `movzx` in x's own home; `x = (cond)` does not** [wacky]. Watcom materialises the
  comparison in a scratch register and moves it to the merge-point home (`sete al` + `movzx ebx,al` +
  `mov eax,ebx`) where the original has `sete al` + `movzx eax,al`: one extra instruction and 2 extra
  bytes, which drifts every branch displacement that crosses it (~16 diff rows). The braced if/else
  (one assignment per line) gets the original's two instructions. Spellings that do not help:
  `!= 0`, `!x`, `cond ? 0 : 1`, `* 1`, `1 - (cond != 0)`, casts, `x = x + 0`, and a temp of either
  integer type holding the compared word. wacky-re `ctl_label` 0x19c68, 19 diff rows -> 0 (a
  12-variant probe; control scored 5).
- **Cold-tail duplication depends on source line layout, not only on the syntax** [wacky]. In a
  two-function probe module the textually identical body came out 338 bytes with the shared
  `done:`/epilogue emitted twice (fallen into from each `default`) when the `if` bodies were written
  on the following line, and 328 bytes with the original's single epilogue when they were written on
  the `if` line. In the full 19k-line module the braced form is the one that gives 328. A probe byte
  size is therefore a property of the probe file, not of the function under test: rank shapes in a
  probe, decide in the real module. (wacky-re `com_isr`.)

- **A word-typed second name for one global reproduces the game's 16-bit truncation** [wacky].
  The game loads a dword global as a *word* and clears AH before storing it (`mov ax,[0x7ed8c];
  xor ah,ah; mov [0x88cae],ax`, wacky-re `net_key` 0x2dd42-0x2dd4e). The same C written on the
  `extern int` name (`x = d & 0xff;`) compiles 32-bit (`mov eax,[d]; and eax,0xff`) and re-shuffles
  the rest of the function (11 more blocks). Doing it through an alias - `extern short w;` plus
  `#pragma aux w "_d"` - gives the game's pair of instructions; retyping the shared extern itself
  changes every other reader, so retype at one site only (same mechanism as the int-alias entry in
  this section; `#pragma aux` renames data, not only functions). The mirror case at a call: an
  `unsigned char` parameter truncates for free and your own mask does not - `net_key(v7eca0 & 0xff,
  0, 0)` gave `mov al,[v7eca0]` + `movzx eax,al` where the game has one `movzx eax, byte [v7eca0]`
  (wacky-re `main_menu` 0x20c3c, 13 rows back); drop the mask when the prototype already says
  `unsigned char`.
- **Write the load of the *next* statement before an assignment whose halves the game splits**
  [wacky]. `-oe` hoists a global load above the operator of the statement written before it and
  sinks that statement's store: `movsx eax,[g1]`, `mov [g2],0x78`, `sar eax,1`, `mov dx,[g3]`,
  `mov [g4],ax` (wacky-re fn_16ca0 0x16cf9-0x16d18) comes from `g2 = 0x78; t = g3; g4 = g1 >> 1;`,
  while `g2 = 0x78; g4 = g1 >> 1; t = g3;` gave load, shift, store, store, load and put `t` in the
  wrong register (10 diff rows -> MATCH). A listing in which a load sits between the two halves of
  an expression says the source wrote that load earlier, not that the compiler rescheduled a
  straight-line sequence. [wacky]
- **An assignment written before a call is scheduled early; sink it below the call** [wacky].
  wacky-re `net_key` 0x2dd8a keeps `'Z'` (`mov esi,0x5a`) in the last slot before `call`, because the
  register it lands in is an argument register there (`mov ecx,esi`); writing `send = 'Z';` above the
  call put it 0x1e bytes earlier. Writing it after the call - legal when the callee does not read
  that variable - moved it to the game's slot and the function went 6 diff rows -> 0 (MATCH). Not the
  same as the inline-argument-constant entry: this is a plain user variable, and the sink is written
  in the source rather than done by `-oe`.
- **A tail `lea eax,[eax]` vs `nop` diff row is usually the row above it** [wacky]. With an absolute
  operand, `mov`/`cmp` in EAX is the 5-byte `A1`/`3D` form and in any other register the 6-byte
  ModRM form (`8B 0D` / `81 F9`); the 1-byte gap shifts the whole tail and the function's padding absorbs it, so ONE
  register choice shows up as two differing rows (wacky-re `com_wait_byte` 0x2df70: esc/t0/temp
  homes plus a `nop`). Do not spend variants on the padding row.
- **A diff row whose two sides differ only in the sign of `[reg +/- @]` is a masking artifact**
  [wacky]. Disassemblers of an unlinked `.OBJ` see the 0x90 filler written over a fixup, so a
  disp32 absolute operand decodes as a *negative* displacement while the linked image decodes it as
  positive: `ours movzx ax,[eax - @] | game movzx ax,[eax + @]` appears in byte-identical functions
  too (wacky-re `com_getc_wait` 0x2da90 is a `check.sh` MATCH and its diff tool still counts that
  row). Subtract such rows before deciding a near miss is worth variants, and never let a
  `variants.py`/diff count of a fixup-heavy function become the target number - the byte compare is.
- **A variant can score FEWER rows by matching less** [wacky]: dropping a
  prologue register and sinking an immediate load shortens the byte window,
  so the diff tool stops pairing rows up and the count falls while the shape
  moves away from the game (wacky-re `shots_clear` 0x2d4fc: 13 rows for the
  swapped EDX/EBX homes, 11-12 for a spelling that lost the game's
  `push ebx` + `mov ebx,0x7f2b0`). Read which rows disappeared before keeping
  a variant.
- **You cannot aim a Watcom load at a branch's shadow, and 9.5b interleaves independent load-use
  chains** [wacky]. In wacky-re `in_sector` 0x24a08 the game emits `test esi,esi` 0x24a31 and then the
  four table loads, each index load adjacent to its indexed load. Writing those assignments below the
  `if (dx) q = dy / dx; else q = dy;` sinks them past the whole division and its merge (15 -> 27
  diff rows), and below a `?:` further still (36): a statement written after a branch never lands
  between the branch's `test` and its `jcc`, so a game load sitting in a branch shadow is a scheduler
  choice, not a source position. With the loads above the test 9.5b still rotates the two dependency
  chains into each other where the game keeps the pairs adjacent, and it may compute into a scratch
  and copy to the home (`sub eax,esi; mov esi,eax`) or straight into the home - same instruction count,
  same length. Also: Watcom does not CSE a global array read across separate condition expressions
  (inline the reads and the function grows 148 -> 216 bytes), so "the original had no local there"
  is testable and testably wrong.

- **State which side of a diff listing is which before writing findings from it** [wacky].
  `tools/wc/fndiff.py` prints OURS (the .OBJ) on the LEFT and the game on the RIGHT; its docstring
  said neither, and `differs:` notes written from its output swapped the two sides twice - the second
  time even though the project's own GOTCHAS already recorded the order, because a generated nightly
  prompt stated the reverse. Print the order in the tool, and re-check a claimed register or stack
  slot against a full disassembly of one side before it goes into prose.

- **Independent bit tests emit in statement order: copy the game's load order** [wacky]. In wacky-re
  `net_input` 0x2f4a8 the four `v88cef & mask` reads written 4, 8, 0x10, 0x20 loaded AH, DL, BL, DH;
  written in the order the game loads them (0x20, 0x10, 8, 4 at 0x2f60b-0x2f61d) they keep the same
  four homes and the loads land in the game's order: 15 diff rows -> 9, baseline unchanged. Grouping
  is not a lever: the game puts its four loads above its four masks, and `b = g; b &= mask;` (36 rows),
  four raw-read temps separate or comma (27) and comma-form masking (9, unchanged) all regroup worse.
- **An absolute store from EAX is the short `A3` form too, and its 1-byte gap reads as a branch
  displacement far from the cause** [wacky]. Same rule as the `A1`/`8B 0D` loads above, store side:
  `mov dword [abs], eax` is `A3 disp32` (5 bytes), `mov dword [abs], edx` is `89 15 disp32` (6). One
  wrong register home thus makes our function shorter than the game's, and a byte compare's FIRST
  differing byte is then a branch displacement in the loop head, not the store (wacky-re `shots_move`
  0x2602c: first diff at +24 is the loop's `je rel32`; the cause is the store at 0x2613b, ours from
  EAX in 5 bytes, the game's from EDX in 6 - 460 bytes against 462). When the two listings have EQUAL
  instruction counts but the compare starts on a displacement, sum instruction sizes per side: they
  diverge at the offending store (byte 271 there). Equal counts + a displacement-only first diff is a
  home/encoding difference, never a missing instruction.
- **A tail-tested loop with its end computed from the loop variable** [wacky]: wacky-re `track_load`
  0x279e8's record loop matched in full (18 diff rows -> 7) when written `p = arr; end = p + N; do {
  ... } while (p != end);`. The game's `lea edi,[esi+0x360]` (0x27d80) computes the end from the
  VARIABLE; writing `p != arr + N` folds it to an immediate compare, and a `while` (or a `for`) leaves a
  second pre-test the game does not have. With the shape right, 9.5b also hoists a loop-invariant call
  argument into a register (`mov ebp,1` above the loop, `mov ebx,ebp` twice inside). Counter-trap in the
  same function: adding one local re-colours an unrelated temp far away (a `movsx ecx,[g]; dec ecx`
  became `movsx eax,[g]; lea ecx,[eax-1]`, 1 byte longer, which moved the byte-compare's first diff onto
  an earlier branch displacement) - score the whole function, not the block you edited.
- **Sort register-home near misses into two kinds before spending variants** [wacky]. A function that
  differs only by an EDX/EAX (or EBX/EDX) swap is one of two things. (a) An emission-ORDER flip: put
  the two listings side by side and see which load the compiler emits first - wacky-re `fn_19db8`
  0x19db8 and the game both home the FIRST load in EDX and the second in EAX, the game loads its local
  first (0x19dbb) and 9.5b emits the switch's controlling expression first, so the swap is the
  scheduler's: only moving a whole statement moves it, and a switch controlling expression is not a
  statement (17 spellings of the initializer and of the switch expression changed nothing). (b) A
  colouring permutation: identical order, swapped homes (wacky-re `shots_move` 0x2602c, `net_recv`
  0x2db00) - a few register/alias spellings may flip it, and if they do not, stop.

- **[wacky] Derive an asm routine's prototype from its own prologue, not from what its callers load.**
  wacky-re had `f375cd` as `parm [eax] [edx] value [dx]` because callers loaded EAX and DX before
  the call and stored DX after it, and logged the resulting `movzx edx` as an unreachable "16-bit
  argument". The routine is `pushal ... popal; ret` with no arguments: EAX was the value of a global
  store just before the call, DX a `short` local saved across it. `void f(void)` (Watcom's default:
  callee keeps every register) fixed nine functions at once. A wrong aux pragma breaks every caller
  in the same way, so a "dead end" that repeats at each call site of one routine points at the pragma.
- **[wacky] A rebuild check script must delete the old object before compiling.** wacky-re's
  `src/check.sh` kept `.work/src/WW.OBJ`, so a source with a compile error was scored as the previous
  build and printed the old MATCH count. `rm -f` the object first, or check the compiler's `Error!`.

- **[wacky] A global the original caches in a register (`mov [G],r; call; mov r,[G]`, load at entry,
  store at exit) means the source computed IN the global, not in a local copy.** wacky-re logged it
  as an unreachable Watcom promotion for months; writing `spr_x = p->x - 0x400; if (spr_x < 0) ...`
  instead of `x = ...; spr_x = x;` matched minimap 0x2a4ac (44 rows) and fn_16eac (11 rows) at once.
  Scan the original for that call sandwich before calling a register home a coin flip. The store
  is not always next to the call: allow a dozen instructions between them (wacky-re's shot_fire
  0x2d5ad was missed by an adjacent-only scan and then matched from 57 rows).
- **[wacky] Check every conditional jump to the epilogue against the C before probing codegen.** A
  `je` straight to the epilogue is an early `return`; wacky-re's duck_screen ran a PRESS FIRE /
  fade / wait tail for both callers where the game returns early for one. The near-miss diff hid it
  because fixups print as `@`: the jump target differed, the instruction text did not. A diff that
  masks addresses cannot see a wrong branch target; compare targets separately.
- **[wacky] Ghidra's `(a - 1) * size` index in a loop can be a stale register name.** wacky-re's
  fn_16d68 read `players[a - 1]` inside the loop because Ghidra kept EDX's earlier meaning; the game
  reassigns it (`mov edx,eax` 0x16e0b) to `players[a]`. Rewriting raw absolute addresses as named
  fields exposed it.
- **[wacky] An unsigned `cmp eax,1; jbe` + `cmp eax,2; je` + `jmp` is a `switch` with `case 0: case
  1:`, and a block the original jumps BACK into is a duplicated source block the compiler
  cross-jumped.** Ghidra prints both as an `if (v <= 1) ... else if (v == 2)` chain, which Watcom
  compiles signed and in a different block order. wacky-re's fn_1c0f4 went 67 -> 14 rows with
  `if (net == 0) { A } else switch (v) { case 0: case 1: A; break; case 2: B; break; }`. Look for the
  unsigned jump on a value the C compares signed.
- **[wacky] An instruction diff with masked addresses cannot see what the code points at.** wacky-re
  ran a reference check on 81 near misses (each function's set of globals, calls and string
  literals, plus the blocks its jumps land on, both sides) and found four behaviour bugs hidden in
  rows that looked like scheduling noise: a struct field off by one member, two strings swapped by
  an inverted test, a store into the neighbouring table, and a block left unreachable after a
  `goto`, which Watcom 9.5b drops without a warning (with it a whole joystick path and a call).
  Compare referenced addresses as sets: counts differ for harmless reasons (cached globals, shared
  address computations, folded array indexes, jump-table placement). The tool is wacky-re's
  `tools/wc/nmrefs.py`.

## Running the port headless

- Run SDL ports under `Xvfb` with `SDL_AUDIODRIVER=dummy`. Make the Xvfb
  screen larger than the window (a 1280 × 960 window on a 1024 × 768 screen is
  placed partly off-screen and clicks miss). [redcat]
- xdotool keys and clicks often do not reach an SDL window without a window
  manager, and `xdotool search --pid` fails when the program runs under
  `timeout`. For tests, add a CLI flag or env hook that puts the port in the
  state you need, and remove ad-hoc hooks before committing. [cold, redcat]
- `import -window root` while the program is still open; after it exits the
  root window is black. A one-shot view that waits for input never exits:
  background it, or give it an exit timer. [cold]
- A build error does not stop a `make | grep` pipeline, and the previous
  binary stays: grep the build output for `error:` before trusting a PASS.
  [cold]
- **Showing a window on the human's desktop: the agent's shell has no
  `DISPLAY`** (and no `WAYLAND_DISPLAY`), even with a desktop session
  running. Do not guess `:0`. List `/tmp/.X11-unix/` (X0, X1, ...), find the
  X server process (`ps -u $(id -u) -o pid,comm | grep -i xwayland`), and
  read the display from its command line (`tr '\0' ' ' < /proc/PID/cmdline`
  shows `Xwayland :1 ...`). On COSMIC (Wayland) it was `:1` through Xwayland;
  `DISPLAY=:1 dosbox ...` then opens on the user's screen. Tests still go
  to a private Xvfb. [SAM2, SAM3]
- **Emulated retrace polled by real time can be missed forever.** A game's
  `wait for 3DAh bit 3` loop that sleeps or presents a frame each iteration
  can alias with a 1.4 ms window in a 14.3 ms frame and never see it
  (SetViewStart hung in some runs only). Make retrace virtual: a read at or
  after the frame boundary starts the retrace, which then lasts a fixed time
  from that read. [SAM3]
- **Scripted key taps must be held.** A game that polls the last scan code
  (its own int 9 stores port 60h) sees only the release code when the press
  and release arrive in the same poll. Hold taps for about 100 ms. [SAM3]

## Process and git

- **`dosrun.py stop` left its Xvfb running** [wacky]. `start()` launches `Xvfb :57` with
  `start_new_session=True` and `stop()` only `pkill`s DOSBox-X by its .conf, so the display
  outlives every session; the next overnight preflight then refuses to start ("harness
  processes of this project are already running: Xvfb :57"). Fixed in wacky-re's
  `tools/dosrun.py`: `start()` writes the Xvfb PID to `.work/dos/xvfb.pid`, `stop()` ends that
  PID if `/proc/PID/cmdline` is still `Xvfb :57`. Port the same fix to the template's dosrun.py.

- A check with few samples can pass with the bug back: Dave's frame check
  saw one animated tile (1 in 5 chance), so a wrong rand seed passed. Check
  the whole state (all 75 animation entries against RAM), not one visible
  consequence. [dave]

- The data file on the disk need not be what the screen shows: Dave ships
  EGADAVE.DAV but draws a VGA set packed inside the EXE in mode 13h. Read the
  mode byte 0x449 before comparing a decoded file with a screenshot. [dave]

- A guide's worked example can be wrong, and agents copy it. When a doc and
  the tool's code disagree, the code wins; fix the doc. The eip rule "an
  offset after an interrupt" survived in three guides while server.py's
  `_resolve_pc` said "always linear". [dave]
- Game memory is game code: RAM dumps, unpacked images and save states stay
  out of git (`.gitignore` covers `captures/*.bin`, `*.state`, `*.dmp`). [dave]

- Notes are not proof. Earlier notes have been confidently wrong; re-check a
  claim against the code or a capture before building on it, and correct the
  note in the same commit. [cold]
- A check that cannot fail proves nothing: put the bug back and see it fail
  (mutation test). Draw onto a blank buffer, not over a copy of the expected
  frame. [cold]
- Two unattended runs in one worktree destroy each other's work. One agent per
  worktree; commit each deliverable with explicit paths as soon as it exists;
  never end with a dirty tree. A lost `git add` survives as a dangling blob
  (`git fsck`). [cold]
- An interrupted run leaves untracked captures: `git status --short` before
  spending harness time. [cold]

- **A memory dump and the words read next to it are not one instant.** A
  64000-byte VRAM read over QMP takes long enough for the guest to advance 1-2
  game steps, so the state words sit 2 px (or 1-2 animation rows) ahead of
  what the screen shows; the readout can also land inside a sprite update
  (background restored, sprite not yet drawn), giving a frame with no sprite at
  all. Replay the state and tolerate the small skew; treat a dump that matches
  nothing as torn rather than as a modelling error, and keep the count of which
  dumps matched. [dave]
- **`git checkout <file>` reverts uncommitted work in it.** During mutation
  experiments on a check/test file, `git checkout` to undo the mutation also
  deleted a check added earlier the same session. Copy the file to /tmp before
  mutating and restore with `cp`, or commit before experimenting. [dave]
- **Decode a table only after checking its base and element size.** A DGROUP
  address read from the wrong linear base (off by the load segment << 4) or a
  word table read as bytes still prints as plausible numbers, and the garbage
  gets written into findings as a pattern (a row-offset table came out as a
   Fibonacci sequence; a tile-class table began 4, 20, 10, 47). Print the same
  range as bytes and as words, and confirm the base against a value whose
  address is already known. [dave]
- **Swapping an emulator config needs the old instance killed properly.** A
  stop/pkill that matches the conf filename leaves the guest started from the
  previous conf holding the control ports; the next start() then reports
  "already running" and the new config is never used, while the run looks
  normal and its screenshots come from the old guest. After a kill, check the
  emulator log actually changed.
- **`pkill -f <pattern>` kills the command that runs it.** Inside a
  `bash -c "..."` wrapper the pattern matches the wrapper's own command line,
  so the shell is SIGKILLed: exit code 137, no output, no new emulator log -
  which reads like the emulator failed to start. Use `pkill -x <name>` (exact
  process name) or a pattern that cannot appear in the caller, e.g.
  `[d]osbox-x`. A whole debug session was lost reading this as a harness
  failure. [dave]
- **A constant in Ghidra's decompiled call is not evidence of the argument.**
  `__cdecl16near` prototypes frequently mis-attribute or drop the real
  argument pair: a call printed as `alloc(0x6000)` turned out to allocate
  71238 bytes (the buffer contents proved it), and the value was an unrelated
  register pair. When a decompiled size, offset or handle matters, check the
  raw bytes at the call site (push sequence) or confirm the effect empirically
  from memory. [dave]

- Replay checks against a captured wait/blink loop can be phase-dependent
  when the guest's animation tick counter persists across screens (set only
  at boot). The captured frames then sample (blink, anim-frame) combinations
  a fresh replay from the screen start never generates. Dump the counter
  alongside the screen, or reconstruct the pass count into the loop, before
  trusting a pixel-replay check. (dave-re: DS:615A, level 10 blink wait.)

## Embedded / cross targets

- devkitARM `gba.specs` (gba_cart.ld) places plain `.bss` and `.data` in the
  32K `iwram` region; a reconstruction with ~100K of static arrays fails to
  link with the misleading "section `.data' is not within region `iwram'".
  Put big zero-initialized buffers in `__attribute__((section(".sbss")))`:
  `.sbss` is NOLOAD in the 256K `ewram` region and the malloc heap starts
  after it. libgba also defines `EWRAM` as the address macro 0x02000000, so
  do not name a helper macro that. (dave-re: GBA port.)
- GBA `REG_DISPSTAT` (0x4000004): bit 0 VBlank flag, 1 HBlank flag, 2
  VCount match flag, 3/4/5 the matching IRQ *enables*. libgba's `LCDC_IRQ`
  enum (gba_video.h) is correct and agrees with GBATEK. `while
  (!(REG_DISPSTAT & 0x8));` waits on an enable bit nothing set and hangs
  after frame 1; `& 2` (HBlank flag) never hangs but paces nothing. Wait on
  bit 0 or on REG_VCOUNT >= 160. Register bit meanings get quoted from the
  header or GBATEK, never written from memory: a local model wrote this
  entry inverted first, and it cost a session. (dave-re: GBA port,
  corrected 2026-11-08.)
- GBA `VBlankIntrWait()` (SWI 5) halts forever unless the VBlank IRQ is
  enabled: `irqInit(); irqSet(IRQ_VBLANK, h); irqEnable(IRQ_VBLANK);`.
  irqSet only stores the handler; irqEnable writes DISPSTAT bit 3, REG_IE and
  REG_IME (objdump of libgba.a). Not a trap: libgba's `SystemCall` asm has no
  outputs, so it is implicitly volatile and `-O2` keeps the SWI (checked).
  (dave-re: GBA port.)
- Driving a Qt emulator headlessly: XTEST keyboard reaches global shortcuts
  but not emulated pad input, XSendEvent is ignored by Qt, and `xdotool
  search` can hang once probe windows churned the display. Do not drive the
  GUI; use a frontend that calls the core's own key API (libmgba
  `core->setKeys`). Poking the input register from a gdb stub is unreliable
  (KEYINPUT is read-only on hardware; the mGBA stub also desynced). Wrap all
  such probes in `timeout` and redirect background GUI apps' stdio or the
  tool call blocks on their pipe. (dave-re: GBA port; its headless runner on
  the distro libmgba is dave-re tools/gba/gba_run.c: script on stdin, keys,
  memory reads, PNG, cycle-weighted PC profile. Build against the distro
  headers with `-include mgba/flags.h`: the USE_* flags change struct
  layouts and common.h does not include them.)
- GBA homebrew lag: devkitARM code runs from cart ROM on a 16-bit bus, and
  the power-on WAITCNT is 4/2 wait states without prefetch. An ARM-mode
  pixel loop there measured ~90 cycles a pixel. Set REG_WAITCNT = 0x4317
  (tonc WS_STANDARD; libgba has no name for it) and put hot loops in IWRAM
  as ARM (libgba IWRAM_CODE + ARM_CODE, plus noinline: GCC otherwise
  inlines the function back into its ROM caller). Profile cycle-weighted;
  instruction-count sampling hides wait states. With -fno-strict-aliasing
  (common in reconstructions) copy struct fields to locals before pixel
  loops, or every store forces a reload from slow RAM. (dave-re: GBA port,
  3 -> 30 fps.)
- Porting a fixed-rate game to slower hardware: do not run one logic pass
  per drawn frame. The dave-re GBA port did, so at 20 fps the game ran at a
  third of the original's 70 passes/s, and users report that as "lag". Run
  logic passes on a hardware timer at the original rate (with the
  original's extra-long passes, such as scroll retraces) and draw as often
  as the remaining time allows. (dave-re: GBA port.)
- PC speaker on GBA: the speaker is a square wave at 1193182 / divisor
  Hz, so PSG square channel 1/2 at 50% duty plays it exactly enough:
  x = 2048 - 131072 / f (GBATEK). Run the game's INT 8 (one sound word per
  PIT channel-0 period) on a timer IRQ, change only the frequency register
  per word (no restart bit), and gate rests with SOUNDCNT_L's enable bits.
  Testing it headlessly: libmgba's blip buffers give the samples, but the
  output filter leaves a decaying tail after a channel switches off, so a
  "loud span" reads 30-50% too long. Count rising edges and time first to
  last edge instead. In-game sounds get cut off by higher-priority ones;
  measure a sequence that waits for each sound to finish (a busy-wait in
  the game). (dave-re: GBA port, tools/gba_check.py.)
- DOSBox-X: the QMP socket (4489) can die or never come up while the GDB
  stub (2189) stays alive. GDB-side tools (breakpoints, registers, linear
  memory reads) keep working; screenshot/save-state/keyboard tools fail with
  "Bad file descriptor" or timeout. If captures are required, restart the
  emulator with the project .conf instead of debugging the socket.
  (digger-re: 2025-06, live INT-handler sampling done GDB-only.)
- DOSBox-X / QMP: arrow keys sent through the QMP key path arrive in the
  guest **E0-prefixed**: one keypress produces four keyboard events
  (E0, code, E0, break). Against a game with its own INT 9 handler every
  byte re-fires the handler, so a breakpoint on the scancode latch store
  sits in a re-fire loop and repeated `continue` looks like an infinite
  loop (it is compounded by the one-call lag). Escape with `delete` or
  `si`; never by repeating `continue`. Also: QMP arrow-key *direction* is
  not trustworthy: "right" produced guest scancode 0x4D (left). Verify
  the scancode via the keyboard latch before concluding.
  (digger-re: 2025-06, INT 9 / scancode-table session.)

- **Watcom lays out switch case bodies in source order** (wacky-re, iter 14): the jump table
  targets give the original case order; a switch written in numeric order when the original was
  not shifts every following block and wrecks the byte comparison (main_menu 0x1f858: case 7
  before case 6, 596 -> 360 differing instructions after reordering). Sort cases by target address.
- **Watcom schedules char * pointer arithmetic, not the same expression on ints** (wacky-re,
  iter 14): a chain `p1 = (p0 = base) + size0; p2 = p1 + size1; ...` over char * globals came out
  with the size loads hoisted into spare registers (+8 instructions), while the original was a
  plain `mov eax,[base]; mov [p0],eax; add eax,[size0]; ...` chain. Declaring int aliases of the
  same globals (`extern int a; #pragma aux a "_sym"`) gave byte-identical code (data_load 0x28180),
  and the operand order of `idx * 8 + base` vs `base + idx * 8` follows the same split. When a
  pointer expression's register use or load order is off, try it on int. The cast placement is a
  lever by itself: `(int *)charbase + i * 2` and `(int *)(charbase + i * 8)` compute the same address,
  but the first keeps the index load below the earlier stores and re-pairs the index registers
  (wacky-re `track_around` 0x283a4, 31 differing instructions -> byte-identical, iter 32).
- **A local's declaration order picks Watcom's registers** (wacky-re, iter 14): `short x1, y1, x2,
  y2` vs `short x1, x2, y1, y2` decided the whole function (view_box 0x28480: 5 of the 24 orders
  match). Generate all permutations when the diff is register assignment only.
- **A compare the original repeats and your build drops = volatile stores in between**
  (wacky-re, iter 14, Watcom 9.5b): after `if (g != 1) { b1 = 0; b2 = 0; }` the original
  re-tests `g == 1` with a fresh `cmp`; the rebuild reused the flags across the plain byte stores.
  Storing through `volatile` aliases of those bytes (`extern volatile char v; #pragma aux v
  "_sym"`) brought the cmp back. Declaring the globals themselves volatile changed another
  function, so do it per function with an alias.
- **An instruction diff that masks displacements can hide stack-slot swaps** (wacky-re, iter 14):
  tools/wc/fncompare.py prints differing displacements as `@`, so `[esp+0x10]` vs `[esp+0x14]`
  looks equal and a function can show 0 diff blocks while the byte check fails. Declare MATCH only
  from the byte comparison (src/check.sh); local declaration order fixes the slots.
- **An EAX/EDX role swap in an address computation can be fixed by routing the offset through a
  local that already lives in EAX** (wacky-re, iter 14, Watcom 9.5b): for `f(path, names[i])` the
  original computes `imul eax,ecx,12; mov edx,esp; add edx,eax`, the rebuild `imul edx,...; mov
  eax,esp`. Seven spellings of the index (`names[0] + i*12`, `*(names+i)`, `&names[i][0]`, ...)
  and a fresh temp did not move it; `n = i * 12; f(path, (char *)names + n);`, where `n` is a
  local the function later fills from a call's EAX result, matched. Before giving up on a "which
  register gets EAX" diff, reuse an existing EAX-homed local for the temp.
- **`lea reg,[eax+eax]` where the original has `add eax,eax` plus a copy wants two locals, and the
  base temp has to be declared before its two consumers** (wacky-re, iter 20, Watcom 9.5b):
  track_pics_load 0x277b8 sets `a = base` and `b = base + 2q`; `a = v7d75c; b = v7d75c + q * 2;`
  loads base into EBX and folds the doubling into `lea ecx,[eax+eax]` (q stays live for the loop's
  `a += q`). `d = q + q; c = base; a = c; b = c + d;` emits the original's five instructions (spill
  q, `add eax,eax`, `mov ebx,ecx`, `add ecx,eax`) - but only when `c` is declared before `a` and
  `b`; the same body with `c` declared last is 7 instruction diffs. The register that receives a
  shared load is the home of the first-declared local defined from it.
- **A `mov [esp],eax` followed at once by `mov edx,[esp]` is Watcom's register-allocation spill, not
  a C construct** (wacky-re, iter 20, Watcom 9.5b): view_at_curpos 0x2f408 - the original loads the
  first operand of a `short + short` sum straight into EDX, the rebuild routes it through the stack
  slot it later reuses for the next sum's first operand. 30 spellings (both operand orders, statement
  order, casts, temp for the sum, temps for the operands, an `int y = <first operand of sum 2>` local)
  never remove it, and adding a local always costs a second frame slot (`sub esp,8`) where the
  original has one. Compare prologues before probing: if the frames already agree, the original has
  no locals and this spill is not reachable from C.
- **A `volatile` local reproduces an original's stack spill of a temporary** [wacky]. Watcom keeps a
  plain `int t` in a register and never grows the frame, so a function whose original prologue has
  `sub esp,4` and a `mov [esp],eax` / `mov ebx,[esp]` pair around a temp cannot be matched by typing
  that temp differently (long, array, declaration order, or deleting the temp: same registers, no
  slot). `volatile int t` forces the slot, the store and the reload: wacky-re `shot_step` 0x25e6c
  went 11 instruction diffs -> 2 that way, the two remaining rows being the order of the slot reload
  and the following base load (writing `p = t;` first gets the order but hands EAX to `p` and EBX to
  the base). Read it as a two-sided rule: no slot in our frame means the original's spill is not
  reachable; a slot the original lacks means our local must lose its address.
- **With a `volatile` slot local, every use is a separate reload: compute in its own statement**
  [wacky]. Watcom folds a use that appears inside a larger expression into a memory operand (`add eax,
  dword [esp]`) and emits the `dec` after it, where the original reloads once into a register and
  decrements that register. wacky-re `drawsprite_clip` 0x11404: `spr_y + last - 1 > 199` -> `add eax,
  [esp]` + `dec eax`; `k = last - 1;` then `spr_y + k > 199` -> `mov ebx,[esp]` 0x11416 + `dec ebx`
  0x11420, and the function lands on the original's exact length (16 diff rows -> 3). Same function,
  two more shapes: assigning a `short` temp to a global feeds the dword store through `movsx ebx,ax`
  and leaves the untruncated value live in EAX for the next expression, while `g = (short)expr;`
  emits `cwde` + an EAX store and then re-reads the global.
- **Watcom forwards a store into a later load of the same address; the original's reload is not
  reachable from C** [wacky]. `p->f0a = d; x = p->f0a;` compiles to a register copy (`mov ecx,edx`
  before the store), no memory reload, even where the original emitted `mov word [ebx+0xa],dx;
  mov cx,[ebx+0xa]`; a `(volatile short *)` cast on the read does not force the reload either
  (wacky-re `kart_catchup` 0x28b20, reload at 0x28bf8). Only breaking the store itself (a byte
  store) forces the reload, and that changes the store's form - SKIP at once.

- **The operand width of a compare tells you the C types, and fixing the type fixes the register
  pairing** [wacky]. Watcom compares two `short` locals in 16 bits (`cmp cx,si`) and only promotes
  when one side is `int`; so a rebuild whose compare is 16-bit while the original's is 32-bit
  (`cmp ebx,ecx`) has the wrong C type, not just the wrong registers. wacky-re `fn_16eac` 0x16eac
  looked like the unpinnable "which pushed register" tie-break (counter ECX vs the original's EBX,
  sign-extended loop bound EBX vs ECX): declaring the counter `int cnt` put both in the original's
  registers at once and took the function from 17 instruction diffs to 11 (22 other spellings -
  declaration order, statement order, comma init, a separate bound local, a pointer to the global,
  chained assignment - changed nothing). Read the width before probing the pairing.
- **An aux-pragma'd asm routine returning in a 16-bit register forces Watcom to extend its call-site
  arguments** [wacky]. 9.5b rejects `#pragma aux f value [edx]` (E1121) and accepts `value [dx]`; with
  that, every `parm [reg]` argument at a call site is built as a full 32-bit value
  (`movzx edx, word [g]`), while the original's build loaded only the needed word
  (`mov dx, word [g]`, wacky-re `demo_mode` 0x1e472 plus 0x1597f/0x1ce57/0x1d73e/0x1e816). No C
  spelling closes it: `(int)` / `(short)` casts, a second `#pragma aux` name for the same routine with
  a `short` or `unsigned short` prototype, or a `short` temp; declaring the parameter register 16-bit
  (`parm [eax] [dx]`) makes the compiler pass it on the stack instead. Count that row as compiler
  noise rather than a missing statement.
- **A stack-slot swap against a pointer the compiler derived from `a[i]` is fixable** (wacky-re,
  iter 30, Watcom 9.5b): in a loop over `names[i]` the strength-reduced name pointer and a named int
  took each other's slots (0x168/0x16c). An explicit `char *nm;` declared before the int, assigned
  where the original first stores it (after the preceding call) and stepped `nm += 12;` at the body
  end matched. Scalar slot order is otherwise not steerable; check for a compiler-made pointer first.
