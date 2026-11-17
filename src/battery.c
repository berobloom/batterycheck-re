/*
 * Battery Check (1998): the game's C, rebuilt to compile to Battery.exe's bytes.
 *
 * Built with Visual C++ 5.0 + VS97 SP3, /O2 (src/check.sh). Each function
 * names its address in the comment above it and is compared with the game
 * there. A function that does not match yet carries a "differs:" note.
 */

#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

/* ---- functions not written yet (addresses: analysis/battery_names.txt) */

void error_dialog(const char *fmt, ...);        /* 0x41fa50 */
void log_printf(const char *fmt, ...);          /* 0x420d00 */
void object_create(int x, int y, int event, int flags);  /* 0x4096e0 */
void window_update_title(HWND hwnd, void *state);       /* 0x42bbb0 */

/* ---- records (only the fields used so far; offsets in hex) */

typedef struct Player {                 /* 0x1e0 bytes */
    char pad_000[0xc];
    int x;                              /* 0x00c: 16.16 pixels */
    int y;                              /* 0x010 */
    char pad_014[0x3e - 0x14];
    char field_03e;                     /* 0x03e: 5 at reset */
    char pad_03f[0x45 - 0x3f];
    char field_045;                     /* 0x045: 1 at reset */
    char pad_046[0x60 - 0x46];
    int field_060;                      /* 0x060: 7000 at reset */
    char pad_064[0xc0 - 0x64];
    int field_0c0;                      /* 0x0c0: 0 after events_init */
    int field_0c4;                      /* 0x0c4 */
    char pad_0c8[0x118 - 0xc8];
    int field_118;                      /* 0x118: 5 at reset */
    char pad_11c[0x140 - 0x11c];
    int field_140;                      /* 0x140: 15 at reset */
    int field_144;                      /* 0x144 */
    char pad_148[0x1a0 - 0x148];
    int field_1a0;                      /* 0x1a0: 1 at reset */
    char pad_1a4[0x1e0 - 0x1a4];
} Player;

typedef struct Object {                 /* 0x80 bytes */
    int active;                         /* 0x00: 0 = free slot */
    char pad_04[0xc - 0x4];
    int x;                              /* 0x0c: 16.16 pixels */
    int y;                              /* 0x10 */
    char pad_14[0x80 - 0x14];
} Object;

typedef struct Slot {                   /* 0x20 bytes, 512 of them at 0x4c1420 */
    char pad_00[0x14];
    char used;                          /* 0x14 */
    char pad_15[0x20 - 0x15];
} Slot;

typedef struct EventInfo {              /* 0x80 bytes, one per event id */
    int has_object;                     /* 0x00: nonzero: the event spawns an object */
    char pad_04[0x7c];
} EventInfo;

/* ---- globals (addresses in Battery.exe; names: analysis/battery_names.txt) */

extern int event_map_width;             /* 0x4d82ec */
extern int event_map_height;            /* 0x4d82f0 */
extern unsigned int **event_map_rows;   /* 0x470f74: one row pointer per y */
extern Player players[];                /* 0x4c55e0 */
extern EventInfo event_info[];          /* 0x4d83a0 */
extern Object *objects;                 /* 0x4b11dc */
extern int nearest_dist;                /* 0x4b00ec: squared pixels, set by object_nearest_player */
extern int object_first_free;           /* 0x4b00e8: no free object below this index */
extern Slot slots[512];                 /* 0x4c1420 */
extern int slot_next;                   /* 0x452844 */
extern int table_452218[8];             /* 0x452218 */
extern int table_452218_count;          /* 0x4b0108 */
extern HWND main_window;                /* 0x453b6c */
extern char window_state[];             /* 0x4533d0 */
extern int key_queue_read;              /* 0x453be4 */
extern int key_queue_count;             /* 0x453bdc */
extern char key_queue[256];             /* 0x453448 */
extern int key2_queue_read;             /* 0x453be8 */
extern int key2_queue_count;            /* 0x453be0 */
extern short key2_queue[256];           /* 0x4537c0 */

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

/* ---- player 0 and the screen area around it */

/* 0x408360: is (x, y) within 640 x 480 pixels of player 0 (16.16)? */
int near_player(int x, int y)
{
    int px;
    int py;

    px = players[0].x;
    py = players[0].y;
    if (x >= px - 640 * 65536 && x <= px + 640 * 65536 &&
        y >= py - 480 * 65536 && y <= py + 480 * 65536)
        return 1;
    return 0;
}

/* 0x408da0: player 0 if it is closer to the object than sqrt(range) pixels,
 * else -1; the squared distance stays in nearest_dist */
