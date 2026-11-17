/*
 * Battery Check (1998): the game's C, rebuilt to compile to Battery.exe's bytes.
 *
 * Built with Visual C++ 5.0 + VS97 SP3, /O2 (src/check.sh). Each function
 * names its address in the comment above it and is compared with the game
 * there. A function that does not match yet carries a "differs:" note.
 */

#include <stdarg.h>
#include <stdio.h>

/* ---- functions not written yet (addresses: analysis/battery_names.txt) */

void error_dialog(const char *fmt, ...);        /* 0x41fa50 */

/* ---- globals (addresses in Battery.exe; names: analysis/battery_names.txt) */

extern unsigned int event_map_width;    /* 0x4d82ec */
extern unsigned int event_map_height;   /* 0x4d82f0 */
extern unsigned int **event_map_rows;   /* 0x470f74: one row pointer per y */

/* ---- fatal errors: the message, then advice, in the error dialog */

/* 0x408850: a problem with the installation */
void error_reinstall(const char *fmt, ...)
{
    char buf[512];
    va_list ap;

    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    va_end(ap);
    error_dialog("%s\n\nMake sure Jazz Jackrabbit 2 has been installed correctly and retry. "
                 "If the problem persists, please reinstall Jazz Jackrabbit 2.", buf);
}

/* 0x408890: a problem the player can fix (video mode, sound, memory) */
void error_fixable(const char *fmt, ...)
{
    char buf[512];
    va_list ap;

    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    va_end(ap);
    error_dialog("%s\n\nPlease solve this problem and restart Jazz Jackrabbit 2.", buf);
}

/* 0x4088d0: a bug in the game */
void error_internal(const char *fmt, ...)
{
    char buf[512];
    va_list ap;

    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    va_end(ap);
    error_dialog("%s\n\nThis is an internal error and cannot be solved.", buf);
}

/* ---- event map: one 32-bit word per tile. Low byte the event, bits 8-9
 * the difficulty, parameter fields from bit 12 (the JJ2 layout: LIKELY). */

/* 0x408910: bits 8-9 of the word, as 0x00/0x40/0x80/0xc0 */
unsigned int event_difficulty(unsigned int x, unsigned int y)
{
    if (x < event_map_width && y < event_map_height)
        return (event_map_rows[y][x] >> 2) & 0xc0;
    return 0;
}

/* 0x408950: parameter field at bit 12 + pos, bits wide; bits < 0 reads it
 * signed.
 * differs: 9 rows, registers only - the game keeps m in esi and m >> 1 in
 * edx (ours the other way round) and negates bits in place. Declaration
 * order, types, h = m >> 1 / h >>= 1 / m / 2 and six other spellings tried
 * (.work/src/field2, field3); none closer. */
int event_param(unsigned int x, unsigned int y, int pos, int bits)
{
    unsigned int v;
    unsigned int m;
    unsigned int h;

    pos += 12;
    if (x < event_map_width && y < event_map_height) {
        v = event_map_rows[y][x];
        if (bits < 0) {
            bits = -bits;
            m = 1 << bits;
            h = m >> 1;
            v = (v >> pos) & (m - 1);
            if ((v & h) == h)
                return v - m;
            return v;
        }
        return (v >> pos) & ((1 << bits) - 1);
    }
    return 0;
}

/* 0x4089d0: the event in the low byte */
unsigned int event_get(unsigned int x, unsigned int y)
{
    if (x < event_map_width && y < event_map_height)
        return event_map_rows[y][x] & 0xff;
    return 0;
}

/* 0x408a00: write the whole word */
void event_set(unsigned int x, unsigned int y, unsigned int word)
{
    if (x < event_map_width && y < event_map_height)
        event_map_rows[y][x] = word;
}
