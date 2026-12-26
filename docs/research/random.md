# Random numbers

Status: OPEN (seeding, and every place that uses it)

## Summary

The game's random numbers come from a lagged XOR generator over a 256-byte
ring, inlined at each use (no call): `rnd_index` 0x4db270 and `rnd_table`
0x4db4e0.

## Findings

- CONFIRMED (code 0x401e10, matched with the inline `rnd()` in
  `src/battery.c`): one draw takes the dword at byte offset
  `(i - 0x2c) & 0xff`, sets `i = (i + 4) & 0xff`, XORs the drawn value into
  the dword at the new `i`, and returns the drawn value. Dwords are read at
  byte offsets, so the ring is 256 bytes plus 3 of overlap.
- STRONGLY SUPPORTED (code 0x4161b0, same instruction pattern, not yet
  matched): the slot code uses the same generator.
- SPECULATIVE: something fills `rnd_table` at startup. Test: find writes to
  0x4db4e0 other than the XOR, or dump it under the harness after start.

## Traps

- The inline form matters for matching: copy `rnd_index` to a local first
  (docs/GOTCHAS.md).