int object_nearest_player(int obj, int range)
{
    int best;
    int dx;
    int dy;
    int d;

    nearest_dist = range;
    best = -1;
    dx = (players[0].x - objects[obj].x) / 65536;
    d = dx * dx;
    if (d < range) {
        dy = (players[0].y - objects[obj].y) / 65536;
        d += dy * dy;
        if (d < range) {
            nearest_dist = d;
            best = 0;
        }
    }
    return best;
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

/* 0x408a30: spawn the object of one event cell, once (bit 11 marks it done).
 * Event 1 spawns only with bit 12 set; events below 32 never spawn here. */
void event_spawn(unsigned int x, unsigned int y)
{
    unsigned int word;
    int event;

    if (x < event_map_width && y < event_map_height) {
        word = event_map_rows[y][x];
        event = word & 0xff;
        if (event == 1) {
            if (word & 0x1000) {
                object_create((x << 21) + 0xf0000, (y << 21) + 0xf0000, event, 0x4000);
                event_set(x, y, word | 0x800);
            }
        } else if (event >= 32 && !(word & 0x800) && event_info[event].has_object) {
            object_create((x << 21) + 0xf0000, (y << 21) + 0xf0000, event, 0x4000);
            event_set(x, y, word | 0x800);
        }
    }
}

/* 0x408ad0: spawn every cell of the event map; logs "InitEvents w h" */
void events_init(int player)
{
    Player *p;
    int x;
    int y;

    log_printf("InitEvents %i %i", event_map_width, event_map_height);
    p = &players[player];
    for (x = 0; x < event_map_width; x++)
        for (y = 0; y < event_map_height; y++)
            event_spawn(x, y);
    p->field_0c0 = 0;
    p->field_0c4 = 0;
}

/* ---- objects */

/* 0x4097c0: free object n */
void object_free(int n)
{
    if (n < object_first_free)
        object_first_free = n;
    objects[n].active = 0;
}

/* ---- players */

/* 0x4094b0: a player at its starting values */
void player_reset(int n)
{
    Player *p;

    p = &players[n];
    memset(p, 0, sizeof(Player));
    p->field_060 = 7000;
    p->field_118 = 5;
    p->field_03e = 5;
    p->field_140 = 15;
    p->field_144 = 0;
    p->field_045 = 1;
    p->field_1a0 = 1;
}

/* ---- a table of 512 slots of 0x20 bytes (meaning open) */

/* 0x416090: all slots free */
void slots_clear(void)
{
    slot_next = 0;
    memset(slots, 0, sizeof(slots));
}

/* 0x4160b0: the next free slot from slot_next on (512: none); slot_next
 * moves past it, or back to 0 */
int slots_advance(void)
{
    int i;
    int n;

    n = slot_next;
    if (n < 512) {
        for (i = n; i < 512; i++)
            if (!slots[i].used)
                break;
    } else
        i = 512;
    if (i >= 512)
        slot_next = 0;
    else
        slot_next = i + 1;
    return i;
}

/* 0x416100: free slot n */
void slot_free(int n)
{
    if (n < slot_next)
        slot_next = n;
    slots[n].used = 0;
}

/* 0x40e3d0 */
void table_452218_clear(void)
{
    table_452218_count = 0;
    memset(table_452218, 0, sizeof(table_452218));
}

/* ---- fixed point */

/* 0x40d290: a * b in 16.16 */
int fixmul(int a, int b)
{
    int r;

    __asm {
        mov eax, a
        imul b
        shrd eax, edx, 16
        mov r, eax
    }
    return r;
}

/* ---- window and input */

/* 0x41c010 */
void window_set_title(const char *text)
{
    SetWindowText(main_window, text);
    window_update_title(main_window, window_state);
}

/* 0x41f9f0: the next byte of the key queue, 0 when empty */
char key_queue_pop(void)
{
    if (key_queue_read < key_queue_count)
        return key_queue[key_queue_read++ & 0xff];
    return 0;
}

/* 0x41fa20: the next word of the second queue, 0 when empty */
short key2_queue_pop(void)
{
    if (key2_queue_read < key2_queue_count)
        return key2_queue[key2_queue_read++ & 0xff];
    return 0;
}

/* ---- memory */

/* 0x41cf40: allocate (block 0) or resize, zero-filled; fatal on failure */
HLOCAL mem_resize(HLOCAL block, unsigned int size)
{
    HLOCAL p;

    if (block == 0)
        p = LocalAlloc(LMEM_ZEROINIT, size);
    else
        p = LocalReAlloc(block, size, LMEM_MOVEABLE | LMEM_ZEROINIT);
    if (p == 0)
        error_dialog("Could not resize memory block %08X to %u Kb (%u bytes)\nError code %d",
                     block, (size + 512) >> 10, size, GetLastError());
    return p;
}
