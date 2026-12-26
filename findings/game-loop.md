# Startup, main loop, frame timing

Status: OPEN (WinMain and its helpers read; `MainProg` 0x401c80 and the frame loop not written up)

## Summary

`WinMain` 0x41cfb0 lets one copy run, starts the clock, reads the command
line, opens the log, checks the Windows version and the colour depth, makes
the window, and calls `fn_401c80` ("MainProg" in the log), then the shutdown
`fn_41fde0`. The C is in `src/battery.c` (8 rows from a match).

## Findings

- CONFIRMED (code 0x41cfb0): one copy only, by a file mapping named
  `Lock_<app name>` that already exists; exit code 1. The byte 0x4521f4 skips
  the test.
- CONFIRMED (code 0x41cfb0): options, each removed from the command line when
  found (`fn_4239a0`): `-log=NAME`, `-safe`, `-windowed`, `-fullscreen`,
  `-log`, `-nolog`, `-safelog` (flush after each line), `-spy`, `-nospy`,
  `-nosound`, `-nodsound`, `-nonetwork`, `-noddrawwin`, `-noddraw`,
  `-noddrawmemcheck`, `-noreg`, `-nojoy`, `-noerrtrap`, `-nocpucheck`; `/?`
  shows dialog 0x87 and exits.
- CONFIRMED (same code): `-safe` is driver 4, no sound, no spy, no
  DirectSound, no network, no joystick, no DirectDraw, no processor check and
  no exception filter.
- CONFIRMED (code 0x41cfb0): the clock is QueryPerformanceCounter when its
  frequency is from 1,000 up to 2^32 - 1 Hz, else timeGetTime. Two divisors:
  0x452e74 = Hz / 1000 (milliseconds, base 0x4539d0) and 0x453a1c = Hz / 70
  (the 70 Hz game ticks, base 0x453440; timeGetTime / 14 without the counter).
- CONFIRMED (its texts): Win32s and fewer than 8 bits per pixel are refused
  (exit codes 3 and 2).
- CONFIRMED (code 0x4233d0): the processor is named in the log from
  `cpuid`; from family 5 up with an FPU the block copy pointer 0x44b860
  becomes 0x439068 (fild/fistp). Bit 23 of the features sets the MMX flag
  0x453b58.
- CONFIRMED (code 0x420610): the settings come from
  `HKCU\Software\<company>\<app>\<version>`, subkey `System`, as 4-byte
  REG_BINARY values: `Last VideoMode`, `Free Scale`, `Music Active`,
  `Music Volume` (80), `Sound FX Active`, `Sound FX Volume` (128), `Sound
  Mixing Rate` (22050), `Sound Mixing Options` (0x8001: bits 0-2 options, bit
  31 DirectSound), `Spy`, `Window Position` (0x2c bytes), `Window Snap
  Presets` and `Window Snap Data`. A flag that is not 0 or 1, or a rate that is
  no multiple of 11025, brings up dialog 0x92 and the sound defaults.
- CONFIRMED (code 0x4218b0, 0x41d8e0): the exception filter shows dialog 0x93
  with the registers, the exception's name and its address.
- CONFIRMED (code 0x41c1d0): a failed allocation shows the free memory, every
  250 ms, and the button 0x412 tries `LocalAlloc` again.
