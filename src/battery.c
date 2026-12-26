/*
 * Battery Check (1998): the game's C, rebuilt to compile to Battery.exe's bytes.
 *
 * Built with Visual C++ 5.0 + VS97 SP3, /O2 (src/check.sh). Each function
 * names its address in the comment above it and is compared with the game
 * there. A function that does not match yet carries a "differs:" note.
 */

#include <windows.h>
#include <mmsystem.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

/* ---- records (only the fields used so far; offsets in hex) */

typedef struct Player {                 /* 0x1e0 bytes */
    char pad_000[4];
    int start_x;                        /* 0x004: set to x by a checkpoint (obj_406d40) */
    int start_y;                        /* 0x008 */
    int x;                              /* 0x00c: 16.16 pixels */
    int y;                              /* 0x010 */
    int xspeed;                         /* 0x014 */
    int yspeed;                         /* 0x018 */
    int field_01c;                      /* 0x01c */
    int field_020;                      /* 0x020 */
    char pad_024[0x28 - 0x24];
    int frame;                          /* 0x028 */
    char pad_02c[0x34 - 0x2c];
    unsigned short anim;                /* 0x034: index into anims */
    char pad_036[0x3c - 0x36];
    char field_03c;                     /* 0x03c: obj_4029f0 raises it towards counter / 100 */
    char pad_03d;
    char field_03e;                     /* 0x03e: 5 at reset */
    char pad_03f[0x41 - 0x3f];
    unsigned char field_041;            /* 0x041: 0x3a and 0x3b tested by obj_405310 */
    char pad_042[0x45 - 0x42];
    char field_045;                     /* 0x045: 1 at reset */
    char pad_046;
    unsigned char field_047;            /* 0x047: field_041 before the last change */
    int field_048;                      /* 0x048: at least 60 after hitting the side of a platform */
    char pad_04c[4];
    int field_050;                      /* 0x050: the platform whose side the player touches */
    char pad_054[4];
    int field_058;                      /* 0x058: animation asked for (fn_409880) */
    int field_05c;                      /* 0x05c */
    int field_060;                      /* 0x060: 7000 at reset; obj_403fd0 refills it */
    int field_064;                      /* 0x064: field_060 at the last tick (player_input_anim) */
    char pad_068[0x70 - 0x68];
    int field_070;                      /* 0x070 */
    char pad_074[0x7c - 0x74];
    int field_07c;                      /* 0x07c: the camera looks so many pixels up or down (0x401000) */
    char pad_080[0xa0 - 0x80];
    int field_0a0;                      /* 0x0a0 */
    char pad_0a4[0xac - 0xa4];
    int field_0ac;                      /* 0x0ac: free above (fn_40af90) */
    int field_0b0;                      /* 0x0b0: free below */
    int field_0b4;                      /* 0x0b4: free to the left */
    int field_0b8;                      /* 0x0b8: free to the right */
    int field_0bc;                      /* 0x0bc */
    int field_0c0;                      /* 0x0c0: 0 after events_init */
    int field_0c4;                      /* 0x0c4 */
    char pad_0c8[0xd0 - 0xc8];
    int field_0d0;                      /* 0x0d0 */
    int field_0d4;                      /* 0x0d4 */
    int field_0d8;                      /* 0x0d8 */
    char pad_0dc[0xe4 - 0xdc];
    int field_0e4;                      /* 0x0e4: sound channel of an animation's looped noise */
    int field_0e8;                      /* 0x0e8: sound channel of the falling noise */
    int field_0ec;                      /* 0x0ec: ticks spent falling fast */
    char pad_0f0[0xf8 - 0xf0];
    int field_0f8;                      /* 0x0f8: ticks per animation frame */
    int field_0fc;                      /* 0x0fc */
    int field_100;                      /* 0x100 */
    int field_104;                      /* 0x104 */
    int field_108;                      /* 0x108 */
    int field_10c;                      /* 0x10c */
    char pad_110[0x118 - 0x110];
    int field_118;                      /* 0x118: 5 at reset */
    int field_11c;                      /* 0x11c */
    int field_120;                      /* 0x120 */
    int field_124;                      /* 0x124 */
    int pad_128;
    unsigned int field_12c;             /* 0x12c: fade_tick at the last HUD drawing (0x40beb0) */
    int score;                          /* 0x130 */
    int pad_134;
    int in_water;                       /* 0x138: the water object the player is in */
    int near_water;                     /* 0x13c: the water object the player is at */
    int field_140;                      /* 0x140: 15 at reset */
    int field_144;                      /* 0x144 */
    int batteries;                      /* 0x148: handed in at obj_4056e0 (name SPECULATIVE) */
    int field_14c;                      /* 0x14c: the platform the player hit from below */
    int field_150;                      /* 0x150: an object index (compared with n by obj_4029f0) */
    int field_154;                      /* 0x154 */
    int station;                        /* 0x158: the obj_403fd0 last used */
    int field_15c;                      /* 0x15c */
    int standing_on;                    /* 0x160: object the player stands on (obj_404fd0) */
    int field_164;                      /* 0x164 */
    int pad_168;
    int field_16c;                      /* 0x16c: x from the platform stood on (0x40b6b0) */
    int field_170;                      /* 0x170: minus the platform height, 16.16 (0x40b6b0) */
    int field_174;                      /* 0x174: a conveyor belt sets its speed << 16 here (obj_405aa0) */
    int field_178;                      /* 0x178 */
    int field_17c;                      /* 0x17c */
    int field_180;                      /* 0x180 */
    int field_184;                      /* 0x184 */
    int view_x;                         /* 0x188: camera, 16.16 (obj_405890) */
    int view_y;                         /* 0x18c */
    int field_190;                      /* 0x190 */
    int field_194;                      /* 0x194 */
    int field_198;                      /* 0x198 */
    int field_19c;                      /* 0x19c */
    int field_1a0;                      /* 0x1a0: 1 at reset */
    int field_1a4;                      /* 0x1a4 */
    int field_1a8;                      /* 0x1a8 */
    int field_1ac;                      /* 0x1ac */
    int vp_x;                           /* 0x1b0 */
    int vp_y;                           /* 0x1b4 */
    int vp_x0;                          /* 0x1b8 */
    int vp_y0;                          /* 0x1bc */
    int field_1c0;                      /* 0x1c0: under 70 the level is drawn (0x401650) */
    int field_1c4;                      /* 0x1c4 */
    int field_1c8;                      /* 0x1c8 */
    int field_1cc;                      /* 0x1cc */
    signed char xdir : 4;               /* 0x1d0: the input of fn_40f2a0: -1 left, 1 right */
    signed char ydir : 4;               /* -1 up, 1 down */
    unsigned char in_bit0 : 1;          /* 0x1d1 */
    unsigned char fire : 1;
    unsigned char in_bit2 : 1;
    unsigned char jump : 1;
    unsigned char in_bits4 : 4;
    char pad_1d2[0x1d4 - 0x1d2];
    int cheats_used;                    /* 0x1d4 */
    int field_1d8;                      /* 0x1d8: levels finished (fn_40af90) */
    int field_1dc;                      /* 0x1dc */
} Player;

#include "battery.h"

typedef struct MemBlock {               /* header before each block of the heap */
    struct MemBlock *next;              /* 0x00 */
    struct MemBlock *prev;              /* 0x04 */
    unsigned int size;                  /* 0x08 */
    char tag;                           /* 0x0c: 0 = free */
    char pad_0d[3];
} MemBlock;

typedef struct File {                   /* 0x110 bytes */
    int magic;                          /* 0x000: 'FHND' */
    unsigned char mode;                 /* 0x004: 0 = read, 1 = write */
    char flag_05;                       /* 0x005: suppress fatal error */
    char flag_06;                       /* 0x006: error occurred */
    char path[0x105];                   /* 0x007..0x10b */
    HANDLE handle;                      /* 0x10c */
} File;

typedef struct SoundCallback {
    void (*fn)(struct SoundCallback *);  /* 0x00 */
    int arg1;                           /* 0x04 */
    int arg2;                           /* 0x08 */
} SoundCallback;

typedef struct SoundObject {
    int field_00;
    int field_04;
    SoundCallback cb;                   /* 0x08 */
} SoundObject;

typedef struct Sample {
    char pad_00[0x39];
    char playing;                       /* 0x39 */
} Sample;

typedef struct ListNode {               /* only the link fields are known */
    char pad_00[0x3c];
    struct ListNode *prev;              /* 0x3c */
    struct ListNode *next;              /* 0x40 */
} ListNode;

typedef struct SoundChannel {           /* 32 of them at 0x452858 */
    int sample;                         /* 0x00 */
    char pad_04[0x14 - 4];
    int active;                         /* 0x14 */
    char pad_18[0x20 - 0x18];
} SoundChannel;

typedef struct VideoMode {              /* 0x38 bytes */
    int field_00;
    unsigned int width;                 /* 0x04 */
    unsigned int height;                /* 0x08 */
    unsigned char bpp;                  /* 0x0c */
    unsigned char has_masks;            /* 0x0d */
    char pad_0e[0x1c - 0xe];
    unsigned char driver;               /* 0x1c: 1 or 2 */
    char pad_1d[0x38 - 0x1d];
} VideoMode;

typedef struct Frame {                  /* 0x18 bytes, at 0x481f80 */
    unsigned short width;               /* 0x0: passed as a width by obj_404fd0 */
    unsigned short height;              /* 0x2 (obj_406890) */
    short pad_04;
    short field_06;                     /* 0x6 */
    short pad_08;
    short field_0a;                     /* 0xa */
    int pad_0c;
    void *data;                         /* 0x10 */
    int pad_14;
} Frame;

typedef struct Slot {                   /* 0x20 bytes, 512 of them at 0x4c1420 */
    int x;                              /* 0x00 */
    int y;                              /* 0x04 */
    int vx;                             /* 0x08 */
    int vy;                             /* 0x0c */
    int pad_10;
    unsigned char used;                          /* 0x14 */
    unsigned char field_15;                      /* 0x15 */
    unsigned char field_16;                      /* 0x16 */
    unsigned char field_17;                      /* 0x17 */
    unsigned char field_18;                      /* 0x18 */
    unsigned char field_19;                      /* 0x19 */
    char pad_1a[0x20 - 0x1a];
} Slot;

/* ---- functions not written yet (addresses: analysis/battery_names.txt) */

void error_dialog(const char *fmt, ...);        /* 0x41fa50 */
void log_printf(const char *fmt, ...);          /* 0x420d00 */
void window_update_title(HWND hwnd, void *state);       /* 0x42bbb0 */
void *mem_alloc(int tag, unsigned int size);            /* 0x42a3c0 */
void mem_free_tagged(int tag, void *p, int flag);       /* 0x42a4a0 */
void *mem_realloc(void *p, unsigned int size);          /* 0x42a620 */
unsigned char file_read(File *f, void *buf, unsigned int n);      /* 0x42ad10 */
unsigned char file_write(File *f, const void *buf, unsigned int n); /* 0x42ac40 */
/* GALAXY music system entry points (library code, names open) */
int galaxy_435050(int a);                               /* 0x435050 */
void galaxy_435100(void);                               /* 0x435100 */
int galaxy_438a5c(int z, int a, int b, int c, int d, int e); /* 0x438a5c */
void galaxy_438c7d(int a, int b, int c, int d);         /* 0x438c7d */
void galaxy_438cfd(int a);                              /* 0x438cfd */
void galaxy_4387c2(void);                               /* 0x4387c2 */
void galaxy_436110(void);                               /* 0x436110 */
void galaxy_438d52(int a, int b);                       /* 0x438d52 */
void galaxy_438da1(int a, int b);                       /* 0x438da1 */
void fn_41c040(int a, int b);                           /* 0x41c040 */
int fn_40fa00(int a, int b);                            /* 0x40fa00 */
int fn_40fc80(int a, int b, unsigned char c);                     /* 0x40fc80 */
int fn_40d2b0(int a, int b);                            /* 0x40d2b0 */
int layer_draw_persp(int a, int b);                            /* 0x40c9d0 */
char music_open(const char *name);                      /* 0x4250f0 */
void fn_4194f0(void);                                   /* 0x4194f0 */
void fn_420580(int a, int b, int c);                    /* 0x420580 */
void fn_42a970(int a);                                  /* 0x42a970 */
int galaxy_438e83(int a);                                /* 0x438e83 */
void fn_401000(int n);                                  /* 0x401000 */
void fn_40af90(int n);                                  /* 0x40af90 */
void player_input_anim(int n);                                  /* 0x409f00
 *
 * differs: 43 rows: operand order of objects[k], the first random number held in edi, two store orders */
void sound_play(int x, int y, int sample, int volume, int a); /* 0x418ea0 */
void sprite_draw(int x, int y, int layer, int dir, int a, int b, int frame); /* 0x40e080 */
int object_create(int x, int y, int event, int creator); /* 0x4096e0 */
void fn_416360(int x, int y, int a);                    /* 0x416360 */
void fn_4166b0(int x, int y);                           /* 0x4166b0 */
unsigned int fn_41fcd0(void);                           /* 0x41fcd0 */
void fn_409880(Player *p, int a, int b);                /* 0x409880 */
void fn_40e210(int x, int y, int a, int b, int n, int c); /* 0x40e210 */
void water_bubble(int x, int y, int id);                /* 0x416780 */
int fn_407990(int x, int y);                            /* 0x407990 */
void fn_40b800(int n, int x, int y, int w, int h, int a); /* 0x40b800
 *
 * differs: 161 rows: registers from the first lines on (the game keeps where on the stack) */
void object_draw(int n);                                /* 0x40dec0 */
void particle_spawn(int x, int y);                      /* 0x4165d0 */
void object_platform(int n, int w, int h, int a);       /* 0x40b6b0 */
void object_pre_update(int n);                          /* 0x4095a0 */
void obj_water(int n);                                 /* 0x404c60 */
int sound_loop(int x, int y, int sample, int volume, int freq, int channel); /* 0x418f90 */
int fps_get(void);                                      /* 0x4271d0 */
void text_draw_40db00(int x, int y, const char *s);     /* 0x40db00 */
char fn_40ef40(int a);                                  /* 0x40ef40 */
void fn_40e2e0(int a);                                  /* 0x40e2e0 */
unsigned char fn_40efe0(int a);                         /* 0x40efe0 */
void fn_40f060(int a);                                  /* 0x40f060 */
const char *video_driver_name(int driver);              /* 0x426fb0 */
unsigned char music_4255b0(void);                       /* 0x4255b0 */
char music_start(void);                                 /* 0x425490 */
void music_4252b0(int a);                               /* 0x4252b0 */
char video_try_mode(VideoMode *m);                      /* 0x40edf0 */
void fn_40e9f0(void);                                   /* 0x40e9f0 */
void fn_412cd0(void);                                   /* 0x412cd0: hand-written; here for its symbol number, see obj_405db0 */

/* ---- globals (addresses in Battery.exe; names: analysis/battery_names.txt) */

extern unsigned int **event_map_rows;   /* 0x470f74: one row pointer per y */
extern Player players[];                /* 0x4c55e0 */
extern Object event_info[];             /* 0x4d83a0: one template object per event id */
extern Object *objects;                 /* 0x4b11dc */
extern int rnd_index;                   /* 0x4db270: byte offset into rnd_table, steps by 4 */
extern unsigned char rnd_table[];       /* 0x4db4e0: read as dwords at byte offsets */
extern unsigned char flags_4b11e0[4];   /* 0x4b11e0 */
extern int object_4c1408;               /* 0x4c1408: an object index */
extern int anim_sets[];                 /* 0x4a7740: first anim index of each set */
typedef struct GameLevel {              /* 0x4d82e0: the level being played (one struct: 0x40af90's stores after the copy of its name) */
    int field_00;                       /* 0x00: 0x2000 at level load (0x407670) */
    int snd_far_y;                      /* 0x04: sounds below this y play at frequency 5000 */
    int snd_far;                        /* 0x08 */
    int map_w;                          /* 0x0c: event map size in tiles */
    int map_h;                          /* 0x10 */
    int px_w;                           /* 0x14: size in pixels - 1 */
    int px_h;                           /* 0x18 */
    int fx_w;                           /* 0x1c: the same in 16.16 */
    int fx_h;                           /* 0x20 */
    int won;                            /* 0x24: the end of the level was reached (0x40af90) */
    int won_ticks;                      /* 0x28: counts up from then */
    char pad_2c[0x34 - 0x2c];
    int field_34;                       /* 0x34: 0 at level load */
    int field_38;                       /* 0x38 */
    int snd_steal;                      /* 0x3c: let sounds take channels in state 9 and up */
    int field_40;                       /* 0x40: 2 when a level is given (0x4091c0) */
    char pad_44[4];
    int split_vert;                     /* 0x48: 2 players side by side */
    int field_4c;                       /* 0x4c: level info byte 9 */
    int field_50;                       /* 0x50: level info byte 10 */
    int field_54;                       /* 0x54 */
    int field_58;                       /* 0x58: 1 at level load */
    char pad_5c[4];
    char name[0x40];                    /* 0x60: file name */
    int music_playing;                  /* 0xa0 */
    int in_level;                       /* 0xa4 */
    int skip_frame;                     /* 0xa8 */
} GameLevel;
extern GameLevel level_4d82e0;          /* 0x4d82e0 */
extern int game_ticks;                  /* 0x4b11c0 */
extern int sine[1024];                  /* 0x448030 */
extern Frame frames_481f80[];           /* 0x481f80 */
extern short water_ids[];               /* 0x4d7d20: object index per water id */
extern unsigned char triggers_4d7dc0[];  /* 0x4d7dc0 */
extern int object_max;                  /* 0x4b00e4: records in objects */
extern int object_count;                /* 0x4b00e0: objects in use go up to this index */
extern int event_value_4dac4c;          /* 0x4dac4c */
extern int event_value_4c5420;          /* 0x4c5420 */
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
extern MemBlock *mem_blocks;            /* 0x454964 */
extern HANDLE mem_mutex;                /* 0x4561b0 */
extern unsigned int mem_heap_size;      /* 0x4561b4 */
extern int mem_4561b8;                  /* 0x4561b8 */
extern void *mem_heap;                  /* 0x4561bc */
extern char sound_on;                   /* 0x453c94 */
extern char music_on;                   /* 0x44c618 */
extern int value_453b8c;                /* 0x453b8c */
extern HKEY reg_key;                    /* 0x453b90 */
extern ListNode *list_4548f8;           /* 0x4548f8 */
extern char flag_44ae8c;                /* 0x44ae8c */
extern char flag_453b58;                /* 0x453b58 */
extern int flag_4b11d4;                 /* 0x4b11d4 */
extern int joystick_found;              /* 0x4b11d8 */
extern char joystick_enabled;           /* 0x44b874 */
extern char level_music[];              /* 0x49f4f3 */
extern char flag_453bc8;                /* 0x453bc8 */
extern int value_4c5434;                /* 0x4c5434 */
extern int music_param;                 /* 0x44c638 */
extern int music_result;                /* 0x453c90 */
extern int flag_4b1120;                 /* 0x4b1120 */
extern SoundChannel sound_channels[32]; /* 0x452858 */
extern Anim anims[];                    /* 0x4a77c0 */
extern int anim_set_4a7754;             /* 0x4a7754: first anim of a set */
extern int sounds_loaded[67];           /* 0x4af400 */
extern char flag_452210;                /* 0x452210 */
extern char video_system;               /* 0x44c8d4 */
extern VideoMode video_mode_default;    /* 0x454870 */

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
    if (x < level_4d82e0.map_w && y < level_4d82e0.map_h)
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
    if (x < level_4d82e0.map_w && y < level_4d82e0.map_h) {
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
    if (x < level_4d82e0.map_w && y < level_4d82e0.map_h)
        return event_map_rows[y][x] & 0xff;
    return 0;
}

/* 0x408a00: write the whole word */
void event_set(unsigned int x, unsigned int y, unsigned int word)
{
    if (x < level_4d82e0.map_w && y < level_4d82e0.map_h)
        event_map_rows[y][x] = word;
}

/* 0x408a30: spawn the object of one event cell, once (bit 11 marks it done).
 * Event 1 spawns only with bit 12 set; events below 32 never spawn here. */
void event_spawn(unsigned int x, unsigned int y)
{
    unsigned int word;
    int event;

    if (x < level_4d82e0.map_w && y < level_4d82e0.map_h) {
        word = event_map_rows[y][x];
        event = word & 0xff;
        if (event == 1) {
            if (word & 0x1000) {
                object_create((x << 21) + 0xf0000, (y << 21) + 0xf0000, event, 0x4000);
                event_set(x, y, word | 0x800);
            }
        } else if (event >= 32 && !(word & 0x800) && event_info[event].behavior) {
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

    log_printf("InitEvents %i %i", level_4d82e0.map_w, level_4d82e0.map_h);
    p = &players[player];
    for (x = 0; x < level_4d82e0.map_w; x++)
        for (y = 0; y < level_4d82e0.map_h; y++)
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
    objects[n].behavior = 0;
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

/* 0x41cfa0 */
HLOCAL mem_release(HLOCAL p)
{
    return LocalFree(p);
}

/* ---- the game's heap: one block from the system, split into tagged blocks */

/* 0x42a350 */
void mem_shutdown(void)
{
    if (mem_mutex)
        CloseHandle(mem_mutex);
    mem_mutex = 0;
    if (mem_heap)
        mem_release(mem_heap);
    mem_4561b8 = 0;
}

/* 0x42a390 */
void *mem_alloc1(unsigned int size)
{
    return mem_alloc(1, size);
}

/* 0x42a3a0 */
void mem_free1(void *p)
{
    mem_free_tagged(1, p, 1);
}

/* 0x42a7d0 */
unsigned int mem_get_heap_size(void)
{
    return mem_heap_size;
}

/* 0x42a7e0: bytes in free blocks */
unsigned int mem_free_total(void)
{
    MemBlock *b;
    unsigned int n;

    n = 0;
    for (b = mem_blocks; b; b = b->next)
        if (!b->tag)
            n += b->size;
    return n;
}

/* 0x42a800: the largest free block */
unsigned int mem_free_largest(void)
{
    MemBlock *b;
    unsigned int n;

    n = 0;
    for (b = mem_blocks; b; b = b->next)
        if (!b->tag && b->size > n)
            n = b->size;
    return n;
}

/* ---- files: a File record around a Win32 handle */

/* 0x42ac10 */
void file_set_flag5(File *f)
{
    if (f)
        f->flag_05 = 1;
}

/* 0x42ac20: flag 6, then both flags cleared */
char file_take_flag6(File *f)
{
    char r;

    if (f == 0)
        return 0;
    r = f->flag_06;
    f->flag_06 = 0;
    f->flag_05 = 0;
    return r;
}

/* 0x42ade0 */
BOOL file_flush(File *f)
{
    return FlushFileBuffers(f->handle);
}

/* 0x42ae00: close and free the record; 0 when CloseHandle failed */
char file_close(File *f)
{
    char ok;

    ok = 1;
    if (f == 0)
        return 0;
    if (!CloseHandle(f->handle))
        ok = 0;
    memset(f, 0, sizeof(File));
    mem_release(f);
    return ok;
}

/* 0x42ae40 */
DWORD file_tell(File *f)
{
    if (f == 0)
        return 0;
    return SetFilePointer(f->handle, 0, 0, FILE_CURRENT);
}

/* 0x42ae60 */
DWORD file_seek(File *f, LONG pos)
{
    if (f == 0)
        return 0;
    return SetFilePointer(f->handle, pos, 0, FILE_BEGIN);
}

/* 0x42ae80 */
DWORD file_seek_end(File *f, LONG pos)
{
    if (f == 0)
        return 0;
    return SetFilePointer(f->handle, pos, 0, FILE_END);
}

/* 0x42aea0 */
DWORD file_skip(File *f, LONG n)
{
    if (f == 0)
        return 0;
    return SetFilePointer(f->handle, n, 0, FILE_CURRENT);
}

/* ---- sound: calls into GALAXY, guarded by sound_on / music_on */

/* 0x425d80 */
int sound_425d80(int a)
{
    return galaxy_435050(a);
}

/* 0x425d90 */
void sound_425d90(void)
{
    galaxy_435100();
}

/* 0x425da0 */
int sound_425da0(int a, int b, int c, int d, int e)
{
    if (!sound_on)
        return 0;
    return galaxy_438a5c(0, a, b, c, d, e);
}

/* 0x425dd0: run the callback of a sound object with two arguments */
void sound_callback(SoundObject **h, int arg1, int arg2)
{
    SoundCallback *cb;

    cb = &(*h)->cb;
    if (cb == 0 || cb->fn == 0)
        error_dialog("Sound callback is NULL");
    cb->arg1 = arg1;
    cb->arg2 = arg2;
    cb->fn(cb);
}

/* 0x425e10 */
char sample_playing(Sample *s)
{
    if (!sound_on)
        return 0;
    return s->playing != 0;
}

/* 0x425e30 */
void sound_425e30(int a, int b, int c, int d)
{
    if (sound_on)
        galaxy_438c7d(a, b, c, d);
}

/* 0x425e60 */
void sound_425e60(int a)
{
    if (sound_on)
        galaxy_438cfd(a);
}

/* 0x425e80 */
void music_425e80(void)
{
    if (music_on)
        galaxy_4387c2();
}

/* 0x425e90 */
void music_425e90(void)
{
    if (music_on)
        galaxy_436110();
}

/* ---- stdio-style file and memory callbacks for GALAXY */

/* 0x425ea0 */
int music_fread(void *buf, int size, int count, File *f)
{
    file_read(f, buf, size * count);
    return count;
}

/* 0x425ed0 */
int music_fwrite(const void *buf, int size, int count, File *f)
{
    file_write(f, buf, size * count);
    return count;
}

/* 0x425f00: whence 0 set, 2 end, else current */
int music_fseek(File *f, long offset, int whence)
{
    if (whence == 0) {
        file_seek(f, offset);
        return 0;
    }
    if (whence == 2) {
        file_seek_end(f, offset);
        return 0;
    }
    file_skip(f, offset);
    return 0;
}

/* 0x425f50 */
long music_ftell(File *f)
{
    return file_tell(f);
}

/* 0x425f60 */
void *music_malloc(unsigned int size)
{
    return mem_alloc1(size);
}

/* 0x425f70 */
void *music_realloc(void *p, unsigned int size)
{
    return mem_realloc(p, size);
}

/* 0x425f90 */
void music_free(void *p)
{
    mem_free1(p);
}

/* ---- small leaves */

/* 0x401560: 0x401570 passes it an object index */
void nothing_401560(int n)
{
}

/* 0x40e970 */
int zero_40e970(void)
{
    return 0;
}

/* 0x41b130 */
int one_41b130(void)
{
    return 1;
}

/* 0x4264e0 */
int one_4264e0(void)
{
    return 1;
}

/* 0x4061a0: -1, 0 or 1 */
int sign(int x)
{
    if (x < 0)
        return -1;
    return x > 0;
}

/* 0x404fc0 */
void object_free_404fc0(int n)
{
    object_free(n);
}

/* 0x415220 */
void fn_415220(void)
{
    fn_41c040(0, 0);
}

/* 0x41c1c0 */
void set_value_453b8c(int v)
{
    value_453b8c = v;
}

/* 0x420570 */
void sleep_ms(DWORD ms)
{
    Sleep(ms);
}

/* 0x40fa70 */
int fn_40fa70(int a, int b)
{
    return fn_40fa00(a, b);
}

/* 0x40fc60 */
int fn_40fc60(int a, int b)
{
    return fn_40fc80(a, b, 0);
}

/* 0x40c9a0: two arguments in ecx/edx; one routine when both flags are set */
int __fastcall fn_40c9a0(int a, int b)
{
    if (flag_44ae8c && flag_453b58)
        return fn_40d2b0(a, b);
    return layer_draw_persp(a, b);
}

/* 0x4249d0 */
void reg_flush(void)
{
    if (reg_key)
        RegFlushKey(reg_key);
}

/* 0x425400: both GALAXY volumes (or channels) to 0 */
void sound_425400(void)
{
    galaxy_438d52(0, 0);
    galaxy_438da1(0, 0);
}

/* 0x427b40: put n in front of list_4548f8 */
void list_push_4548f8(ListNode *n)
{
    if (list_4548f8) {
        list_4548f8->prev = n;
        n->next = list_4548f8;
    }
    list_4548f8 = n;
}

/* ---- more callers of the above */

/* 0x423a50: joystick n answers joyGetPos */
char joystick_present(UINT n)
{
    JOYINFO ji;

    if (!joystick_enabled)
        return 0;
    return joyGetPos(n, &ji) == JOYERR_NOERROR;
}

/* 0x40f270 */
void joystick_init(void)
{
    flag_4b11d4 = 1;
    if (joystick_present(0))
        joystick_found = 1;
}

/* 0x40fc30 */
char music_load(const char *name)
{
    if (!music_open(name)) {
        log_printf("Could not load music file \"%s\". Music disabled", name);
        return 0;
    }
    return 1;
}

/* 0x419560 */
void music_load_level(void)
{
    if (music_on) {
        log_printf("LoadLevelMusic \"%s\"", level_music);
        fn_4194f0();
        music_load(level_music);
    }
}

/* 0x418e70: stop every active channel */
void sound_stop_all(void)
{
    int i;

    for (i = 0; i < 32; i++)
        if (sound_channels[i].active && sound_channels[i].sample) {
            sound_425e60(sound_channels[i].sample);
            sound_channels[i].active = 0;
        }
}

/* 0x41b140 */
void fn_41b140(void)
{
    if (!flag_453bc8)
        fn_420580(200, 0, 1);
    fn_42a970(10);
    value_4c5434 = 0;
}

/* 0x425460 */
void music_425460(int a)
{
    if (music_on) {
        music_param = a;
        music_result = galaxy_438e83(a & 0xff);
    }
}

/* 0x401570 */
void fn_401570(int n)
{
    if (flag_4b1120)
        fn_401000(n);
    fn_40af90(n);
    player_input_anim(n);
    nothing_401560(n);
    fn_401000(n);
}

/* ---- object behaviours */

/* 0x4055d0: flies at its target object for 64 ticks, then a sound and gone */
void obj_4055d0(int n)
{
    Object *o;

    o = &objects[n];
    if (o->state == 0) {
        o->state = 8;
        o->xspeed = (objects[o->creator].x - o->x + 0x500000) / 64;
        o->yspeed = (objects[o->creator].y - o->y) / 64;
    }
    if (o->state == 8) {
        o->counter++;
        o->x += o->xspeed;
        o->y += o->yspeed;
        if (o->counter > 63) {
            sound_play(o->x, o->y, 12, 64, 0);
            object_free(n);
        }
        o->anim = anim_set_4a7754 + 8;
        o->anim_frame = (o->counter / 4) % anims[o->anim].count;
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 2, o->direction, 9, 0, o->frame);
    }
}

/* 0x40de80: the frame rate, at most 70, at the top left */
void fps_draw(void)
{
    char buf[32];
    int fps;

    fps = fps_get();
    if (fps > 70)
        fps = 70;
    sprintf(buf, "%2u", fps);
    text_draw_40db00(0, 0, buf);
}

/* 0x40e390 */
void fn_40e390(void)
{
    if (fn_40ef40(0)) {
        fn_40e2e0(value_4c5434);
        fn_40efe0(0);
        fn_40f060(0);
    }
}

/* 0x418e30: channels whose sample has finished are free again */
void sound_reap(void)
{
    int i;

    for (i = 0; i < 32; i++)
        if (sound_channels[i].active && sound_channels[i].sample)
            if (!sample_playing((Sample *)sound_channels[i].sample))
                sound_channels[i].active = 0;
}

/* 0x4194b0 */
void sounds_free_all(void)
{
    int i;

    for (i = 0; i < 67; i++)
        if (sounds_loaded[i])
            sound_425d80(sounds_loaded[i]);
    memset(sounds_loaded, 0, sizeof(sounds_loaded));
}

/* 0x419590 */
void music_play_level(void)
{
    if (music_on) {
        music_425460(8);
        music_4255b0();
        sound_425400();
        music_start();
        music_4252b0(1);
        level_4d82e0.music_playing = 1;
    }
}

/* 0x40edb0 */
void video_mode_error(VideoMode *m)
{
    error_fixable("Could not set video mode %ux%ux%u with %s\n\n"
                  "Make sure that this mode is supported by your adapter and that "
                  "drivers for your video board are properly installed. "
                  "If you have not installed DirectX, please do so.",
                  m->width, m->height, m->bpp, video_driver_name(m->driver));
}

/* 0x40ecd0: the mode, then the same with driver 0, else a fatal error */
int video_set_mode(VideoMode *m)
{
    if (!video_try_mode(m)) {
        m->driver = 0;
        if (!video_try_mode(m))
            video_mode_error(m);
    }
    if (!flag_452210)
        fn_40e9f0();
    return 1;
}

/* 0x40ed70 */
int video_set_default_mode(void)
{
    VideoMode m;

    m = video_mode_default;
    if (video_system == 4)
        m.driver = 2;
    else
        m.driver = 1;
    video_set_mode(&m);
    return 0;
}

/* 0x401da0: the obj_water object whose box holds (x, y), else 0 */
int object_box_at(int x, int y)
{
    int i;
    Object *o;

    o = &objects[1];
    for (i = 1; i < object_count; i++, o++)
        if (o->behavior == obj_water && o->field_6c > 0
            && x > o->x && x < o->x + (o->xspeed << 16)
            && y > o->y && y < o->y + (o->field_68 << 16))
            return i;
    return 0;
}

/* 0x401ee0: a looping sound while player 0 is within 128 pixels */
void obj_sound_near(int n)
{
    Object *o;

    o = &objects[n];
    if (players[0].x > o->x - 128*65536 && players[0].x < o->x + 128*65536
        && players[0].y > o->y - 128*65536 && players[0].y < o->y + 128*65536)
        o->sound_channel = sound_loop(o->x, o->y, 0x38, 16, 0, o->sound_channel);
}

void fn_416850(int n, int a);                           /* 0x416850 */
void fn_4083b0(int n);                                  /* 0x4083b0 */
extern int anim_next_4a7798;            /* 0x4a7798 */

/* 0x401f50 (event 51): walks (state 5) while its tile bit (event_param 0,1)
 * is clear, else waits (0x24) until player 0 is near with energy
 * (players[0].field_060 > 0), wakes (0x13), then walks, lunges (state 6) and
 * grabs the player (0x1d -> 0x20 -> 0x1c), or falls (0x14) / drowns in water
 * (state 3). */
void obj_401f50(int n)
{
    Object *o;
    int ahead;
    int below;

    o = &objects[n];
    switch (o->state) {
    case 0:                                         /* 0x401f82 */
        if (event_param(o->x / 0x200000, o->y / 0x200000, 0, 1) != 0) {
            o->state = 0x24;
            o->anim = (unsigned short)(anim_next_4a7798 + 1);
            o->counter = 0;
            o->y += 8*65536;
            return;
        }
        o->anim_frame = 0;
        o->anim = (unsigned short)(anim_next_4a7798 + 6);
        o->frame = anims[o->anim].frames[0];
        fn_4083b0(n);
        o->state = 5;
        o->vy = 0;
        o->direction = 1;
        return;
    case 0x24:                                      /* 0x402011: waiting, before waking up */
        o->counter++;
        if (o->counter > 7) {
            o->counter = 0;
            o->anim_frame++;
            if (o->anim_frame >= anims[o->anim].count)
                o->anim_frame = 0;
        }
        o->frame = anims[o->anim].frames[o->anim_frame];
        object_draw(n);
        if (players[0].field_060 <= 0)
            return;
        if (object_nearest_player(n, 0x10000) != 0)
            return;
        o->anim = (unsigned short)(anim_next_4a7798 + 2);
        o->state = 0x13;
        o->field_50 = 0;
        o->counter = 0;
        return;

    case 0x13:                                      /* 0x4020aa */
        o->counter++;
        if (o->field_50 == 0) {
            if (o->counter > 4) {
                o->counter = 0;
                o->anim_frame++;
                if (o->anim_frame >= anims[o->anim].count) {
                    o->anim_frame = 0;
                    o->anim = (unsigned short)anim_next_4a7798;
                    o->field_50 = 1;
                    o->vy = 0;
                }
            }
        } else {
            o->vy += 0x4000;
            o->y += o->vy;
            if (o->vy > 0x60000)
                o->vy = 0x60000;
            if (fn_407990(o->x, o->y + 0x140000) != 0) {
                o->anim = (unsigned short)(anim_next_4a7798 + 6);
                fn_4083b0(n);
                o->state = 5;
                o->vy = 0;
                o->anim_frame = 0;
                o->vx = 0x100000;
                if (players[0].x < o->x)
                    o->direction = -1;
                else
                    o->direction = 1;
            }
        }
        o->frame = anims[o->anim].frames[o->anim_frame];
        object_draw(n);
        return;
    case 5:                                         /* 0x4021ab: walking */
        o->sound_channel = (unsigned char)sound_loop(o->x, o->y, 0x3f, 0x40, 0, o->sound_channel);
        o->anim = (unsigned short)(anim_next_4a7798 + 6);
        o->vx = 0x100000;
        o->counter++;
        if (o->counter > 6) {
            o->anim_frame++;
            o->counter = 0;
            o->x += o->direction << 20;
            o->field_6c = object_box_at(o->x, o->y);
            if (o->field_6c != 0) {
                o->state = 3;
                o->anim = (unsigned short)(anim_next_4a7798 + 5);
                o->anim_frame = 0;
                o->counter = 0;
                o->frame = anims[o->anim].frames[0];
            }
        }
        ahead = fn_407990(o->x + (o->direction * 3 << 20), o->y);
        below = fn_407990(o->x + (o->direction << 21),
                          o->y + ((frames_481f80[o->frame].field_0a
                                    - frames_481f80[o->frame].field_06) << 16));
        if (below == 0 || ahead != 0)
            o->direction = (char)-o->direction;
        if (players[0].field_060 <= 0)
            o->state = 5;
        else if (players[0].y > o->y - 64*65536 && players[0].y < o->y + 64*65536) {
            o->state = 5;
            if (players[0].field_10c == 0 && players[0].field_154 == 0
                && ((o->direction > 0 && players[0].x > o->x
                     && players[0].x < o->x + 160*65536)
                    || (o->direction < 0 && players[0].x < o->x
                        && players[0].x > o->x - 160*65536))) {
                o->state = 6;
                o->vy = -0x60000;
                o->anim_frame = 0;
                o->anim = (unsigned short)(anim_next_4a7798 + 6);
                o->vx = (players[0].x - o->x) / ((int)anims[o->anim].count << 2);
                if (o->vx > 0x60000)
                    o->vx = 0x60000;
                else if (o->vx < -0x60000)
                    o->vx = -0x60000;
            }
        }
        if (o->anim_frame >= anims[o->anim].count)
            o->anim_frame = 0;
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, -o->direction, 0, 0, o->frame);
        break;
    case 6:                                         /* 0x4023b3: lunging */
        o->sound_channel = (unsigned char)sound_loop(o->x, o->y, 0x3f, 0x40, 0, o->sound_channel);
        o->counter++;
        if (o->counter > 4) {
            o->counter = 0;
            o->anim_frame++;
        }
        if (fn_407990(o->x + (o->direction << 20), o->y) != 0)
            o->vx = 0;
        o->x += o->vx;
        o->y += o->vy;
        o->vy += 0x4000;
        o->field_6c = object_box_at(o->x, o->y);
        if (o->field_6c != 0) {
            o->state = 3;
            o->anim = (unsigned short)(anim_next_4a7798 + 5);
            o->anim_frame = 0;
            o->counter = 0;
            o->frame = anims[o->anim].frames[0];
        } else if (o->anim_frame == (int)anims[o->anim].count - 2) {
            if (object_nearest_player(n, 0x1000) < 0 || players[0].field_154 != 0
                || players[0].field_10c != 0)
                o->state = 0x14;
        }
        if (o->anim_frame < anims[o->anim].count) {
            o->frame = anims[o->anim].frames[o->anim_frame];
            sprite_draw(o->x, o->y, 3, -o->direction, 0, 0, o->frame);
            break;
        }
        o->anim_frame = 0;
        o->state = 0x1d;
        players[0].field_154 = n;
        players[0].xspeed = 0;
        players[0].field_01c = 0;
        players[0].yspeed = 0;
        players[0].field_10c = 0;
        players[0].field_060 -= 700;
        fn_409880(&players[0], 0x17, 0);
        o->frame = 0;
        return;
    case 0x1d:                                      /* 0x40251a: holding the player */
        if (players[0].field_154 != 0)
            return;
        o->vy = 0;
        o->vx = 0;
        o->state = 0x20;
        o->anim = (unsigned short)anim_next_4a7798;
        o->anim_frame = 0;
        o->counter = 0;
        o->field_50 = 0;
        o->frame = anims[o->anim].frames[0];
        return;
    case 0x20:                                      /* 0x40255f: carrying the player down */
        o->counter++;
        if (o->field_50 == 0) {
            if (o->counter > 4) {
                o->counter = 0;
                o->anim_frame++;
                if (o->anim_frame >= anims[o->anim].count) {
                    o->anim_frame = 0;
                    o->anim = (unsigned short)anim_next_4a7798;
                    o->field_50 = 1;
                    o->vy = 0;
                }
            }
        } else {
            o->vy += 0x4000;
            o->y += o->vy;
            if (o->vy > 0x60000)
                o->vy = 0x60000;
            if (fn_407990(o->x, o->y + 0x140000) != 0) {
                o->anim = (unsigned short)(anim_next_4a7798 + 5);
                fn_4083b0(n);
                o->state = 0x1c;
                o->vy = 0;
                o->anim_frame = 0;
            }
        }
        o->frame = anims[o->anim].frames[o->anim_frame];
        object_draw(n);
        return;
    case 0x1c:                                      /* 0x40263e */
        o->counter++;
        if (o->counter > 4) {
            o->counter = 0;
            o->anim_frame++;
            if (o->anim_frame == 1)
                sound_play(o->x, o->y, 0x40, 0, 0);
            else if (o->anim_frame == 0xa)
                sound_play(o->x, o->y, 0x41, 0, 0);
        }
        if (o->anim_frame >= anims[o->anim].count) {
            o->field_50++;
            if (o->field_50 > 0x23) {
                o->anim_frame = 0;
                o->state = 5;
                o->anim = (unsigned short)(anim_next_4a7798 + 6);
                o->counter = 0;
            } else {
                o->anim_frame = (char)((unsigned char)anims[o->anim].count - 1);
            }
        }
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, -o->direction, 0, 0, o->frame);
        break;
    case 0x14:                                      /* 0x4026e2: falling to the player */
        if (fn_407990(o->x + (o->direction * 3 << 20), o->y) != 0)
            o->vx = 0;
        o->x += o->vx;
        o->y += o->vy;
        o->vy += 0x4000;
        if (o->vy > 0x60000)
            o->vy = 0x60000;
        o->field_6c = object_box_at(o->x, o->y);
        if (o->field_6c != 0) {
            o->state = 3;
            o->anim = (unsigned short)(anim_next_4a7798 + 5);
            o->anim_frame = 0;
            o->counter = 0;
            o->frame = anims[o->anim].frames[0];
        } else if (fn_407990(o->x + (o->direction * 5 << 18), o->y + 0x140000) != 0) {
            o->anim = (unsigned short)(anim_next_4a7798 + 6);
            fn_4083b0(n);
            o->state = 5;
            o->vy = 0;
            o->anim_frame = 0;
            o->vx = 0x100000;
            if (players[0].x < o->x)
                o->direction = -1;
            else
                o->direction = 1;
        }
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, -o->direction, 0, 0, o->frame);
        break;
    case 3:                                         /* 0x402814: in water */
        o->y = objects[o->field_6c].y;
        o->counter++;
        if (o->counter > 4) {
            o->anim_frame++;
            o->counter = 0;
            if (o->anim_frame == 8)
                sound_play(o->x, o->y, 0x16, 0x20, 0);
        }
        if (o->anim_frame >= anims[o->anim].count) {
            o->anim_frame = (char)((unsigned char)anims[o->anim].count - 1);
            o->frame = anims[o->anim].frames[o->anim_frame];
            fn_416850(n, 2);
            object_free(n);
            return;
        }
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, -o->direction, 0, 0, o->frame);
        break;
    }
}

/* 0x404f50: reads two 8-bit parameters of its event tile into globals, then goes */
void obj_404f50(int n)
{
    Object *o;
    int tx;
    int ty;

    o = &objects[n];
    tx = o->x / 0x200000;
    ty = o->y / 0x200000;
    event_value_4dac4c = event_param(tx, ty, 0, 8);
    event_value_4c5420 = event_param(tx, ty, 8, 8);
    object_free(n);
}

/* 0x4096e0: a new object from event's template at (x, y); its index, 0 when full.
 * The search starts at object_first_free, then wraps to 1. */
int object_create(int x, int y, int event, int creator)
{
    int i;
    Object *o;

    if (object_first_free < object_max) {
        i = object_first_free;
        if (objects[i].behavior) {
            for (; i < object_max; i++)
                if (!objects[i].behavior) {
                    object_first_free = i + 1;
                    goto found;
                }
        } else {
            object_first_free++;
        }
    } else
        i = object_max;
    if (i >= object_max) {
        for (i = 1; i < object_max; i++)
            if (!objects[i].behavior) {
                object_first_free = i + 1;
                goto found;
            }
        return 0;
    }
found:
    o = &objects[i];
    *o = event_info[event];
    o->x = x;
    o->x0 = x;
    o->y = y;
    o->y0 = y;
    o->creator = creator;
    if (i >= object_count)
        object_count = i + 1;
    return i;
}

/* 0x409650: once a tick: recount, then run every object */
void objects_update(void)
{
    int i;

    object_count = 0;
    for (i = 1; i < object_max; i++)
        if (objects[i].behavior)
            object_count = i;
    object_count++;
    for (i = 1; i < object_count; i++)
        if (objects[i].behavior) {
            object_pre_update(i);
            if (objects[i].behavior)
                objects[i].behavior(i);
        }
}

/* the game's random numbers: a lagged XOR over a 256-byte ring, inlined
 * wherever it is used (0x401e10, 0x4161b0) */
static __inline int rnd(void)
{
    int r;
    int i;
    int j;

    i = rnd_index;
    j = (unsigned char)(i + 4);
    r = *(int *)&rnd_table[(unsigned char)(i - 0x2c)];
    rnd_index = j;
    *(int *)&rnd_table[j] ^= r;
    return r;
}

/* 0x401e10: now and then, near player 0, 1 to 8 of something at its position */
void obj_401e10(int n)
{
    Object *o;
    int k;

    o = &objects[n];
    if ((unsigned char)rnd() == 0x8c
        && players[0].x > o->x - 400*65536 && players[0].x < o->x + 400*65536
        && players[0].y > o->y - 300*65536 && players[0].y < o->y + 300*65536)
    {
        k = (rnd() & 7) + 1;
        do
            fn_416360(o->x, o->y, 1);
        while (--k > 0);
    }
}

/* 0x4059f0 (event 50): every field_50 ticks (event parameter 0 x 70, at
 * least 70; the phase from parameter 1 x 7) calls 0x4166b0 at its position */
void obj_4059f0(int n)
{
    Object *o;
    int tx;
    int ty;

    o = &objects[n];
    if (o->state == 0) {
        tx = o->x / 0x200000;
        ty = o->y / 0x200000;
        o->field_50 = event_param(tx, ty, 0, 8) * 70;
        if (o->field_50 < 70)
            o->field_50 = 70;
        o->counter = event_param(tx, ty, 8, 8) * 7;
        o->state = 0x1c;
    }
    if (++o->counter >= o->field_50) {
        o->counter = 0;
        fn_4166b0(o->x, o->y);
    }
}

/* 0x403090 (event 66): waits for a flag of flags_4b11e0, plays anim 8 of set
 * 0, then idles; player 0 close by pressing fire triggers
 * object_4c1408 */
void obj_403090(int n)
{
    Object *o;
    int i;

    o = &objects[n];
    for (i = 0; i < 4; i++)
        if (flags_4b11e0[i] > 0)
            flags_4b11e0[i] = 0xff;
    switch (o->state) {
    case 0:
        o->y += 41*65536;
        o->x += 54*65536;
        o->state = 0x1c;
        /* fall through */
    case 0x1c:
        for (i = 0; i < 4; i++)
            if (flags_4b11e0[i]) {
                o->state = 0x10;
                break;
            }
        break;
    case 0x10:
        o->anim = anim_sets[0] + 8;
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, 0, 10, 0, o->frame);
        o->counter++;
        if ((o->counter & 3) == 0)
            if (++o->anim_frame >= anims[o->anim].count) {
                o->anim_frame = 0;
                o->state = 0x1f;
            }
        break;
    case 0x1f:
        o->anim_frame = (fn_41fcd0() >> 7) & 1;
        o->anim = anim_sets[0] + 9;
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, 0, 10, 0, o->frame);
        if (object_nearest_player(n, 0x1900) == 0 && players[0].fire) {
            o->state = 0x1d;
            if (objects[object_4c1408].field_3e >= 0) {
                objects[object_4c1408].state = 0x10;
                objects[object_4c1408].counter = 0;
                objects[object_4c1408].anim_frame = 0;
                o->counter = 0;
                sound_play(0, 0, 1, 0, 0);
            }
        }
        break;
    case 0x1d:
        o->anim = anim_sets[0] + 10;
        o->frame = anims[o->anim].frames[0];
        sprite_draw(o->x, o->y, 3, 0, 10, 0, o->frame);
        if (objects[object_4c1408].field_3e >= 0)
            if (++o->counter > 140)
                o->state = 0x1f;
        break;
    }
}

/* 0x403fd0 (event 42): drawn in layers with random flicker; player 0 close
 * by, with field_10c and field_154 clear: field_060 below 6650 stops the
 * player and (once per object) plays sound 0x1e and calls 0x409880(p, 7, 0);
 * otherwise field_060 is set to 7000.
 * differs: the third rnd() (frames 8-11) and the sound_play arguments:
 * registers and the order of the generator's index arithmetic (the game
 * stores the new index before both loads there). Tried: a second rnd form
 * updating the index first, the XOR as one expression, a local, 8 + r. */
void obj_403fd0(int n)
{
    Object *o;
    int a;

    o = &objects[n];
    if (o->state == 0) {
        o->direction = event_param(o->x / 0x200000, o->y / 0x200000, 0, 1) * 2 - 1;
        o->anim = anim_sets[0x13];
        o->anim_frame = 0;
        o->state = 0x1c;
        o->y += 22*65536;
    }
    o->counter++;
    a = anim_sets[0x13];
    sprite_draw(o->x, o->y, 3, o->direction, 0, 0, anims[a].frames[0]);
    if (rnd() & 1)
        sprite_draw(o->x, o->y, 3, o->direction, 0, 0, anims[a].frames[(rnd() & 1) + 1]);
    a = anim_sets[0x13];
    sprite_draw(o->x, o->y, 3, o->direction, 9, 0, anims[a].frames[3]);
    sprite_draw(o->x, o->y, 3, o->direction, 9, 0, anims[a].frames[((o->counter / 16) & 3) + 4]);
    sprite_draw(o->x, o->y, 3, o->direction, 9, 0, anims[a].frames[(rnd() & 3) + 8]);
    if (object_nearest_player(n, 0x1000) == 0 && players[0].field_10c == 0
        && players[0].field_154 == 0) {
        if (players[0].field_060 < 0x19fa) {
            players[0].xspeed = 0;
            players[0].yspeed = 0;
            if (players[0].station != n) {
                sound_play(o->x, o->y, 0x1e, 0, 0);
                players[0].station = n;
                fn_409880(&players[0], 7, 0);
            }
        } else
            players[0].field_060 = 7000;
    }
}

/* 0x405310 (event 48): a column keyed to flags_4b11e0[field_50]; while the
 * flag is set, looping sound 0x42 whose rate ramps with the flag value; player
 * 0 inside the column: 0x409880(p, 0x3b, 0), the player held, sound 0x1b.
 * differs: 29 rows. The difficulty in a local d (ebx, as the game) took it
 * from 54; tx and ty loaded before the x/y adjustments (the game keeps o->y
 * in ebx across them) took it from 34. Left: the game has 0 in ebp, not
 * ebx, loads the flag byte into bl in the long condition, spills into the
 * sound_loop argument slots, and adds field_50 the other way; an add-swap,
 * an assignment in the condition and ordersweep do not move them. */
void obj_405310(int n)
{
    Object *o;
    int tx;
    int ty;
    int v;
    int freq;
    int d;

    o = &objects[n];
    if (o->state) {
        if (o->state == 0x1c) {
            if (players[0].field_041 != 0x3a) {
                o->anim = anim_sets[0x19];
                o->frame = anims[o->anim].frames[0];
                sprite_draw(o->x + 16*65536, o->y + ((32 - o->xspeed) << 16), 3, 0, 0, 0, o->frame);
            }
            if (players[0].field_041 != 0x3b) {
                o->anim = anim_sets[0x19] + 1;
                o->frame = anims[o->anim].frames[0];
                sprite_draw(o->x + 16*65536, o->y - 5*65536, 3, 0, 0, 0, o->frame);
            }
        }
    } else {
        tx = o->x / 0x200000;
        ty = o->y / 0x200000;
        o->x -= 15*65536;
        o->y += 15*65536;
        d = event_difficulty(tx, ty);
        d += event_param(tx, ty, 0, 6);
        o->field_50 = d;
        o->xspeed = (event_param(tx, ty, 6, 4) + 2) * 32;
        o->yspeed = event_param(tx, ty, 10, 4) * 70;
        o->field_5c = event_param(tx, ty, 14, 4) + 4;
        o->state = 0x1c;
    }
    v = flags_4b11e0[o->field_50];
    if (v != 0 && music_on) {
        if (v < 32)
            freq = v * 22050 / 32;
        else if (v > 0xdf)
            freq = (255 - v) * 22050 / 32;
        else
            freq = 22050;
        o->sound_channel = sound_loop(o->x, o->y, 0x42, 100, freq, o->sound_channel);
    }
    if (players[0].x > o->x + 21*65536 && players[0].x < o->x + 43*65536
        && players[0].y > o->y - (o->xspeed << 16) && players[0].y < o->y + 64*65536
        && flags_4b11e0[o->field_50] > 0 && players[0].y > o->y - 32*65536
        && players[0].field_10c != n) {
        fn_409880(&players[0], 0x3b, 0);
        players[0].field_10c = n;
        players[0].field_178 = 0;
        players[0].field_174 = 0;
        players[0].xspeed = 0;
        players[0].yspeed = 0;
        sound_play(0, 0, 0x1b, 0, 0);
    }
}

/* 0x404c60 (event 46): water. Parameters: id (6 bits), width and depth in
 * 32 pixels (5 bits each), two flags. The surface bobs on the sine table;
 * every 8 ticks near player 0 a bubble at a random x; the player inside
 * sets in_water (sound 0x16 on entry) and near_water, and clears them on
 * exit. */
void obj_water(int n)
{
    Object *o;
    int tx;
    int ty;
    int wave;

    o = &objects[n];
    if (o->state == 0) {
        tx = o->x / 0x200000;
        o->x -= 15*65536;
        ty = o->y / 0x200000;
        o->field_50 = event_param(tx, ty, 0, 6);
        o->xspeed = event_param(tx, ty, 6, 5) * 32;
        o->yspeed = event_param(tx, ty, 11, 5) * 32 + 16;
        o->field_5c = event_param(tx, ty, 16, 1);
        o->field_60 = event_param(tx, ty, 17, 1);
        o->field_64 = o->y + ((o->yspeed - 31) << 16);
        if (o->field_5c)
            o->field_6c = o->yspeed;
        else
            o->field_6c = 0;
        if (water_ids[o->field_50] && o->field_50)
            log_printf("Water met ID %i bestaat al", o->field_50);
        water_ids[o->field_50] = n;
        o->state = 1;
    }
    if (o->field_6c > 0) {
        wave = sine[(game_ticks * 4) & 0x3ff] / 8192 + 8;
        o->y = ((wave - o->field_6c) << 16) + o->field_64;
        o->field_68 = o->field_6c - wave;
        if (o->field_68 > 0) {
            if (level_4d82e0.skip_frame == 0)
                fn_40e210(o->x, o->y, 4, 4, n, 0);
            if ((game_ticks & 7) == 0
                && players[0].x > o->x - 320*65536
                && players[0].x < o->x + ((o->xspeed + 320) << 16)
                && players[0].y > o->y - 400*65536
                && players[0].y < o->y + ((o->field_68 + 400) << 16)) {
                tx = o->x + (rnd() & 0x7fff) * (o->xspeed - 16) * 2 + 0x80000;
                ty = o->y + ((o->field_68 - 8) << 16);
                water_bubble(tx, ty, o->field_50);
            }
        }
    } else {
        o->field_68 = 0;
        o->y = o->field_64;
    }
    if (o->field_6c > 0
        && players[0].x > o->x && players[0].x < o->x + (o->xspeed << 16)
        && players[0].y + 128*65536 > o->y
        && players[0].y < o->y + (o->field_68 << 16)) {
        if (players[0].y + 32*65536 > o->y) {
            if (players[0].in_water != n)
                sound_play(0, 0, 0x16, 0, 0);
            players[0].in_water = n;
            players[0].near_water = n;
        } else {
            if (players[0].in_water == n)
                players[0].in_water = 0;
            players[0].near_water = n;
        }
    } else {
        if (players[0].in_water == n)
            players[0].in_water = 0;
        if (players[0].near_water == n)
            players[0].near_water = 0;
    }
}

/* 0x4061c0 (event 40): rides sideways once its trigger byte changes; the
 * speed cap, direction, trips and set from its tile; looping sound 0x38 at
 * a rate rising with speed; turns at event 0x27 or where 0x407990 says so;
 * bobs on the sine table; 0x40b800 every tick (a surface to stand on?).
 * event_difficulty inline, not in a local: a local kept across the call
 * takes ebx and the zero register moves to ebp (GOTCHAS). */
void obj_4061c0(int n)
{
    Object *o;
    int tx;
    int ty;
    int x;
    int y0;
    int s;

    o = &objects[n];
    if (o->state == 0) {
        tx = o->x / 0x200000;
        ty = o->y / 0x200000;
        o->field_50 = event_difficulty(tx, ty) + event_param(tx, ty, 0, 6);
        o->xspeed = event_param(tx, ty, 6, 3);
        o->yspeed = event_param(tx, ty, 9, 1) * 2 - 1;
        o->field_5c = event_param(tx, ty, 10, 4) << 16;
        o->xspeed += event_param(tx, ty, 14, 3) * 8;
        o->field_6c = o->y;
        o->field_60 = triggers_4d7dc0[o->field_50];
        o->vy = 0;
        o->vx = 0;
        o->field_68 = 0x24;
        o->state = 0x1c;
        o->field_6c = o->y;
        o->field_70 = 0;
    }
    if (triggers_4d7dc0[o->field_50] != o->field_60) {
        o->state = 8;
        o->field_60 = triggers_4d7dc0[o->field_50];
        o->accel = o->yspeed << 11;
        o->vx = 0;
        o->field_64 = 0;
    }
    if (o->state == 8) {
        s = sign(o->vx);
        if (s != sign(o->accel))
            o->vx += o->accel * 8;
        else {
            o->field_70 = 0;
            o->vx += o->accel;
        }
        if (o->vx > o->field_5c)
            o->vx = o->field_5c;
        else if (o->vx < -o->field_5c)
            o->vx = -o->field_5c;
        o->x += o->vx;
        o->sound_channel = sound_loop(o->x, o->y, 0x38, 0x80, abs(o->vx) / 64 + 8000,
                                      o->sound_channel);
        if (o->field_70 == 0) {
            if (o->vx < 0)
                x = o->x - 80*65536;
            else
                x = o->x + 80*65536;
            y0 = o->y0;
            if (event_get(x >> 21, y0 >> 21) == 0x27 || fn_407990(x, y0)) {
                if (o->vx > 0)
                    o->accel = -abs(o->accel);
                else
                    o->accel = abs(o->accel);
                o->field_70 = 1;
                if (++o->field_64 >= o->xspeed) {
                    o->state = 0x1c;
                    o->field_64 = 0;
                }
            }
        }
    } else {
        if (o->field_70 && (s = sign(o->vx)) != sign(o->accel))
            o->vx += o->accel * 16;
        else {
            o->field_70 = 0;
            o->vx = 0;
        }
        o->x += o->vx;
    }
    o->y = o->field_6c + sine[(game_ticks * 8) & 0x3ff] * 4;
    if (o->vx > 0x1000) {
        if (o->field_68 > 0x24)
            o->field_68--;
    } else if (o->vx < -0x1000) {
        if (o->field_68 < 0x44)
            o->field_68++;
    }
    o->anim = anim_sets[0x11];
    o->frame = anims[o->anim].frames[o->field_68 / 4 - 9];
    sprite_draw(o->x, o->y, 3, 0, 0, 0, o->frame);
    sprite_draw(o->x, o->y, 3, 0, 9, 0, anims[o->anim].frames[o->field_68 / 4]);
    fn_40b800(n, o->x - 24*65536, o->y, 0x2c, 0x10, 2);
}

/* 0x404fd0 (event 35): a raft on the water whose id is its tile parameter;
 * it sits 8 pixels above that water's surface and sinks (up to 4 pixels a
 * tick) while the player stands on it, no lower than 16 pixels above the
 * water's rest level (field_64). */
void obj_404fd0(int n)
{
    Object *o;
    Object *w;

    o = &objects[n];
    if (o->state == 0) {
        o->field_50 = event_param(o->x / 0x200000, o->y / 0x200000, 0, 6);
        o->field_5c = 0;
        o->state = 0x1c;
    }
    o->anim = anim_sets[7];
    w = &objects[(unsigned short)water_ids[o->field_50]];
    o->y = w->y - 8*65536;
    if (o->y > w->field_64 - 16*65536) {
        o->field_5c = 0;
        o->y = w->field_64 - 16*65536;
    } else {
        if (players[0].standing_on == n) {
            if (o->field_5c < 0x40000)
                o->field_5c += 0x4000;
            else
                o->field_5c = 0x40000;
        } else {
            if (o->field_5c > 0x4000)
                o->field_5c -= 0x4000;
            else
                o->field_5c = 0;
        }
        o->y += o->field_5c;
    }
    o->frame = anims[o->anim].frames[0];
    object_draw(n);
    object_platform(n, frames_481f80[o->frame].width, 0x2c, 2);
}

/* obj_405db0's declaration-count tie-break puts it at 5 rows (vs 105) here */
void obj_405db0(int n);
/* 0x405db0: event 43, the same platform as event 44 (obj_4029f0) on a
 * longer path: 15000/65536 px per phase step, up to 120 px above y0. It
 * calls event_param before event_difficulty, draws frame 6 of anim set 21
 * at (x0, y0) and frame 7 there 15 ticks out of every 32 (a blinking
 * light), raises player byte 0x3c to phase * 3 / 200 (up to 5), and is a
 * 50 x 120 px platform at (x - 22, y - 20).
 * Placed here, after obj_404fd0, not at the end of the file: its code
 * depends on the symbols before it, with a period of 8 (one more gave 3 rows
 * instead of 94, see fn_412cd0's declaration). fn_402940 is declared inside
 * it so that the functions after it keep their count. */
void obj_405db0(int n)
{
    long ty;
    void fn_402940(int n);
    int k;
    int tx;
    Object *o = &objects[n];
    Player *q1;

    o = &objects[n];
    if (o->state == 0) {
        tx = o->x / (32 * 65536);
        ty = o->y / (32 * 65536);
        o->field_50 = event_param(tx, ty, 0, 6) + event_difficulty(tx, ty);
        o->xspeed = event_param(tx, ty, 6, 1) << 9;
        o->yspeed = event_param(tx, ty, 8, 1) << 9;
        o->field_5c = event_param(tx, ty, 9, 3) * 2;
        o->field_60 = event_param(tx, ty, 12, 6);
        o->field_64 = 0;
        o->anim = anim_sets[21];
        o->counter = o->xspeed;
        o->state = 0x1c;
        if (o->counter > 0x1ff)
            o->y = o->y0 + (1024 - o->counter) * 15000 - 120 * 65536;
        else
            o->y = o->y0 + o->counter * 15000 - 120 * 65536;
        o->field_70 = triggers_4d7dc0[o->field_50];
    }
    o->frame = anims[o->anim].frames[2];
    if (o->field_70 != triggers_4d7dc0[o->field_50]) {
        o->field_70 = triggers_4d7dc0[o->field_50];
        o->field_6c = (o->field_60 << 10) - o->yspeed + o->counter;
    }
    if (o->field_6c > 0) {
        o->sound_channel = sound_loop(o->x, o->y, 0x37, 0, 0, o->sound_channel);
        o->field_6c -= abs(o->field_5c);
        if (o->field_6c < 0)
            o->counter = o->yspeed;
        else
            o->counter = (o->field_5c + o->counter) & 0x3ff;
        if (o->counter < o->field_5c && players[0].standing_on == n) {
            players[0].yspeed = -8 * 65536;
            players[0].y -= 4 * 65536;
            if (players[0].field_10c == 0 && players[0].field_150 == 0)
                if (players[0].xdir)
                    fn_409880(&players[0], 0x2b, 0);
                else
                    fn_409880(&players[0], 0x49, 0);
        }
        if (o->counter > 0x1ff) {
            o->vy = -4 * 65536;
            o->y = o->y0 + (1024 - o->counter) * 15000 - 120 * 65536;
        } else {
            o->y = o->y0 + o->counter * 15000 - 120 * 65536;
            if (o->counter > 0x1e0 && o->field_64 == 0)
                o->field_64 = -1;
            if (o->counter > 200) {
                o->vy = 4 * 65536;
                fn_402940(n);
            } else
                o->vy = 0;
        }
    } else
        o->vy = 0;
    q1 = &players[0];
    if (q1->field_150 == n && q1->standing_on != n && 400 > o->counter && q1->field_03c < 6)
        q1->field_03c = 3 * o->counter / 200;
    if (o->field_64 < 0) {
        o->field_64--;
        k = 2 + o->field_64 / 4;
        if (k <= 0)
            k = -2 - o->field_64 / 4;
        if (k > 2) {
            k = 2;
            o->field_64 = 0;
        }
        o->frame = anims[o->anim].frames[k];
    } else if (o->field_64 > 0) {
        o->field_64++;
        k = o->field_64 / 4 + 2;
        if (k > 4)
            k = 8 - k;
        if (k < 2) {
            k = 2;
            o->field_64 = 0;
        }
        o->frame = anims[o->anim].frames[k];
    } else
        o->frame = anims[o->anim].frames[2];
    sprite_draw(o->x, o->y, 3, 0, 0, 0, o->frame);
    sprite_draw(o->x0, o->y0, 3, 0, 9, 0, anims[o->anim].frames[6]);
    if ((unsigned)(game_ticks & 0x1f) < 0xf)
        sprite_draw(o->x0, o->y0, 3, 0, 9, 0, anims[o->anim].frames[7]);
    fn_40b800(n, o->x - 22 * 65536, o->y - 20 * 65536, 50, 120, 1);
}

void fn_41b680(void *, void *);                          /* 0x41b680: hand-written; keeps the symbol numbers of what follows */

/* declared here, not at the top: see GOTCHAS (declaration count) */
extern unsigned short **layer_rows;      /* 0x46ee6c: per row, words of 4 tiles */
extern unsigned short *layer_words;      /* 0x46ef20: 4 tile numbers per word */
extern int screen_width;                 /* 0x4db25c */
extern int rain_rate;                    /* 0x449830 */

/* 0x405890 (event 54): rain. Sets rain_rate from its tile (5 bits, * 16);
 * each tick a drop at a random x within the screen width + 256 around
 * view_x, on the first non-empty tile of that column if it is below 32
 * pixels above view_y, at a random height from there.
 * differs: 6 rows, registers - the game's imul leaves r * (width + 256) in
 * eax, ours in edx; it loads view_y into eax and subtracts with lea, ours
 * mov + add. rnd() needed the new index in its own variable j: with
 * rnd_index re-read, ours kept it in esi instead of ecx (52 rows).
 * SKIP 2026-12-08: the multiply's operand order, product-first grouping
 * and the rnd result in a local do not move imul's dst; placesweep cannot
 * move it either (its externs). */
void obj_405890(int n)
{
    Object *o;
    int x;
    int tx;
    int i;
    int y;
    int t1;

    o = &objects[n];
    if (o->state == 0) {
        rain_rate = event_param(o->x / 0x200000, o->y / 0x200000, 0, 5) << 4;
        o->state = 8;
    }
    x = players[0].view_x + (rnd() & 0x7fff) * (screen_width + 256) * 2 - 128 * 65536;
    tx = x / 0x200000;
    for (i = 0; layer_words[(tx & 3) + layer_rows[i][tx >> 2] * 4] == 0;) {
        i++;
        if (i >= level_4d82e0.map_h)
            break;
    }
    t1 = players[0].view_y;
    y = t1 - 32 * 65536;
    if (i << 21 > y)
        particle_spawn(x, (rnd() & 0x7fd7) * 64 + y);
}

/* 0x406530 (event 38): the vertical twin of event 40, a lift. Same tile
 * parameters; rides up or down once its trigger byte changes, looping sound
 * 0xd at a rate of |speed|/32, turns at event 0x27 or 0x407990 80 pixels
 * ahead, rests (bobbing on the sine table) after the set number of turns. */
void obj_406530(int n)
{
    Object *o;
    int tx;
    int ty;
    int x;
    int y;
    int s;

    o = &objects[n];
    if (o->state == 0) {
        tx = o->x / 0x200000;
        ty = o->y / 0x200000;
        o->field_50 = event_difficulty(tx, ty) + event_param(tx, ty, 0, 6);
        o->xspeed = event_param(tx, ty, 6, 3);
        o->yspeed = event_param(tx, ty, 9, 1) * 2 - 1;
        o->field_5c = event_param(tx, ty, 10, 4) << 16;
        o->xspeed += event_param(tx, ty, 14, 3) * 8;
        o->field_6c = o->y;
        o->field_60 = triggers_4d7dc0[o->field_50];
        o->vy = 0;
        o->vx = 0;
        o->field_70 = 0;
        o->state = 0x1c;
    }
    if (triggers_4d7dc0[o->field_50] != o->field_60) {
        o->state = 8;
        o->field_60 = triggers_4d7dc0[o->field_50];
        o->accel_y = o->yspeed << 11;
        o->vy = 0;
        o->field_64 = 0;
    }
    if (o->state == 8) {
        s = sign(o->vy);
        if (s != sign(o->accel_y))
            o->vy += o->accel_y * 16;
        else {
            o->field_70 = 0;
            o->vy += o->accel_y;
        }
        if (o->vy > o->field_5c)
            o->vy = o->field_5c;
        else if (o->vy < -o->field_5c)
            o->vy = -o->field_5c;
        o->field_6c += o->vy;
        o->sound_channel = sound_loop(o->x, o->y, 0xd, 0x80, abs(o->vy) / 32, o->sound_channel);
        if (o->field_70 == 0) {
            x = o->x;
            if (o->vy < 0)
                y = o->y - 80*65536;
            else
                y = o->y + 80*65536;
            if (event_get(x >> 21, y >> 21) == 0x27 || fn_407990(x, y)) {
                if (o->vy > 0)
                    o->accel_y = -abs(o->accel_y);
                else
                    o->accel_y = abs(o->accel_y);
                o->field_70 = 1;
                if (++o->field_64 >= o->xspeed) {
                    o->state = 0x1c;
                    o->field_64 = 0;
                }
            }
        }
        o->y = o->field_6c;
    } else if (o->state == 0x1c) {
        if (o->field_70 && (s = sign(o->vy)) != sign(o->accel_y))
            o->vy += o->accel_y * 16;
        else {
            o->field_70 = 0;
            o->vy = 0;
        }
        o->field_6c += o->vy;
        o->y = o->field_6c + sine[(game_ticks * 8) & 0x3ff] * 4;
    }
    o->anim = anim_sets[0xc];
    o->frame = anims[o->anim].frames[0];
    sprite_draw(o->x, o->y, 3, 0, 0, 0, o->frame);
    if ((unsigned)(game_ticks & 0x1f) < 0xf) {
        o->frame = anims[o->anim].frames[1];
        sprite_draw(o->x, o->y, 3, 0, 0, 0, o->frame);
    }
    sprite_draw(o->x, o->y, 3, 0, 9, 0, anims[o->anim].frames[2]);
    fn_40b800(n, o->x - 20*65536, o->y, 0x28, 0x10, 2);
}

/* 0x4056e0 (event 53): a collection point. Idle (0x1c): animates; when
 * player 0 is within 64 pixels and holds any 0x148 (batteries?), state 0x10:
 * every 32 ticks takes one, spawns event 0x43 at the player, and every third
 * one event 0x3e; back to idle when none are left. */
void obj_4056e0(int n)
{
    Object *o;

    o = &objects[n];
    switch (o->state) {
    case 0x1c:
        o->anim = anim_sets[0xa];
        if ((game_ticks & 7) == 0)
            o->anim_frame++;
        if (o->anim_frame >= anims[o->anim].count)
            o->anim_frame = 0;
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, 0, 0, 0, o->frame);
        if (players[0].batteries > 0 && object_nearest_player(n, 0x1000) == 0) {
            o->state = 0x10;
            o->field_50 = 0;
        }
        break;
    case 0x10:
        if ((o->counter & 0x1f) == 0) {
            if (players[0].batteries > 0) {
                players[0].batteries--;
                o->field_50++;
            }
            if (players[0].batteries <= 0) {
                players[0].batteries = 0;
                o->state = 0x1c;
            }
            object_create(players[0].x, players[0].y, 0x43, n);
            if (o->field_50 == 3) {
                o->field_50 = 0;
                object_create(players[0].x, players[0].y, 0x3e, 0);
            }
        }
        o->counter++;
        o->anim = anim_sets[0xa] + 1;
        if ((o->counter & 7) == 0)
            o->anim_frame++;
        if (o->anim_frame >= anims[o->anim].count)
            o->anim_frame = 0;
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, 0, 0, 0, o->frame);
        break;
    case 0:
        o->state = 0x1c;
        o->y = o->y0 - 20*65536;
        break;
    default:
        o->state = 0x1c;
        break;
    }
}

/* 0x406d40 (event 61): a checkpoint flag beside the object id_objects[id]
 * names (64 pixels to the side it faces, 8 down). When its trigger byte
 * changes: player 0's start_x/y = its position, sound 0x3b, and from then
 * flags_4b11e0[id] = 0xff every tick and a waving animation. */
extern int id_objects[];                 /* 0x4d7ee0: object index per id */

void obj_406d40(int n)
{
    Object *o;
    int tx;
    int ty;
    int d;

    o = &objects[n];
    if (o->state == 0) {
        tx = o->x / 0x200000;
        ty = o->y / 0x200000;
        d = event_difficulty(tx, ty);
        o->field_50 = d + event_param(tx, ty, 0, 6);
        o->field_60 = triggers_4d7dc0[o->field_50];
        o->state = 0x1c;
        o->field_64 = 0;
    }
    o->direction = objects[id_objects[o->field_50]].direction;
    o->x = objects[id_objects[o->field_50]].x + (o->direction << 22);
    o->y = objects[id_objects[o->field_50]].y + 8*65536;
    if (o->field_60 != triggers_4d7dc0[o->field_50]) {
        o->field_64 = 1;
        o->field_60 = triggers_4d7dc0[o->field_50];
        players[0].start_x = players[0].x;
        players[0].start_y = players[0].y;
        sound_play(o->x, o->y, 0x3b, 0, 0);
    }
    if (o->field_64)
        flags_4b11e0[o->field_50] = 0xff;
    if (level_4d82e0.skip_frame == 0) {
        o->anim = anim_sets[3] + 1;
        o->frame = anims[o->anim].frames[0];
        sprite_draw(o->x, o->y, 3, o->direction, 0, 0, o->frame);
        if (o->field_64) {
            o->anim_frame = (unsigned)game_ticks / 8 % 5 + 1;
            o->frame = anims[o->anim].frames[o->anim_frame];
            sprite_draw(o->x, o->y, 3, o->direction, 0, 0, o->frame);
        }
    }
}

/* 0x405100 (events 37, 41): a pump between two water objects, ids from its
 * tile (6 bits each). Its trigger byte changing flips both waters' fill
 * flag (field_5c); then each tick each water level (field_6c) moves one
 * step towards empty or full (yspeed), with looping sounds 0x39 (pump) and
 * 0x3a (each water still moving), until both are done. */
void obj_405100(int n)
{
    Object *o;
    Object *a;
    Object *b;
    int tx;
    int ty;
    int done_a;
    int done_b;

    o = &objects[n];
    if (o->state == 0) {
        tx = o->x / 0x200000;
        ty = o->y / 0x200000;
        o->field_50 = event_difficulty(tx, ty) + event_param(tx, ty, 0, 6);
        o->xspeed = event_param(tx, ty, 6, 6);
        o->yspeed = event_param(tx, ty, 12, 6);
        if (o->xspeed == o->yspeed)
            error_dialog("pomp at %i,%i heeft 2x zelfde water id", tx, ty);
        o->state = 0x1c;
        o->field_60 = triggers_4d7dc0[o->field_50];
        o->field_64 = 0;
    }
    a = &objects[(unsigned short)water_ids[o->xspeed]];
    b = &objects[(unsigned short)water_ids[o->yspeed]];
    if (triggers_4d7dc0[o->field_50] != o->field_60) {
        a->field_5c = !a->field_5c;
        b->field_5c = !b->field_5c;
        o->field_60 = triggers_4d7dc0[o->field_50];
        o->field_64 = 0x80;
    }
    if (flags_4b11e0[o->field_50] > 0)
        flags_4b11e0[o->field_50]--;
    if (o->field_64 > 0) {
        done_a = 0;
        done_b = 0;
        if (a->field_5c == 0) {
            if (a->field_6c > 0)
                a->field_6c--;
            else
                done_a = 1;
        } else {
            if (a->field_6c < a->yspeed)
                a->field_6c++;
            else
                done_a = 1;
        }
        if (b->field_5c == 0) {
            if (b->field_6c > 0)
                b->field_6c--;
            else
                done_b = 1;
        } else {
            if (b->field_6c < b->yspeed)
                b->field_6c++;
            else
                done_b = 1;
        }
        if (done_a && done_b)
            o->field_64 = 0;
        else {
            o->field_64 = 1;
            o->sound_channel = sound_loop(o->x, o->y, 0x39, 0x80, 0, o->sound_channel);
        }
        if (!done_a)
            a->sound_channel = sound_loop(a->x, a->y, 0x3a, 0x80, 0, a->sound_channel);
        if (!done_b)
            b->sound_channel = sound_loop(b->x, b->y, 0x3a, 0x80, 0, b->sound_channel);
    }
}

/* 0x402db0 (event 58): event 40's movement without the platform: rides
 * sideways when its trigger byte changes (sound first, counter-thrust x4),
 * bobs twice as far, a 4-frame animation of anim set 0xf on layer 9.
 * differs: 7 rows, the look-ahead x in edi and y0 in ebp, the game the other
 * way round (obj_4061c0, the same code, matches). Not moved by: their
 * declaration order, reusing tx/ty, a ternary, x = ...; x -= ..., the
 * declaration count (tools/vc5/declsweep.py). */
void obj_402db0(int n)
{
    Object *o;
    int tx;
    int ty;
    int x;
    int y0;
    int s;

    o = &objects[n];
    if (o->state == 0) {
        tx = o->x / 0x200000;
        ty = o->y / 0x200000;
        o->field_50 = event_difficulty(tx, ty) + event_param(tx, ty, 0, 6);
        o->xspeed = event_param(tx, ty, 6, 3);
        o->yspeed = event_param(tx, ty, 9, 1) * 2 - 1;
        o->field_5c = event_param(tx, ty, 10, 4) << 16;
        o->xspeed += event_param(tx, ty, 14, 3) * 8;
        o->field_6c = o->y;
        o->field_60 = triggers_4d7dc0[o->field_50];
        o->vy = 0;
        o->vx = 0;
        o->state = 0x1c;
        o->field_6c = o->y;
        o->field_70 = 0;
    }
    if (triggers_4d7dc0[o->field_50] != o->field_60) {
        o->state = 8;
        o->field_60 = triggers_4d7dc0[o->field_50];
        o->accel = o->yspeed << 11;
        o->vx = 0;
        o->field_64 = 0;
    }
    if (o->state == 8) {
        o->sound_channel = sound_loop(o->x, o->y, 0x38, 0x80, abs(o->vx) / 64 + 8000,
                                      o->sound_channel);
        s = sign(o->vx);
        if (s != sign(o->accel))
            o->vx += o->accel * 4;
        else {
            o->field_70 = 0;
            o->vx += o->accel;
        }
        if (o->vx > o->field_5c)
            o->vx = o->field_5c;
        else if (o->vx < -o->field_5c)
            o->vx = -o->field_5c;
        o->x += o->vx;
        if (o->field_70 == 0) {
            if (o->vx < 0)
                x = o->x - 80*65536;
            else
                x = o->x + 80*65536;
            y0 = o->y0;
            if (event_get(x >> 21, y0 >> 21) == 0x27 || fn_407990(x, y0)) {
                if (o->vx > 0)
                    o->accel = -abs(o->accel);
                else
                    o->accel = abs(o->accel);
                o->field_70 = 1;
                if (++o->field_64 >= o->xspeed) {
                    o->state = 0x1c;
                    o->field_64 = 0;
                }
            }
        }
    } else {
        if (o->field_70 && (s = sign(o->vx)) != sign(o->accel))
            o->vx += o->accel * 16;
        else {
            o->field_70 = 0;
            o->vx = 0;
        }
        o->x += o->vx;
    }
    o->y = o->field_6c + sine[(game_ticks * 8) & 0x3ff] * 8;
    o->anim = anim_sets[0xf];
    o->frame = anims[o->anim].frames[((unsigned)game_ticks >> 2) & 3];
    sprite_draw(o->x, o->y, 3, 0, 9, 0, o->frame);
}

/* 0x403310 (event 68): something thrown at the player. Sound 2, then it
 * plays anim set 0 + 15 once (a frame every 4 ticks), then flies at where
 * player 0 was (1/64 of the distance a tick, anim 0 + 16) until it hits a
 * solid point (0x407990), then 16 fn_416360 at random offsets of up to 16
 * pixels and it is freed. */
void obj_403310(int n)
{
    Object *o;
    int i;

    o = &objects[n];
    switch (o->state) {
    case 0:
        o->state = 0x1c;
        sound_play(o->x, o->y, 2, 0x100, 0);
    case 0x1c:
        o->anim = anim_sets[0] + 15;
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, o->direction, 9, 0, o->frame);
        o->counter++;
        if ((o->counter & 3) == 0) {
            if (++o->anim_frame >= anims[o->anim].count) {
                o->state = 7;
                o->field_50 = 0;
                o->xspeed = (players[0].x - o->x) / 64;
                o->yspeed = (players[0].y - o->y) / 64;
            }
        }
        break;
    case 7:
        o->x += o->xspeed;
        o->y += o->yspeed;
        if (fn_407990(o->x, o->y))
            o->state = 0xa;
        o->counter++;
        o->anim = anim_sets[0] + 16;
        o->anim_frame = o->counter % anims[o->anim].count;
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, o->direction, 0, 0, o->frame);
        break;
    case 0xa:
        for (i = 0; i < 16; i++)
            fn_416360(o->x + (((rnd() & 0x1f) - 15) << 16), o->y + (((rnd() & 0x1f) - 15) << 16), -1);
        object_free(n);
        break;
    }
}

/* 0x403e40: event 55, an ornament that looks at the player. Parameters: an
 * animation (0 or 1, from anim set 1) and a direction bit. Each tick it
 * animates at a quarter speed and draws a second sprite (anim set 1 + 2)
 * shifted 1/32 of the way to player 0, at most 3 px across and 2 px up or
 * down (SPECULATIVE: an eye or a light following the player). */
void obj_403e40(int n)
{
    Object *o;
    int tx;
    int ty;
    int dx;
    int dy;

    o = &objects[n];
    if (o->state == 0) {
        tx = o->x / (32*65536);
        ty = o->y / (32*65536);
        o->field_50 = event_param(tx, ty, 0, 1);
        o->anim = anim_sets[1] + o->field_50;
        o->frame = anims[o->anim].frames[0];
        o->direction = event_param(tx, ty, 1, 1) * 2 - 1;
        o->state = 0x1c;
    }
    o->counter++;
    if (level_4d82e0.skip_frame == 0) {
        o->anim_frame = (o->counter / 4) % anims[o->anim].count;
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, o->direction, 0, 0, o->frame);
        dx = (players[0].x - o->x) / 32;
        if (dx < -0x30000)
            dx = -0x30000;
        else if (dx > 0x30000)
            dx = 0x30000;
        dy = (players[0].y - o->y) / 32;
        if (dy < -0x20000)
            dy = -0x20000;
        else if (dy > 0x20000)
            dy = 0x20000;
        sprite_draw(o->x + dx, o->y + dy, 3, o->direction, 0, 0, anims[anim_sets[1] + 2].frames[0]);
    }
}

/* one more declaration keeps obj_4029f0 at 6 rows (declsweep: 94 at 0 and
 * 8 extra, 6 at 1-7); the count moved when obj_401f50 got its `draw:` label */
void obj_4029f0(int n);


/* 0x406f10: events 60, 62, 63 and 69, pickups. State 0x1c bobs on the sine
 * (8 * sine, one frame per 8 ticks); the player's touch (0x40bd00) counts it
 * and sets state 0x1f, in which it flies over 64 ticks from where it was
 * created to a corner of the screen, one per event, then frees itself. */
void obj_406f10(int n)
{
    extern int screen_height;            /* 0x4db258 */
    Object *o;
    int tx;
    int ty;

    o = &objects[n];
    switch (o->state) {
    case 0x1f:
        if (o->event == 0x3c) {
            tx = players[0].view_x + 32*65536;
            ty = ((screen_height - 32) << 16) + players[0].view_y;
            o->anim = anim_set_4a7754 + 9;
        } else if (o->event == 0x3e) {
            tx = players[0].view_x + 32*65536;
            ty = players[0].view_y + 32*65536;
            o->anim = anim_set_4a7754 + 11;
        } else if (o->event == 0x3f) {
            tx = ((screen_width - 32) << 16) + players[0].view_x;
            ty = ((screen_height - 32) << 16) + players[0].view_y;
            o->anim = anim_set_4a7754 + 10;
        } else if (o->event == 0x45) {
            tx = ((screen_width - 32) << 16) + players[0].view_x;
            ty = players[0].view_y + 32*65536;
            o->anim = anim_set_4a7754 + 8;
        }
        o->x = tx / 64 * o->field_50 + o->x0 / 64 * (64 - o->field_50);
        o->y = ty / 64 * o->field_50 + o->y0 / 64 * (64 - o->field_50);
        o->counter++;
        o->anim_frame = (o->counter / 4) % anims[o->anim].count;
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 2, o->direction, 9, 0, o->frame);
        if (++o->field_50 > 60)
            object_free(n);
        break;
    case 0x1c:
        o->y = o->y0 + sine[(game_ticks * 4) & 0x3ff] * 8;
        if ((game_ticks & 7) == 0) {
            if (++o->anim_frame >= anims[o->anim].count)
                o->anim_frame = 0;
        }
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, 0, 0, 0, o->frame);
        break;
    case 0:
        o->state = 0x1c;
        o->field_50 = 0;
        break;
    }
}

void fn_402940(int n);                  /* 0x402940 */

/* 0x405aa0: event 47, a conveyor belt. Parameters: trigger id (+ the
 * difficulty), speed (signed 5 bits), length in middle pieces (4 bits),
 * run time in units of 70 ticks (5 bits). When its trigger byte changes it
 * runs for that time, speeding up over the first 128 ticks and slowing
 * down over the last 128; the speed turns its animation counter and sets
 * the sound's pitch (22050 at full speed, at the listener when player 0
 * stands on it), and player 0 standing on it gets speed << 16 in
 * field_174. It is drawn as an end, the middle pieces and the other end
 * (anim set 2 + 0, 1, 2) and is a platform (fn_40b800) as wide as that.
 * Matching: field_5c - t written twice, not kept in a local (36 rows with
 * one: the local takes a register of its own and moves t and speed). */
void obj_405aa0(int n)
{
    Object *o;
    int tx;
    int ty;
    int t;
    int speed;
    int freq;
    int x;
    int y;
    int i;

    o = &objects[n];
    if (o->state == 0) {
        tx = o->x / (32*65536);
        ty = o->y / (32*65536);
        o->field_50 = event_difficulty(tx, ty) + event_param(tx, ty, 0, 6);
        o->vx = event_param(tx, ty, 6, -5);
        o->xspeed = event_param(tx, ty, 11, 4);
        o->field_5c = event_param(tx, ty, 15, 5) * 70;
        o->state = 0x1c;
        o->field_60 = (o->xspeed + 2) * 64;
        o->y -= 7*65536;
        o->field_64 = triggers_4d7dc0[o->field_50];
    }
    if (o->field_64 != triggers_4d7dc0[o->field_50]) {
        o->field_64 = triggers_4d7dc0[o->field_50];
        o->field_68 = o->field_5c;
    }
    if (o->field_68 > 0) {
        t = --o->field_68;
        if (t < 128) {
            speed = o->vx * t / 128;
            freq = t * 22050 / 128;
        } else if (t > o->field_5c - 128) {
            speed = o->vx * (o->field_5c - t) / 128;
            freq = (o->field_5c - t) * 22050 / 128;
        } else {
            speed = o->vx;
            freq = 22050;
        }
        if (players[0].standing_on == n)
            o->sound_channel = sound_loop(0, 0, 8, 0x40, freq, o->sound_channel);
        else
            o->sound_channel = sound_loop(o->x, o->y, 8, 0x80, freq, o->sound_channel);
        if (speed != 0) {
            o->counter -= speed;
            if (o->counter < 0)
                o->counter += 6300;
        }
    }
    o->anim_frame = o->counter / 7 % 3;
    x = o->x - 15*65536;
    y = o->y - 8*65536;
    o->anim = anim_sets[2];
    o->frame = anims[o->anim].frames[o->anim_frame];
    sprite_draw(x, y, 3, 0, 0, 0, o->frame);
    x += 62*65536;
    for (i = 0; i < o->xspeed; i++) {
        o->anim = anim_sets[2] + 1;
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(x, y, 3, 0, 0, 0, o->frame);
        x += 63*65536;
    }
    o->anim = anim_sets[2] + 2;
    o->frame = anims[o->anim].frames[o->anim_frame];
    sprite_draw(x, y, 3, 0, 0, 0, o->frame);
    fn_40b800(n, o->x, o->y, o->field_60 - 16, 14, 1);
    if (players[0].standing_on == n && o->field_68 > 0)
        players[0].field_174 = speed << 16;
}

/* 0x406890: event 33, a charger. Parameters: id (6 bits, + the
 * difficulty), direction (1 bit). It registers in id_objects[id]. Its
 * level is flags_4b11e0[id], which drops by one every 4 ticks. In its rest
 * state it draws its base (anim set 3), a lamp (anim set 13 + 4 when
 * empty, else + 6, or + 0x3f while object_4c1408 is set), and while
 * charged an animation running faster the higher the level and a bar of
 * frame 24 cut to (256 - level) / 256 of its height. State 0x10 (set from
 * outside) runs 34 ticks of an animation, then fills the level (0xff),
 * steps trigger id and goes to state 8; in state 8 something (anim set 13
 * + 4, 3 or 2) flies from it towards player 0 on a sine arc over 54 ticks,
 * with sound 0x20 at tick 4, then it is back at rest.
 * differs: 22 rows, registers in two draws: in the counter >= 0x22 branch
 * the game loads o->x before the direction for the lamp's x (so both
 * branches end in `push ecx` and share the call), and in the last draw it
 * loads the frame before the other arguments. From 24: (sine + 0x3e00) *
 * 128, not << 7 (VC5 distributes the shift). Not moved by: 7 spellings of
 * the lamp's x, a ternary or a frame local there, i as int, a frame local
 * in the last draw, the declaration count, 30 positions (placesweep). */
void obj_406890(int n)
{
    extern unsigned int frame_count;    /* 0x4d58e8: one per frame drawn */
    Object *o;
    int tx;
    int ty;
    int v;
    int a;
    int f;
    int t;
    int x;
    int y;
    unsigned int i;

    o = &objects[n];
    if (o->state == 0) {
        tx = o->x / (32*65536);
        ty = o->y / (32*65536);
        o->field_50 = event_difficulty(tx, ty) + event_param(tx, ty, 0, 6);
        o->direction = event_param(tx, ty, 6, 1) * 2 - 1;
        id_objects[o->field_50] = n;
        flags_4b11e0[o->field_50] = 0;
        o->y += 11*65536;
        o->state = 0x1c;
        o->field_3e = 0;
    }
    if (flags_4b11e0[o->field_50] > 0 && (game_ticks & 3) == 0)
        flags_4b11e0[o->field_50]--;
    v = flags_4b11e0[o->field_50];
    if (o->state == 0x10 && o->counter >= 0x22) {
        flags_4b11e0[o->field_50] = 0xff;
        triggers_4d7dc0[o->field_50]++;
        o->state = 8;
    }
    if (o->state != 8 && o->state != 0x10) {
        o->anim = anim_sets[3];
        o->frame = anims[o->anim].frames[0];
        sprite_draw(o->x, o->y, 3, o->direction, 0, 0, o->frame);
        if (v <= 0)
            a = anim_sets[13] + 4;
        else if (object_4c1408)
            a = anim_sets[13] + 0x3f;
        else
            a = anim_sets[13] + 6;
        sprite_draw(o->x - (o->direction << 20), o->y - 31*65536, 3, 0, 0, 0, anims[a].frames[0]);
        if (v > 0 && level_4d82e0.skip_frame == 0) {
            sprite_draw(o->x, o->y, 3, o->direction, 0, 0,
                        anims[o->anim].frames[(unsigned)(game_ticks << 9) / (0x1100 - v * 16) % 6 + 18]);
            f = anims[o->anim].frames[24];
            sprite_draw(o->x, o->y, 3, o->direction, 8, frames_481f80[f].height * (256 - v) / 256, f);
        }
        return;
    }
    if (o->counter < 0) {
        o->anim = anim_sets[3];
        o->frame = anims[o->anim].frames[0];
        sprite_draw(o->x, o->y, 3, o->direction, 0, 0, o->frame);
        sprite_draw(o->x - (o->direction << 20), o->y - 31*65536, 3, 0, 0, 0, anims[anim_sets[13] + 4].frames[0]);
    } else {
        if (o->counter < 0x22) {
            o->anim = anim_sets[3];
            o->frame = anims[o->anim].frames[o->counter / 2];
            sprite_draw(o->x, o->y, 3, o->direction, 0, 0, o->frame);
        } else {
            o->anim = anim_sets[3];
            o->frame = anims[o->anim].frames[0];
            sprite_draw(o->x, o->y, 3, o->direction, 0, 0, o->frame);
            if (object_4c1408)
                a = anim_sets[13] + 0x3f;
            else
                a = anim_sets[13] + 6;
            sprite_draw(o->x - (o->direction << 20), o->y - 31*65536, 3, 0, 0, 0, anims[a].frames[0]);
        }
        t = o->counter;
        x = o->x - (o->direction << 20);
        x += (players[0].x - x) * t / 54;
        y = o->y - (sine[((t << 9) / 64) & 0x3ff] + 0x3e00) * 128;
        if (t < 4) {
            a = anim_sets[13] + 4;
            i = 0;
        } else if (t < 16) {
            a = anim_sets[13] + 3;
            i = frame_count % anims[a].count;
        } else {
            a = anim_sets[13] + 2;
            i = (frame_count >> 2) % anims[a].count;
        }
        sprite_draw(x, y, 3, o->direction, 0, 0, anims[a].frames[i]);
    }
    if (++o->counter == 4)
        sound_play(0, 0, 0x20, 0, 0);
    if (o->counter >= 0x36) {
        o->counter = 0;
        o->state = 0x1c;
    }
}

/* 0x403580 (event 56): the boss. See findings/objects.md. field_70 counts
 * the trigger bytes 0-3 that are set (recounted every tick); yspeed (0x58)
 * cycles its idle attacks, field_5c and field_50 count repeats, field_6c
 * the hit animations.
 * differs: 21 rows, registers: in state 0x1d the game keeps field_74 in ecx
 * and a in eax (ours swaps them) and loads the frame before o->x, o->y;
 * `--o->field_6c` is in edx, ours ecx. From 77: anim stored before
 * field_6c in every branch (51), objmatch --diff comparing switch tables as
 * words (21). Not moved by: 15 spellings (inline anims, an Anim pointer, a
 * field_74 local, !, +=, separate locals per case, local order, unsigned
 * a), the declaration count, 30 positions (placesweep). */
void obj_403580(int n)
{
    extern unsigned int frame_count;    /* 0x4d58e8 */
    Object *o;
    int i;
    int dx;
    int dy;
    int a;

    o = &objects[n];
    o->field_70 = 0;
    for (i = 0; i < 4; i++)
        if (triggers_4d7dc0[i])
            o->field_70++;
    switch (o->state) {
    case 0:
        o->state = 0x1c;
        o->y -= 32*65536;
        o->x += 15*65536;
        players[0].field_140 = 0;
        players[0].batteries = 0;
        object_4c1408 = n;
        break;
    case 0x1c:
        sprite_draw(o->x, o->y, 3, 0, 0, 0, anims[anim_sets[0] + 1].frames[0]);
        dx = (players[0].x - o->x) / 0x100000;
        if (dx < -4)
            dx = -4;
        else if (dx > 4)
            dx = 4;
        dy = (players[0].y - o->y + 32*65536) / 0x100000;
        if (dy < -4)
            dy = -4;
        else if (dy > 4)
            dy = 4;
        sprite_draw(o->x + (dx << 16), o->y + (dy << 16), 3, 0, 0, 0, anims[anim_sets[0] + 7].frames[0]);
        o->anim = anim_sets[0] + 1;
        o->frame = anims[o->anim].frames[1];
        sprite_draw(o->x, o->y, 3, 0, 0, 0, o->frame);
        if (++o->counter > 0x46) {
            o->counter = 0;
            o->anim_frame = 0;
            o->yspeed = (o->yspeed + 1) & 3;
            switch (o->yspeed) {
            case 0:
            case 2:
                o->state = 7;
                o->field_50 = rnd() & 3;
                break;
            case 1:
                o->anim = anim_sets[0] + 2;
                o->state = 0x1f;
                o->field_5c = (rnd() & 3) + 2;
                break;
            case 3:
                o->anim = anim_sets[0] + 3;
                o->state = 0x1f;
                o->field_5c = (rnd() & 3) + 2;
                break;
            }
        }
        break;
    case 0x1f:
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, 0, 0, 0, o->frame);
        if (++o->counter > 5) {
            o->anim_frame++;
            o->counter = 0;
            if (o->anim_frame >= anims[o->anim].count) {
                o->anim_frame = 0;
                if (--o->field_5c < 0)
                    o->state = 0x1c;
            }
        }
        break;
    case 7:
        o->anim = anim_sets[0] + 14;
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, 0, 0, 0, o->frame);
        if (++o->counter > 4) {
            o->counter = 0;
            if (++o->anim_frame == 10) {
                sound_play(o->x, o->y, 1, 0x80, 0);
                object_create(o->x, o->y - 100*65536, 0x44, n);
                if (--o->field_50 >= 0) {
                    o->anim_frame = 9;
                    o->counter = -10;
                }
            } else if (o->anim_frame >= anims[o->anim].count)
                o->state = 0x1c;
        }
        break;
    case 16:
        if (o->field_70 == 1)
            sound_play(0, 0, 4, 0x80, 0);
        else if (o->field_70 == 2)
            sound_play(0, 0, 5, 0x80, 0);
        else if (o->field_70 >= 3)
            sound_play(0, 0, 6, 0x80, 0);
        o->state = 14;
        /* fall through */
    case 14:
        o->anim_frame = frame_count & 1;
        o->anim = anim_sets[0] + 6;
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, 0, 0, 0, o->frame);
        for (i = 0; i < 4; i++) {
            if (flags_4b11e0[i] >= 7)
                flags_4b11e0[i] -= 7;
            else
                flags_4b11e0[i] = 0;
        }
        if (++o->counter > o->field_70 * 70 / 2) {
            o->state = 0x1d;
            o->anim_frame = 0;
            o->counter = 0;
            if (o->field_70 == 1) {
                o->anim = anim_sets[0] + 11;
                o->field_6c = 3;
            } else if (o->field_70 == 2) {
                o->anim = anim_sets[0] + 12;
                o->field_6c = 3;
            } else if (o->field_70 >= 3) {
                o->field_3e = -1;
                o->anim = anim_sets[0] + 5;
                o->field_6c = 6;
            }
        }
        o->direction = 1;
        break;
    case 0x1d:
        if (o->anim == anim_sets[0] + 13 && o->anim_frame != 0) {
            o->frame = anims[o->anim].frames[0];
            sprite_draw(o->x, o->y, 3, 0, 0, 0, o->frame);
        }
        if (o->field_74 != 0) {
            a = anim_sets[0] + 18;
            if ((game_ticks & 3) == 0)
                o->field_74++;
            if (o->field_74 < anims[a].count + 1) {
                sprite_draw(o->x, o->y - 100*65536, 3, 0, 0, 0, anims[a].frames[o->field_74 - 1]);
                o->anim = anim_sets[0];
                o->anim_frame = anims[o->anim].count - 1;
            } else {
                o->field_74 = 0;
                o->direction = -1;
                o->anim = anim_sets[0];
                o->anim_frame = anims[o->anim].count - 2;
            }
        }
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, 0, 0, 0, o->frame);
        if ((++o->counter & 3) == 0) {
            o->anim_frame += o->direction;
            if (o->anim_frame < 0) {
                o->anim_frame = 0;
                o->state = 0x1c;
                o->counter = 0;
            } else if (o->anim_frame >= anims[o->anim].count) {
                if (o->anim == anim_sets[0]) {
                    if (o->field_74 == 0)
                        o->field_74 = 1;
                } else {
                    o->anim_frame = 0;
                    if (--o->field_6c <= 0) {
                        if (o->field_70 == 1) {
                            if (o->anim == anim_sets[0] + 11) {
                                o->anim = anim_sets[0] + 12;
                                o->field_6c = 3;
                            } else if (o->anim == anim_sets[0] + 12) {
                                o->anim = anim_sets[0] + 13;
                                o->field_6c = 3;
                            } else {
                                o->state = 0x1c;
                                o->counter = 0;
                            }
                        } else if (o->field_70 == 2) {
                            if (o->anim == anim_sets[0] + 12) {
                                o->anim = anim_sets[0];
                                o->field_6c = 1;
                            } else if (o->anim == anim_sets[0]) {
                                o->anim = anim_sets[0] + 13;
                                o->field_6c = 1;
                            } else {
                                o->state = 0x1c;
                                o->counter = 0;
                            }
                        } else if (o->field_70 >= 3) {
                            o->state = 3;
                            o->field_70 = 0;
                            sound_play(0, 0, 0, 0x80, 0);
                        }
                    }
                }
            }
        }
        break;
    case 3:
        o->anim = anim_sets[0] + 4;
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, 0, 0, 0, o->frame);
        if ((++o->counter & 3) == 0) {
            if (++o->anim_frame == 4 && o->field_70 == 0) {
                o->field_70 = 1;
                for (i = 0; i < 64; i++)
                    fn_416360(o->x + (((rnd() & 0xff) - 0x7f) << 16), o->y + ((rnd() & 0x1f) << 16), -1);
            } else if (o->anim_frame >= anims[o->anim].count)
                o->anim_frame = anims[o->anim].count - 1;
        }
        if (o->counter > 0x8c) {
            a = o->counter - 0x8c;
            if (a < 0x1e)
                a = a * a << 14;
            else {
                a = 0xe10000;
                o->counter = 0x230;
            }
            sprite_draw(320*65536, a, 3, 0, 9, 0, anims[anim_sets[0] + 17].frames[0]);
        }
        break;
    }
}

extern int anim_base_4a7750;            /* 0x4a7750 */

/* 0x404250 (event 52): event 51's creature (obj_401f50) with its own anim
 * base 0x4a7750 and a second walk: in state 5 it walks (vx 0x100000, a step
 * every 7 ticks); with the player within 64 pixels in y and 400 ahead it goes
 * to state 0x1b, a slower walk (vx 0xe0000, a step every 4 ticks) with
 * looping sound 9. No water test while walking. The lunge (state 6, anim +3)
 * takes 1400 off players[0].field_060 (event 51: 700) and calls
 * fn_409880(players, 0x18, 0) (event 51: 0x17); its sounds are 9 and
 * 0xa/0xb (event 51: 0x3f, 0x40/0x41). Same case order as event 51 (jump
 * table 0x404c08, byte index 0x404c38). */
void obj_404250(int n)
{
    Object *o;
    int ahead;
    int every;

    o = &objects[n];
    switch (o->state) {
    case 0:                                         /* 0x404287 */
        if (event_param(o->x / 0x200000, o->y / 0x200000, 0, 1) != 0) {
            o->state = 0x24;
            o->anim = (unsigned short)(anim_base_4a7750 + 1);
            o->counter = 0;
            o->y += 8*65536;
            return;
        }
        o->anim_frame = 0;
        o->anim = (unsigned short)(anim_base_4a7750 + 7);
        o->frame = anims[o->anim].frames[0];
        fn_4083b0(n);
        o->state = 5;
        o->vy = 0;
        o->direction = 1;
        return;
    case 0x24:                                      /* 0x404316: waiting, before waking up */
        o->counter++;
        if (o->counter > 7) {
            o->counter = 0;
            o->anim_frame++;
            if (o->anim_frame >= anims[o->anim].count)
                o->anim_frame = 0;
        }
        o->frame = anims[o->anim].frames[o->anim_frame];
        object_draw(n);
        if (players[0].field_060 <= 0)
            return;
        if (object_nearest_player(n, 0x10000) != 0)
            return;
        o->anim = (unsigned short)(anim_base_4a7750 + 2);
        o->state = 0x13;
        o->field_50 = 0;
        o->counter = 0;
        return;

    case 0x13:                                      /* 0x4043af */
        o->counter++;
        if (o->field_50 == 0) {
            if (o->counter > 4) {
                o->counter = 0;
                o->anim_frame++;
                if (o->anim_frame >= anims[o->anim].count) {
                    o->anim_frame = 0;
                    o->anim = (unsigned short)anim_base_4a7750;
                    o->field_50 = 1;
                    o->vy = 0;
                }
            }
        } else {
            o->vy += 0x4000;
            o->y += o->vy;
            if (o->vy > 0x60000)
                o->vy = 0x60000;
            if (fn_407990(o->x, o->y + 0x140000) != 0) {
                o->anim = (unsigned short)(anim_base_4a7750 + 7);
                fn_4083b0(n);
                o->state = 5;
                o->vy = 0;
                o->anim_frame = 0;
                o->vx = 0x100000;
                if (players[0].x < o->x)
                    o->direction = -1;
                else
                    o->direction = 1;
            }
        }
        o->frame = anims[o->anim].frames[o->anim_frame];
        object_draw(n);
        return;
    case 5:                                         /* 0x4044b0: walking */
    case 0x1b:                                      /* walking, slower, with a sound */
        if (o->state == 5) {
            o->anim = (unsigned short)(anim_base_4a7750 + 7);
            o->vx = 0x100000;
            every = 6;
        } else {
            o->anim = (unsigned short)(anim_base_4a7750 + 6);
            o->vx = 0xe0000;
            every = 3;
            o->sound_channel = (unsigned char)sound_loop(o->x, o->y, 9, 0x80, 0, o->sound_channel);
        }
        o->counter++;
        if (o->counter > every) {
            o->anim_frame++;
            o->counter = 0;
            o->x += o->direction * o->vx;
        }
        ahead = fn_407990(o->x + (o->direction * 3 << 20), o->y);
        every = fn_407990(o->x + (o->direction << 21),
                          o->y + ((frames_481f80[o->frame].field_0a
                                    - frames_481f80[o->frame].field_06) << 16));
        if (every == 0 || ahead != 0)
            o->direction = (char)-o->direction;
        if (players[0].field_060 <= 0)
            o->state = 5;
        else if (players[0].y > o->y - 64*65536 && players[0].y < o->y + 64*65536) {
            if ((o->direction > 0 && players[0].x > o->x
                 && players[0].x < o->x + 400*65536)
                || (o->direction < 0 && players[0].x < o->x
                    && players[0].x > o->x - 400*65536))
                o->state = 0x1b;
            else
                o->state = 5;
            if (players[0].field_10c == 0 && players[0].field_154 == 0
                && ((o->direction > 0 && players[0].x > o->x
                     && players[0].x < o->x + 160*65536)
                    || (o->direction < 0 && players[0].x < o->x
                        && players[0].x > o->x - 160*65536))) {
                o->state = 6;
                o->vy = -0x60000;
                o->anim_frame = 0;
                o->anim = (unsigned short)(anim_base_4a7750 + 3);
                o->vx = (players[0].x - o->x) / ((int)anims[o->anim].count << 2);
                if (o->vx > 0x60000)
                    o->vx = 0x60000;
                else if (o->vx < -0x60000)
                    o->vx = -0x60000;
            }
        }
        if (o->anim_frame >= anims[o->anim].count)
            o->anim_frame = 0;
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, -o->direction, 0, 0, o->frame);
        break;
    case 6:                                         /* 0x4046d5: lunging */
        o->sound_channel = (unsigned char)sound_loop(o->x, o->y, 9, 0x80, 0, o->sound_channel);
        o->counter++;
        if (o->counter > 4) {
            o->counter = 0;
            o->anim_frame++;
        }
        if (fn_407990(o->x + (o->direction * 3 << 20), o->y) != 0)
            o->vx = 0;
        o->x += o->vx;
        o->y += o->vy;
        o->vy += 0x4000;
        o->field_6c = object_box_at(o->x, o->y);
        if (o->field_6c != 0) {
            o->state = 3;
            o->anim = (unsigned short)(anim_base_4a7750 + 5);
            o->anim_frame = 0;
            o->counter = 0;
            o->frame = anims[o->anim].frames[0];
        } else if (o->anim_frame == (int)anims[o->anim].count - 2) {
            if (object_nearest_player(n, 0x1000) < 0 || players[0].field_10c != 0
                || players[0].field_154 != 0)
                o->state = 0x14;
        }
        if (o->anim_frame < anims[o->anim].count) {
            o->frame = anims[o->anim].frames[o->anim_frame];
            sprite_draw(o->x, o->y, 3, -o->direction, 0, 0, o->frame);
            break;
        }
        o->anim_frame = 0;
        o->state = 0x1d;
        players[0].field_154 = n;
        players[0].xspeed = 0;
        players[0].field_01c = 0;
        players[0].yspeed = 0;
        players[0].field_10c = 0;
        players[0].field_060 -= 1400;
        fn_409880(&players[0], 0x18, 0);
        o->frame = 0;
        return;
    case 0x1d:                                      /* 0x404842: holding the player */
        if (players[0].field_154 != 0)
            return;
        o->vy = 0;
        o->vx = 0;
        o->state = 0x20;
        o->anim = (unsigned short)anim_base_4a7750;
        o->anim_frame = 0;
        o->counter = 0;
        o->field_50 = 0;
        o->frame = anims[o->anim].frames[0];
        return;
    case 0x20:                                      /* 0x404887: carrying the player down */
        o->counter++;
        if (o->field_50 == 0) {
            if (o->counter > 4) {
                o->counter = 0;
                o->anim_frame++;
                if (o->anim_frame >= anims[o->anim].count) {
                    o->anim_frame = 0;
                    o->anim = (unsigned short)anim_base_4a7750;
                    o->field_50 = 1;
                    o->vy = 0;
                }
            }
        } else {
            o->vy += 0x4000;
            o->y += o->vy;
            if (o->vy > 0x60000)
                o->vy = 0x60000;
            if (fn_407990(o->x, o->y + 0x140000) != 0) {
                o->anim = (unsigned short)(anim_base_4a7750 + 5);
                fn_4083b0(n);
                o->state = 0x1c;
                o->vy = 0;
                o->anim_frame = 0;
            }
        }
        o->frame = anims[o->anim].frames[o->anim_frame];
        object_draw(n);
        return;
    case 0x1c:                                      /* 0x404966 */
        o->counter++;
        if (o->counter > 4) {
            o->counter = 0;
            o->anim_frame++;
            if (o->anim_frame == 1)
                sound_play(o->x, o->y, 0xa, 0, 0);
            else if (o->anim_frame == 0xa)
                sound_play(o->x, o->y, 0xb, 0, 0);
        }
        if (o->anim_frame >= anims[o->anim].count) {
            o->field_50++;
            if (o->field_50 > 0x23) {
                o->anim_frame = 0;
                o->state = 5;
                o->anim = (unsigned short)(anim_base_4a7750 + 7);
                o->counter = 0;
            } else {
                o->anim_frame = (char)((unsigned char)anims[o->anim].count - 1);
            }
        }
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, -o->direction, 0, 0, o->frame);
        break;
    case 0x14:                                      /* 0x404a0a: falling to the player */
        if (fn_407990(o->x + (o->direction * 3 << 20), o->y) != 0)
            o->vx = 0;
        o->x += o->vx;
        o->y += o->vy;
        o->vy += 0x4000;
        if (o->vy > 0x60000)
            o->vy = 0x60000;
        o->field_6c = object_box_at(o->x, o->y);
        if (o->field_6c != 0) {
            o->state = 3;
            o->anim = (unsigned short)(anim_base_4a7750 + 5);
            o->anim_frame = 0;
            o->counter = 0;
            o->frame = anims[o->anim].frames[0];
        } else if (fn_407990(o->x + (o->direction * 5 << 18), o->y + 0x140000) != 0) {
            o->anim = (unsigned short)(anim_base_4a7750 + 7);
            fn_4083b0(n);
            o->state = 5;
            o->vy = 0;
            o->anim_frame = 0;
            o->vx = 0x100000;
            if (players[0].x < o->x)
                o->direction = -1;
            else
                o->direction = 1;
        }
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, -o->direction, 0, 0, o->frame);
        break;
    case 3:                                         /* 0x404b3c: in water */
        o->y = objects[o->field_6c].y;
        o->counter++;
        if (o->counter > 4) {
            o->anim_frame++;
            o->counter = 0;
            if (o->anim_frame == 8)
                sound_play(o->x, o->y, 0x16, 0x20, 0);
        }
        if (o->anim_frame >= anims[o->anim].count) {
            o->anim_frame = (char)((unsigned char)anims[o->anim].count - 1);
            o->frame = anims[o->anim].frames[o->anim_frame];
            fn_416850(n, 2);
            object_free(n);
            return;
        }
        o->frame = anims[o->anim].frames[o->anim_frame];
        sprite_draw(o->x, o->y, 3, -o->direction, 0, 0, o->frame);
        break;
    }
}

/* 0x426fb0: name of a video mode choice for the "Could not set video mode
 * (x, y) with %s" error (0x40edb0: the mode struct's driver byte at +0x1c).
 * 0 "Any compatible mode", 1 "Any windowed mode", 2 "Any fullscreen mode",
 * 4 "Window (DIB)", 5 "DirectDraw"; 3 and anything above 5: 0. Jump table
 * 0x426fe4, slots in value order, case bodies in source order 0, 1, 2,
 * default, 4, 5 (the default's body sits between case 2's and case 4's). */
const char *video_driver_name(int driver)
{
    switch (driver) {
    case 0:
        return "Any compatible mode";
    case 1:
        return "Any windowed mode";
    case 2:
        return "Any fullscreen mode";
    default:
        return 0;
    case 4:
        return "Window (DIB)";
    case 5:
        return "DirectDraw";
    }
}

/* 0x4161b0: spawn a type-3 particle in slots near (x, y) */
void fn_4161b0(int x, int y)
{
    int i;
    Slot *s;

    i = slots_advance();
    if (i < 512) {
        s = &slots[i];
        s->x = x + (rnd() & 0x7fff) * 2 - 0x7ffe;
        s->y = y - (rnd() & 0x7fff) * 2;
        s->field_15 = (char)(rnd() & 3);
        s->field_16 = 1;
        s->used = 3;
        s->field_17 = 0x47;
    }
}

int __fastcall fn_427b80(void *p, unsigned char flag);  /* 0x427b80 */

/* 0x427b60: calls fn_427b80(p, video_system == 5) */
int fn_427b60(void *p)
{
    return fn_427b80(p, video_system == 5);
}

int fn_407cc0(Player *p, Object *o);                    /* 0x407cc0 */
int fn_40bd00(int n, int a, int b);                     /* 0x40bd00 */

/* 0x4029f0: event 44, a lift. Parameters: trigger id (+ the difficulty),
 * start and end phase (bits 6 and 8, 0 or 512), speed (bits 9-11, * 2),
 * run length (bits 12-17, in 1024 steps). The phase (counter, 0..1023)
 * moves the platform along a triangle wave, 10000/65536 px per step, up
 * to 80 px above y0 at phase 0. A change of its trigger byte starts a run;
 * while it runs it loops sample 0x37 and the player standing on it is
 * lifted. Drawn with anim set 26: the cage (frame 2, or a short animation
 * through field_64) and a fixed part at (x0, y0 - 10 px).
 * Placed here: it needs 184 to 440 more symbols before it than it had next to
 * its twin obj_405db0 (MATCHING.md on symbol numbers). */
void obj_4029f0(int n)
{
    Object *o;
    int tx;
    int ty;
    int k;

    o = &objects[n];
    if (o->state == 0) {
        tx = o->x / (32*65536);
        ty = o->y / (32*65536);
        o->field_50 = event_difficulty(tx, ty) + event_param(tx, ty, 0, 6);
        o->xspeed = event_param(tx, ty, 6, 1) << 9;
        o->yspeed = event_param(tx, ty, 8, 1) << 9;
        o->field_5c = event_param(tx, ty, 9, 3) * 2;
        o->field_60 = event_param(tx, ty, 12, 6);
        o->field_64 = 0;
        o->anim = anim_sets[26];
        o->counter = o->xspeed;
        o->state = 0x1c;
        k = o->counter;
        if (k > 0x1ff)
            o->y = o->y0 + (1024 - k) * 10000 - 80*65536;
        else
            o->y = o->y0 + k * 10000 - 80*65536;
        o->field_70 = triggers_4d7dc0[o->field_50];
    }
    o->frame = anims[o->anim].frames[2];
    if (o->field_70 != triggers_4d7dc0[o->field_50]) {
        o->field_70 = triggers_4d7dc0[o->field_50];
        o->field_6c = (o->field_60 << 10) - o->yspeed + o->counter;
    }
    if (o->field_6c > 0) {
        o->sound_channel = sound_loop(o->x, o->y, 0x37, 0, 0, o->sound_channel);
        o->field_6c -= abs(o->field_5c);
        if (o->field_6c < 0)
            o->counter = o->yspeed;
        else
            o->counter = (o->field_5c + o->counter) & 0x3ff;
        if (o->counter < o->field_5c && players[0].standing_on == n) {
            players[0].yspeed = -8*65536;
            players[0].y -= 4*65536;
            if (players[0].field_10c == 0 && players[0].field_150 == 0)
                if (players[0].xdir)
                    fn_409880(&players[0], 0x2b, 0);
                else
                    fn_409880(&players[0], 0x49, 0);
        }
        if (o->counter > 0x1ff) {
            o->vy = -4*65536;
            o->y = o->y0 + (1024 - o->counter) * 10000 - 80*65536;
        } else {
            k = o->counter;
            o->y = o->y0 + k * 10000 - 80*65536;
            if (o->counter > 0x1e0 && o->field_64 == 0)
                o->field_64 = -1;
            if (o->counter > 200) {
                o->vy = 4*65536;
                fn_402940(n);
            } else
                o->vy = 0;
        }
    } else
        o->vy = 0;
    if (players[0].field_150 == n && players[0].standing_on != n && o->counter < 400
            && players[0].field_03c < 4)
        players[0].field_03c = o->counter * 2 / 200;
    if (o->field_64 < 0) {
        o->field_64--;
        k = o->field_64 / 4 + 2;
        if (k <= 0)
            k = -2 - o->field_64 / 4;
        if (k > 2) {
            k = 2;
            o->field_64 = 0;
        }
        o->frame = anims[o->anim].frames[k];
    } else if (o->field_64 > 0) {
        o->field_64++;
        k = o->field_64 / 4 + 2;
        if (k > 4)
            k = 8 - k;
        if (k < 2) {
            k = 2;
            o->field_64 = 0;
        }
        o->frame = anims[o->anim].frames[k];
    } else
        o->frame = anims[o->anim].frames[2];
    sprite_draw(o->x, o->y, 3, 0, 0, 0, o->frame);
    sprite_draw(o->x0, o->y0 - 10*65536, 3, 0, 9, 0, anims[o->anim].frames[7]);
    fn_40b800(n, o->x - 25*65536, o->y - 37*65536, 50, 100, 1);
}
/* 0x40be70: if player 0 overlaps objects[n] (> 7), trigger touch 0x40bd00 */
void fn_40be70(int n)
{
    if (fn_407cc0(&players[0], &objects[n]) > 7)
        fn_40bd00(n, 0, 0);
}

extern unsigned char rnd_seed_table[];                  /* 0x44b8b0 */

/* 0x423bb0: seed the RNG ring from the 256-byte table at 0x44b8b0 */
void rnd_seed(int seed)
{
    int i;

    for (i = 0; i < 0x104; i++)
        rnd_table[i] = rnd_seed_table[(i + seed) & 0xff];
    rnd_index = seed & 0xff;
}

extern int win_border_w;                                /* 0x452c60 */
extern int win_border_h;                                /* 0x452c64 */
extern char flag_4548b0;                                /* 0x4548b0 */

/* 0x41fc90: compute window border/chrome width and height via GetSystemMetrics */
void fn_41fc90(void)
{
    win_border_w = GetSystemMetrics(SM_CXFRAME) * 2 + 5;
    win_border_h = GetSystemMetrics(SM_CYFRAME) * 2 + GetSystemMetrics(SM_CYCAPTION) + 5;
    if (!flag_4548b0)
        win_border_h += GetSystemMetrics(SM_CYMENU);
}

/* 0x428390: unlink n from list_4548f8 */
void list_remove_4548f8(ListNode *n)
{
    if (n == list_4548f8) {
        list_4548f8 = n->next;
        if (list_4548f8)
            list_4548f8->prev = 0;
    } else {
        n->prev->next = n->next;
        if (n->next)
            n->next->prev = n->prev;
    }
}

/* 0x42aec0: file size via SetFilePointer (save pos, seek end, restore pos) */
DWORD file_size(File *f)
{
    DWORD pos;
    DWORD end;

    if (f == 0)
        return 0;
    pos = SetFilePointer(f->handle, 0, 0, FILE_CURRENT);
    end = SetFilePointer(f->handle, 0, 0, FILE_END);
    SetFilePointer(f->handle, pos, 0, FILE_BEGIN);
    return end;
}

/* 0x424260: __stdcall clamped file read (reads min(len, remaining), writes *out) */
int __stdcall fn_424260(File *f, void *buf, int len, int *out)
{
    int rem;

    rem = file_size(f);
    rem -= file_tell(f);
    if (len < rem)
        rem = len;
    file_read(f, buf, rem);
    *out = rem;
    return 0;
}

extern char byte_44b89c;                                /* 0x44b89c */
extern char byte_44b8a8;                                /* 0x44b8a8 */
extern char byte_44b898;                                /* 0x44b898 */
extern char byte_44b8a4;                                /* 0x44b8a4 */

/* 0x425420: apply music and SFX volumes to GALAXY */
void fn_425420(void)
{
    galaxy_438d52((unsigned char)(byte_44b89c * byte_44b8a8), 0x2f);
    galaxy_438da1((unsigned char)(byte_44b898 * byte_44b8a4), 0x2f);
}

void galaxy_435240(void *r, void *s, void *t, void *w); /* 0x435240 */
int galaxy_434ee0(void *a, int flags);                  /* 0x434ee0 */

/* 0x425d30: install music file callbacks and call GALAXY loader 0x434ee0 */
int fn_425d30(void *a, int mode)
{
    unsigned char flags[2];

    flags[0] = 4;
    flags[1] = 2;
    if (!music_on)
        return 0;
    galaxy_435240(music_fread, music_fseek, music_ftell, music_fwrite);
    return galaxy_434ee0(a, flags[mode]);
}

typedef struct VideoCfg {               /* 0x20 bytes */
    int field_00;
    int field_04;
    int field_08;
    int field_0c;
    int field_10;
    void *fn_14;
    void *fn_18;
    void *fn_1c;
} VideoCfg;

int fn_40ec40(void *m);                 /* 0x40ec40 */
unsigned char fn_426ce0(VideoCfg *cfg); /* 0x426ce0 */
void fn_4265b0(void);                   /* 0x4265b0 */

/* 0x40ed10: register video callbacks and initialize video subsystem */
void fn_40ed10(void)
{
    VideoCfg cfg;

    memset(&cfg, 0, sizeof(cfg));
    cfg.field_08 = 0;
    cfg.field_0c = 1;
    cfg.fn_18 = fn_40ec40;
    cfg.fn_1c = video_set_mode;
    cfg.field_10 = 3;
    cfg.fn_14 = video_set_default_mode;
    fn_426ce0(&cfg);
    fn_4265b0();
}

typedef struct Entry34 {                /* 0x34 bytes */
    char name[0x24];                    /* 0x00 */
    int offset;                         /* 0x24 */
    int field_28;                       /* 0x28: CRC-32 of the unpacked data, not checked */
    int comp_size;                      /* 0x2c */
    int uncomp_size;                    /* 0x30 */
} Entry34;

extern char flag_4522ac;                /* 0x4522ac */
extern int count_4522a4;                /* 0x4522a4 */
extern Entry34 *entries_4522b0;         /* 0x4522b0 */
void fn_40faf0(void);                   /* 0x40faf0 */

/* 0x40fa90: find entry by name (case-insensitive) in entries_4522b0; -1 if not found */
int fn_40fa90(const char *name)
{
    int i;

    if (!flag_4522ac)
        fn_40faf0();
    for (i = 0; i < count_4522a4; i++)
        if (_stricmp(entries_4522b0[i].name, name) == 0)
            break;
    if (i == count_4522a4)
        return -1;
    return i;
}

void fn_42ded0(void);                   /* 0x42ded0 */

/* 0x41fd80: format message, log it, call fn_42ded0, show Information MessageBox */
void info_dialog(const char *fmt, ...)
{
    char buf[512];
    va_list ap;

    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    va_end(ap);
    log_printf("WIN: Application notified message: %s", buf);
    fn_42ded0();
    MessageBoxA(main_window, buf, "Information", MB_SETFOREGROUND | MB_ICONINFORMATION);
}

extern char timer_qpc_ok;               /* 0x45364c */
extern unsigned int timer_qpc_div;      /* 0x453a1c */
extern unsigned int timer_base;         /* 0x453440 */

/* 0x41fd20: current 70 Hz tick count (QueryPerformanceCounter or timeGetTime / 14) */
unsigned int timer_get(void)
{
    LARGE_INTEGER cnt;

    if (timer_qpc_ok) {
        QueryPerformanceCounter(&cnt);
        __asm {
            mov edx, cnt.HighPart
            mov eax, cnt.LowPart
            div timer_qpc_div
            mov cnt.LowPart, eax
        }
        return cnt.LowPart - timer_base;
    }
    cnt.LowPart = timeGetTime() / 14;
    return cnt.LowPart - timer_base;
}

typedef struct SurfaceWrap {            /* 0x44 bytes */
    unsigned char mem_type;             /* 0x00 */
    char pad_01[3];
    int width;                          /* 0x04 */
    int height;                         /* 0x08 */
    unsigned char bpp;                  /* 0x0c */
    char pad_0d[3];
    unsigned int r_mask;                /* 0x10 */
    unsigned int g_mask;                /* 0x14 */
    unsigned int b_mask;                /* 0x18 */
    void *pixels;                       /* 0x1c: locked surface pointer */
    int pitch;                          /* 0x20: locked surface pitch */
    void *ddsurf;                       /* 0x24: IDirectDrawSurface * or software pixels */
    int sw_pitch;                       /* 0x28: software surface pitch */
    int kind;                           /* 0x2c: 5 = DirectDraw */
    int pad_30;
    void *extra_buf;                    /* 0x34 */
    int pad_38;
    struct SurfaceWrap *prev;           /* 0x3c */
    struct SurfaceWrap *next;           /* 0x40 */
} SurfaceWrap;

extern void *ddraw_454934;              /* 0x454934 */
extern SurfaceWrap *surface_454900;     /* 0x454900 */

/* 0x428e20: call IDirectDrawSurface::IsLost (vtable +0x60) if DD surface active */
unsigned char fn_428e20(void)
{
    void *s;

    if (!ddraw_454934)
        return 0;
    if (!surface_454900)
        return 0;
    if (surface_454900->kind != 5)
        return 0;
    s = surface_454900->ddsurf;
    if (!s)
        return 0;
    return ((unsigned char (__stdcall **)(void *))(*(void ***)s))[0x18](s);
}

typedef struct DdBltFx {                /* 0x64 bytes (DDBLTFX) */
    int dwSize;
    char pad_04[0x40 - 4];
    int field_40;                       /* 0x40 */
    int field_44;                       /* 0x44 */
    char pad_48[0x64 - 0x48];
} DdBltFx;

extern DdBltFx ddbltfx_454100[6];       /* 0x454100 */
extern int val_4db240;                  /* 0x4db240 */
extern void *fn_ptr_4db244;             /* 0x4db244 */
extern void *fn_ptr_4db248;             /* 0x4db248 */
extern void *fn_ptr_4db24c;             /* 0x4db24c */
extern int val_4db254;                  /* 0x4db254 */
typedef struct BltArgs {                /* 0x18 bytes */
    SurfaceWrap *dst;                   /* 0x00 */
    RECT *dst_rect;                     /* 0x04 */
    SurfaceWrap *src;                   /* 0x08 */
    RECT *src_rect;                     /* 0x0c */
    int field_10;                       /* 0x10 */
    int field_14;                       /* 0x14 */
} BltArgs;

unsigned char __fastcall fn_429930(BltArgs *b); /* 0x429930 */
unsigned char __fastcall fn_4299c0(BltArgs *b); /* 0x4299c0 */
unsigned char __fastcall fn_429a50(BltArgs *b); /* 0x429a50 */

/* 0x4298e0: init 6 DDBLTFX structs and DirectDraw blitter callback pointers */
void fn_4298e0(void)
{
    unsigned int i;

    for (i = 0; i < 6; i++) {
        memset(&ddbltfx_454100[i], 0, sizeof(DdBltFx));
        ddbltfx_454100[i].dwSize = sizeof(DdBltFx);
    }
    val_4db240 = 0;
    fn_ptr_4db244 = fn_429930;
    fn_ptr_4db248 = fn_4299c0;
    fn_ptr_4db24c = fn_429a50;
    val_4db254 = 0;
}

extern char flag_452828;                /* 0x452828 */
extern int count_4527f0;                /* 0x4527f0 */
extern void **surfaces_4527ec;          /* 0x4527ec */
extern void *surface_4527e4;            /* 0x4527e4 */
unsigned char fn_427cd0(void *s);       /* 0x427cd0 */
void fn_42a970(int pool);               /* 0x42a970 */

/* 0x415c50: free loaded surfaces in surfaces_4527ec and surface_4527e4, release pool 3 */
void fn_415c50(void)
{
    int i;

    if (!flag_452828)
        return;
    for (i = 0; i < count_4527f0; i++)
        if (surfaces_4527ec[i])
            fn_427cd0(surfaces_4527ec[i]);
    if (surface_4527e4)
        fn_427cd0(surface_4527e4);
    fn_42a970(3);
    flag_452828 = 0;
}

extern unsigned char count_44c8d7;      /* 0x44c8d7 */
extern unsigned char count_44c8d6;      /* 0x44c8d6 */
extern void *surfaces_454910[];         /* 0x454910 */

/* 0x4278e0: get surface pointer for kind 3 (0x454910) or kind 1 (0x454900) */
void *fn_4278e0(int kind, int idx)
{
    if (kind == 3) {
        if (idx < count_44c8d7)
            return surfaces_454910[idx];
    } else if (kind == 1) {
        if (idx == 0 && video_system == 4)
            return surface_454900;
        if (idx < count_44c8d6)
            return (&surface_454900)[idx];
    }
    return 0;
}

extern int key_binds_4c5440[];          /* 0x4c5440 */
extern char keys_4db2c0[0x400];         /* 0x4db2c0 */

/* 0x40f210: nonzero if either bound key for (flag_4b11d4 - 1, ctrl) is pressed */
int fn_40f210(int unused, int ctrl)
{
    int s;
    int k;

    if (flag_4b11d4) {
        s = flag_4b11d4 - 1;
        k = key_binds_4c5440[(s << 4) + ctrl];
        if (k != 0 && k < 0x400 && keys_4db2c0[k])
            return 1;
        k = key_binds_4c5440[(s << 4) + ctrl + 1];
        if (k != 0 && k < 0x400 && keys_4db2c0[k])
            return 1;
    }
    return 0;
}

extern char flag_45ce9b;                /* 0x45ce9b */
extern char flag_453bd4;                /* 0x453bd4 */
extern char flag_4548f4;                /* 0x4548f4 */
extern unsigned int timer_pause_453b80; /* 0x453b80 */
void fn_420bc0(int a, int b, int c, int d, int e, int f); /* 0x420bc0 */

/* 0x4285f0: pause audio/timer while running fn_420bc0(0xf, ...), accumulate elapsed */
void fn_4285f0(void)
{
    unsigned int t0;

    t0 = fn_41fcd0();
    flag_453bd4 = 1;
    if (flag_45ce9b)
        galaxy_436110();
    fn_420bc0(0xf, 0, 0, 0, 0, 0);
    if (flag_4548f4)
        music_4255b0();
    flag_453bd4 = 0;
    timer_pause_453b80 += fn_41fcd0() - t0;
}

typedef struct DdErrorEntry {           /* 8 bytes, 96 entries at 0x44cdb8 */
    int code;
    const char *msg;
} DdErrorEntry;

extern char ddraw_err_silent;           /* 0x4548a8 */
extern DdErrorEntry ddraw_errors[96];   /* 0x44cdb8 */
extern char ddraw_err_buf[64];          /* 0x454368 */
extern const char *ddraw_err_str;       /* 0x4548ec */

/* 0x429af0: return 1 on DD_OK (0), else record DirectDraw error message and return 0 */
unsigned char ddraw_check(int hr)
{
    unsigned int i;

    if (hr == 0)
        return 1;
    if (!ddraw_err_silent) {
        for (i = 0; i < 96; i++)
            if (ddraw_errors[i].code == hr)
                break;
        if (i == 96) {
            sprintf(ddraw_err_buf, "Unknown DirectDraw error code %08X", hr);
            ddraw_err_str = ddraw_err_buf;
            return 0;
        }
        ddraw_err_str = ddraw_errors[i].msg;
    }
    return 0;
}

/* 0x4277a0: DirectDraw WaitForVerticalBlank (vtable +0x58) */
void fn_4277a0(void)
{
    int hr;
    unsigned int i;

    if (video_system == 5) {
        hr = ((int (__stdcall **)(void *, int, void *))(*(void ***)ddraw_454934))[22](ddraw_454934, 1, 0);
        if (hr != 0 && !ddraw_err_silent) {
            for (i = 0; i < 96; i++)
                if (ddraw_errors[i].code == hr)
                    break;
            if (i == 96) {
                sprintf(ddraw_err_buf, "Unknown DirectDraw error code %08X", hr);
                ddraw_err_str = ddraw_err_buf;
                return;
            }
            ddraw_err_str = ddraw_errors[i].msg;
        }
    }
}

/* 0x429930: __fastcall DirectDraw Blt (DDBLT_WAIT, ddbltfx_454100[1]) */
unsigned char __fastcall fn_429930(BltArgs *b)
{
    void *dst = b->dst->ddsurf;
    int hr;
    unsigned int i;

    hr = ((int (__stdcall **)(void *, RECT *, void *, RECT *, int, DdBltFx *))(*(void ***)dst))[5](
        dst, b->dst_rect, b->src->ddsurf, b->src_rect, 0x1000000, &ddbltfx_454100[1]);
    if (hr == 0)
        return 1;
    if (!ddraw_err_silent) {
        for (i = 0; i < 96; i++)
            if (ddraw_errors[i].code == hr)
                break;
        if (i == 96) {
            sprintf(ddraw_err_buf, "Unknown DirectDraw error code %08X", hr);
            ddraw_err_str = ddraw_err_buf;
            return 0;
        }
        ddraw_err_str = ddraw_errors[i].msg;
    }
    return 0;
}

/* 0x4299c0: __fastcall DirectDraw Blt (DDBLT_WAIT | DDBLT_KEYSRC, ddbltfx_454100[2]) */
unsigned char __fastcall fn_4299c0(BltArgs *b)
{
    void *dst = b->dst->ddsurf;
    int hr;
    unsigned int i;

    hr = ((int (__stdcall **)(void *, RECT *, void *, RECT *, int, DdBltFx *))(*(void ***)dst))[5](
        dst, b->dst_rect, b->src->ddsurf, b->src_rect, 0x1008000, &ddbltfx_454100[2]);
    if (hr == 0)
        return 1;
    if (!ddraw_err_silent) {
        for (i = 0; i < 96; i++)
            if (ddraw_errors[i].code == hr)
                break;
        if (i == 96) {
            sprintf(ddraw_err_buf, "Unknown DirectDraw error code %08X", hr);
            ddraw_err_str = ddraw_err_buf;
            return 0;
        }
        ddraw_err_str = ddraw_errors[i].msg;
    }
    return 0;
}

/* 0x429a50: __fastcall DirectDraw Blt (DDBLT_WAIT | DDBLT_ALPHA, ddbltfx_454100[3]) */
unsigned char __fastcall fn_429a50(BltArgs *b)
{
    void *dst = b->dst->ddsurf;
    int hr;
    unsigned int i;

    ddbltfx_454100[3].field_40 = 8;
    ddbltfx_454100[3].field_44 = 0x14;
    hr = ((int (__stdcall **)(void *, RECT *, void *, RECT *, int, DdBltFx *))(*(void ***)dst))[5](
        dst, b->dst_rect, b->src->ddsurf, b->src_rect, 0x1000002, &ddbltfx_454100[3]);
    if (hr == 0)
        return 1;
    if (!ddraw_err_silent) {
        for (i = 0; i < 96; i++)
            if (ddraw_errors[i].code == hr)
                break;
        if (i == 96) {
            sprintf(ddraw_err_buf, "Unknown DirectDraw error code %08X", hr);
            ddraw_err_str = ddraw_err_buf;
            return 0;
        }
        ddraw_err_str = ddraw_errors[i].msg;
    }
    return 0;
}

extern int uncompress(void *dst, unsigned long *dst_len,
                      void *src, unsigned long src_len); /* 0x42b970 */

/* 0x41b1e0: reads 4-byte compressed size, allocates buffer, reads and uncompresses via zlib */
int fn_41b1e0(File *f, void *dst, unsigned long dst_len)
{
    unsigned long comp_size;
    void *buf;
    int ret;

    file_read(f, &comp_size, 4);
    buf = mem_alloc1(comp_size);
    file_read(f, buf, comp_size);
    ret = uncompress(dst, &dst_len, buf, comp_size);
    mem_free1(buf);
    return ret;
}

extern int compress(void *dst, unsigned long *dst_len,
                    const void *src, unsigned long src_len); /* 0x42b8d0 */

/* 0x41b170: compresses buffer via zlib and writes 4-byte length + compressed payload to File */
int fn_41b170(File *f, const void *src, unsigned long src_len)
{
    unsigned long comp_size = src_len + 0x2000;
    void *buf;
    int ret;

    buf = mem_alloc1(comp_size);
    ret = compress(buf, &comp_size, src, src_len);
    file_write(f, &comp_size, 4);
    file_write(f, buf, comp_size);
    mem_free1(buf);
    return ret;
}

extern char *str_4db268;                /* 0x4db268 */

/* 0x409440: finds and removes substring from str_4db268, returns nonzero if found */
unsigned char fn_409440(const char *sub)
{
    char *p = strstr(str_4db268, sub);
    unsigned int len = strlen(sub);

    if (p) {
        if (strlen(p) > len + 1)
            strcpy(p, p + len);
        else
            *p = '\0';
    }
    return p != 0;
}

/* 0x429310: call IDirectDrawSurface::Release (vtable +0x08) with inlined ddraw_check */
unsigned char fn_429310(SurfaceWrap *s)
{
    void *surf = s->ddsurf;
    int hr;
    unsigned int i;

    hr = ((int (__stdcall **)(void *))(*(void ***)surf))[2](surf);
    if (hr == 0)
        return 1;
    if (!ddraw_err_silent) {
        for (i = 0; i < 96; i++)
            if (ddraw_errors[i].code == hr)
                break;
        if (i == 96) {
            sprintf(ddraw_err_buf, "Unknown DirectDraw error code %08X", hr);
            ddraw_err_str = ddraw_err_buf;
            return 0;
        }
        ddraw_err_str = ddraw_errors[i].msg;
    }
    return 0;
}

extern void __fastcall fn_427f60(unsigned char); /* 0x427f60 */
extern void *ddobj_454930;              /* 0x454930 */
extern HMODULE hmod_ddraw_454360;       /* 0x454360 */

/* 0x4264f0: DirectDraw shutdown (releases ddobj_454930, ddraw_454934, FreeLibrary(ddraw.dll)) */
void fn_4264f0(void)
{
    fn_427f60(0);
    if (ddobj_454930) {
        ((int (__stdcall **)(void *))(*(void ***)ddobj_454930))[2](ddobj_454930);
        ddobj_454930 = 0;
    }
    if (ddraw_454934) {
        if (((int (__stdcall **)(void *))(*(void ***)ddraw_454934))[2](ddraw_454934))
            ((int (__stdcall **)(void *))(*(void ***)ddraw_454934))[2](ddraw_454934);
        ddraw_454934 = 0;
    }
    if (hmod_ddraw_454360) {
        FreeLibrary(hmod_ddraw_454360);
        hmod_ddraw_454360 = 0;
    }
}

/* 0x4296e0: call IDirectDrawSurface::Unlock (vtable +0x80) with inlined ddraw_check */
unsigned char fn_4296e0(SurfaceWrap *s)
{
    int hr;
    unsigned int i;

    hr = ((int (__stdcall **)(void *, void *))(*(void ***)s->ddsurf))[0x20](s->ddsurf, s->pixels);
    if (hr != 0) {
        if (!ddraw_err_silent) {
            for (i = 0; i < 96; i++)
                if (ddraw_errors[i].code == hr)
                    break;
            if (i == 96) {
                sprintf(ddraw_err_buf, "Unknown DirectDraw error code %08X", hr);
                ddraw_err_str = ddraw_err_buf;
                return 0;
            }
            ddraw_err_str = ddraw_errors[i].msg;
        }
        return 0;
    }
    return 1;
}

extern unsigned char byte_45488d;       /* 0x45488d */
extern int dword_452238;                /* 0x452238 */
extern int dword_4db264;                /* 0x4db264 */
extern int dword_4db260;                /* 0x4db260 */
extern unsigned char fn_427a80(void *); /* 0x427a80 */

/* 0x40efe0: unlock backbuffer surface */
unsigned char fn_40efe0(int unused)
{
    void *surf;

    if (byte_45488d == 1) {
        if (dword_452238 == 1)
            surf = fn_4278e0(1, 1);
        else if (dword_452238 == 2)
            surf = fn_4278e0(3, 0);
        if (!fn_427a80(surf)) {
            log_printf("Could not unlock backbuffer");
            return 0;
        }
        dword_4db264 = 0;
        dword_4db260 = 0;
        return 1;
    }
    return fn_427a80(0);
}

typedef struct Pool454970 {             /* 0x184 bytes */
    int count;                          /* 0x000 */
    int free_size[32];                  /* 0x004 */
    int total_size[32];                 /* 0x084 */
    void *ptr[32];                      /* 0x104 */
} Pool454970;

extern Pool454970 pool_454970[];        /* 0x454970 */
extern int fn_42a530(void *, int, int); /* 0x42a530 */

/* 0x42aab0: shrink all blocks in pool_454970[idx] to used size and reset count */
void fn_42aab0(unsigned char idx)
{
    int i;
    Pool454970 *p = &pool_454970[idx];

    for (i = 0; i < p->count; i++) {
        int used = p->total_size[i] - p->free_size[i];
        fn_42a530(p->ptr[i], used, used);
    }
    p->count = 0;
}

extern void *fn_42a8a0(int, int);       /* 0x42a8a0 */
extern int dword_454958;                /* 0x454958 */
extern int dword_454960;                /* 0x454960 */
extern int pool_slot_4db1e0[];          /* 0x4db1e0 */
extern int pool_off_4db1a0[];           /* 0x4db1a0 */

/* 0x42a9e0: begin pool allocation in pool_454970[idx], saving slot and offset */
void *fn_42a9e0(unsigned char idx, int size)
{
    Pool454970 *p = &pool_454970[idx];
    void *ret = fn_42a8a0(idx, size);
    int slot = dword_454958;
    int off = dword_454960;

    pool_slot_4db1e0[idx] = slot;
    pool_off_4db1a0[idx] = off;
    p->free_size[slot] = p->total_size[slot] - off;
    return ret;
}

/* 0x42a830: allocate from pool_454970[idx] and compact slot if < 32 bytes remain */
void *fn_42a830(unsigned char idx, int size)
{
    void *ret = fn_42a8a0(idx, size);
    int slot = dword_454958;
    Pool454970 *p = &pool_454970[idx];

    if (p->free_size[slot] < 32) {
        int i;
        for (i = slot; i < p->count - 1; i++) {
            p->free_size[i] = p->free_size[i + 1];
            p->total_size[i] = p->total_size[i + 1];
            p->ptr[i] = p->ptr[i + 1];
        }
        p->count--;
    }
    return ret;
}

/* 0x42a970: free all tagged blocks for pool idx and reset pool_454970[idx].count */
void fn_42a970(int idx)
{
    MemBlock *b = mem_blocks;
    unsigned char tag = (unsigned char)(idx | 0x80);

    while (b) {
        if ((unsigned char)b->tag == tag)
            mem_free_tagged(tag, (char *)b + 0x10, 1);
        b = b->next;
    }
    pool_454970[idx & 0xff].count = 0;
}

extern void *fnptr_46ed80;              /* 0x46ed80 */
extern void *fnptr_46ed84;              /* 0x46ed84 */
extern void *fnptr_46ed88;              /* 0x46ed88 */
extern void *fnptr_46ed8c;              /* 0x46ed8c */
extern void *fnptr_46ed90;              /* 0x46ed90 */
extern void *fnptr_46ed94;              /* 0x46ed94 */
extern void *fnptr_46ed98;              /* 0x46ed98 */
extern void *fnptr_46ed9c;              /* 0x46ed9c */
extern void *fnptr_46eda0;              /* 0x46eda0 */
extern void *fnptr_46eda4;              /* 0x46eda4 */
extern void fn_419640(void);            /* 0x419640 */
extern void fn_419820(void);            /* 0x419820 */
extern void fn_419a50(void);            /* 0x419a50 */
extern void fn_419c40(void);            /* 0x419c40 */
extern void fn_419e30(void);            /* 0x419e30 */
extern void fn_41a030(void);            /* 0x41a030 */
extern void fn_41a230(void);            /* 0x41a230 */
extern void fn_41a430(void);            /* 0x41a430 */
extern void fn_41a650(void);            /* 0x41a650 */
extern void fn_41a850(void);            /* 0x41a850 */

/* 0x4195d0: install blitter/renderer function pointers */
void fn_4195d0(int bpp)
{
    fnptr_46ed90 = (void *)fn_419640;
    fnptr_46ed84 = (void *)fn_419820;
    fnptr_46ed80 = (void *)fn_419a50;
    fnptr_46eda0 = (void *)fn_419c40;
    fnptr_46ed9c = (void *)fn_419e30;
    fnptr_46ed8c = (void *)fn_41a030;
    fnptr_46ed98 = (void *)fn_41a230;
    fnptr_46eda4 = (void *)fn_41a430;
    fnptr_46ed88 = (void *)fn_41a650;
    fnptr_46ed94 = (void *)fn_41a850;
}

typedef struct SoundChanFull {          /* 0x20 bytes, 32 of them at 0x452850 */
    int field_00;                       /* 0x00 */
    int field_04;                       /* 0x04 */
    int sample;                         /* 0x08 */
    int field_0c;                       /* 0x0c */
    int field_10;                       /* 0x10 */
    int volume;                         /* 0x14 */
    int field_18;                       /* 0x18 */
    int active;                         /* 0x1c */
} SoundChanFull;

extern SoundChanFull sound_channels_base[32]; /* 0x452850 */

/* 0x4194f0: audio shutdown (reap, stop music, stop channels, free samples) */
void fn_4194f0(void)
{
    int i;

    sound_reap();
    if (level_4d82e0.music_playing) {
        music_4252b0(6);
        music_425e80();
        level_4d82e0.music_playing = 0;
    }
    for (i = 0; i < 32; i++) {
        if (sound_channels[i].active && sound_channels[i].sample)
            sound_425e60(sound_channels[i].sample);
    }
    memset(sound_channels_base, 0, sizeof(sound_channels_base));
    sounds_free_all();
    sound_425d90();
    music_425e90();
}

extern File *file_4522a8;               /* 0x4522a8 */
extern int fn_410200(File *, void *, int, int); /* 0x410200 */

/* 0x40fa00: load named entry from entries_4522b0 into pool */
int fn_40fa00(int name, int pool)
{
    int idx = fn_40fa90((const char *)name);
    void *buf = fn_42a830((unsigned char)pool, entries_4522b0[idx].uncomp_size);

    file_seek(file_4522a8, entries_4522b0[idx].offset);
    fn_410200(file_4522a8, buf, entries_4522b0[idx].uncomp_size, entries_4522b0[idx].comp_size);
    return (int)buf;
}

extern void *mem_alloc_zero(unsigned int); /* 0x41ce20 */
extern int file_magic_44dd04;           /* 0x44dd04: 'FHND' */
extern char file_err_buf_456508[512];   /* 0x456508 */

/* 0x42ab10: open file for reading */
File *fn_42ab10(const char *path)
{
    HANDLE h = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, 0,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, 0);
    File *f;

    if (h == INVALID_HANDLE_VALUE)
        return 0;
    f = (File *)mem_alloc_zero(sizeof(File));
    f->mode = 0;
    f->handle = h;
    strcpy(f->path, path);
    f->magic = file_magic_44dd04;
    return f;
}

/* 0x42ab90: open file for writing */
File *fn_42ab90(const char *path)
{
    HANDLE h = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, 0,
                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, 0);
    File *f;

    if (h == INVALID_HANDLE_VALUE)
        return 0;
    f = (File *)mem_alloc_zero(sizeof(File));
    f->mode = 1;
    f->handle = h;
    strcpy(f->path, path);
    f->magic = file_magic_44dd04;
    return f;
}

/* 0x42ac40: write bytes to File, reporting fatal error unless flag_05 is set */
unsigned char file_write(File *f, const void *buf, unsigned int n)
{
    DWORD written;

    if (!f || f->mode != 1 || f->flag_06)
        return 0;
    if (n == 0)
        return 1;
    if (WriteFile(f->handle, buf, n, &written, 0) && written == n)
        return 1;
    if (f->flag_05) {
        f->flag_06 = 1;
        return 0;
    }
    if (GetLastError() == 0 && written != n) {
        error_dialog("Fatal Error in %s on file \"%s\", error: %s",
                     "fileWrite", f->path, "Unable to write all bytes");
        return 0;
    }
    FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM, 0, GetLastError(), 0x400,
                   file_err_buf_456508, 0x1fe, 0);
    error_dialog("Fatal Error in %s on file \"%s\", error: %s",
                 "fileWrite", f->path, file_err_buf_456508);
    return 0;
}

/* 0x42ad10: read bytes from File, reporting fatal error unless flag_05 is set */
unsigned char file_read(File *f, void *buf, unsigned int n)
{
    DWORD got;

    if (!f || f->mode != 0 || f->flag_06)
        return 0;
    if (n == 0)
        return 1;
    if (ReadFile(f->handle, buf, n, &got, 0) && got == n)
        return 1;
    if (f->flag_05) {
        f->flag_06 = 1;
        return 0;
    }
    if (GetLastError() == 0 && got != n) {
        error_dialog("Fatal Error in %s on file \"%s\", error: %s",
                     "fileRead", f->path, "Input past end of file");
        return 0;
    }
    FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM, 0, GetLastError(), 0x400,
                   file_err_buf_456508, 0x1fe, 0);
    error_dialog("Fatal Error in %s on file \"%s\", error: %s",
                 "fileRead", f->path, file_err_buf_456508);
    return 0;
}

typedef struct VideoMode38 {            /* 0x38 bytes */
    int field_00;                       /* 0x00 */
    int width;                          /* 0x04 */
    int height;                         /* 0x08 */
    unsigned char bpp;                  /* 0x0c */
    unsigned char has_masks;            /* 0x0d */
    char pad_0e[2];
    unsigned int r_mask;                /* 0x10 */
    unsigned int g_mask;                /* 0x14 */
    unsigned int b_mask;                /* 0x18 */
    unsigned char kind;                 /* 0x1c */
    unsigned char flag_1d;              /* 0x1d */
    unsigned char flag_1e;              /* 0x1e */
    unsigned char flag_1f;              /* 0x1f */
    char pad_20[0x38 - 0x20];
} VideoMode38;

typedef struct DdSurfaceDesc {          /* 0x6c bytes (DDSURFACEDESC) */
    unsigned int dwSize;                /* 0x00 */
    unsigned int dwFlags;               /* 0x04 */
    unsigned int dwHeight;              /* 0x08 */
    unsigned int dwWidth;               /* 0x0c */
    unsigned int lPitch;                /* 0x10 */
    unsigned int dwBackBufferCount;     /* 0x14 */
    char pad_18[0x24 - 0x18];
    void *lpSurface;                    /* 0x24 */
    char pad_28[0x48 - 0x28];
    unsigned int pf_dwSize;             /* 0x48 */
    unsigned int pf_dwFlags;            /* 0x4c */
    unsigned int pf_dwFourCC;           /* 0x50 */
    unsigned int pf_dwRGBBitCount;      /* 0x54 */
    unsigned int pf_dwRBitMask;         /* 0x58 */
    unsigned int pf_dwGBitMask;         /* 0x5c */
    unsigned int pf_dwBBitMask;         /* 0x60 */
    unsigned int pf_dwRGBAlphaBitMask;  /* 0x64 */
    unsigned int ddsCaps;               /* 0x68 */
} DdSurfaceDesc;

extern int mode_count_454928;           /* 0x454928 */
extern VideoMode38 *modes_45492c;       /* 0x45492c */

/* 0x429760: DirectDraw EnumDisplayModes callback */
int __stdcall fn_429760(DdSurfaceDesc *desc, void *ctx)
{
    VideoMode38 *m;

    if (!(desc->pf_dwFlags & 0x40))
        return 1;
    if (desc->pf_dwRGBBitCount != 8 && desc->pf_dwRGBBitCount != 16 && desc->pf_dwRGBBitCount != 32)
        return 1;
    mode_count_454928++;
    modes_45492c = (VideoMode38 *)mem_resize(modes_45492c, mode_count_454928 * sizeof(VideoMode38));
    m = &modes_45492c[mode_count_454928 - 1];
    m->kind = 5;
    m->flag_1d = 1;
    m->flag_1e = 1;
    m->flag_1f = 0;
    m->width = desc->dwWidth;
    m->height = desc->dwHeight;
    m->bpp = (unsigned char)desc->pf_dwRGBBitCount;
    return 1;
}

extern unsigned char byte_44c90c;       /* 0x44c90c */

/* 0x429800: query DirectDraw display mode and available video memory */
unsigned char fn_429800(unsigned int *out)
{
    DdSurfaceDesc ddsd;
    unsigned int caps;

    if (!ddraw_454934)
        return 0;
    if (!byte_44c90c)
        return 0;
    memset(out, 0, 16);
    caps = 0x10004000;
    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = sizeof(ddsd);
    if (((int (__stdcall **)(void *, DdSurfaceDesc *))(*(void ***)ddraw_454934))[0xc](ddraw_454934, &ddsd) < 0)
        return 0;
    if (((int (__stdcall **)(void *, unsigned int *, unsigned int *, unsigned int *))(*(void ***)ddraw_454934))[0x17](
            ddraw_454934, &caps, &out[0], &out[1]) < 0)
        return 0;
    out[0] += ((ddsd.dwBackBufferCount + 1) * ddsd.dwWidth * ddsd.dwHeight * ddsd.pf_dwRGBBitCount) >> 3;
    caps = 0x20000000;
    ((int (__stdcall **)(void *, unsigned int *, unsigned int *, unsigned int *))(*(void ***)ddraw_454934))[0x17](
        ddraw_454934, &caps, &out[2], &out[3]);
    return 1;
}

/* 0x409510: reset per-player state fields */
void fn_409510(int n)
{
    Player *p = &players[n];

    p->field_03e = 5;
    p->field_060 = 7000;
    p->field_1cc = 0;
    p->field_1c8 = 0;
    p->field_11c = 0;
    p->field_120 = -210;
    p->field_124 = -210;
    p->standing_on = 0;
    p->field_164 = 0;
    p->field_0d4 = 0;
    p->field_1a0 = 1;
    level_4d82e0.won = 0;
    level_4d82e0.won_ticks = 0;
    p->field_1a8 = 0;
    p->field_174 = 0;
    p->field_178 = 0;
    p->field_1c4 = 0;
}

extern int dword_4af544;                /* 0x4af544 */
extern int dword_4af548;                /* 0x4af548 */
extern int dword_4af54c;                /* 0x4af54c */
extern char byte_452278;                /* 0x452278 */
extern int dword_4db224;                /* 0x4db224 */

/* 0x40ec40: video mode filter callback */
int fn_40ec40(void *arg)
{
    VideoMode38 *m = (VideoMode38 *)arg;
    extern int screen_height;           /* 0x4db258 */

    if (flag_452210) {
        if (m->width == dword_4af548 && m->height == dword_4af54c && m->bpp == dword_4af544)
            return 1;
        return 0;
    }
    if (byte_452278) {
        if (m->width == screen_width && m->height == screen_height && m->bpp == dword_4db224)
            return 1;
        return 0;
    }
    if (m->width == 640 && m->bpp == 8)
        return 1;
    return 0;
}

extern unsigned int timer_freq_452e74;  /* 0x452e74 */
extern unsigned int timer_base_4539d0;  /* 0x4539d0 */
extern unsigned int timer_last_453010;  /* 0x453010 */
extern int timer_cb_453b98;             /* 0x453b98 */
extern int timer_period_453b9c;         /* 0x453b9c */
extern unsigned char timer_flag_453ba0; /* 0x453ba0 */

/* 0x420580: configure periodic timer callback */
void fn_420580(int period, int cb, int flag)
{
    LARGE_INTEGER cnt;
    unsigned int now;

    if (!period || !cb) {
        timer_cb_453b98 = 0;
        timer_period_453b9c = 0;
        timer_flag_453ba0 = 0;
        return;
    }
    if (timer_qpc_ok) {
        QueryPerformanceCounter(&cnt);
        __asm {
            mov edx, cnt.HighPart
            mov eax, cnt.LowPart
            div timer_freq_452e74
            mov cnt.LowPart, eax
        }
        now = cnt.LowPart;
    } else {
        now = timeGetTime();
    }
    timer_cb_453b98 = cb;
    timer_last_453010 = now - timer_base_4539d0;
    timer_period_453b9c = period;
    timer_flag_453ba0 = (unsigned char)flag;
}

extern char byte_453bcc;                /* 0x453bcc */
extern int dword_4d58e4;                /* 0x4d58e4 */
extern int dword_4dac48;                /* 0x4dac48 */
extern int dword_4daba0;                /* 0x4daba0 */
extern void fn_40f570(int);             /* 0x40f570 */
extern void fn_4097f0(int);             /* 0x4097f0 */
extern void fn_414e50(void);            /* 0x414e50 */
extern void fn_416fa0(void);            /* 0x416fa0 */
extern void fn_419100(void);            /* 0x419100 */

/* 0x4015b0: per-tick game update */
void fn_4015b0(void)
{
    if (!level_4d82e0.skip_frame) {
        sound_reap();
        table_452218_clear();
    }
    if (!byte_453bcc && !dword_4d58e4 && !dword_4dac48 && !dword_4daba0)
        fn_40f570(0);
    fn_401570(0);
    if (level_4d82e0.won_ticks == 1 && music_on)
        music_425e80();
    if (level_4d82e0.won_ticks)
        level_4d82e0.won_ticks++;
    objects_update();
    if (!level_4d82e0.skip_frame)
        fn_4097f0(0);
    fn_414e50();
    fn_416fa0();
    fn_419100();
}

extern int fn_427810(void);             /* 0x427810 */
extern unsigned char fn_428ca0(BltArgs *);       /* 0x428ca0 */

/* 0x40f060: present/flip backbuffer */
void fn_40f060(int unused)
{
    BltArgs blt;

    if (byte_45488d == 1) {
        if (dword_452238 == 2) {
            SurfaceWrap *src = (SurfaceWrap *)fn_4278e0(3, 0);
            SurfaceWrap *dst = (SurfaceWrap *)fn_4278e0(1, 1);
            blt.dst = dst;
            blt.dst_rect = 0;
            blt.src = src;
            blt.src_rect = 0;
            blt.field_10 = 1;
            blt.field_14 = 0;
            if (video_system == 5)
                ((void (__fastcall *)(BltArgs *))fn_ptr_4db244)(&blt);
            else
                fn_428ca0(&blt);
        }
        fn_427810();
    } else {
        fn_428ca0(0);
    }
}

extern char byte_45274c;                /* 0x45274c */
extern char byte_452748;                /* 0x452748 */
extern int dword_4b00fc;                /* 0x4b00fc */
extern unsigned char fn_427940(void *); /* 0x427940 */

/* 0x40ef40: lock backbuffer surface and store pixels/pitch */
char fn_40ef40(int unused)
{
    if (byte_45488d == 1) {
        SurfaceWrap *surf;
        if (byte_45274c && byte_452748 && !dword_4b00fc) {
            dword_452238 = 1;
            surf = (SurfaceWrap *)fn_4278e0(1, 1);
        } else {
            dword_452238 = 2;
            surf = (SurfaceWrap *)fn_4278e0(3, 0);
        }
        if (fn_427940(surf)) {
            dword_4db264 = (int)surf->pixels;
            dword_4db260 = surf->pitch;
            return 1;
        }
        return 0;
    }
    if (byte_45488d == 0) {
        dword_452238 = 3;
        return (char)fn_427940(0);
    }
    dword_452238 = 0;
    return 0;
}

/* 0x416120: spawn particle slot of kind 2, 3, or 4 */
void fn_416120(int x, int y, int kind)
{
    int idx = slots_advance();
    Slot *s;

    if (idx >= 512)
        return;
    s = &slots[idx];
    s->x = x;
    s->y = y;
    s->field_16 = 1;
    s->used = (char)kind;
    if (kind == 2)
        return;
    if (kind == 3) {
        s->field_17 = 0x47;
        return;
    }
    if (kind == 4) {
        int r;
        s->field_17 = 0x20;
        r = rnd();
        s->vy = -(r & 0x7fff);
    }
}

/* 0x419070: duplicate sound channel into a free slot with attenuated volume */
void fn_419070(int src, int divisor)
{
    int i;

    for (i = 0; i < 32; i++)
        if (!sound_channels_base[i].active)
            break;
    if (i < 32 && i != src) {
        int vol;
        sound_channels_base[i] = sound_channels_base[src];
        vol = sound_channels_base[i].volume;
        if (vol > 63)
            vol = 63;
        sound_channels_base[i].volume = vol / divisor;
        if (divisor == 2 || divisor == 4)
            sound_channels_base[i].active = 5;
        else
            sound_channels_base[i].active = 1;
    }
}

extern int dword_44c628;                /* 0x44c628 */
extern int dword_44c62c;                /* 0x44c62c */
extern int dword_44c630;                /* 0x44c630 */
extern int dword_44c634;                /* 0x44c634 */
extern int dword_44c63c;                /* 0x44c63c */
extern unsigned int dword_453c88;       /* 0x453c88 */
extern unsigned int dword_453c8c;       /* 0x453c8c */
extern unsigned char byte_45ce0b;       /* 0x45ce0b */
extern unsigned char byte_45ce06;       /* 0x45ce06 */
extern int dword_45cea0;                /* 0x45cea0 */

/* 0x425350: step music fade interpolation */
void fn_425350(void)
{
    if (dword_44c628 != -1) {
        if (dword_44c63c != byte_45ce0b) {
            if (dword_453c8c + dword_453c88 <= 100) {
                byte_45ce06 = (unsigned char)((dword_44c628 * (100 - (int)dword_453c8c) + dword_44c630 * (int)dword_453c8c) / 100);
                dword_44c63c = byte_45ce0b;
                dword_45cea0 = (dword_44c62c * (100 - (int)dword_453c8c) + dword_44c634 * (int)dword_453c8c) / 100;
                dword_453c8c += dword_453c88;
            }
        }
    }
}

extern int dword_4a77ac;                /* 0x4a77ac */
extern int dword_4af3e4;                /* 0x4af3e4 */
extern const char *title_449ac4;        /* 0x449ac4 */

/* 0x4100c0: reset frames, anim sets, pools, objects, slots, and window title */
void fn_4100c0(void)
{
    int i;
    short *p;

    fn_415c50();
    for (i = 0; i < 5000; i++)
        frames_481f80[i].data = 0;
    memset(anim_sets, 0, 27 * sizeof(int));
    fn_42a970(0);
    fn_42a970(1);
    fn_42a970(3);
    objects = 0;
    anims[0].count = 1;
    *(unsigned char *)&anims[0].pad_2 = 1;
    p = (short *)fn_42a830(0, 2);
    anims[0].frames = (unsigned short *)p;
    *p = 0;
    frames_481f80[0].data = 0;
    dword_4a77ac = 1;
    dword_4af3e4 = 1;
    slots_clear();
    fn_41c040(0, 0);
    window_set_title(title_449ac4);
}

/* 0x4097f0: draw player sprite */
void fn_4097f0(int n)
{
    Player *p = &players[n];
    int y;

    if (p->field_041 == 0x39)
        return;
    y = p->y;
    if (p->field_070 == -1)
        y += sine[(game_ticks * 12) & 0x3ff] * 8 - 0x80000;
    if ((p->field_124 ? ((fn_41fcd0() >> 7) & 1) : 1))
        sprite_draw(p->x, y, 3, p->field_045, 0, 0, p->frame);
}

/* 0x40e2e0: fill backbuffer with byte color */
void fn_40e2e0(int color)
{
    extern int screen_height;           /* 0x4db258 */

    if (dword_4db260 == screen_width) {
        memset((void *)dword_4db264, color, screen_width * screen_height);
    } else {
        int stride = (dword_4db224 >> 3) * screen_width;
        unsigned char *dst = (unsigned char *)dword_4db264;
        int y;

        for (y = 0; y < screen_height; y++) {
            memset(dst, color, stride);
            dst += dword_4db260;
        }
    }
}

extern HHOOK kbd_hook_453788;           /* 0x453788 */
extern LRESULT CALLBACK keyboard_hook(int, WPARAM, LPARAM); /* 0x41f810 */

/* 0x41f770: install WH_KEYBOARD hook and initialize key state table */
void fn_41f770(void)
{
    int i;

    kbd_hook_453788 = SetWindowsHookExA(WH_KEYBOARD, (HOOKPROC)keyboard_hook, 0, GetCurrentThreadId());
    if (!kbd_hook_453788)
        error_dialog("Could not obtain keyboard hook!");
    memset(keys_4db2c0, 0, 0x203);
    for (i = 2; i < 256; i++)
        keys_4db2c0[i] = (char)(((unsigned int)GetAsyncKeyState(i) >> 15) & 1);
    keys_4db2c0[0x200] = (char)(GetKeyState(VK_CAPITAL) & 1);
    keys_4db2c0[0x202] = (char)(GetKeyState(VK_SCROLL) & 1);
    keys_4db2c0[0x201] = (char)(GetKeyState(VK_NUMLOCK) & 1);
}

/* 0x4162a0: spawn type-5 particle slot */
void fn_4162a0(int x, int y, int unused)
{
    int idx = slots_advance();
    Slot *s;

    if (idx >= 512)
        return;
    s = &slots[idx];
    s->x = x;
    s->y = y;
    s->field_16 = 1;
    s->used = 5;
    s->field_15 = 0;
    s->field_17 = 0x28;
    s->vy = -(rnd() & 0x7fff) * 4;
    s->vx = (rnd() & 0x7fff) * 4 - 0xfffc;
}

/* 0x429610: IDirectDrawSurface::Lock (vtable +0x64) with DDLOCK_NOSYSLOCK fallback and inlined ddraw_check */
unsigned char fn_429610(SurfaceWrap *s)
{
    void *surf = s->ddsurf;
    DdSurfaceDesc ddsd;
    int hr;
    unsigned int i;

    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = sizeof(ddsd);
    hr = ((int (__stdcall **)(void *, void *, DdSurfaceDesc *, int, void *))(*(void ***)surf))[0x19](
        surf, 0, &ddsd, 0x801, 0);
    if (hr == (int)0x80070057)
        hr = ((int (__stdcall **)(void *, void *, DdSurfaceDesc *, int, void *))(*(void ***)surf))[0x19](
            surf, 0, &ddsd, 1, 0);
    if (hr != 0) {
        if (!ddraw_err_silent) {
            for (i = 0; i < 96; i++)
                if (ddraw_errors[i].code == hr)
                    break;
            if (i == 96) {
                sprintf(ddraw_err_buf, "Unknown DirectDraw error code %08X", hr);
                ddraw_err_str = ddraw_err_buf;
                return 0;
            }
            ddraw_err_str = ddraw_errors[i].msg;
        }
        return 0;
    }
    s->pixels = ddsd.lpSurface;
    s->pitch = ddsd.lPitch;
    return 1;
}

extern int dword_4daba8;                /* 0x4daba8 */

/* 0x409e30: handle player 0 death / respawn */
void fn_409e30(int flag)
{
    players[0].xspeed = 0;
    players[0].yspeed = 0;
    players[0].field_01c = 0;
    players[0].field_020 = 0;
    if (players[0].field_060 < 0 && (players[0].field_104 || !flag) && players[0].jump) {
        if (players[0].field_118 < 0) {
            dword_4daba8 = 5;
            return;
        }
        if (players[0].field_041 == 0xe) {
            fn_409880(&players[0], 0xf, 0);
            return;
        }
        if (players[0].field_041 == 0xc) {
            fn_409880(&players[0], 0xd, 0);
            return;
        }
        players[0].x = players[0].start_x;
        players[0].y = players[0].start_y;
        players[0].field_150 = 0;
        players[0].field_060 = 7000;
        players[0].in_water = 0;
        fn_409880(&players[0], 0x3e, 0);
    }
}

extern unsigned char *img_452204;       /* 0x452204 */
extern void fn_40c2f0(int, int, int);   /* 0x40c2f0 */

/* 0x40c430: blit 640-wide background image + 4 overlay layers to backbuffer and present */
void fn_40c430(int a, int b)
{
    extern int screen_height;           /* 0x4db258 */
    int y;

    if (fn_40ef40(0)) {
        for (y = 0; y < screen_height; y++)
            memcpy((unsigned char *)dword_4db264 + y * dword_4db260,
                   img_452204 + y * 640 + 0x40c, screen_width);
        fn_40c2f0(a, 0, b);
        fn_40c2f0(a, 1, b);
        fn_40c2f0(a, 2, b);
        fn_40c2f0(a, 3, b);
        fn_40efe0(0);
        fn_40f060(0);
    }
}

/* 0x4164f0: spawn type-6 score popup particle slot */
void fn_4164f0(int x, int y, unsigned int score)
{
    int idx = slots_advance();
    Slot *s;

    if (idx >= 512)
        return;
    s = &slots[idx];
    s->x = x;
    s->y = y;
    s->vx = -0x8000 - (rnd() & 0x3fff);
    s->vy = -0x10000 - (rnd() & 0x7fff);
    s->field_16 = 1;
    s->used = 6;
    s->field_15 = 0;
    sprintf(&s->field_17, "%u", score);
}

extern unsigned int ss_timeout_453a24;  /* 0x453a24 */
extern unsigned int pwr_timeout_4537b8; /* 0x4537b8 */
extern int dword_4539c8;                /* 0x4539c8 */
extern unsigned int ss_next_453760;     /* 0x453760 */
extern unsigned int pwr_next_452c6c;    /* 0x452c6c */

/* 0x424cd0: query screensaver and power-off timeouts and schedule next deadlines */
void fn_424cd0(void)
{
    LARGE_INTEGER cnt;
    unsigned int now;

    ss_timeout_453a24 = 300;
    SystemParametersInfoA(SPI_GETSCREENSAVETIMEOUT, 0, &ss_timeout_453a24, 0);
    pwr_timeout_4537b8 = ss_timeout_453a24 * 2;
    SystemParametersInfoA(SPI_GETLOWPOWERTIMEOUT, 0, &pwr_timeout_4537b8, 0);
    dword_4539c8 = 0;
    ss_timeout_453a24 *= 1000;
    pwr_timeout_4537b8 *= 1000;
    if (timer_qpc_ok) {
        QueryPerformanceCounter(&cnt);
        __asm {
            mov edx, cnt.HighPart
            mov eax, cnt.LowPart
            div timer_freq_452e74
            mov cnt.LowPart, eax
        }
        now = cnt.LowPart;
    } else {
        now = timeGetTime();
    }
    now -= timer_base_4539d0;
    ss_next_453760 = now + ss_timeout_453a24;
    pwr_next_452c6c = now + pwr_timeout_4537b8;
}

extern HINSTANCE hinst_453b60;          /* 0x453b60 */
extern void __fastcall fn_428650(unsigned char); /* 0x428650 */
extern void fn_4289c0(void);            /* 0x4289c0 */

/* 0x424f00: show modal dialog, suspending DirectDraw and pausing game timer */
int fn_424f00(unsigned short res_id, DLGPROC proc, LPARAM param)
{
    LARGE_INTEGER cnt;
    int ret;
    unsigned int now, t0;
    unsigned char was_dd;

    if (timer_qpc_ok) {
        QueryPerformanceCounter(&cnt);
        __asm {
            mov edx, cnt.HighPart
            mov eax, cnt.LowPart
            div timer_freq_452e74
            mov cnt.LowPart, eax
        }
        now = cnt.LowPart;
    } else {
        now = timeGetTime();
    }
    t0 = now - timer_base_4539d0;
    was_dd = (unsigned char)(video_system == 5);
    if (was_dd)
        fn_428650(0);
    ret = DialogBoxParamA(hinst_453b60, MAKEINTRESOURCEA(res_id), main_window, proc, param);
    if (was_dd)
        fn_4289c0();
    if (timer_qpc_ok) {
        QueryPerformanceCounter(&cnt);
        __asm {
            mov edx, cnt.HighPart
            mov eax, cnt.LowPart
            div timer_freq_452e74
            mov cnt.LowPart, eax
        }
        now = cnt.LowPart;
    } else {
        now = timeGetTime();
    }
    timer_pause_453b80 += (now - t0) - timer_base_4539d0;
    return ret;
}

extern unsigned char pal_4d7900[256][4]; /* 0x4d7900 */
extern void fn_427000(void *, char);     /* 0x427000 */
extern unsigned int fade_tick_4c57c0;   /* 0x4c57c0 */
extern void fn_420420(void);            /* 0x420420 */

/* 0x40c200: fade palette in (dir > 0) or out (dir < 0) over 32 steps */
void fn_40c200(int dir)
{
    unsigned char tmp[256][4];
    int step = (dir > 0) ? 0 : 32;
    int i;

    for (;;) {
        fn_420420();
        fade_tick_4c57c0 = timer_get();
        for (i = 0; i < 256; i++) {
            tmp[i][0] = (unsigned char)((pal_4d7900[i][0] * step) / 32);
            tmp[i][1] = (unsigned char)((pal_4d7900[i][1] * step) / 32);
            tmp[i][2] = (unsigned char)((pal_4d7900[i][2] * step) / 32);
        }
        fn_4277a0();
        fn_427000(tmp, 1);
        fn_40f060(0);
        while (fade_tick_4c57c0 == timer_get())
            fn_420420();
        if (dir > 0) {
            step++;
            if (step > 32)
                break;
        } else if (dir < 0) {
            step--;
            if (step < 0)
                break;
        }
    }
}

typedef struct ScaleEntry {             /* 8 bytes at 0x453660 */
    unsigned int dim;                   /* 0x00: MAKELONG(w, h) */
    unsigned int scale;                 /* 0x04: MAKELONG(sx, sy) */
} ScaleEntry;

extern int dword_4548c0;                /* 0x4548c0 */
extern int dword_44c910;                /* 0x44c910 */
extern unsigned int scale_count_453bd8; /* 0x453bd8 */
extern ScaleEntry scales_453660[];      /* 0x453660 */

/* 0x41fb80: resize main_window to match screen_width/screen_height and scale table */
void fn_41fb80(void)
{
    extern int screen_height;           /* 0x4db258 */
    RECT rc;
    unsigned int sx = 1, sy = 1;

    if (dword_4548c0 == 1)
        return;
    if (!main_window)
        return;
    if (IsZoomed(main_window))
        return;
    if (IsIconic(main_window))
        return;
    if (dword_44c910 == 2 || (dword_44c910 == 3 && !dword_4548c0)) {
        unsigned int i;
        for (i = 0; i < scale_count_453bd8; i++) {
            if (MAKELONG(screen_width, screen_height) == scales_453660[i].dim) {
                sx = LOWORD(scales_453660[i].scale);
                sy = HIWORD(scales_453660[i].scale);
            }
        }
    }
    GetWindowRect(main_window, &rc);
    MoveWindow(main_window, rc.left, rc.top,
               sx * screen_width + win_border_w,
               sy * screen_height + win_border_h, 1);
    RedrawWindow(main_window, 0, 0, RDW_INVALIDATE);
}

extern int dword_44b8a0;                /* 0x44b8a0 */
extern HWND hwnd_453c84;                /* 0x453c84 */
extern int dword_44c620;                /* 0x44c620 */
extern unsigned char byte_45b2d0;       /* 0x45b2d0 */
extern void galaxy_4351f0(void *, void *, void *); /* 0x4351f0 */
extern int galaxy_435770(void);         /* 0x435770 */
extern void galaxy_438e4f(char **, int *); /* 0x438e4f */
extern int galaxy_435850(int, int);     /* 0x435850 */
extern void galaxy_438df0(void *);      /* 0x438df0 */
extern void galaxy_4383a0(int);         /* 0x4383a0 */

/* 0x424fe0: initialize GALAXY sound system */
void fn_424fe0(void)
{
    int info[2];

    if (!music_on)
        return;
    galaxy_4351f0((void *)music_malloc, (void *)music_realloc, (void *)music_free);
    if (dword_44b8a0 == -1)
        dword_44b8a0 = 1;
    hwnd_453c84 = main_window;
    if (galaxy_435770()) {
        log_printf("SND: Error initialising Sound System - Sound disabled");
        music_on = 0;
        return;
    }
    galaxy_438e4f((char **)&info[0], &info[1]);
    log_printf("SND: %s", (char *)info[0]);
    music_result = galaxy_438e83(music_param);
    if (galaxy_435850(0, 0) || byte_45b2d0 == 0xe) {
        log_printf("SND: Sound card autodection failed - Sound disabled");
        music_on = 0;
        return;
    }
    if (byte_45b2d0 == 0xc)
        log_printf("SND: Detected DirectSound driver");
    else if (byte_45b2d0 == 0xd)
        log_printf("SND: Detected Windows Multimedia sound driver");
    galaxy_438df0((void *)sound_callback);
    galaxy_4383a0(dword_44c620);
}

static __inline void reg_open_inline(const char *subkey)
{
    extern char reg_default_453c14[];       /* 0x453c14 */
    extern char reg_cur_453c18[];           /* 0x453c18 */
    extern HKEY reg_root_44b878;            /* 0x44b878 */
    extern char reg_path_453298[];          /* 0x453298 */
    extern char reg_class_4522bc[];         /* 0x4522bc */
    extern const char *app_company_449ad4;  /* 0x449ad4 */
    extern const char *app_name_449ad8;     /* 0x449ad8 */
    extern const char *app_ver_449adc;      /* 0x449adc */
    DWORD disp;

    if (!subkey)
        subkey = reg_default_453c14;
    if (reg_key && strcmp(subkey, reg_cur_453c18) == 0)
        return;
    reg_root_44b878 = HKEY_CURRENT_USER;
    strcpy(reg_cur_453c18, subkey);
    if (reg_key)
        RegCloseKey(reg_key);
    if (_strnicmp(subkey, "HKEY_LOCAL_MACHINE:", 19) == 0) {
        reg_root_44b878 = HKEY_LOCAL_MACHINE;
        subkey += 19;
    }
    if (subkey[0] == '\\')
        strcpy(reg_path_453298, subkey + 1);
    else
        sprintf(reg_path_453298, "Software\\%s\\%s\\%s\\%s",
                app_company_449ad4, app_name_449ad8, app_ver_449adc, subkey);
    RegCreateKeyExA(reg_root_44b878, reg_path_453298, 0, reg_class_4522bc,
                    0, KEY_ALL_ACCESS, 0, &reg_key, &disp);
}

/* 0x424b80: write 4-byte REG_BINARY value to registry subkey */
void fn_424b80(const char *subkey, const char *name, int val)
{
    reg_open_inline(subkey);
    RegSetValueExA(reg_key, name, 0, REG_BINARY, (const BYTE *)&val, 4);
}

extern unsigned char reg_enabled_44b880; /* 0x44b880 */

/* 0x4249f0: read 4-byte REG_BINARY value from registry subkey, or return defval */
int fn_4249f0(const char *subkey, const char *name, int defval)
{
    DWORD cb = 4;
    int val;
    DWORD type;

    if (!reg_enabled_44b880)
        return defval;
    reg_open_inline(subkey);
    if (RegQueryValueExA(reg_key, name, 0, &type, (BYTE *)&val, &cb) == 0 && cb == 4 && type == REG_BINARY)
        return val;
    return defval;
}

extern unsigned int rmask_src_44c8c8;   /* 0x44c8c8 */
extern unsigned int gmask_src_44c8cc;   /* 0x44c8cc */
extern unsigned int bmask_src_44c8d0;   /* 0x44c8d0 */
extern unsigned int rmask_44c8b0;       /* 0x44c8b0 */
extern unsigned int gmask_44c8a4;       /* 0x44c8a4 */
extern unsigned int bmask_44c898;       /* 0x44c898 */
extern unsigned int rshift_44c8a8;      /* 0x44c8a8 */
extern unsigned int rbits_44c8ac;       /* 0x44c8ac */
extern unsigned int gshift_44c89c;      /* 0x44c89c */
extern unsigned int gbits_44c8a0;       /* 0x44c8a0 */
extern unsigned int bshift_454868;      /* 0x454868 */
extern unsigned int bbits_44c894;       /* 0x44c894 */
extern unsigned int rgb_mode_44c890;    /* 0x44c890 */

/* 0x427640: compute RGB shift/bit-width fields from r/g/b masks */
void fn_427640(void)
{
    if (dword_4db224 == 8) {
        rmask_44c8b0 = 0;
        gmask_44c8a4 = 0;
        bmask_44c898 = 0;
        rshift_44c8a8 = 0;
        rbits_44c8ac = 0;
        gshift_44c89c = 0;
        gbits_44c8a0 = 0;
        bshift_454868 = 0;
        bbits_44c894 = 0;
        rgb_mode_44c890 = 0;
    } else if (dword_4db224 > 8) {
        unsigned int rm = rmask_src_44c8c8;
        unsigned int gm = gmask_src_44c8cc;
        unsigned int bm = bmask_src_44c8d0;
        unsigned int i, bit;

        rmask_44c8b0 = rm;
        gmask_44c8a4 = gm;
        bmask_44c898 = bm;
        for (i = 0, bit = 1; i < 32; i++, bit <<= 1) {
            if ((rm & bit) == bit) {
                rshift_44c8a8 = i;
                break;
            }
        }
        for (; i < 32; i++, bit <<= 1) {
            if ((rm & bit) == 0) {
                rbits_44c8ac = i - rshift_44c8a8;
                break;
            }
        }
        for (i = 0, bit = 1; i < 32; i++, bit <<= 1) {
            if ((gm & bit) == bit) {
                gshift_44c89c = i;
                break;
            }
        }
        for (; i < 32; i++, bit <<= 1) {
            if ((gm & bit) == 0) {
                gbits_44c8a0 = i - gshift_44c89c;
                break;
            }
        }
        for (i = 0, bit = 1; i < 32; i++, bit <<= 1) {
            if ((bm & bit) == bit) {
                bshift_454868 = i;
                break;
            }
        }
        for (; i < 32; i++, bit <<= 1) {
            if ((bm & bit) == 0) {
                bbits_44c894 = i - bshift_454868;
                break;
            }
        }
        rgb_mode_44c890 = (rbits_44c8ac << 8) + (gbits_44c8a0 << 4) + bbits_44c894;
    }
}

extern HMENU hmenu_453b94;              /* 0x453b94 */
extern HICON hicon_453b68;              /* 0x453b68 */
extern LRESULT CALLBACK window_proc(HWND, UINT, WPARAM, LPARAM); /* 0x41e610 */
extern LRESULT CALLBACK fn_42cb90(HWND, UINT, WPARAM, LPARAM); /* 0x42cb90 */

/* 0x41d9f0: register DDWndClass and DDWinSock window classes */
void fn_41d9f0(void)
{
    WNDCLASSA wc;

    memset(&wc, 0, sizeof(wc));
    hmenu_453b94 = CreateMenu();
    hicon_453b68 = LoadIconA(hinst_453b60, MAKEINTRESOURCEA(0x66));
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = window_proc;
    wc.hInstance = hinst_453b60;
    wc.hIcon = hicon_453b68;
    wc.lpszClassName = "DDWndClass";
    if (!RegisterClassA(&wc))
        error_dialog("Could not register window class");
    memset(&wc, 0, sizeof(wc));
    wc.lpfnWndProc = fn_42cb90;
    wc.hInstance = hinst_453b60;
    wc.lpszClassName = "DDWinSock";
    if (!RegisterClassA(&wc))
        error_dialog("Could not register window class");
}

/* 0x429380: attach DirectDraw backbuffer surfaces (1 and 2) to primary surface */
void fn_429380(VideoMode38 *m)
{
    void *primary = surface_454900->ddsurf;
    void *back1 = 0;
    void *back2 = 0;
    unsigned int caps;
    int hr;
    unsigned int i;

    if (m->flag_1e > 1) {
        caps = 4;
        hr = ((int (__stdcall **)(void *, unsigned int *, void **))(*(void ***)primary))[0xc](
            primary, &caps, &back1);
        if (hr != 0 && !ddraw_err_silent) {
            for (i = 0; i < 96; i++)
                if (ddraw_errors[i].code == hr)
                    break;
            if (i == 96) {
                sprintf(ddraw_err_buf, "Unknown DirectDraw error code %08X", hr);
                ddraw_err_str = ddraw_err_buf;
            } else {
                ddraw_err_str = ddraw_errors[i].msg;
            }
        }
        (&surface_454900)[1]->ddsurf = back1;
        if (m->flag_1e > 2) {
            caps = 0x10;
            hr = ((int (__stdcall **)(void *, unsigned int *, void **))(*(void ***)back1))[0xc](
                back1, &caps, &back2);
            if (hr != 0 && !ddraw_err_silent) {
                for (i = 0; i < 96; i++)
                    if (ddraw_errors[i].code == hr)
                        break;
                if (i == 96) {
                    sprintf(ddraw_err_buf, "Unknown DirectDraw error code %08X", hr);
                    ddraw_err_str = ddraw_err_buf;
                } else {
                    ddraw_err_str = ddraw_errors[i].msg;
                }
            }
            (&surface_454900)[2]->ddsurf = back2;
        }
    }
}

extern char reg_default_453c14[];       /* 0x453c14 */
extern char reg_cur_453c18[];           /* 0x453c18 */
extern HKEY reg_root_44b878;            /* 0x44b878 */
extern char reg_path_453298[];          /* 0x453298 */
extern char reg_class_4522bc[];         /* 0x4522bc */
extern const char *app_company_449ad4;  /* 0x449ad4 */
extern const char *app_name_449ad8;     /* 0x449ad8 */
extern const char *app_ver_449adc;      /* 0x449adc */

/* 0x4248a0: open/create registry subkey (cached by path) */
void fn_4248a0(const char *subkey)
{
    DWORD disp;

    if (!subkey)
        subkey = reg_default_453c14;
    if (reg_key && strcmp(subkey, reg_cur_453c18) == 0)
        return;
    reg_root_44b878 = HKEY_CURRENT_USER;
    strcpy(reg_cur_453c18, subkey);
    if (reg_key)
        RegCloseKey(reg_key);
    if (_strnicmp(subkey, "HKEY_LOCAL_MACHINE:", 19) == 0) {
        reg_root_44b878 = HKEY_LOCAL_MACHINE;
        subkey += 19;
    }
    if (subkey[0] == '\\')
        strcpy(reg_path_453298, subkey + 1);
    else
        sprintf(reg_path_453298, "Software\\%s\\%s\\%s\\%s",
                app_company_449ad4, app_name_449ad8, app_ver_449adc, subkey);
    RegCreateKeyExA(reg_root_44b878, reg_path_453298, 0, reg_class_4522bc,
                    0, KEY_ALL_ACCESS, 0, &reg_key, &disp);
}

/* 0x427cd0: unlock, release, unlink, zero, and free a SurfaceWrap */
unsigned char fn_427cd0(void *arg)
{
    SurfaceWrap *s = (SurfaceWrap *)arg;
    int hr;
    unsigned int i;

    if (!s)
        return 0;
    if (!s->kind)
        return 0;
    if (s->pixels) {
        if (s->kind == 5) {
            void *surf = s->ddsurf;
            hr = ((int (__stdcall **)(void *, void *))(*(void ***)surf))[0x20](surf, s->pixels);
            if (hr != 0 && !ddraw_err_silent) {
                for (i = 0; i < 96; i++)
                    if (ddraw_errors[i].code == hr)
                        break;
                if (i == 96) {
                    sprintf(ddraw_err_buf, "Unknown DirectDraw error code %08X", hr);
                    ddraw_err_str = ddraw_err_buf;
                } else {
                    ddraw_err_str = ddraw_errors[i].msg;
                }
            }
        }
        s->pixels = 0;
        s->pitch = 0;
    }
    switch (s->kind) {
    case 4:
        break;
    case 5: {
        void *surf = s->ddsurf;
        hr = ((int (__stdcall **)(void *))(*(void ***)surf))[2](surf);
        if (hr != 0 && !ddraw_err_silent) {
            for (i = 0; i < 96; i++)
                if (ddraw_errors[i].code == hr)
                    break;
            if (i == 96) {
                sprintf(ddraw_err_buf, "Unknown DirectDraw error code %08X", hr);
                ddraw_err_str = ddraw_err_buf;
            } else {
                ddraw_err_str = ddraw_errors[i].msg;
            }
        }
        break;
    }
    }
    if (s->extra_buf)
        mem_release(s->extra_buf);
    if ((ListNode *)s == list_4548f8) {
        list_4548f8 = (ListNode *)s->next;
        if (list_4548f8)
            list_4548f8->prev = 0;
    } else {
        s->prev->next = s->next;
        if (s->next)
            s->next->prev = s->prev;
    }
    memset(s, 0, sizeof(SurfaceWrap));
    mem_release(s);
    return 1;
}

extern void fn_42d050(void);            /* 0x42d050 */

/* 0x420bc0: pump messages, music fade, and periodic timer callback until matching msg arrives */
void fn_420bc0(int msg_id, int wval, int wmask, int lval, int lmask, int stop_if_not_iconic)
{
    MSG msg;
    LARGE_INTEGER cnt;

    for (;;) {
        fn_425350();
        fn_42d050();
        if (timer_cb_453b98) {
            for (;;) {
                unsigned int raw, now;
                if (timer_qpc_ok) {
                    QueryPerformanceCounter(&cnt);
                    __asm {
                        mov edx, cnt.HighPart
                        mov eax, cnt.LowPart
                        div timer_freq_452e74
                        mov cnt.LowPart, eax
                    }
                    raw = cnt.LowPart;
                } else {
                    raw = timeGetTime();
                }
                now = raw - timer_base_4539d0;
                if (now <= timer_last_453010 + timer_period_453b9c)
                    break;
                ((void (*)(unsigned int))timer_cb_453b98)(timer_last_453010);
                if (timer_flag_453ba0) {
                    timer_last_453010 += ((now - timer_last_453010) / (unsigned int)timer_period_453b9c) * (unsigned int)timer_period_453b9c;
                    break;
                }
                timer_last_453010 += timer_period_453b9c;
            }
        }
        if ((unsigned char)stop_if_not_iconic && !IsIconic(main_window))
            return;
        if (!PeekMessageA(&msg, main_window, 0, 0, PM_REMOVE)) {
            Sleep(2);
            continue;
        }
        if (msg.message == (unsigned int)(msg_id & 0xffff)
            && (int)(msg.wParam & wmask) == wval
            && (int)(msg.lParam & lmask) == lval)
            return;
    }
}

extern unsigned char heap_dumping_4561c4; /* 0x4561c4 */
extern HANDLE heap_mutex_4561b0;        /* 0x4561b0 */
extern void *heap_end_45495c;           /* 0x45495c */

/* 0x42a0c0: dump memory pools and linked list of heap blocks to battery.log */
void fn_42a0c0(void)
{
    MemBlock *b = mem_blocks;
    MemBlock *prev = 0;

    if (heap_dumping_4561c4)
        return;
    heap_dumping_4561c4 = 1;
    WaitForSingleObject(heap_mutex_4561b0, INFINITE);
    log_printf("MEM: Pools dump");
    log_printf("");
    {
        int i;
        for (i = 0; i < 16; i++) {
            if (pool_454970[i].count) {
                int j;
                log_printf("MEM: -- Pool %2u ---- %2u Blocks ------------", i, pool_454970[i].count);
                for (j = 0; j < pool_454970[i].count; j++)
                    log_printf("MEM: Block %2u @ %08Xh, Size %6u, Free space %6u",
                               j, pool_454970[i].ptr[j], pool_454970[i].total_size[j], pool_454970[i].free_size[j]);
                log_printf("");
            }
        }
    }
    log_printf("MEM: Memory Linked-List Dump");
    log_printf("");
    while (b) {
        log_printf("MEM: Block %08X Size %8u Flags %02X Previous %08X Next %08X",
                   b, b->size, (unsigned char)b->tag, b->prev, b->next);
        if (b->prev != prev
            || (char *)b + b->size > (char *)heap_end_45495c
            || ((unsigned int)b->next & 7)
            || (b->next && (char *)b + b->size > (char *)b->next)) {
            log_printf("MEM: Block corrupted, stopping memory dump");
            break;
        }
        prev = b;
        b = b->next;
    }
    ReleaseMutex(heap_mutex_4561b0);
    heap_dumping_4561c4 = 0;
}

extern unsigned char win_mode_453bc4;   /* 0x453bc4: 1=windowed, 2=fullscreen */
extern int saved_x_4db280;              /* 0x4db280 */
extern int saved_y_4db284;              /* 0x4db284 */
extern int saved_w_4db288;              /* 0x4db288 */
extern int saved_h_4db28c;              /* 0x4db28c */
extern unsigned char saved_rect_ok_4db2a8; /* 0x4db2a8 */
extern void menu_build(void);            /* 0x41dc90.
 * Some case has its last two lines in both branches of an if (the compiler
 * merges them, but it decides the registers); which one is a guess */

/* 0x41dab0: switch main_window between fullscreen (1) and windowed (0) */
void fn_41dab0(unsigned char fullscreen, unsigned char show)
{
    RECT rc;

    if (fullscreen) {
        if (win_mode_453bc4 == 1) {
            GetWindowRect(main_window, &rc);
            saved_x_4db280 = rc.left;
            saved_y_4db284 = rc.top;
            saved_w_4db288 = rc.right - rc.left;
            saved_h_4db28c = rc.bottom - rc.top;
            saved_rect_ok_4db2a8 = 1;
        }
        SetMenu(main_window, 0);
        SetWindowLongA(main_window, GWL_STYLE, WS_POPUP);
        SetWindowLongA(main_window, GWL_EXSTYLE, WS_EX_TOPMOST);
        win_mode_453bc4 = 2;
        if (show)
            SetWindowPos(main_window, HWND_TOPMOST, 0, 0,
                         GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN),
                         SWP_FRAMECHANGED);
        if (show && !IsZoomed(main_window))
            ShowWindow(main_window, SW_SHOW);
        return;
    }
    if (win_mode_453bc4 == 2 && saved_rect_ok_4db2a8) {
        ShowWindow(main_window, SW_HIDE);
        MoveWindow(main_window, saved_x_4db280, saved_y_4db284, saved_w_4db288, saved_h_4db28c, 1);
        fn_41fb80();
        window_update_title(main_window, window_state);
    }
    SetWindowLongA(main_window, GWL_STYLE, WS_OVERLAPPEDWINDOW);
    SetWindowLongA(main_window, GWL_EXSTYLE, WS_EX_WINDOWEDGE | WS_EX_CLIENTEDGE);
    menu_build();
    SetWindowPos(main_window, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    win_mode_453bc4 = 1;
    ShowWindow(main_window, SW_SHOW);
    SetForegroundWindow(main_window);
    UpdateWindow(main_window);
    InvalidateRect(GetDesktopWindow(), 0, 1);
}

typedef struct NetNode {
    int pad_00;                         /* 0x00 */
    struct NetNode *next;               /* 0x04 */
    int pad_08;                         /* 0x08 */
    unsigned char state;                /* 0x0c */
    char pad_0d[0x1c - 0x0d];
    void (*cb)(struct NetNode *);       /* 0x1c */
} NetNode;

extern unsigned char net_pending_45ae40; /* 0x45ae40 */
extern HANDLE net_mutex_45ae44;         /* 0x45ae44 */
extern NetNode *net_list_44df14;        /* 0x44df14 */

/* 0x42d050: dispatch pending state-4 network node callbacks under mutex */
void fn_42d050(void)
{
    if (!net_pending_45ae40)
        return;
    WaitForSingleObject(net_mutex_45ae44, INFINITE);
    for (;;) {
        NetNode *n = net_list_44df14;
        NetNode *found;
        while (n && n->next && n->state != 4)
            n = n->next;
        if (n->state == 4)
            found = n;
        else
            found = 0;
        if (!found)
            break;
        found->state = 3;
        ReleaseMutex(net_mutex_45ae44);
        found->cb(found);
        WaitForSingleObject(net_mutex_45ae44, INFINITE);
    }
    net_pending_45ae40 = 0;
    ReleaseMutex(net_mutex_45ae44);
}

typedef struct DdCaps {                 /* 0x16c bytes (DDCAPS) */
    unsigned int dwSize;                /* 0x00 */
    unsigned int dwCaps;                /* 0x04 */
    unsigned int dwCaps2;               /* 0x08 */
    unsigned int pad[0x5b - 3];
} DdCaps;

extern unsigned int crc32_42b520(unsigned int, const void *, unsigned int); /* 0x42b520 */

/* 0x410170: compute CRC32 over len bytes of File* in 32KB chunks, restoring pos */
unsigned int fn_410170(File *f, unsigned int len)
{
    unsigned int pos;
    unsigned int crc;
    void *buf;
    unsigned int chunk;

    pos = file_tell(f);
    crc = 0;
    buf = mem_alloc1(0x8000);
    while (len != 0) {
        chunk = (len > 0x8000) ? 0x8000 : len;
        file_read(f, buf, chunk);
        crc = crc32_42b520(crc, buf, chunk);
        len -= chunk;
    }
    mem_free1(buf);
    file_seek(f, pos);
    return crc;
}

extern int __stdcall dlg_crash_proc(HWND, UINT, WPARAM, LPARAM); /* 0x4218b0 */

/* 0x41d8e0: SEH exception filter showing crash dialog 0x93 */
int fn_41d8e0(void **ep)
{
    unsigned int code;
    LARGE_INTEGER cnt1, cnt2;
    unsigned int raw, t0;
    int ret;

    code = **(unsigned int **)ep;
    if (code != 0xc0000005 && code != 0xc000008e && code != 0xc0000092 &&
        code != 0xc000001d && code != 0xc0000006 && code != 0xc0000094 &&
        code != 0xc0000096 && code != 0xc00000fd)
        return 0;

    if (timer_qpc_ok) {
        QueryPerformanceCounter(&cnt1);
        __asm {
            mov edx, cnt1.HighPart
            mov eax, cnt1.LowPart
            div timer_freq_452e74
            mov cnt1.LowPart, eax
        }
        raw = cnt1.LowPart;
    } else {
        raw = timeGetTime();
    }
    t0 = raw - timer_base_4539d0;
    fn_427f60(0);
    ShowWindow(main_window, 0);
    ret = DialogBoxParamA(hinst_453b60, MAKEINTRESOURCEA(0x93), NULL, dlg_crash_proc, (LPARAM)ep);
    if (timer_qpc_ok) {
        QueryPerformanceCounter(&cnt2);
        __asm {
            mov edx, cnt2.HighPart
            mov eax, cnt2.LowPart
            div timer_freq_452e74
            mov cnt2.LowPart, eax
        }
        raw = cnt2.LowPart;
    } else {
        raw = timeGetTime();
    }
    timer_pause_453b80 += (raw - t0) - timer_base_4539d0;
    return ret;
}

/* 0x417810: draw 1x1, 2x1, 2x2, or 3x3+wings solid particle on locked surface */
void fn_417810(int x, int y, int size, unsigned char color)
{
    unsigned char *p = (unsigned char *)dword_4db264 + y * dword_4db260 + x;

    switch (size & 3) {
    case 0:
        *p = color;
        break;
    case 1:
        p[0] = color;
        p[1] = color;
        break;
    case 2:
        *p++ = color;
        *p = color;
        p += dword_4db260 - 1;
        p[0] = color;
        p[1] = color;
        break;
    default:
        *p++ = color;
        *p++ = color;
        *p = color;
        p += dword_4db260 - 3;
        *p++ = color;
        *p++ = color;
        *p++ = color;
        *p++ = color;
        *p = color;
        p += dword_4db260 - 3;
        *p++ = color;
        *p = color;
        p[1] = color;
        break;
    }
}

/* 0x40e800: draw sprite frame with viewport culling and flip/mode dispatch */
void fn_40e800(int x, int y, int dir, int mode, int frame)
{
    extern int screen_height;           /* 0x4db258 */
    Frame *fr;
    void *data;
    int w, h;

    if (frame <= 0 || frame >= 5000)
        return;
    fr = &frames_481f80[frame];
    data = fr->data;
    if (!data)
        return;
    w = fr->width;
    h = fr->height;
    y += fr->field_0a;
    if (dir < 0) {
        x -= fr->pad_08;
        if (x - w >= screen_width || y >= screen_height || x <= 0 || y + h < 0)
            return;
    } else {
        x += fr->pad_08;
        if (x >= screen_width || y >= screen_height || x + w < 0 || y + h < 0)
            return;
    }
    if (mode == 1) {
        if (dir < 0)
            ((void (*)(void *, int, int))fnptr_46ed8c)(data, x, y);
        else
            ((void (*)(void *, int, int))fnptr_46ed9c)(data, x, y);
    } else {
        if (dir < 0)
            ((void (*)(void *, int, int))fnptr_46ed84)(data, x, y);
        else
            ((void (*)(void *, int, int))fnptr_46ed90)(data, x, y);
    }
}

extern int fn_4104c0(File *, int);      /* 0x4104c0 */

/* 0x410410: open and load .j2t tileset file */
int fn_410410(char *path)
{
    File *f;

    if (strrchr(path, '.') && strrchr(path, '.') > strrchr(path, '\\'))
        *strrchr(path, '.') = '\0';
    strcat(path, ".j2t");
    f = fn_42ab10(path);
    if (!f)
        return -1;
    fn_4104c0(f, file_size(f));
    file_close(f);
    return 0;
}

extern unsigned int shot_num_452848;    /* 0x452848 */
extern int dword_4c1404;                /* 0x4c1404 */
extern void fn_418a00(char *, void *, int, int, int, void *); /* 0x418a00 */
extern void fn_418ba0(char *, void *, int, int, int);         /* 0x418ba0 */

/* 0x418d00: capture screenshot to Batt%04u.pcx (8bpp) or .tga (16bpp) */
void fn_418d00(void)
{
    extern int screen_height;           /* 0x4db258 */
    char name[32];
    unsigned char locked;

    locked = (unsigned char)(dword_4db264 == 0);
    shot_num_452848++;
    sprintf(name, "Batt%04u", shot_num_452848);
    if (dword_4db224 == 8) {
        strcat(name, ".pcx");
        if (locked)
            fn_40ef40(0);
        fn_418a00(name, (void *)dword_4db264, screen_width, screen_height, dword_4db260, pal_4d7900);
        if (locked)
            fn_40efe0(0);
    } else {
        strcat(name, ".tga");
        if (locked)
            fn_40ef40(0);
        fn_418ba0(name, (void *)dword_4db264, screen_width, screen_height, dword_4db260);
        if (locked)
            fn_40efe0(0);
    }
    dword_4c1404 = 0;
}

extern void (__cdecl *fnptr_44b860)(void *, const void *, unsigned int); /* 0x44b860 */

/* 0x429fc0: software surface-to-surface blit (BltArgs) */
unsigned char __fastcall fn_429fc0(BltArgs *a)
{
    SurfaceWrap *dst = a->dst;
    SurfaceWrap *src = a->src;
    RECT *dr = a->dst_rect;
    unsigned char *dp = (unsigned char *)dst->ddsurf;
    unsigned char *sp = (unsigned char *)src->ddsurf;
    int dpitch = dst->sw_pitch;
    int spitch = src->sw_pitch;
    unsigned char shift = (unsigned char)dst->bpp >> 4;
    int w, h;

    if (dr) {
        RECT *sr;
        w = (dr->right - dr->left) << shift;
        h = dr->bottom - dr->top;
        dp += dr->left << shift;
        if (dr->top)
            dp += dpitch * dr->top;
        sr = a->src_rect;
        sp += sr->left << shift;
        if (sr->top)
            sp += spitch * sr->top;
    } else {
        w = dst->width << shift;
        h = src->height;
        if (w == dpitch && dpitch == spitch) {
            fnptr_44b860(dp, sp, h * w);
            return 1;
        }
    }
    while (h-- != 0) {
        memcpy(dp, sp, w);
        dp += dpitch;
        sp += spitch;
    }
    return 1;
}

typedef struct AnimsInfo {              /* at 0x446408 */
    char name[12];                      /* 0x00: "Anims.j2a" */
    unsigned int size;                  /* 0x0c: 0x446414 */
    unsigned int crc;                   /* 0x10: 0x446418 */
} AnimsInfo;

typedef struct AnimsHdr {
    char magic[8];                      /* 0x00 */
    unsigned int hdr_size;              /* 0x08 */
    unsigned short version;             /* 0x0c */
    unsigned char field_0e;             /* 0x0e */
    unsigned char field_0f;             /* 0x0f */
    unsigned int file_len;              /* 0x10 */
    unsigned int crc;                   /* 0x14 */
    unsigned int field_18;              /* 0x18 */
} AnimsHdr;

extern AnimsInfo anims_info_446408;     /* 0x446408 */
extern File *anims_file_4522b8;         /* 0x4522b8 */
extern AnimsHdr *anims_hdr_4522b4;      /* 0x4522b4 */

/* 0x40ff60: open and validate Anims.j2a animation library header and CRC */
int fn_40ff60(void)
{
    AnimsHdr hdr;
    unsigned int payload_len = anims_info_446408.size - 0x1c;

    log_printf("Reading animation library");
    anims_file_4522b8 = fn_42ab10(anims_info_446408.name);
    if (!anims_file_4522b8)
        error_reinstall("Could not find the Animation library file '%s'.", anims_info_446408.name);
    file_read(anims_file_4522b8, &hdr, 12);
    fn_420420();
    if (memcmp(hdr.magic, "ALIB\x00\xba\xbe\x00", 8) != 0)
        return -3;
    anims_hdr_4522b4 = (AnimsHdr *)mem_alloc1(hdr.hdr_size);
    file_read(anims_file_4522b8, (char *)anims_hdr_4522b4 + 12, hdr.hdr_size - 12);
    file_seek(anims_file_4522b8, 0x1c);
    if (anims_hdr_4522b4->version != 0x200 ||
        anims_hdr_4522b4->file_len != (unsigned int)file_size(anims_file_4522b8) ||
        anims_hdr_4522b4->field_0e != 8 ||
        anims_hdr_4522b4->field_0f != 0x18 ||
        anims_hdr_4522b4->field_18 != 0x1b ||
        anims_hdr_4522b4->file_len != anims_info_446408.size ||
        anims_hdr_4522b4->crc != anims_info_446408.crc ||
        (unsigned int)file_size(anims_file_4522b8) != anims_info_446408.size ||
        (flag_453bc8 && fn_410170(anims_file_4522b8, payload_len) != anims_info_446408.crc)) {
        error_reinstall("The Animation library file '%s' is incomplete, corrupt or of an unknown version.", anims_info_446408.name);
    }
    return 0;
}

extern unsigned char pal_save_4afce0[256][4]; /* 0x4afce0 */
extern unsigned char *pic_452c54;             /* 0x452c54 */
extern void fn_40e8f0(void);                  /* 0x40e8f0 */

/* 0x41b010: load and display level loading screen picture */
void fn_41b010(void)
{
    extern int screen_height;           /* 0x4db258 */
    unsigned char *pic;
    int y;

    memcpy(pal_save_4afce0, pal_4d7900, 1024);
    if (strstr(_strupr(level_4d82e0.name), "BINNEN"))
        pic = (unsigned char *)fn_40fa70((int)"Picture.Level1b", 10);
    else if (strstr(_strupr(level_4d82e0.name), "RAIN"))
        pic = (unsigned char *)fn_40fa70((int)"Picture.Level2b", 10);
    else
        pic = (unsigned char *)fn_40fa70((int)"Picture.Level3b", 10);
    pic_452c54 = pic;
    memcpy(pal_4d7900, pic + 12, 1024);
    fn_40e8f0();
    fn_420420();
    if (fn_40ef40(0)) {
        for (y = 0; y < screen_height; y++)
            memcpy((unsigned char *)dword_4db264 + y * dword_4db260,
                   pic_452c54 + 0x40c + y * screen_width, screen_width);
        fn_40efe0(0);
        fn_40f060(0);
    }
    if (!flag_453bc8)
        fn_420580(200, (int)one_41b130, 1);
}

typedef struct StartPos {
    int x;
    int y;
} StartPos;

/* 0x408b50: scan event map for start positions (0x1d) and place player */
void fn_408b50(int player_idx)
{
    StartPos *positions;
    int count;
    int y, x;

    positions = (StartPos *)fn_42a9e0(0, 0x4000);
    players[player_idx].start_y = 0xffe00000;
    players[player_idx].y = 0xffe00000;
    players[player_idx].start_x = 0xa00000;
    players[player_idx].x = 0xa00000;
    count = 0;
    for (y = 0; y <= level_4d82e0.map_h; y++) {
        for (x = 0; x <= level_4d82e0.map_w; x++) {
            if ((unsigned char)event_map_rows[y][x] == 0x1d && count < 2048) {
                log_printf("found (%i,%i)", x, y);
                positions[count].x = x << 21;
                positions[count].y = y << 21;
                count++;
            }
        }
    }
    if (count == 0) {
        error_dialog("No Start positions found!");
        return;
    }
    {
        int pick = player_idx % count;
        players[player_idx].x = players[player_idx].start_x = positions[pick].x;
        players[player_idx].y = players[player_idx].start_y = positions[pick].y;
    }
}

/* 0x408c60: find nearest active object matching event (and optional state >= 0) */
int fn_408c60(int x, int y, int max_dist_sq, int event_id, int state)
{
    int best_dist = max_dist_sq;
    int best = -1;
    int i;

    if (state >= 0) {
        for (i = 1; i < object_count; i++) {
            if (objects[i].event == event_id && objects[i].behavior && objects[i].state == state) {
                int dx = (x - objects[i].x) / 65536;
                int dy = (y - objects[i].y) / 65536;
                int d = dx * dx + dy * dy;
                if (d < best_dist) {
                    best_dist = d;
                    best = i;
                }
            }
        }
    } else {
        for (i = 1; i < object_count; i++) {
            if (objects[i].event == event_id && objects[i].behavior) {
                int dx = (x - objects[i].x) / 65536;
                int dy = (y - objects[i].y) / 65536;
                int d = dx * dx + dy * dy;
                if (d < best_dist) {
                    best_dist = d;
                    best = i;
                }
            }
        }
    }
    return best;
}

extern unsigned char *tile_gfx_4a93e4[];      /* 0x4a93e4 */
extern RECT tile_rect_4527d0;           /* 0x4527d0 */
extern int tile_cache_452808[8];        /* 0x452808 */
extern int tile_cache_idx_45283c;       /* 0x45283c */
extern unsigned char fn_427e30(void *, int);     /* 0x427e30 */

/* 0x415f80: look up or upload 32x32 tile into 8-slot surface_4527e4 cache */
RECT * __fastcall fn_415f80(int tile_id)
{
    int i;
    int slot;
    unsigned char *src, *dst;

    if (((unsigned char *)surface_4527e4)[0x38]) {
        for (i = 0; i < 8; i++)
            tile_cache_452808[i] = -1;
        ((unsigned char *)surface_4527e4)[0x38] = 0;
    }
    tile_rect_4527d0.top = 0;
    tile_rect_4527d0.bottom = 32;
    for (i = 0; i < 8; i++) {
        if (tile_cache_452808[i] == tile_id) {
            tile_rect_4527d0.left = i << 5;
            tile_rect_4527d0.right = (i + 1) << 5;
            return &tile_rect_4527d0;
        }
    }
    slot = tile_cache_idx_45283c;
    tile_cache_452808[slot] = tile_id;
    tile_rect_4527d0.left = slot << 5;
    tile_rect_4527d0.right = (slot + 1) << 5;
    fn_427940(surface_4527e4);
    dst = (unsigned char *)((SurfaceWrap *)surface_4527e4)->pixels + (tile_cache_idx_45283c << 5);
    src = tile_gfx_4a93e4[tile_id];
    for (i = 0; i < 32; i++) {
        memcpy(dst, src, 32);
        dst += ((SurfaceWrap *)surface_4527e4)->pitch;
        src += 32;
    }
    fn_427a80(surface_4527e4);
    fn_427e30(surface_4527e4, 0);
    tile_cache_idx_45283c = (tile_cache_idx_45283c + 1) & 7;
    return &tile_rect_4527d0;
}

extern void fn_408460(void);            /* 0x408460 */
extern char *version_449ac8;            /* 0x449ac8 */
extern int cfg_4b11d0[3];               /* 0x4b11d0 */
extern int dword_44c61c;                /* 0x44c61c */
extern char flag_44ae94;                /* 0x44ae94 */
extern char flag_44ae90;                /* 0x44ae90 */

/* 0x4085c0: load BATTERY.CFG and registry graphics preferences */
void fn_4085c0(void)
{
    File *f;
    unsigned int ver;

    fn_408460();
    f = fn_42ab10("BATTERY.CFG");
    if (f) {
        unsigned int expected = *(unsigned int *)(version_449ac8 + 2);
        file_set_flag5(f);
        file_read(f, &ver, 4);
        if (ver == expected) {
            file_read(f, cfg_4b11d0, 12);
            file_read(f, key_binds_4c5440, 0x180);
            file_read(f, &byte_44b8a4, 4);
            file_read(f, &byte_44b8a8, 4);
            file_read(f, &dword_44b8a0, 4);
            file_read(f, &dword_44c61c, 4);
            file_read(f, &dword_44c620, 4);
        }
        if (file_take_flag6(f))
            fn_408460();
        file_close(f);
    }
    flag_44ae8c = (char)fn_4249f0(0, "MMX Support", 1);
    byte_452748 = (char)fn_4249f0(0, "Hardware Acceleration", 1);
    flag_44ae94 = (char)fn_4249f0(0, "Textured Background", 1);
    flag_44ae90 = (char)fn_4249f0(0, "Ambient Lighting", 1);
}

/* 0x408700: save BATTERY.CFG and registry graphics preferences */
void fn_408700(void)
{
    File *f;
    unsigned int ver;

    f = ((File *(*)(const char *, int))fn_42ab90)("BATTERY.CFG", 1);
    if (f) {
        file_set_flag5(f);
        ver = *(unsigned int *)(version_449ac8 + 2);
        file_write(f, &ver, 4);
        file_write(f, cfg_4b11d0, 12);
        file_write(f, key_binds_4c5440, 0x180);
        file_write(f, &byte_44b8a4, 4);
        file_write(f, &byte_44b8a8, 4);
        file_write(f, &dword_44b8a0, 4);
        file_write(f, &dword_44c61c, 4);
        file_write(f, &dword_44c620, 4);
        if (file_take_flag6(f))
            log_printf("Warning: Could not save config!");
        file_close(f);
    } else {
        log_printf("Warning: Could not save config!");
    }
    fn_424b80(0, "MMX Support", (unsigned char)flag_44ae8c);
    fn_424b80(0, "Hardware Acceleration", (unsigned char)byte_452748);
    fn_424b80(0, "Textured Background", (unsigned char)flag_44ae94);
    fn_424b80(0, "Ambient Lighting", (unsigned char)flag_44ae90);
}

typedef struct PlibHdr {                /* 0x1c bytes, at 0x452288 */
    char magic[8];                      /* 0x00 */
    unsigned int version;               /* 0x08: 0x100 */
    unsigned int file_len;              /* 0x0c */
    unsigned int crc;                   /* 0x10 */
    unsigned int dir_comp;              /* 0x14 */
    unsigned int dir_uncomp;            /* 0x18 */
} PlibHdr;

extern char *plib_name_44aadc;          /* 0x44aadc */
extern PlibHdr plib_hdr_452288;         /* 0x452288 */

/* 0x40faf0: open and validate PLIB archive and decompress entry directory */
void fn_40faf0(void)
{
    int base_off;
    int i;

    file_4522a8 = fn_42ab10(plib_name_44aadc);
    if (!file_4522a8)
        error_reinstall("Could not find the library file '%s'.", plib_name_44aadc);
    file_read(file_4522a8, &plib_hdr_452288, sizeof(PlibHdr));
    if (memcmp(plib_hdr_452288.magic, "PLIB\xde\xad\xba\xbe", 8) != 0 ||
        plib_hdr_452288.version != 0x100 ||
        plib_hdr_452288.file_len != (unsigned int)file_size(file_4522a8) ||
        plib_hdr_452288.crc != fn_410170(file_4522a8, plib_hdr_452288.file_len - 0x1c)) {
        error_reinstall("The library file '%s' is incomplete, corrupt or of an unknown version.", plib_name_44aadc);
    }
    entries_4522b0 = (Entry34 *)mem_alloc1(plib_hdr_452288.dir_uncomp);
    fn_410200(file_4522a8, entries_4522b0, plib_hdr_452288.dir_uncomp, plib_hdr_452288.dir_comp);
    base_off = file_tell(file_4522a8);
    count_4522a4 = plib_hdr_452288.dir_uncomp / sizeof(Entry34);
    for (i = 0; i < count_4522a4; i++)
        entries_4522b0[i].offset += base_off;
    flag_4522ac = 1;
}

extern int joy_ok_4dabc0[4][8];         /* 0x4dabc0 */

/* 0x408460: initialize default config, joystick presence, audio, and keybinds */
void fn_408460(void)
{
    int i;

    cfg_4b11d0[0] = 0;
    for (i = 0; i < 4; i++)
        joy_ok_4dabc0[i][0] = (unsigned char)joystick_present(i);
    dword_44b8a0 = 0;
    *(int *)&byte_44b8a4 = 0x80;
    *(int *)&byte_44b8a8 = 0x40;
    dword_44c620 = 0x5622;
    dword_44c61c = 3;

    key_binds_4c5440[2] = 0x128;
    key_binds_4c5440[0] = 0x126;
    key_binds_4c5440[4] = 0x125;
    key_binds_4c5440[6] = 0x127;
    key_binds_4c5440[8] = 0x20;
    key_binds_4c5440[10] = 0x0d;
    key_binds_4c5440[12] = 0x111;
    key_binds_4c5440[13] = 0x11;
    key_binds_4c5440[14] = 0x10;

    key_binds_4c5440[18] = 'S';
    key_binds_4c5440[16] = 'W';
    key_binds_4c5440[20] = 'A';
    key_binds_4c5440[22] = 'D';
    key_binds_4c5440[24] = 'H';
    key_binds_4c5440[26] = 'F';
    key_binds_4c5440[28] = 'G';
    key_binds_4c5440[30] = 'J';

    for (i = 2; i < 6; i++) {
        key_binds_4c5440[i * 16 + 2] = 0x404;
        key_binds_4c5440[i * 16 + 0] = 0x403;
        key_binds_4c5440[i * 16 + 4] = 0x401;
        key_binds_4c5440[i * 16 + 6] = 0x402;
        key_binds_4c5440[i * 16 + 8] = 0x801;
        key_binds_4c5440[i * 16 + 12] = 0x802;
        key_binds_4c5440[i * 16 + 10] = 0x804;
        key_binds_4c5440[i * 16 + 14] = 0x840;
    }
}

extern void fn_40ed10(int);             /* 0x40ed10 */
extern void fn_40e980(void);            /* 0x40e980 */
extern void fn_4091c0(void);            /* 0x4091c0 */
extern void fn_40c4f0(int);             /* 0x40c4f0 */
extern void fn_401ad0(void);            /* 0x401ad0 */
extern void fn_41fde0(void);            /* 0x41fde0 */
extern unsigned char byte_45488c;       /* 0x45488c */
extern int dword_4c5424;                /* 0x4c5424 */
extern int dword_4daba8;                /* 0x4daba8 */
extern unsigned char quit_flag_453bd0;  /* 0x453bd0 */

/* 0x401c80: top-level game entry (video init, menu/level loop, shutdown) */
int fn_401c80(void)
{
    VideoMode mode;

    fn_420420();
    fn_40ed10(-1);
    memset(&mode, 0, sizeof(mode));
    mode.width = 640;
    mode.height = 480;
    mode.bpp = 8;
    mode.driver = byte_45488c;
    mode.pad_1d[0] = 0;
    if (!video_try_mode(&mode)) {
        mode.width = 640;
        mode.height = 400;
        if (!video_try_mode(&mode))
            video_mode_error(&mode);
    }
    fn_40e980();
    fn_4085c0();
    fn_4091c0();
    flag_452210 = 0;
    do {
        if (!dword_4c5424)
            fn_40c4f0(1);
        if (dword_4daba8 != 4) {
            if (!quit_flag_453bd0)
                fn_401ad0();
        }
    } while (dword_4daba8 != 4 && !quit_flag_453bd0);
    reg_flush();
    log_printf("total memory %u, largest block %u", mem_free_largest(), mem_free_total());
    log_printf("Normally exiting program");
    fn_408700();
    fn_40e390();
    fn_41fde0();
    return 0;
}

extern int dword_4daba0;                /* 0x4daba0 */
extern int dword_4b12e8;                /* 0x4b12e8 */
extern int dword_4b00f8;                /* 0x4b00f8 */
extern int dword_4dabac;                /* 0x4dabac */
extern unsigned char byte_44c618;       /* 0x44c618 */
extern int fn_410290(char *);           /* 0x410290 */
extern void fn_40e9f0(void);            /* 0x40e9f0 */
extern void fn_407670(void);            /* 0x407670 */
extern int fn_41b450(int);              /* 0x41b450 */
extern void fn_401860(void);            /* 0x401860 */
extern void fn_415220(void);            /* 0x415220 */

/* 0x401ad0: load and run levels until exit or quit */
void fn_401ad0(void)
{
    int err;

    player_reset(0);
    dword_4daba0 = 0;
    level_4d82e0.in_level = 1;
    dword_4c5424 = 0;
    do {
        dword_4daba8 = 0;
        ((void (*)(int))fn_41b010)(0);
        fn_4100c0();
        err = fn_410290(level_4d82e0.name);
        if (err != 0) {
            switch (err) {
            case -1:
                if (dword_4b12e8 > 0)
                    error_dialog("Downloading from changed content not supported yet!");
                else
                    error_reinstall("Could not find level file or tileset for level \"%s\".", level_4d82e0.name);
                break;
            case -3:
            case -5:
            case -6:
            case -8:
            case -9:
                error_reinstall("Could not load level file \"%s\" because the level file or tileset has been damaged.", level_4d82e0.name);
                break;
            case -4:
                error_reinstall("The level file \"%s\" cannot be loaded because of a version conflict.", level_4d82e0.name);
                break;
            case -7:
                error_fixable("There is not enough memory to load the level file \"%s\".", level_4d82e0.name);
                break;
            }
        }
        fn_41b140();
        music_load_level();
        fn_40e9f0();
        fn_407670();
        fn_420420();
        fn_408b50(0);
        fn_409510(0);
        if (dword_4b00f8 >= 256) {
            log_printf("load events");
            fn_41b450(dword_4b00f8);
        } else {
            events_init(0);
        }
        dword_4b00f8 = 0;
        dword_4dabac = 0;
        music_play_level();
        fn_40e390();
        fn_40e8f0();
        fn_401860();
        fn_40e390();
        if (byte_44c618)
            fn_4194f0();
        fn_4100c0();
        if (dword_4daba8 == 6)
            dword_4daba8 = 0;
    } while (dword_4daba8 == 0 && !quit_flag_453bd0);
    level_4d82e0.in_level = 0;
    if (!quit_flag_453bd0)
        dword_4daba8 = 0;
    fn_415220();
}

extern int fn_4106a0(File *, char *, int); /* 0x4106a0 */

/* 0x410290: open .j2l level file, parse via fn_4106a0, and log any error */
int fn_410290(char *name)
{
    char path[260];
    File *f;
    int err;

    strcpy(path, name);
    if (strrchr(path, '.') && strrchr(path, '.') > strrchr(path, '\\'))
        *strrchr(path, '.') = '\0';
    strcat(path, ".j2l");
    f = fn_42ab10(path);
    if (!f)
        error_reinstall("Could not find the level file %s.", path);
    err = fn_4106a0(f, path, file_size(f));
    file_close(f);
    switch (err) {
    case -1:
        log_printf("Warning! LoadLevel(%s): File not found", name);
        break;
    case -3:
        log_printf("Warning! LoadLevel(%s): Header corrupt", name);
        break;
    case -4:
        log_printf("Warning! LoadLevel(%s): Incorrect version", name);
        break;
    case -5:
        log_printf("Warning! LoadLevel(%s): Premature end of file", name);
        break;
    case -6:
        log_printf("Warning! LoadLevel(%s): CRC error, file corrupt", name);
        break;
    case -7:
        log_printf("Warning! LoadLevel(%s): Out of memory", name);
        break;
    case -8:
        log_printf("Warning! LoadLevel(%s): Decompression error", name);
        break;
    case -9:
        log_printf("Warning! LoadLevel(%s): File corrupt", name);
        break;
    }
    return err;
}

/* 0x40bbe0: check solid floor ahead of player 0 and no nearby platform objects */
int fn_40bbe0(void)
{
    int ok = 0;
    int px, py, step, i;

    if (players[0].field_0b0 == 0 && players[0].field_164 == 0) {
        px = (players[0].x / 65536 - 20) << 16;
        py = (players[0].y / 65536 + 46) << 16;
        step = (-players[0].field_045) << 16;
        for (i = 0; i < 88; i++) {
            if (!fn_407990(px, py))
                goto done;
            px += step;
        }
        for (i = 1; i < object_count; i++) {
            if (objects[i].behavior == obj_405db0 || objects[i].behavior == obj_4029f0) {
                int dx = (players[0].x - objects[i].x) / 65536;
                int dx2 = dx * dx;
                if (dx2 < 0x10000) {
                    int dy = (players[0].y - objects[i].y) / 65536;
                    if (dy * dy + dx2 < 0x10000)
                        goto done;
                }
            }
        }
        ok = 1;
    }
done:
    return ok;
}

extern int dword_4af440;                /* 0x4af440 */

/* 0x40c840: display Picture.credits screen for up to 8s or until keypress */
void fn_40c840(void)
{
    extern int screen_height;           /* 0x4db258 */
    int faded = 0;
    unsigned int deadline;

    fn_40e390();
    img_452204 = (unsigned char *)fn_40fa70((int)"Picture.credits", 10);
    memcpy(pal_4d7900, img_452204 + 12, 1024);
    while (key2_queue_pop())
        fn_420420();
    while (key_queue_pop())
        fn_420420();
    deadline = fn_41fcd0() + 8000;
    if (byte_44c618)
        sound_425da0(dword_4af440, -1, 0xff, 32, 0);
    do {
        fn_420420();
        if (fn_40ef40(0)) {
            int y;
            for (y = 0; y < screen_height; y++)
                memcpy((unsigned char *)dword_4db264 + y * dword_4db260,
                       img_452204 + y * 640 + 0x40c, screen_width);
            fn_40efe0(0);
            fn_40f060(0);
        }
        if (!faded) {
            fn_40c200(1);
            faded = 1;
        }
    } while (!key_queue_pop() && fn_41fcd0() <= deadline && !quit_flag_453bd0);
    fn_42a970(10);
    dword_4daba0 = 0;
}

typedef struct TileCache1c {            /* 0x1c bytes */
    int field_00;                       /* 0x00 */
    int field_04;                       /* 0x04 */
    unsigned int timestamp;             /* 0x08 */
    int field_0c;                       /* 0x0c */
    int slot_a;                         /* 0x10 */
    int slot_b;                         /* 0x14 */
    unsigned char flag_18;              /* 0x18 */
    unsigned char pad[3];
} TileCache1c;

typedef struct TileFree8 {              /* 8 bytes */
    int slot_a;                         /* 0x00 */
    int slot_b;                         /* 0x04 */
} TileFree8;

typedef struct CacheState1c {           /* 0x1c bytes, at 0x4527e8 */
    TileFree8 *free_slots;              /* 0x00: 0x4527e8 */
    void **surfaces;                    /* 0x04: 0x4527ec */
    int surf_count;                     /* 0x08: 0x4527f0 */
    int free_count;                     /* 0x0c: 0x4527f4 */
    int total;                          /* 0x10: 0x4527f8 */
    int count;                          /* 0x14: 0x4527fc */
    TileCache1c *tbl;                   /* 0x18: 0x452800 */
} CacheState1c;

extern CacheState1c tile_cache_4527e8;  /* 0x4527e8 */
extern void __fastcall fn_415840(int, int); /* 0x415840 */

extern unsigned int dword_4a87c8;       /* 0x4a87c8 */
extern int max_cache_44ae98;            /* 0x44ae98 */
typedef struct SurfDescInit {           /* 0x1c bytes */
    unsigned char mem_type;             /* 0x00 */
    char pad_01[3];
    int width;                          /* 0x04 */
    int height;                         /* 0x08 */
    unsigned char bpp;                  /* 0x0c */
    unsigned char flags;                /* 0x0d */
    char pad_0e[2];
    unsigned int r_mask;                /* 0x10 */
    unsigned int g_mask;                /* 0x14 */
    unsigned int b_mask;                /* 0x18 */
} SurfDescInit;

/* 0x415a30: allocate hardware tile-cache and section-cache surfaces in VRAM */
void fn_415a30(void)
{
    extern int screen_height;           /* 0x4db258 */
    CacheState1c *st = &tile_cache_4527e8;
    SurfDescInit tile_desc;
    SurfDescInit sect_desc;
    int rows_per_surf;
    int sections;
    int i;

    sect_desc.mem_type = 1;
    sect_desc.width = 128;
    sect_desc.height = 0;
    sect_desc.bpp = 0;
    sect_desc.flags = 0;
    sect_desc.r_mask = 0;
    sect_desc.g_mask = 0;
    sect_desc.b_mask = 0;

    tile_desc.mem_type = 1;
    tile_desc.width = 256;
    tile_desc.height = 32;
    tile_desc.bpp = 0;
    tile_desc.flags = 0;
    tile_desc.r_mask = 0;
    tile_desc.g_mask = 0;
    tile_desc.b_mask = 0;

    sections = dword_4a87c8 >> 3;
    rows_per_surf = screen_height / 32;

    surface_4527e4 = (void *)fn_427b60(&tile_desc);
    if (!surface_4527e4)
        error_fixable("Cannot create a tiles cache surface sized 256x32 in the video memory");
    for (i = 0; i < 8; i++)
        tile_cache_452808[i] = -1;
    memset(st, 0, sizeof(CacheState1c));
    st->count = sections;
    st->total = 0;
    st->surf_count = 0;
    st->tbl = (TileCache1c *)(((unsigned int)fn_42a830(3, sections * sizeof(TileCache1c) + 0x3c) + 0x1f) & ~0x1f);
    st->free_slots = (TileFree8 *)fn_42a830(3, max_cache_44ae98 * sizeof(TileFree8));
    st->surfaces = (void **)fn_42a830(3, max_cache_44ae98 * sizeof(void *));
    for (i = 0; i < sections; i++)
        st->tbl[i].slot_b = -1;
    ddraw_err_silent = 1;
    sect_desc.height = rows_per_surf << 5;
    while (st->total < max_cache_44ae98) {
        void *surf = (void *)fn_427b60(&sect_desc);
        if (!surf)
            break;
        st->surfaces[st->surf_count] = surf;
        st->surf_count++;
        for (i = 0; i < rows_per_surf; i++) {
            st->free_slots[st->total].slot_b = i << 5;
            st->free_slots[st->total].slot_a = (int)surf;
            st->total++;
            if (st->total == max_cache_44ae98)
                break;
        }
        fn_427e30(surf, 0);
    }
    ddraw_err_silent = 0;
    flag_452828 = 1;
    st->free_count = st->total;
    log_printf("CACHE: Created section cache with %u entries", st->total);
}

extern unsigned char layer_tex_flag_46ef28[8]; /* 0x46ef28 */
extern int dword_4c55c0;                /* 0x4c55c0 */
extern int dword_4d7d00;                /* 0x4d7d00 */
extern int dword_4d58e0;                /* 0x4d58e0 */
extern int vp_w_4b0104;                 /* 0x4b0104 */
extern int vp_h_4b0100;                 /* 0x4b0100 */

/* 0x40e9f0: configure 1/2/3/4-player splitscreen viewport rectangles */
void fn_40e9f0(void)
{
    extern int screen_height;           /* 0x4db258 */
    int p;

    if (dword_4c55c0 == 1) {
        dword_4d7d00 = 0;
        dword_4d58e0 = 0;
        vp_w_4b0104 = screen_width;
        vp_h_4b0100 = screen_height;
        p = ((int (*)(int))zero_40e970)(1);
        players[p].vp_x = 0;
        players[p].vp_x0 = 0;
        players[p].vp_y = 0;
        players[p].vp_y0 = 0;
    } else if (dword_4c55c0 == 2) {
        if (!level_4d82e0.split_vert) {
            vp_w_4b0104 = screen_width;
            vp_h_4b0100 = screen_height / 2;
            p = ((int (*)(int))zero_40e970)(1);
            players[p].vp_x = 0;
            players[p].vp_x0 = 0;
            players[p].vp_y = 0;
            players[p].vp_y0 = 0;
            p = ((int (*)(int))zero_40e970)(2);
            players[p].vp_x = 0;
            players[p].vp_x0 = 0;
            players[p].vp_y = screen_height / 2;
            players[p].vp_y0 = screen_height / 2;
        } else {
            vp_w_4b0104 = screen_width / 2;
            vp_h_4b0100 = screen_height;
            p = ((int (*)(int))zero_40e970)(1);
            players[p].vp_x = 0;
            players[p].vp_x0 = 0;
            players[p].vp_y = 0;
            players[p].vp_y0 = 0;
            p = ((int (*)(int))zero_40e970)(2);
            players[p].vp_x = screen_width / 2;
            players[p].vp_x0 = screen_width / 2;
            players[p].vp_y = 0;
            players[p].vp_y0 = 0;
        }
    } else {
        vp_w_4b0104 = screen_width / 2;
        vp_h_4b0100 = screen_height / 2;
        p = ((int (*)(int))zero_40e970)(1);
        players[p].vp_x = 0;
        players[p].vp_x0 = 0;
        players[p].vp_y = 0;
        players[p].vp_y0 = 0;
        p = ((int (*)(int))zero_40e970)(2);
        players[p].vp_x = vp_w_4b0104;
        players[p].vp_x0 = vp_w_4b0104;
        players[p].vp_y = 0;
        players[p].vp_y0 = 0;
        p = ((int (*)(int))zero_40e970)(3);
        players[p].vp_x = 0;
        players[p].vp_x0 = 0;
        players[p].vp_y = screen_height / 2;
        players[p].vp_y0 = screen_height / 2;
        if (dword_4c55c0 > 3) {
            p = ((int (*)(int))zero_40e970)(4);
            players[p].vp_x = vp_w_4b0104;
            players[p].vp_x0 = vp_w_4b0104;
            players[p].vp_y = screen_height / 2;
            players[p].vp_y0 = screen_height / 2;
        }
    }
}

extern int (__cdecl *fnptr_4548d0)(VideoMode38 *); /* 0x4548d0 */
extern VideoMode38 *modes_4548e4;       /* 0x4548e4 */
extern int mode_cnt_4548e8;             /* 0x4548e8 */
extern int mode_cap_4548f0;             /* 0x4548f0 */
extern int dd_ok_44c904;                /* 0x44c904 */
extern int dd_alt_44c8fc;               /* 0x44c8fc */
extern int gdi_ok_44c900;               /* 0x44c900 */
extern unsigned char flag_4548ac;       /* 0x4548ac */
extern unsigned int gdi_res_44cd20[];   /* 0x44cd20 */
extern int __cdecl fn_426560(const void *, const void *); /* 0x426560 */

static __inline void enum_video_modes_inline(int (__cdecl *filter)(VideoMode38 *))
{
    int (__cdecl *fn)(VideoMode38 *) = (int (__cdecl *)(VideoMode38 *))one_4264e0;
    int i;
    VideoMode38 mode;

    if (filter)
        fn = filter;
    if (modes_4548e4)
        mem_release(modes_4548e4);
    modes_4548e4 = 0;
    mode_cnt_4548e8 = 0;
    mode_cap_4548f0 = 0;
    if (dd_ok_44c904 || dd_alt_44c8fc) {
        if (!modes_45492c) {
            mode_count_454928 = 0;
            ((void (__stdcall **)(void *, int, void *, void *, void *))(*(void ***)ddraw_454934))[8](
                ddraw_454934, 0, 0, 0, fn_429760);
        }
        for (i = 0; i < mode_count_454928; i++) {
            if (fn(&modes_45492c[i])) {
                VideoMode38 *src = &modes_45492c[i];
                mode_cnt_4548e8++;
                if (mode_cnt_4548e8 > mode_cap_4548f0) {
                    mode_cap_4548f0 = mode_cap_4548f0 > 0 ? mode_cap_4548f0 * 2 : 16;
                    modes_4548e4 = (VideoMode38 *)mem_resize(modes_4548e4, mode_cap_4548f0 * sizeof(VideoMode38));
                }
                modes_4548e4[mode_cnt_4548e8 - 1] = *src;
            }
        }
    }
    if (gdi_ok_44c900 && !flag_4548ac) {
        memset(&mode, 0, sizeof(mode));
        mode.flag_1d = 0;
        mode.flag_1e = 0;
        mode.flag_1f = 0;
        mode.kind = 4;
        for (mode.bpp = 8; mode.bpp <= 32; mode.bpp += mode.bpp) {
            for (i = 0; gdi_res_44cd20[i]; i++) {
                mode.width = (unsigned short)gdi_res_44cd20[i];
                mode.height = gdi_res_44cd20[i] >> 16;
                if (fn(&mode)) {
                    mode_cnt_4548e8++;
                    if (mode_cnt_4548e8 > mode_cap_4548f0) {
                        mode_cap_4548f0 = mode_cap_4548f0 > 0 ? mode_cap_4548f0 * 2 : 16;
                        modes_4548e4 = (VideoMode38 *)mem_resize(modes_4548e4, mode_cap_4548f0 * sizeof(VideoMode38));
                    }
                    modes_4548e4[mode_cnt_4548e8 - 1] = mode;
                }
            }
        }
    }
    qsort(modes_4548e4, mode_cnt_4548e8, sizeof(VideoMode38), fn_426560);
}

/* 0x4265b0: enumerate, filter, and sort available DirectDraw and GDI video modes */
void fn_4265b0(void)
{
    enum_video_modes_inline(fnptr_4548d0);
}

extern unsigned char flag_4548b4;       /* 0x4548b4 */
extern unsigned char flag_4548b8;       /* 0x4548b8 */
extern unsigned char flag_4548d8;       /* 0x4548d8 */
extern unsigned char flag_4548bc;       /* 0x4548bc */
extern int dword_4548c4;                /* 0x4548c4 */
extern int dword_4548c8;                /* 0x4548c8 */
extern void *fnptr_4548d4;              /* 0x4548d4 */
extern void *fnptr_4548cc;              /* 0x4548cc */

/* 0x426ce0: apply VideoCfg settings and enumerate video modes */
unsigned char fn_426ce0(VideoCfg *cfg)
{
    unsigned char *b = (unsigned char *)cfg;

    flag_4548ac = b[0];
    flag_4548b0 = b[1];
    flag_4548b4 = b[2];
    flag_4548b8 = b[3];
    flag_4548d8 = b[4];
    flag_4548bc = b[5];
    dword_4548c4 = cfg->field_08;
    dword_4548c8 = cfg->field_0c;
    dword_44c910 = cfg->field_10;
    fnptr_4548d0 = (int (__cdecl *)(VideoMode38 *))cfg->fn_18;
    fnptr_4548d4 = cfg->fn_14;
    fnptr_4548cc = cfg->fn_1c;
    dword_4548c0 = 0;
    if (dword_44c910 == 1)
        dword_4548c0 = 1;
    enum_video_modes_inline(fnptr_4548d0);
    menu_build();
    fn_41fc90();
    fn_41fb80();
    return 1;
}

extern int object_cap_4b00e4;           /* 0x4b00e4 */
extern int dword_4b00e8;                /* 0x4b00e8 */
extern int layer3_w_46ef0c;             /* 0x46ef0c */
extern int layer3_h_470f4c;             /* 0x470f4c */
extern int dword_4c1408;                /* 0x4c1408 */
extern void event_info_setup(void);     /* 0x407170 */

/* 0x407670: allocate objects array, compute level bounds, preload needed anim sets */
void fn_407670(void)
{
    int x, y, total;
    int lw, lh;
    int i;

    object_cap_4b00e4 = 512;
    objects = (Object *)fn_42a830(0, 0x10000);
    memset(objects, 0, object_cap_4b00e4 * sizeof(Object));
    level_4d82e0.field_00 = 0x2000;
    dword_4b00e8 = 1;
    object_count = 1;
    lw = layer3_w_46ef0c;
    level_4d82e0.px_w = (lw << 5) - 1;
    lh = layer3_h_470f4c;
    level_4d82e0.px_h = (lh << 5) - 1;
    level_4d82e0.map_w = lw - 1;
    level_4d82e0.map_h = lh - 1;
    level_4d82e0.fx_w = (lw << 21) - 0x10000;
    level_4d82e0.fx_h = (lh << 21) - 0x10000;
    fn_40fc60(9, 0);
    fn_40fc60(0xd, 0);
    fn_40fc60(0x10, 0);
    fn_40fc60(5, 0);
    fn_40fc60(0x17, 0);
    if (byte_44c618)
        fn_40fc60(0x14, 0);
    total = 0;
    for (y = 0; y <= level_4d82e0.map_h; y++) {
        for (x = 0; x <= level_4d82e0.map_w; x++) {
            unsigned int raw = event_map_rows[y][x];
            if ((unsigned char)raw)
                total++;
            if ((unsigned char)raw > 0x1f && (unsigned char)raw < 0x50 && event_info[(unsigned char)raw].behavior) {
                if ((unsigned char)raw == 0x42 || (unsigned char)raw == 0x38 || (unsigned char)raw == 0x44)
                    log_printf("BAAS found at %i,%i", x, y);
                if (!anim_sets[event_info[(unsigned char)raw].anim_set])
                    fn_40fc60(event_info[(unsigned char)raw].anim_set, 0);
            }
        }
    }
    log_printf("Total objects in level %i", total);
    fn_420420();
    dword_4c1408 = 0;
    fn_42aab0(0);
    event_info_setup();
    for (i = 0; i < 80; i++) {
        event_info[i].event = (unsigned char)i;
        event_info[i].frame = anims[event_info[i].anim].frames[0];
    }
}

extern int dword_4b1120;                /* 0x4b1120 */
extern int dword_4dac48;                /* 0x4dac48 */
extern int frame_count;                 /* 0x4d58e8 */
extern int dword_4d58e4;                /* 0x4d58e4 */
extern int dword_4521f0;                /* 0x4521f0 */
extern void fn_401650(int);             /* 0x401650 */
extern void fn_41abf0(int, int, int, int, const char *, int); /* 0x41abf0 */

/* 0x401860: main in-level gameplay loop (fixed 70Hz logic + render + pause/menu) */
void fn_401860(void)
{
    extern int screen_height;           /* 0x4db258 */
    int arr1[5], arr2[5];
    int i;
    int ticks;

    fn_41fcd0();
    for (i = 0; i < 5; i++) {
        arr1[i] = 0;
        arr2[i] = 0;
    }
    joystick_init();
    dword_4b1120 = 4;
    dword_4dac48 = 0;
    dword_4daba8 = 0;
    game_ticks = 0;
    frame_count = 0;
    rnd_seed(0);
    nothing_401560(0);
    fade_tick_4c57c0 = timer_get() - 1;
    fn_414e50();
    log_printf("***gameloop started***");
    do {
        fn_420420();
        ticks = timer_get() - fade_tick_4c57c0;
        if (ticks > 35) {
            log_printf("Timer SYNC: AIFrames %d RenderFrame %d", ticks, fade_tick_4c57c0);
            ticks = 1;
        }
        while (ticks > 0) {
            fn_420420();
            ticks--;
            if ((!byte_453bcc && !dword_4d58e4 && !dword_4dac48 && !dword_4daba0) || dword_4b12e8 > 0) {
                game_ticks++;
                level_4d82e0.skip_frame = (ticks > 0) ? 1 : 0;
                fn_4015b0();
            }
            if (dword_4d58e4)
                fn_40f570(0);
        }
        if (dword_4daba0) {
            if (byte_44c618) {
                music_425e80();
                sound_stop_all();
            }
            fn_40c4f0(0);
            if (dword_4daba8)
                break;
            if (byte_44c618)
                music_start();
        }
        fade_tick_4c57c0 = timer_get();
        if (fn_40ef40(0)) {
            frame_count++;
            fn_401650(0);
            if ((dword_4d58e4 || byte_453bcc) && !dword_4b12e8) {
                fn_41abf0(0x8000, screen_height / 2, fade_tick_4c57c0 << 3, 0x2000, "PAUZE", anim_sets[9] + 1);
                if (!dword_4521f0) {
                    music_425e80();
                    sound_425400();
                }
                dword_4521f0 = 1;
            } else if (dword_4521f0) {
                music_start();
                music_4252b0(1);
                dword_4521f0 = 0;
            }
            if (dword_4c1404)
                fn_418d00();
            fn_40efe0(0);
            fn_40f060(0);
        }
    } while ((dword_4daba8 == 0 || (dword_4daba8 & 0x8000)) && !quit_flag_453bd0);
    log_printf("***gameloop ended after %u gameticks", game_ticks);
}

extern void *buf_4533f4;                /* 0x4533f4 */
extern int count_4533ec;                /* 0x4533ec */
extern BOOL CALLBACK dlg_memory_proc(HWND, UINT, WPARAM, LPARAM); /* 0x41c1d0 */

/* 0x41c040: allocate tile/data buffer with OOM dialog retry and copy via fnptr_44b860 */
void fn_41c040(int a, int b)
{
    unsigned int size;
    void *ptr;

    if (buf_4533f4) {
        LocalFree(buf_4533f4);
        buf_4533f4 = 0;
    }
    if (a && b) {
        size = (unsigned int)b << 7;
        ptr = LocalAlloc(LPTR, size);
        if (!ptr) {
            unsigned int t0, now;
            LARGE_INTEGER cnt1, cnt2;
            unsigned char was_dd;
            int ret;

            log_printf("WIN: Could not allocate %u KB memory block, negotiating with user");
            if (timer_qpc_ok) {
                QueryPerformanceCounter(&cnt1);
                __asm {
                    mov edx, cnt1.HighPart
                    mov eax, cnt1.LowPart
                    div timer_freq_452e74
                    mov cnt1.LowPart, eax
                }
                now = cnt1.LowPart;
            } else {
                now = timeGetTime();
            }
            t0 = now - timer_base_4539d0;
            was_dd = (unsigned char)(video_system == 5);
            if (was_dd)
                fn_428650(0);
            ret = DialogBoxParamA(hinst_453b60, MAKEINTRESOURCEA(0x8f), main_window, dlg_memory_proc, size);
            if (was_dd)
                fn_4289c0();
            if (timer_qpc_ok) {
                QueryPerformanceCounter(&cnt2);
                __asm {
                    mov edx, cnt2.HighPart
                    mov eax, cnt2.LowPart
                    div timer_freq_452e74
                    mov cnt2.LowPart, eax
                }
                now = cnt2.LowPart;
            } else {
                now = timeGetTime();
            }
            timer_pause_453b80 += (now - t0) - timer_base_4539d0;
            if (ret) {
                log_printf("WIN: Memory block succesfully allocated");
                ptr = (void *)ret;
            } else {
                log_printf("WIN: Amnesia Error: Out of memory, user canceled memory request");
                fn_41fde0();
                ptr = 0;
            }
        }
        buf_4533f4 = ptr;
        count_4533ec = b;
        fnptr_44b860(ptr, (const void *)a, size);
    }
    window_update_title(main_window, window_state);
}

/* 0x41abf0: draw sine-waving sprite-font text string */
void fn_41abf0(int x, int y, int phase, int amp, const char *str, int anim)
{
    int len = strlen(str);
    int i;

    if (x > 0x4000) {
        int w = 0;
        for (i = 0; i < len; i++) {
            int ch = (unsigned char)str[i] - 0x20;
            if (ch > 0 && frames_481f80[anims[anim].frames[ch]].data)
                w += frames_481f80[anims[anim].frames[ch]].width;
            else
                w += 16;
        }
        if (x == 0x10000)
            x = screen_width - w;
        else
            x = x - 0x8000 + (screen_width / 2 - w / 2);
    }
    y -= 10;
    for (i = 0; i < len; i++) {
        int ch = (unsigned char)str[i] - 0x20;
        if (ch > 0) {
            int f = anims[anim].frames[ch];
            if (frames_481f80[f].data) {
                ((void (*)(void *, int, int))fnptr_46ed90)(
                    frames_481f80[f].data,
                    x + frames_481f80[f].pad_08,
                    y + sine[phase & 0x3ff] / amp + frames_481f80[f].field_0a);
                x += frames_481f80[f].width;
            } else {
                x += 16;
            }
        } else {
            x += 16;
        }
        phase += ch * 8;
    }
}

typedef struct PcxHdr {                 /* 128 bytes */
    unsigned char manuf;                /* 0x00 */
    unsigned char version;              /* 0x01 */
    unsigned char encoding;             /* 0x02 */
    unsigned char bpp;                  /* 0x03 */
    unsigned short xmin;                /* 0x04 */
    unsigned short ymin;                /* 0x06 */
    unsigned short xmax;                /* 0x08 */
    unsigned short ymax;                /* 0x0a */
    unsigned short hdpi;                /* 0x0c */
    unsigned short vdpi;                /* 0x0e */
    unsigned char ega_pal[48];          /* 0x10 */
    unsigned char reserved;             /* 0x40 */
    unsigned char planes;               /* 0x41 */
    unsigned short bytes_per_line;      /* 0x42 */
    unsigned char pad[128 - 0x44];
} PcxHdr;

/* 0x418a00: write 8-bit RLE-compressed PCX image with optional 256-color palette */
void fn_418a00(char *name, void *pixels, int width, int height, int pitch, void *pal)
{
    File *f;
    unsigned char *row_ptr;
    int rows_left;
    PcxHdr hdr;
    unsigned char buf[0x1000];
    unsigned char *out;
    unsigned char *p;
    int rem;
    int run;
    int c;
    int i;

    out = buf;
    f = ((File *(*)(const char *, int))fn_42ab90)(name, 0);
    memset(&hdr, 0, sizeof(hdr));
    hdr.manuf = 10;
    hdr.version = 5;
    hdr.encoding = 1;
    hdr.bpp = 8;
    hdr.xmax = (unsigned short)(width - 1);
    hdr.ymax = (unsigned short)(height - 1);
    hdr.hdpi = (unsigned short)width;
    hdr.vdpi = (unsigned short)height;
    hdr.planes = 1;
    hdr.bytes_per_line = (unsigned short)width;
    file_write(f, &hdr, sizeof(hdr));

    for (rows_left = 0; rows_left < height; rows_left++) {
        p = (unsigned char *)pixels + rows_left * pitch;
        rem = width;
        while (rem != 0) {
            c = *p++;
            rem--;
            run = 1;
            while (rem > 0 && *p == c && run < 63) {
                p++;
                rem--;
                run++;
            }
            if (run != 1 || c >= 0xc0)
                *out++ = (unsigned char)(run + 0xc0);
            *out++ = (unsigned char)c;
            if (out - buf >= 0xc00) {
                file_write(f, buf, out - buf);
                out = buf;
            }
        }
    }

    if (pal) {
        unsigned char *pp = (unsigned char *)pal;
        *out++ = 12;
        for (i = 0; i < 256; i++) {
            memcpy(out, pp, 3);
            pp += 4;
            out += 3;
        }
    }
    file_write(f, buf, out - buf);
    file_close(f);
}

extern unsigned int flags_4548e0;       /* 0x4548e0 */
extern unsigned char fn_427240(VideoMode *);     /* 0x427240 */
extern void fn_428e60(char);             /* 0x428e60 */

/* 0x4283d0: handle alt-tab / minimize suspend and restore of DirectDraw + audio */
void fn_4283d0(void)
{
    unsigned int t0;

    if (fnptr_4548d4) {
        ((void (*)(int))fnptr_4548d4)(0);
        return;
    }
    if (byte_45488d != 1 && !flag_4548ac) {
        if (byte_45488d == 0) {
            VideoMode m = video_mode_default;
            if (video_system == 4)
                m.driver = 2;
            else if (video_system == 5)
                m.driver = 1;
            if (fnptr_4548cc)
                ((void (*)(VideoMode *))fnptr_4548cc)(&m);
            else
                fn_427240(&m);
        }
        return;
    }
    flags_4548e0 |= 1;
    t0 = fn_41fcd0();
    flag_453bd4 = 1;
    if (ddraw_454934 && video_system == 5) {
        int hr;
        ShowWindow(main_window, SW_HIDE);
        SetWindowLongA(main_window, GWL_EXSTYLE, 0x300);
        hr = ((int (__stdcall **)(void *, HWND, int))(*(void ***)ddraw_454934))[20](ddraw_454934, main_window, 8);
        if (hr != 0 && !ddraw_err_silent) {
            unsigned int i;
            for (i = 0; i < 96; i++)
                if (ddraw_errors[i].code == hr)
                    break;
            if (i == 96) {
                sprintf(ddraw_err_buf, "Unknown DirectDraw error code %08X", hr);
                ddraw_err_str = ddraw_err_buf;
            } else {
                ddraw_err_str = ddraw_errors[i].msg;
            }
        }
        ((int (__stdcall **)(void *))(*(void ***)ddraw_454934))[10](ddraw_454934);
    }
    ShowWindow(main_window, SW_SHOWMINIMIZED);
    flags_4548e0 &= ~1;
    flag_4548f4 = flag_45ce9b;
    if (flag_4548f4)
        galaxy_436110();
    fn_420bc0(0x112, 0xf120, 0xfff0, 0, 0, 1);
    flags_4548e0 |= 2;
    if (video_system == 5) {
        SetWindowLongA(main_window, GWL_EXSTYLE, 8);
        ShowWindow(main_window, SW_RESTORE);
    }
    fn_428e60(1);
    if (flag_4548f4)
        music_4255b0();
    flag_453bd4 = 0;
    flags_4548e0 &= ~2;
    timer_pause_453b80 += fn_41fcd0() - t0;
}

typedef struct TitleState {             /* 0x28 bytes (e.g. 0x4533d0, 0x4533f8, 0x453a28) */
    int field_00;                       /* 0x00 */
    int field_04;                       /* 0x04 */
    int pad_08[3];                      /* 0x08..0x13 */
    int width;                          /* 0x14 */
    char active_flag;                   /* 0x18 */
    char field_19;                      /* 0x19 */
    char pad_1a[0x28 - 0x1a];           /* 0x1a..0x27 */
} TitleState;

extern TitleState dlg_state_4533f8;     /* 0x4533f8 */
extern int cursor_cnt_453b88;           /* 0x453b88 */
extern HDC hdc_453b64;                  /* 0x453b64 */
extern int bpp_453b7c;                  /* 0x453b7c */
extern HICON icon_452c68;               /* 0x452c68 */
extern void fn_42ba30(HWND, void *, int, HRGN); /* 0x42ba30 */

/* 0x4242b0: DialogProc for message/exclamation dialog with custom title bar */
BOOL CALLBACK fn_4242b0(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_ACTIVATE:
        if (dlg_state_4533f8.active_flag) {
            fn_42ba30(hwnd, &dlg_state_4533f8, (wParam == 1 || wParam == 2) ? 1 : 0, 0);
            return 1;
        }
        break;
    case WM_CLOSE:
        EndDialog(hwnd, 0);
        return 0;
    case WM_INITDIALOG:
        SetWindowLongA(hwnd, GWL_EXSTYLE, 0x300);
        SetForegroundWindow(hwnd);
        while (cursor_cnt_453b88 < 0)
            cursor_cnt_453b88 = ShowCursor(1);
        memset(&dlg_state_4533f8, 0, sizeof(dlg_state_4533f8));
        dlg_state_4533f8.field_04 = 1;
        dlg_state_4533f8.field_00 = 0;
        dlg_state_4533f8.field_19 = 0;
        window_update_title(hwnd, &dlg_state_4533f8);
        SendDlgItemMessageA(hwnd, 0x40e, WM_SETTEXT, 0, lParam);
        if (!icon_452c68)
            icon_452c68 = LoadIconA(0, IDI_ASTERISK);
        SendDlgItemMessageA(hwnd, 0x41d, STM_SETICON, (WPARAM)icon_452c68, 0);
        return 1;
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case 1:
            EndDialog(hwnd, 1);
            return 0;
        }
        break;
    case WM_SYSCOLORCHANGE:
    case WM_WININICHANGE:
    case WM_DEVMODECHANGE:
        bpp_453b7c = GetDeviceCaps(hdc_453b64, BITSPIXEL);
        window_update_title(hwnd, &dlg_state_4533f8);
        return 1;
    case WM_NCACTIVATE:
        if (dlg_state_4533f8.active_flag) {
            fn_42ba30(hwnd, &dlg_state_4533f8, wParam, 0);
            return wParam;
        }
        break;
    case WM_NCPAINT:
        if (dlg_state_4533f8.active_flag) {
            RECT rc;
            GetWindowRect(hwnd, &rc);
            if (rc.right - rc.left != dlg_state_4533f8.width) {
                window_update_title(hwnd, &dlg_state_4533f8);
                dlg_state_4533f8.width = rc.right - rc.left;
            }
            if (wParam <= 1) {
                HRGN rgn = CreateRectRgnIndirect(&rc);
                fn_42ba30(hwnd, &dlg_state_4533f8, GetActiveWindow() == hwnd, rgn);
                DefWindowProcA(hwnd, WM_NCPAINT, (WPARAM)rgn, lParam);
                DeleteObject(rgn);
                return 1;
            } else {
                fn_42ba30(hwnd, &dlg_state_4533f8, GetActiveWindow() == hwnd, (HRGN)wParam);
                DefWindowProcA(hwnd, WM_NCPAINT, wParam, lParam);
                return 1;
            }
        }
        break;
    case WM_NCLBUTTONDOWN:
        if (dlg_state_4533f8.active_flag) {
            DefWindowProcA(hwnd, WM_NCLBUTTONDOWN, wParam, lParam);
            fn_42ba30(hwnd, &dlg_state_4533f8, GetActiveWindow() == hwnd, 0);
            return 1;
        }
        break;
    case WM_SETCURSOR:
        {
            unsigned short ht = LOWORD(lParam);
            if (ht == 0x0f || ht == 0x0c)
                SetCursor(LoadCursorA(0, IDC_SIZENS));
            else if (ht == 0x0a || ht == 0x0b)
                SetCursor(LoadCursorA(0, IDC_SIZEWE));
            else if (ht == 0x0d || ht == 0x11)
                SetCursor(LoadCursorA(0, IDC_SIZENWSE));
            else if (ht == 0x0e || ht == 0x10)
                SetCursor(LoadCursorA(0, IDC_SIZENESW));
            else
                SetCursor(LoadCursorA(0, IDC_ARROW));
            return 1;
        }
    }
    return 0;
}

extern TitleState dlg_state_453a28;     /* 0x453a28 */
extern TitleState dlg_state_453790;     /* 0x453790 */
extern const char *str_449acc;          /* 0x449acc */
extern const char *str_449aec;          /* 0x449aec */

/* 0x4229f0: DialogProc for simple info/about dialog with custom title bar */
BOOL CALLBACK fn_4229f0(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_ACTIVATE:
        if (dlg_state_453a28.active_flag) {
            fn_42ba30(hwnd, &dlg_state_453a28, (wParam == 1 || wParam == 2) ? 1 : 0, 0);
            return 1;
        }
        break;
    case WM_CLOSE:
        EndDialog(hwnd, 0);
        return 0;
    case WM_INITDIALOG:
        {
            HWND ctrl;
            SetWindowLongA(hwnd, GWL_EXSTYLE, 0x300);
            SetForegroundWindow(hwnd);
            while (cursor_cnt_453b88 < 0)
                cursor_cnt_453b88 = ShowCursor(1);
            memset(&dlg_state_453a28, 0, sizeof(dlg_state_453a28));
            dlg_state_453a28.field_04 = 1;
            dlg_state_453a28.field_00 = 0;
            dlg_state_453a28.field_19 = 0;
            window_update_title(hwnd, &dlg_state_453a28);
            ctrl = GetDlgItem(hwnd, 0x41d);
            if (ctrl) {
                if (!icon_452c68)
                    icon_452c68 = LoadIconA(0, IDI_ASTERISK);
                SendMessageA(ctrl, STM_SETICON, (WPARAM)icon_452c68, 0);
            }
            return 1;
        }
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case 1:
            EndDialog(hwnd, 1);
            return 0;
        }
        break;
    case WM_SYSCOLORCHANGE:
    case WM_WININICHANGE:
    case WM_DEVMODECHANGE:
        bpp_453b7c = GetDeviceCaps(hdc_453b64, BITSPIXEL);
        window_update_title(hwnd, &dlg_state_453a28);
        return 1;
    case WM_NCACTIVATE:
        if (dlg_state_453a28.active_flag) {
            fn_42ba30(hwnd, &dlg_state_453a28, wParam, 0);
            return wParam;
        }
        break;
    case WM_NCPAINT:
        if (dlg_state_453a28.active_flag) {
            RECT rc;
            GetWindowRect(hwnd, &rc);
            if (rc.right - rc.left != dlg_state_453a28.width) {
                window_update_title(hwnd, &dlg_state_453a28);
                dlg_state_453a28.width = rc.right - rc.left;
            }
            if (wParam <= 1) {
                HRGN rgn = CreateRectRgnIndirect(&rc);
                fn_42ba30(hwnd, &dlg_state_453a28, GetActiveWindow() == hwnd, rgn);
                DefWindowProcA(hwnd, WM_NCPAINT, (WPARAM)rgn, lParam);
                DeleteObject(rgn);
                return 1;
            } else {
                fn_42ba30(hwnd, &dlg_state_453a28, GetActiveWindow() == hwnd, (HRGN)wParam);
                DefWindowProcA(hwnd, WM_NCPAINT, wParam, lParam);
                return 1;
            }
        }
        break;
    case WM_NCLBUTTONDOWN:
        if (dlg_state_453a28.active_flag) {
            DefWindowProcA(hwnd, WM_NCLBUTTONDOWN, wParam, lParam);
            fn_42ba30(hwnd, &dlg_state_453a28, GetActiveWindow() == hwnd, 0);
            return 1;
        }
        break;
    case WM_SETCURSOR:
        {
            unsigned short ht = LOWORD(lParam);
            if (ht == 0x0f || ht == 0x0c)
                SetCursor(LoadCursorA(0, IDC_SIZENS));
            else if (ht == 0x0a || ht == 0x0b)
                SetCursor(LoadCursorA(0, IDC_SIZEWE));
            else if (ht == 0x0d || ht == 0x11)
                SetCursor(LoadCursorA(0, IDC_SIZENWSE));
            else if (ht == 0x0e || ht == 0x10)
                SetCursor(LoadCursorA(0, IDC_SIZENESW));
            else
                SetCursor(LoadCursorA(0, IDC_ARROW));
            return 1;
        }
    }
    return 0;
}

/* 0x422ea0: DialogProc for command-line options help dialog */
BOOL CALLBACK fn_422ea0(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_ACTIVATE:
        if (dlg_state_453a28.active_flag) {
            fn_42ba30(hwnd, &dlg_state_453a28, (wParam == 1 || wParam == 2) ? 1 : 0, 0);
            return 1;
        }
        break;
    case WM_CLOSE:
        EndDialog(hwnd, 0);
        return 0;
    case WM_INITDIALOG:
        {
            char buf[512];
            SetWindowLongA(hwnd, GWL_EXSTYLE, 0x300);
            SetForegroundWindow(hwnd);
            while (cursor_cnt_453b88 < 0)
                cursor_cnt_453b88 = ShowCursor(1);
            memset(&dlg_state_453a28, 0, sizeof(dlg_state_453a28));
            dlg_state_453a28.field_04 = 1;
            dlg_state_453a28.field_00 = 0;
            dlg_state_453a28.field_19 = 0;
            window_update_title(hwnd, &dlg_state_453a28);
            sprintf(buf, "%s Command-Line Options\n\nUsage: %s [options] %s",
                    title_449ac4, str_449aec, str_449acc);
            SendDlgItemMessageA(hwnd, 0x411, WM_SETTEXT, 0, (LPARAM)buf);
            if (!icon_452c68)
                icon_452c68 = LoadIconA(0, IDI_ASTERISK);
            SendDlgItemMessageA(hwnd, 0x41d, STM_SETICON, (WPARAM)icon_452c68, 0);
            return 1;
        }
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case 1:
            EndDialog(hwnd, 1);
            return 0;
        }
        break;
    case WM_SYSCOLORCHANGE:
    case WM_WININICHANGE:
    case WM_DEVMODECHANGE:
        bpp_453b7c = GetDeviceCaps(hdc_453b64, BITSPIXEL);
        window_update_title(hwnd, &dlg_state_453a28);
        return 1;
    case WM_NCACTIVATE:
        if (dlg_state_453a28.active_flag) {
            fn_42ba30(hwnd, &dlg_state_453a28, wParam, 0);
            return wParam;
        }
        break;
    case WM_NCPAINT:
        if (dlg_state_453a28.active_flag) {
            RECT rc;
            GetWindowRect(hwnd, &rc);
            if (rc.right - rc.left != dlg_state_453a28.width) {
                window_update_title(hwnd, &dlg_state_453a28);
                dlg_state_453a28.width = rc.right - rc.left;
            }
            if (wParam <= 1) {
                HRGN rgn = CreateRectRgnIndirect(&rc);
                fn_42ba30(hwnd, &dlg_state_453a28, GetActiveWindow() == hwnd, rgn);
                DefWindowProcA(hwnd, WM_NCPAINT, (WPARAM)rgn, lParam);
                DeleteObject(rgn);
                return 1;
            } else {
                fn_42ba30(hwnd, &dlg_state_453a28, GetActiveWindow() == hwnd, (HRGN)wParam);
                DefWindowProcA(hwnd, WM_NCPAINT, wParam, lParam);
                return 1;
            }
        }
        break;
    case WM_NCLBUTTONDOWN:
        if (dlg_state_453a28.active_flag) {
            DefWindowProcA(hwnd, WM_NCLBUTTONDOWN, wParam, lParam);
            fn_42ba30(hwnd, &dlg_state_453a28, GetActiveWindow() == hwnd, 0);
            return 1;
        }
        break;
    case WM_SETCURSOR:
        {
            unsigned short ht = LOWORD(lParam);
            if (ht == 0x0f || ht == 0x0c)
                SetCursor(LoadCursorA(0, IDC_SIZENS));
            else if (ht == 0x0a || ht == 0x0b)
                SetCursor(LoadCursorA(0, IDC_SIZEWE));
            else if (ht == 0x0d || ht == 0x11)
                SetCursor(LoadCursorA(0, IDC_SIZENWSE));
            else if (ht == 0x0e || ht == 0x10)
                SetCursor(LoadCursorA(0, IDC_SIZENESW));
            else
                SetCursor(LoadCursorA(0, IDC_ARROW));
            return 1;
        }
    }
    return 0;
}

extern char str_44b9d8[];               /* 0x44b9d8: "Fatal Application Error" */

/* 0x422430: DialogProc for Fatal Application Error dialog */
BOOL CALLBACK fn_422430(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_ACTIVATE:
        if (dlg_state_453790.active_flag) {
            fn_42ba30(hwnd, &dlg_state_453790, (wParam == 1 || wParam == 2) ? 1 : 0, 0);
            return 1;
        }
        break;
    case WM_CLOSE:
        EndDialog(hwnd, 0);
        return 0;
    case WM_INITDIALOG:
        {
            char buf[512];
            sprintf(buf, "%s signaled the following internal error:\n\n%s",
                    title_449ac4, (const char *)lParam);
            SendDlgItemMessageA(hwnd, 0x3ff, WM_SETTEXT, 0, (LPARAM)buf);
            SetWindowLongA(hwnd, GWL_EXSTYLE, 0x300);
            SetForegroundWindow(hwnd);
            while (cursor_cnt_453b88 < 0)
                cursor_cnt_453b88 = ShowCursor(1);
            memset(&dlg_state_453790, 0, sizeof(dlg_state_453790));
            dlg_state_453790.field_04 = 1;
            dlg_state_453790.field_00 = 0;
            dlg_state_453790.field_19 = 0;
            window_update_title(hwnd, &dlg_state_453790);
            return 1;
        }
    case WM_DRAWITEM:
        if (wParam == 0x42f) {
            LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lParam;
            HFONT font = CreateFontA(GetDeviceCaps(dis->hDC, LOGPIXELSY) / 3,
                                     0, 0, 0, 700, 0, 0, 0, 0, 0, 1, 0, 0x20, "Arial");
            HGDIOBJ old = SelectObject(dis->hDC, font);
            DrawTextA(dis->hDC, str_44b9d8, strlen(str_44b9d8),
                      &dis->rcItem, 0x825);
            SelectObject(dis->hDC, old);
            return 1;
        }
        break;
    case WM_COMMAND:
        if (LOWORD(wParam) == 0x3eb) {
            EndDialog(hwnd, 0);
            return 1;
        }
        break;
    case WM_SYSCOLORCHANGE:
    case WM_WININICHANGE:
    case WM_DEVMODECHANGE:
        bpp_453b7c = GetDeviceCaps(hdc_453b64, BITSPIXEL);
        window_update_title(hwnd, &dlg_state_453790);
        return 1;
    case WM_NCACTIVATE:
        if (dlg_state_453790.active_flag) {
            fn_42ba30(hwnd, &dlg_state_453790, wParam, 0);
            return wParam;
        }
        break;
    case WM_NCPAINT:
        if (dlg_state_453790.active_flag) {
            RECT rc;
            GetWindowRect(hwnd, &rc);
            if (rc.right - rc.left != dlg_state_453790.width) {
                window_update_title(hwnd, &dlg_state_453790);
                dlg_state_453790.width = rc.right - rc.left;
            }
            if (wParam <= 1) {
                HRGN rgn = CreateRectRgnIndirect(&rc);
                fn_42ba30(hwnd, &dlg_state_453790, GetActiveWindow() == hwnd, rgn);
                DefWindowProcA(hwnd, WM_NCPAINT, (WPARAM)rgn, lParam);
                DeleteObject(rgn);
                return 1;
            } else {
                fn_42ba30(hwnd, &dlg_state_453790, GetActiveWindow() == hwnd, (HRGN)wParam);
                DefWindowProcA(hwnd, WM_NCPAINT, wParam, lParam);
                return 1;
            }
        }
        break;
    case WM_NCLBUTTONDOWN:
        if (dlg_state_453790.active_flag) {
            DefWindowProcA(hwnd, WM_NCLBUTTONDOWN, wParam, lParam);
            fn_42ba30(hwnd, &dlg_state_453790, GetActiveWindow() == hwnd, 0);
            return 1;
        }
        break;
    case WM_SETCURSOR:
        {
            unsigned short ht = LOWORD(lParam);
            if (ht == 0x0f || ht == 0x0c)
                SetCursor(LoadCursorA(0, IDC_SIZENS));
            else if (ht == 0x0a || ht == 0x0b)
                SetCursor(LoadCursorA(0, IDC_SIZEWE));
            else if (ht == 0x0d || ht == 0x11)
                SetCursor(LoadCursorA(0, IDC_SIZENWSE));
            else if (ht == 0x0e || ht == 0x10)
                SetCursor(LoadCursorA(0, IDC_SIZENESW));
            else
                SetCursor(LoadCursorA(0, IDC_ARROW));
            return 1;
        }
    }
    return 0;
}

typedef struct JoyState {               /* 20 bytes, array at 0x453018 */
    int x;                              /* 0x00 */
    int y;                              /* 0x04 */
    int buttons;                        /* 0x08 */
    int r;                              /* 0x0c */
    int z;                              /* 0x10 */
} JoyState;

extern JoyState joy_prev_453018[];      /* 0x453018 */

/* 0x423a80: poll joystick via joyGetPosEx, reset idle timers on movement/buttons */
unsigned char fn_423a80(int joy_id, JoyState *out)
{
    LARGE_INTEGER cnt;
    JOYINFOEX ji;

    if (!joystick_enabled)
        return 0;
    memset(&ji, 0, sizeof(ji));
    ji.dwSize = sizeof(ji);
    ji.dwFlags = 0xcaf;
    if (joyGetPosEx(joy_id, &ji) != 0)
        return 0;
    out->x = ji.dwXpos - 0x8000;
    out->y = ji.dwYpos - 0x8000;
    out->r = ji.dwRpos - 0x8000;
    out->z = ji.dwZpos - 0x8000;
    out->buttons = ji.dwButtons;
    if (abs(joy_prev_453018[joy_id].x - out->x) >= 0x800 ||
        abs(joy_prev_453018[joy_id].y - out->y) >= 0x800 ||
        joy_prev_453018[joy_id].buttons != out->buttons) {
        unsigned int now;
        if (timer_qpc_ok) {
            QueryPerformanceCounter(&cnt);
            __asm {
                mov edx, cnt.HighPart
                mov eax, cnt.LowPart
                div timer_freq_452e74
                mov cnt.LowPart, eax
            }
            now = cnt.LowPart;
        } else {
            now = timeGetTime();
        }
        now -= timer_base_4539d0;
        ss_next_453760 = now + ss_timeout_453a24;
        pwr_next_452c6c = now + pwr_timeout_4537b8;
    }
    joy_prev_453018[joy_id] = *out;
    return 1;
}

/* 0x424da0: show modal dialog (param=0), suspending DirectDraw and pausing game timer */
int fn_424da0(unsigned short res_id, DLGPROC proc)
{
    LARGE_INTEGER cnt2;
    unsigned int now, t0, t1;
    unsigned char was_dd;
    int ret;

    if (timer_qpc_ok) {
        LARGE_INTEGER cnt1;
        QueryPerformanceCounter(&cnt1);
        __asm {
            mov edx, cnt1.HighPart
            mov eax, cnt1.LowPart
            div timer_freq_452e74
            mov cnt1.LowPart, eax
        }
        now = cnt1.LowPart;
    } else {
        now = timeGetTime();
    }
    t0 = now - timer_base_4539d0;

    if (timer_qpc_ok) {
        QueryPerformanceCounter(&cnt2);
        __asm {
            mov edx, cnt2.HighPart
            mov eax, cnt2.LowPart
            div timer_freq_452e74
            mov cnt2.LowPart, eax
        }
        now = cnt2.LowPart;
    } else {
        now = timeGetTime();
    }
    t1 = now - timer_base_4539d0;
    was_dd = (unsigned char)(video_system == 5);
    if (was_dd)
        fn_428650(0);
    ret = DialogBoxParamA(hinst_453b60, MAKEINTRESOURCEA(res_id), main_window, proc, 0);
    if (was_dd)
        fn_4289c0();
    if (timer_qpc_ok) {
        QueryPerformanceCounter(&cnt2);
        __asm {
            mov edx, cnt2.HighPart
            mov eax, cnt2.LowPart
            div timer_freq_452e74
            mov cnt2.LowPart, eax
        }
        now = cnt2.LowPart;
    } else {
        now = timeGetTime();
    }
    timer_pause_453b80 += (now - t1) - timer_base_4539d0;

    if (timer_qpc_ok) {
        QueryPerformanceCounter(&cnt2);
        __asm {
            mov edx, cnt2.HighPart
            mov eax, cnt2.LowPart
            div timer_freq_452e74
            mov cnt2.LowPart, eax
        }
        now = cnt2.LowPart;
    } else {
        now = timeGetTime();
    }
    timer_pause_453b80 += (now - t0) - timer_base_4539d0;
    return ret;
}

extern TitleState dlg_state_453c58;     /* 0x453c58 */
extern unsigned char byte_44c614;       /* 0x44c614 */
extern int dword_44c624;                /* 0x44c624 */
extern int galaxy_435b90(HWND, int, int); /* 0x435b90 */

/* 0x425830: DialogProc for "Sound Device Busy" retry dialog */
BOOL CALLBACK fn_425830(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_ACTIVATE:
        if (dlg_state_453c58.active_flag) {
            fn_42ba30(hwnd, &dlg_state_453c58, (wParam == 1 || wParam == 2) ? 1 : 0, 0);
            return 1;
        }
        break;
    case WM_CLOSE:
        EndDialog(hwnd, 0xc);
        return 0;
    case WM_INITDIALOG:
        SetWindowLongA(hwnd, GWL_EXSTYLE, 0x300);
        SetForegroundWindow(hwnd);
        while (cursor_cnt_453b88 < 0)
            cursor_cnt_453b88 = ShowCursor(1);
        memset(&dlg_state_453c58, 0, sizeof(dlg_state_453c58));
        dlg_state_453c58.field_04 = 1;
        dlg_state_453c58.field_00 = 0;
        dlg_state_453c58.field_19 = 0;
        window_update_title(hwnd, &dlg_state_453c58);
        return 1;
    case WM_COMMAND:
        if (LOWORD(wParam) == 2) {
            byte_44c614 = (unsigned char)(SendDlgItemMessageA(hwnd, 0x42d, BM_GETCHECK, 0, 0) == 0);
            EndDialog(hwnd, 0xc);
            return 0;
        }
        if (LOWORD(wParam) == 4) {
            if (galaxy_435b90(dword_44b8a0 ? hwnd_453c84 : 0, dword_44c61c, dword_44c624) == 0) {
                sound_on = 1;
                byte_44c614 = (unsigned char)(SendDlgItemMessageA(hwnd, 0x42d, BM_GETCHECK, 0, 0) == 0);
                EndDialog(hwnd, 0);
                return 0;
            }
        }
        break;
    case WM_SYSCOLORCHANGE:
    case WM_WININICHANGE:
    case WM_DEVMODECHANGE:
        bpp_453b7c = GetDeviceCaps(hdc_453b64, BITSPIXEL);
        window_update_title(hwnd, &dlg_state_453c58);
        return 1;
    case WM_NCACTIVATE:
        if (dlg_state_453c58.active_flag) {
            fn_42ba30(hwnd, &dlg_state_453c58, wParam, 0);
            return wParam;
        }
        break;
    case WM_NCPAINT:
        if (dlg_state_453c58.active_flag) {
            RECT rc;
            GetWindowRect(hwnd, &rc);
            if (rc.right - rc.left != dlg_state_453c58.width) {
                window_update_title(hwnd, &dlg_state_453c58);
                dlg_state_453c58.width = rc.right - rc.left;
            }
            if (wParam <= 1) {
                HRGN rgn = CreateRectRgnIndirect(&rc);
                fn_42ba30(hwnd, &dlg_state_453c58, GetActiveWindow() == hwnd, rgn);
                DefWindowProcA(hwnd, WM_NCPAINT, (WPARAM)rgn, lParam);
                DeleteObject(rgn);
                return 1;
            } else {
                fn_42ba30(hwnd, &dlg_state_453c58, GetActiveWindow() == hwnd, (HRGN)wParam);
                DefWindowProcA(hwnd, WM_NCPAINT, wParam, lParam);
                return 1;
            }
        }
        break;
    case WM_NCLBUTTONDOWN:
        if (dlg_state_453c58.active_flag) {
            DefWindowProcA(hwnd, WM_NCLBUTTONDOWN, wParam, lParam);
            fn_42ba30(hwnd, &dlg_state_453c58, GetActiveWindow() == hwnd, 0);
            return 1;
        }
        break;
    case WM_SETCURSOR:
        {
            unsigned short ht = LOWORD(lParam);
            if (ht == 0x0f || ht == 0x0c)
                SetCursor(LoadCursorA(0, IDC_SIZENS));
            else if (ht == 0x0a || ht == 0x0b)
                SetCursor(LoadCursorA(0, IDC_SIZEWE));
            else if (ht == 0x0d || ht == 0x11)
                SetCursor(LoadCursorA(0, IDC_SIZENWSE));
            else if (ht == 0x0e || ht == 0x10)
                SetCursor(LoadCursorA(0, IDC_SIZENESW));
            else
                SetCursor(LoadCursorA(0, IDC_ARROW));
            return 1;
        }
    }
    return 0;
}

static __inline const char *galaxy_err_str_4255b0(int err)
{
    if (err == 0)
        return 0;
    switch (err) {
    case 2:  return "Music is Playing";
    case 3:  return "No Music Loaded";
    case 5:  return "Output Active";
    case 7:  return "Out of Channels";
    case 8:  return "Out of Instruments";
    case 9:  return "Out of Memory";
    case 10: return "Out of Pattern memory";
    case 11: return "Out of Sample memory";
    case 12: return "Device Busy";
    case 13: return "Could not write to device";
    case 14: return "Unsupported Device";
    case 15: return "Unsupported Format";
    case 16: return "Bad Parameter";
    default: return "Unknown error";
    }
}

/* 0x4255b0: start Galaxy audio output, handling busy-device dialog and logging errors */
unsigned char music_4255b0(void)
{
    int err;

    sound_on = 0;
    if (!music_on)
        return 0;
    galaxy_436110();
    if (dword_44b8a0 == -1)
        dword_44b8a0 = 1;
    err = galaxy_435b90(dword_44b8a0 ? hwnd_453c84 : 0, dword_44c61c, dword_44c624);
    galaxy_438d52((unsigned char)(byte_44b8a8 * byte_44b89c), 0x2f);
    galaxy_438da1((unsigned char)(byte_44b8a4 * byte_44b898), 0x2f);
    if (err == 0) {
        sound_on = 1;
        return 1;
    }
    if (err == 0xc && byte_44c614) {
        err = fn_424da0(0x95, fn_425830);
        if (err == 0) {
            sound_on = 1;
            return 1;
        }
    }
    log_printf("SND: Warning! Could not start output - %s", galaxy_err_str_4255b0(err));
    return 0;
}

extern int game_mode_4c5430;            /* 0x4c5430 */

/* 0x408e10: award object's point value to player and spawn score popup */
void fn_408e10(int player_id, int obj_idx)
{
    if (player_id < 0x8000 || player_id > 0x8001)
        return;
    if (obj_idx >= object_max)
        return;
    if (objects[obj_idx].points <= 0)
        return;
    if (game_mode_4c5430 == 2 || game_mode_4c5430 == 3 || game_mode_4c5430 == 4)
        return;
    players[player_id - 0x8000].score += objects[obj_idx].points;
    fn_4164f0(objects[obj_idx].x, objects[obj_idx].y, objects[obj_idx].points);
    objects[obj_idx].points = 0;
}

typedef struct DdSurfDesc108 {          /* 0x6c bytes */
    unsigned int dwSize;                /* 0x00 */
    unsigned int dwFlags;               /* 0x04 */
    unsigned int dwHeight;              /* 0x08 */
    unsigned int dwWidth;               /* 0x0c */
    unsigned int lPitch;                /* 0x10 */
    unsigned int dwBackBufferCount;     /* 0x14 */
    unsigned int pad_18[12];            /* 0x18..0x47 */
    unsigned int ddpf_size;             /* 0x48 */
    unsigned int ddpf_flags;            /* 0x4c */
    unsigned int ddpf_fourcc;           /* 0x50 */
    unsigned int ddpf_bpp;              /* 0x54 */
    unsigned int ddpf_r;                /* 0x58 */
    unsigned int ddpf_g;                /* 0x5c */
    unsigned int ddpf_b;                /* 0x60 */
    unsigned int ddpf_a;                /* 0x64 */
    unsigned int ddsCaps;               /* 0x68 */
} DdSurfDesc108;

extern unsigned int dd_caps_446420[];   /* 0x446420 */
extern unsigned int dd_alpha_mask_453cb4; /* 0x453cb4 */

static __inline unsigned char ddraw_check_in(int hr)
{
    unsigned int i;

    if (hr == 0)
        return 1;
    if (ddraw_err_silent)
        return 0;
    for (i = 0; i < 96; i++)
        if (ddraw_errors[i].code == hr)
            break;
    if (i == 96) {
        sprintf(ddraw_err_buf, "Unknown DirectDraw error code %08X", hr);
        ddraw_err_str = ddraw_err_buf;
        return 0;
    }
    ddraw_err_str = ddraw_errors[i].msg;
    return 0;
}

/* 0x429190: create DirectDraw primary or offscreen surface for SurfaceWrap */
unsigned char fn_429190(SurfaceWrap *s, unsigned int back_count)
{
    DdSurfDesc108 ddsd;
    int hr;

    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = sizeof(ddsd);
    ddsd.dwFlags = 1;
    if (back_count == 0) {
        ddsd.dwWidth = s->width;
        ddsd.dwHeight = s->height;
        ddsd.dwFlags = 0x1007;
        ddsd.ddpf_size = 0x20;
        ddsd.ddsCaps = dd_caps_446420[s->mem_type] | 0x40;
        ddsd.ddpf_flags = 0x40;
        ddsd.ddpf_bpp = s->bpp;
        if (s->bpp > 8) {
            ddsd.ddpf_r = s->r_mask;
            ddsd.ddpf_g = s->g_mask;
            ddsd.ddpf_b = s->b_mask;
            ddsd.ddpf_a = dd_alpha_mask_453cb4;
        } else {
            ddsd.ddpf_flags = 0x60;
            ddsd.ddpf_r = 0;
            ddsd.ddpf_g = 0;
            ddsd.ddpf_b = 0;
        }
    }
    if (back_count != 0) {
        ddsd.ddsCaps = 0x200;
        if (back_count > 1) {
            ddsd.ddsCaps = 0x218;
            ddsd.dwFlags |= 0x20;
            ddsd.dwBackBufferCount = back_count - 1;
        }
    }
    hr = ((int (__stdcall **)(void *, DdSurfDesc108 *, void **, void *))(*(void ***)ddraw_454934))[6](
        ddraw_454934, &ddsd, &s->ddsurf, 0);
    {
        unsigned char ok = ddraw_check_in(hr);
        if (ok)
            s->kind = 5;
        return ok;
    }
}

extern void *ddpal_454938;              /* 0x454938 */
extern PALETTEENTRY dd_pal_entries_44c91c[256]; /* 0x44c91c */

/* 0x4294d0: update or create DirectDraw 8-bit palette and attach to primary surfaces */
void fn_4294d0(void)
{
    int hr;
    SurfaceWrap **p;

    if (!surface_454900 || surface_454900->bpp != 8)
        return;
    if (ddpal_454938) {
        hr = ((int (__stdcall **)(void *, int, int, int, PALETTEENTRY *))(*(void ***)ddpal_454938))[6](
            ddpal_454938, 0, 0, 256, dd_pal_entries_44c91c);
        ddraw_check_in(hr);
        return;
    }
    hr = ((int (__stdcall **)(void *, int, PALETTEENTRY *, void **, void *))(*(void ***)ddraw_454934))[5](
        ddraw_454934, 0x4c, dd_pal_entries_44c91c, &ddpal_454938, 0);
    if (!ddraw_check_in(hr))
        return;
    p = &surface_454900;
    for (;;) {
        if (*p) {
            void *s = (*p)->ddsurf;
            hr = ((int (__stdcall **)(void *, void *))(*(void ***)s))[31](s, ddpal_454938);
            if (!ddraw_check_in(hr))
                return;
        }
        p++;
        if (p >= &surface_454900 + 3)
            return;
    }
}

extern unsigned char __fastcall fn_429b50(BltArgs *); /* 0x429b50 */

/* 0x427ed0: WM_PAINT handler for main window (GDI present or black fill) */
void __fastcall fn_427ed0(HWND hwnd)
{
    RECT rc;
    BltArgs blt;
    PAINTSTRUCT ps;

    blt.dst = surface_454900;
    blt.dst_rect = 0;
    blt.src = (SurfaceWrap *)surfaces_454910[0];
    blt.src_rect = 0;
    blt.field_10 = 1;
    blt.field_14 = 0;
    if (GetClientRect(hwnd, &rc)) {
        HDC dc = BeginPaint(hwnd, &ps);
        if (video_system != 4)
            FillRect(dc, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
        else
            fn_429b50(&blt);
        EndPaint(hwnd, &ps);
    }
}

typedef struct PlayerInput2 {
    signed char xdir : 4;
    signed char ydir : 4;
    unsigned char pad0 : 1;
    unsigned char fire : 1;
    unsigned char jump : 1;
    unsigned char run : 1;
    unsigned char special : 1;
    unsigned char pad5 : 1;
    unsigned char pad6 : 2;
} PlayerInput2;

extern int fn_40f100(int, int);         /* 0x40f100 */
extern int dword_452280;                /* 0x452280 */

/* 0x40f2a0: poll joystick and keyboard input into player p_idx's input bitfield */
void fn_40f2a0(int p_idx)
{
    PlayerInput2 *in = (PlayerInput2 *)((char *)&players[p_idx] + 0x1d0);

    *(unsigned char *)in = 0;
    in->fire = 0;
    in->jump = 0;
    in->run = 0;
    in->special = 0;
    in->pad5 = 0;
    if (joystick_found) {
        int dt = game_ticks - joy_ok_4dabc0[0][1];
        if (dt <= 0)
            dt = joy_ok_4dabc0[0][1] - game_ticks;
        if (dt > 2 || dword_4d58e4) {
            JoyState js;
            memset(&js, 0, sizeof(js));
            fn_423a80(0, &js);
            joy_ok_4dabc0[0][1] = game_ticks;
            joy_ok_4dabc0[0][5] = (js.x < -16000) ? -1 : (js.x > 16000);
            joy_ok_4dabc0[0][6] = (js.y < -16000) ? -1 : (js.y > 16000);
            joy_ok_4dabc0[0][7] = js.buttons;
        }
        in->xdir = 0;
        if (fn_40f100(p_idx, 4))
            in->xdir = -1;
        if (fn_40f100(p_idx, 6))
            in->xdir = 1;
        in->ydir = 0;
        if (fn_40f100(p_idx, 2))
            in->ydir = 1;
        if (fn_40f100(p_idx, 0))
            in->ydir = -1;
        in->fire = fn_40f100(p_idx, 8);
        in->run = fn_40f100(p_idx, 12);
        in->jump = fn_40f100(p_idx, 10);
        in->special = fn_40f100(p_idx, 14);
        if ((joy_ok_4dabc0[0][7] & 0x100) == 0x100) {
            if (!(joy_ok_4dabc0[0][0] & 0x100))
                dword_4d58e4 = !dword_4d58e4;
            joy_ok_4dabc0[0][0] |= 0x100;
        } else {
            joy_ok_4dabc0[0][0] &= 0xff;
        }
    }
    if (flag_4b11d4) {
        if (fn_40f210(p_idx, 4))
            in->xdir = -1;
        if (fn_40f210(p_idx, 6))
            in->xdir = 1;
        if (fn_40f210(p_idx, 0))
            in->ydir = -1;
        if (fn_40f210(p_idx, 2))
            in->ydir = 1;
        if (fn_40f210(p_idx, 8))
            in->fire = 1;
        if (fn_40f210(p_idx, 10))
            in->jump = 1;
        if (fn_40f210(p_idx, 12))
            in->run = 1;
        if (fn_40f210(p_idx, 14))
            in->special = 1;
    }
    if (in->fire) {
        if (dword_4d58e4) {
            dword_4d58e4 = 0;
            dword_452280 = 1;
        }
        if (dword_452280)
            in->fire = 0;
    } else {
        dword_452280 = 0;
    }
}

extern int vp_cur_4526f4;               /* 0x4526f4 */
extern int vp_w_471080;                 /* 0x471080 */
extern int vp_w_m128_46ee80;            /* 0x46ee80 */
extern int vp_h_470f70;                 /* 0x470f70 */
extern int vp_h_m32_46ee00;             /* 0x46ee00 */
extern RECT vp_rect_471090;             /* 0x471090 */
extern int vp_cols_452710;              /* 0x452710 */
extern int vp_rows_452738;              /* 0x452738 */
extern int pitch_4526f8;                /* 0x4526f8 */
extern int pitch32_4526f0;              /* 0x4526f0 */
extern void fn_412df0(void);            /* 0x412df0 */
extern void fn_412f70(void);            /* 0x412f70 */
extern void __fastcall fn_415230(SurfaceWrap *, int); /* 0x415230
 *
 * differs: 236 rows: stack slots and registers, and the mask test starts from the third word */
extern void fn_412160(SurfaceWrap *);   /* 0x412160 */
extern void fn_4115a0(SurfaceWrap *);   /* 0x4115a0 */

/* 0x411450: configure viewport bounds/grid and dispatch hardware, MMX, or software layer renderer */
void __fastcall fn_411450(int viewport_idx, RECT *rc)
{
    int w, h, x0, y0;
    SurfaceWrap *s;

    vp_cur_4526f4 = viewport_idx;
    w = (rc->right - rc->left - dword_4d7d00) & ~1;
    vp_w_471080 = w;
    h = (rc->bottom - dword_4d7d00 / 2 - rc->top) & ~1;
    vp_w_m128_46ee80 = w - 128;
    vp_h_470f70 = h;
    vp_h_m32_46ee00 = h - 32;
    x0 = rc->left + dword_4d7d00 / 2;
    vp_rect_471090.left = x0;
    y0 = rc->top + dword_4d7d00 / 4;
    vp_rect_471090.top = y0;
    vp_rect_471090.right = x0 + w;
    vp_rect_471090.bottom = y0 + h;
    vp_cols_452710 = (w + 255) >> 7;
    vp_rows_452738 = (h + 63) >> 5;
    fn_412df0();
    fn_412f70();
    if (byte_45274c && byte_452748 && byte_45488d == 1) {
        s = (SurfaceWrap *)fn_4278e0(1, 1);
        if (!flag_452828)
            fn_415a30();
        fn_415230(s, viewport_idx);
        return;
    }
    s = (SurfaceWrap *)fn_4278e0(3, 0);
    pitch_4526f8 = s->pitch;
    pitch32_4526f0 = pitch_4526f8 << 5;
    if (flag_452828)
        fn_415c50();
    if (flag_44ae8c && flag_453b58)
        fn_412160(s);
    else
        fn_4115a0(s);
}

extern int layer_scrollx_46eee0[8];     /* 0x46eee0 */
extern int layer_scrolly_46eea0[8];     /* 0x46eea0 */
extern int layer_offx_46ede0[8];        /* 0x46ede0 */
extern int layer_offy_46edc0[8];        /* 0x46edc0 */
extern char layer_vis_46eda8[8];        /* 0x46eda8 */
extern char layer_flag_4526c0[8];       /* 0x4526c0 */
extern char layer_tilex_4526c8[8];      /* 0x4526c8 */
extern int layer_w_4526d0[8];           /* 0x4526d0 */
extern int layer_h_470f40[8];           /* 0x470f40 */
extern unsigned short **layer_map_46ee60[8]; /* 0x46ee60 */
extern int layer_grid_46ef40[8][32][8]; /* 0x46ef40 */

/* 0x412df0: populate visible tile-section grid for all 8 layers from scroll offsets */
void fn_412df0(void)
{
    int i, r, c;

    for (i = 0; i < 8; i++) {
        int col0 = layer_scrollx_46eee0[i] >> 23;
        int row = layer_scrolly_46eea0[i] >> 21;

        layer_offx_46ede0[i] = -((layer_scrollx_46eee0[i] >> 16) & 0x7f);
        layer_offy_46edc0[i] = -((layer_scrolly_46eea0[i] >> 16) & 0x1f);
        if (layer_vis_46eda8[i]) {
            if (layer_flag_4526c0[i]) {
                int h = layer_h_470f40[i];
                int t = row;
                while (t < 0)
                    t += h;
                row = t % h;
            }
            for (r = 0; r < vp_rows_452738 + 1; r++) {
                int col = col0;
                int *dst = layer_grid_46ef40[i][r];
                if (layer_tilex_4526c8[i]) {
                    int w = layer_w_4526d0[i];
                    int t = col;
                    while (t < 0)
                        t += w;
                    col = t % w;
                }
                for (c = 0; c < vp_cols_452710; c++) {
                    if ((unsigned int)col < (unsigned int)layer_w_4526d0[i] &&
                        (unsigned int)row < (unsigned int)layer_h_470f40[i])
                        *dst = layer_map_46ee60[i][row][col];
                    else
                        *dst = 0;
                    dst++;
                    col++;
                    if (layer_tilex_4526c8[i] && col == layer_w_4526d0[i])
                        col = 0;
                }
                row++;
                if (layer_flag_4526c0[i] && row == layer_h_470f40[i])
                    row = 0;
            }
        }
    }
}

static __inline int rnd_next_in(void)
{
    int i = rnd_index;
    int j = (unsigned char)(i + 4);
    int r = *(int *)&rnd_table[(unsigned char)(i - 0x2c)];
    rnd_index = j;
    *(int *)&rnd_table[j] ^= r;
    return r;
}

/* 0x408eb0: apply bullet/hazard damage to object n, with deflection, score, and death */
void fn_408eb0(int n, int attacker, int bullet)
{
    Player *p;
    Object *b;
    Object *o;
    int dmg;
    int deflect = 0;
    int killed = 0;

    if (attacker >= 0x8000)
        p = &players[attacker - 0x8000];
    else
        p = 0;

    if (bullet > 0) {
        b = &objects[bullet];
        dmg = *(int *)&b->pad_48[0x4c - 0x48];
    } else {
        if (bullet < -0x4000)
            dmg = -0x4000 - bullet;
        else
            dmg = -bullet;
        b = &objects[0];
        memset(b, 0, sizeof(Object));
    }

    o = &objects[n];
    if (o->state == 3)
        return;

    if ((o->field_3d & 4) == 4) {
        if ((b->field_50 & 6) == 0) {
            deflect = 1;
            if (b->xspeed == 0 || (unsigned int)b->yspeed > 7) {
                int vx = b->vx;
                int vy;
                int i;
                b->x -= vx;
                b->vx = -vx;
                b->accel = -b->accel;
                b->direction = -b->direction;
                vy = (((rnd_next_in() & 0x7fff) - 0x3fff) << 4) - b->vy;
                b->vy = vy;
                if (vy < -0x80000)
                    b->vy = -0x80000;
                else if (b->vy > 0x80000)
                    b->vy = 0x80000;
                for (i = 0; i < ((rnd_next_in() & 7) + 8); i++)
                    fn_4162a0(b->x, b->y, -b->direction);
                b->yspeed = 0;
                b->xspeed++;
            }
        } else if ((b->field_50 & 4) == 0 && bullet > 0) {
            object_free(bullet);
        }
    }

    {
        unsigned char mode = o->field_3d & 3;
        if (mode == 1)
            return;
        if (mode == 2) {
            b->state = 10;
            return;
        }
        if (o->field_3e > 0 && mode != 3) {
            o->field_46 = 5;
            o->field_3e -= (char)dmg;
            if (o->field_3e <= 0) {
                o->field_3e = 0;
                o->state = 3;
                killed = 1;
                fn_408e10(attacker, n);
            }
        }
        if (b->field_68 == 8)
            deflect = 1;
        if ((o->kind & 0xf) == 8) {
            switch (o->event) {
            case 60:
                p->field_118++;
                break;
            case 62:
                p->field_140++;
                break;
            case 63:
                p->field_144++;
                break;
            }
        }
        if (killed) {
            fn_408e10(attacker, n);
            if (killed <= 1) {
                if (attacker > 0)
                    ((void (*)(int, int, int))nothing_401560)(attacker, n, 10);
            }
            if (killed >= 1) {
                if ((b->field_50 & 2) == 0)
                    fn_416850(n, 0);
                else
                    fn_416850(n, 1);
            }
        }
        if (!deflect && bullet > 0)
            b->state = 10;
    }
}

/* 0x409c00: select and trigger player animation based on movement, water, and input */
void fn_409c00(Player *p)
{
    PlayerInput2 *in = (PlayerInput2 *)((char *)p + 0x1d0);

    if (p->field_11c != 0)
        return;

    if (p->in_water > 0) {
        if (p->yspeed > 0x10000) {
            fn_409880(p, 0x19, 1);
            return;
        }
        if (!in->run) {
            if (p->xspeed == 0)
                fn_409880(p, 0x42, 1);
            else
                fn_409880(p, 0x41, 1);
            return;
        }
        if (in->xdir != 0)
            fn_409880(p, 0x28, 0);
        else
            fn_409880(p, 0x46, 0);
        return;
    } else {
        int f7c = *(int *)((char *)p + 0x7c);
        if (f7c != 0) {
            if (f7c < 0) {
                if (!in->run && in->xdir == 0 && in->ydir <= 0)
                    return;
                fn_409880(p, 0x45, 0);
                return;
            }
            if (f7c > 0) {
                if (!in->run && in->xdir == 0 && in->ydir >= 0)
                    return;
                fn_409880(p, 0x12, 0);
                return;
            }
            return;
        }
        if (in->run) {
            if (in->xdir != 0)
                fn_409880(p, 0x28, 0);
            else
                fn_409880(p, 0x46, 0);
            return;
        }
        if (in->xdir != 0) {
            if (p->field_0b0 == 0) {
                if (in->xdir > 0 && *(int *)((char *)p + 0xb8) != 0) {
                    if (p->xspeed < -0x20000) {
                        fn_409880(p, 0, 8);
                        return;
                    }
                    fn_409880(p, 0, 6);
                    return;
                }
                if (in->xdir < 0 && *(int *)((char *)p + 0xb4) != 0) {
                    if (p->xspeed > 0x20000) {
                        fn_409880(p, 0, 8);
                        return;
                    }
                    fn_409880(p, 0, 6);
                    return;
                }
                fn_409880(p, 0, 0x12);
                return;
            }
            fn_409880(p, 0x2b, 0);
            return;
        }
        if (p->field_0b0 != 0) {
            if (p->xspeed != 0)
                fn_409880(p, 0x2b, 0);
            else
                fn_409880(p, 0x49, 0);
            return;
        }
        {
            int sp = p->xspeed / 0x10000;
            if (sp <= 0)
                sp = -(p->xspeed / 0x10000);
            if (sp > 2) {
                fn_409880(p, 0, 10);
                return;
            }
        }
        if (in->ydir < 0) {
            fn_409880(p, 0x43, 0);
            return;
        }
        if (in->ydir > 0) {
            fn_409880(p, 0x10, 0);
            return;
        }
        fn_409880(p, 0, 0x12);
    }
}

/* 0x4267f0: query DirectDraw hardware capability bitmask */
unsigned int fn_4267f0(int sys)
{
    unsigned int res = 0;

    if (sys == 4)
        return res;
    if (sys == 5) {
        unsigned int caps = 0;
        unsigned int hel[91];
        unsigned int hal[91];

        if (!ddraw_454934)
            return 0;
        memset(hel, 0, sizeof(hel));
        memset(hal, 0, sizeof(hal));
        hel[0] = 0x16c;
        hal[0] = 0x16c;
        if (!ddraw_check_in(((int (__stdcall **)(void *, void *, void *))(*(void ***)ddraw_454934))[11](ddraw_454934, hal, hel)))
            return 0;
        if (!(hal[1] & 0x2000000))
            caps |= 1;
        if (hal[1] & 0x8000000)
            caps |= 2;
        if (hal[1] & 1)
            caps |= 4;
        if (hal[1] & 0x40)
            caps |= 8;
        if (hal[1] & 0x80)
            caps |= 0x10;
        if (hal[1] & 0x200)
            caps |= 0x20;
        if (hal[1] & 0x80000000)
            caps |= 0x40;
        if (hal[1] & 0x800000)
            caps |= 0x80;
        if (hal[2] & 0x200)
            caps |= 0x100;
        if (hal[2] & 0x800)
            caps |= 0x200;
        if (hal[2] & 0x1000)
            caps |= 0x400;
        res = caps;
    }
    return res;
}

typedef struct PixelFmt10 {             /* 0x10 bytes */
    unsigned char bpp;
    unsigned char flags;
    char pad[2];
    unsigned int r_mask;
    unsigned int g_mask;
    unsigned int b_mask;
} PixelFmt10;

extern PixelFmt10 dd_fmt_44c8c4;        /* 0x44c8c4 */

/* 0x427b80: allocate and initialize a SurfaceWrap (software or DirectDraw) and push to list */
int __fastcall fn_427b80(void *p, unsigned char use_dd)
{
    SurfDescInit *desc = (SurfDescInit *)p;
    SurfDescInit d;
    SurfaceWrap *s;
    PixelFmt10 *pf;
    unsigned char mt;

    if (!desc->width || !desc->height)
        return 0;

    mt = 3;
    if (desc->mem_type)
        mt = desc->mem_type;
    d.mem_type = mt;
    d.width = desc->width;
    d.height = desc->height;
    pf = (PixelFmt10 *)&desc->bpp;
    if (!pf->bpp) {
        *(PixelFmt10 *)&d.bpp = dd_fmt_44c8c4;
    } else {
        *(PixelFmt10 *)&d.bpp = *pf;
    }

    if (use_dd) {
        s = (SurfaceWrap *)mem_alloc_zero(sizeof(SurfaceWrap));
        *(SurfDescInit *)s = d;
        if (!fn_429190(s, 0))
            return 0;
    } else {
        if (d.mem_type != 3)
            return 0;
        s = (SurfaceWrap *)mem_alloc_zero((((unsigned int)d.width * (unsigned int)d.height * d.bpp) >> 3) + 100);
        *(SurfDescInit *)s = d;
        s->ddsurf = (void *)(((unsigned int)((char *)s + 99)) & ~31);
        s->sw_pitch = ((unsigned int)d.width * d.bpp) >> 3;
        s->kind = *(unsigned int *)&video_system & 0xff;
    }
    s->pixels = 0;
    s->pitch = 0;
    if (list_4548f8) {
        ((SurfaceWrap *)list_4548f8)->prev = s;
        s->next = (SurfaceWrap *)list_4548f8;
    }
    list_4548f8 = (ListNode *)s;
    return (int)s;
}

extern int screen_width;                /* 0x4db25c */
extern int screen_height;               /* 0x4db258 */
extern const char *ver_str_449ac8;      /* 0x449ac8 */
extern char lvl_name_49f453[32];        /* 0x49f453 */
extern unsigned int event_map_size_470f60; /* 0x470f60 */

extern char str_44afc8[13];             /* 0x44afc8: "SAVEGAME.TMP" */

/* 0x41b240: write compressed savegame to SAVEGAME.%03u or SAVEGAME.TMP */
int fn_41b240(int slot)
{
    char fname[20];
    File *f;
    int ret = 0;

    if (slot < 0)
        memcpy(fname, str_44afc8, 13);
    else
        sprintf(fname, "SAVEGAME.%03u", slot);

    f = ((File *(*)(const char *, int))fn_42ab90)(fname, 1);
    if (f) {
        int i;
        slot = *(int *)(ver_str_449ac8 + 2);
        file_write(f, &slot, 4);
        file_write(f, level_4d82e0.name, 32);
        file_write(f, lvl_name_49f453, 32);
        file_write(f, &game_ticks, 4);
        fn_41b170(f, &players[0], sizeof(Player));
        fn_41b170(f, &level_4d82e0.field_00, 0xa0);
        file_write(f, &object_count, 4);
        for (i = 1; i < object_count; i++) {
            void (*beh)(int) = objects[i].behavior;
            if (beh != 0) {
                int rel = (int)beh - (int)nothing_401560;
                file_write(f, &rel, 4);
                file_write(f, (char *)&objects[i] + 4, sizeof(Object) - 4);
            } else {
                file_write(f, &objects[i], 4);
            }
        }
        fn_41b170(f, event_map_rows[0], event_map_size_470f60);
        fn_41b170(f, layer_words, dword_4a87c8);
        fn_41b170(f, flags_4b11e0, 0x100);
        fn_41b170(f, triggers_4d7dc0, 0x100);
        fn_41b170(f, id_objects, 0x400);
        fn_41b170(f, water_ids, 0x80);
        if (file_take_flag6(f)) {
            log_printf("Warning: file save error");
            ret = -2;
        }
        file_close(f);
    } else {
        ret = -1;
    }
    return ret;
}

extern unsigned char trans_lut_4c58e0[256][256]; /* 0x4c58e0 */

extern int save_w_4dac40;               /* 0x4dac40 */
extern int save_h_4dabb0;               /* 0x4dabb0 */
extern int save_pixels_4c1400;          /* 0x4c1400 */
extern int vp_bytes_4c5428;             /* 0x4c5428 */
extern int vp_end_4b12e0;               /* 0x4b12e0 */
extern char busy_453bf4;                /* 0x453bf4 */
extern char lost_453ba4;                /* 0x453ba4 */
extern char lost_453ba8;                /* 0x453ba8 */
extern char in_error_453b70;            /* 0x453b70 */
extern char luts_todo_44ae74;           /* 0x44ae74 */
extern int mode_w_44c8bc;               /* 0x44c8bc */
extern int mode_h_44c8c0;               /* 0x44c8c0 */
extern char *pic_452200;                /* 0x452200 */
extern int record_4dac44;               /* 0x4dac44 */

/* 0x417700: draw 1x1, 2x1, 2x2, or 3x3+wings translucent particle via trans_lut_4c58e0 */
void fn_417700(int x, int y, int size, int color)
{
    unsigned char *p = (unsigned char *)dword_4db264 + y * dword_4db260 + x;
    unsigned char *lut = trans_lut_4c58e0[color];

    switch (size & 3) {
    case 0:
        *p = lut[*p];
        break;
    case 1:
        *p = lut[*p]; p++;
        *p = lut[*p];
        break;
    case 2:
        *p = lut[*p]; p++;
        *p = lut[*p];
        p += dword_4db260 - 1;
        *p = lut[*p]; p++;
        *p = lut[*p];
        break;
    case 3:
        *p = lut[*p]; p++;
        *p = lut[*p]; p++;
        *p = lut[*p];
        p += dword_4db260 - 3;
        *p = lut[*p]; p++;
        *p = lut[*p]; p++;
        *p = lut[*p]; p++;
        *p = lut[*p]; p++;
        *p = lut[*p];
        p += dword_4db260 - 3;
        *p = lut[*p]; p++;
        *p = lut[*p]; p++;
        *p = lut[*p];
        break;
    }
}

extern unsigned char tex_bg_4b1400[8][8192]; /* 0x4b1400 */

/* 0x410be0: render 8x8 textured background layer into 256x256 buffer tex_bg_4b1400 */
void fn_410be0(void)
{
    int layer;

    for (layer = 0; layer < 8; layer++) {
        if (layer_tex_flag_46ef28[layer]) {
            int row;
            for (row = 0; row < 8; row++) {
                int col;
                for (col = 0; col < 8; col++) {
                    unsigned char *dst = &tex_bg_4b1400[row][col * 32];
                    unsigned short tile = layer_words[layer_map_46ee60[layer][row][col >> 2] * 4 + (col & 3)];
                    unsigned char *src = tile_gfx_4a93e4[tile];
                    int y;
                    for (y = 0; y < 32; y++) {
                        memcpy(dst, src, 32);
                        src += 32;
                        dst += 256;
                    }
                }
            }
            {
                int i;
                for (i = 0; i < 65536; i += 4)
                    *(unsigned int *)(&tex_bg_4b1400[0][0] + i) &= 0x7f7f7f7f;
            }
        }
    }
}

extern int last_event_4b00f0;           /* 0x4b00f0 */
extern unsigned int *tile_mask_4ad3e4[]; /* 0x4ad3e4 */

/* 0x407990: test whether 16.16 point (x, y) hits a solid tile mask pixel (-2 if out of bounds) */
int fn_407990(int x, int y)
{
    int px, py, tx, ty, tile;

    px = x >> 16;
    py = y >> 16;
    tx = px >> 5;
    ty = py >> 5;
    if ((unsigned int)px > (unsigned int)level_4d82e0.px_w || (unsigned int)py > (unsigned int)level_4d82e0.px_h)
        return -2;
    tile = layer_words[layer_rows[ty][tx >> 2] * 4 + (tx & 3)];
    if (tile) {
        last_event_4b00f0 = event_get(tx, ty);
        return (tile_mask_4ad3e4[tile][py & 31] & (1 << (px & 31))) != 0;
    }
    return 0;
}

extern int dword_4daba4;                /* 0x4daba4 */

/* 0x40e980: game start-up: clear 80 event templates, seed state, fill the templates, set 8 bpp */
void fn_40e980(void)
{
    level_4d82e0.field_38 = 0;
    memset(event_info, 0, 80 * sizeof(Object));
    fn_420420();
    dword_4daba4 = 1;
    dword_4c55c0 = 1;
    fn_420420();
    set_value_453b8c((int)zero_40e970);
    event_info_setup();
    ((void (*)(void))nothing_401560)();
    fn_4195d0(8);
    fn_420420();
    dword_4daba8 = 0;
}

/* drop slot from p when less than 32 bytes remain in it (inlined in 0x42aa40) */
static __inline void pool_drop_small(Pool454970 *p, int slot)
{
    if (p->free_size[slot] < 0x20) {
        int i;
        for (i = slot; i < p->count - 1; i++) {
            p->free_size[i] = p->free_size[i + 1];
            p->total_size[i] = p->total_size[i + 1];
            p->ptr[i] = p->ptr[i + 1];
        }
        p->count--;
    }
}

/* 0x42aa40: end pool allocation in pool_454970[idx]: take size (rounded up to 8) from the saved slot */
void fn_42aa40(unsigned char idx, int size)
{
    Pool454970 *p = &pool_454970[idx];
    int slot = pool_slot_4db1e0[idx];

    p->free_size[slot] -= (size + 7) & ~7;
    pool_drop_small(&pool_454970[idx], slot);
}

extern volatile unsigned char byte_45ce4f; /* 0x45ce4f: volatile: the wait loop needs it to match */
extern volatile unsigned char byte_45ce52; /* 0x45ce52 */

/* 0x4252b0: fade both volumes to their settings (flags & 1) or to 0; flags & 4 waits for the fade */
void music_4252b0(int flags)
{
    unsigned char mask = 0;

    if (sound_on) {
        unsigned char v1, v2;
        if (flags & 1)
            mask = 0xff;
        v1 = (unsigned char)(byte_44b8a8 * byte_44b89c) & mask;
        v2 = (unsigned char)(byte_44b8a4 * byte_44b898) & mask;
        galaxy_438d52(v1, 3);
        galaxy_438da1(v2, 3);
        if (flags & 4)
            while (byte_45ce4f != v1 || byte_45ce52 != v2)
                fn_420420();
    }
}

/* 0x407870: collide bullet n with every object: damage it, freeze it (field_3a) or push a loose item
 *
 * differs: 15 rows, registers only: b and n * 128 have ebx and edi swapped */
void fn_407870(int n)
{
    int i = 1;
    Object *b = &objects[n];

    for (; i < object_count; i++) {
        Object *o = &objects[i];
        if (o->behavior) {
            unsigned char k = o->kind & 0xf;
            if (k == 0 || k == 8) {
                if (fn_407cc0((Player *)&objects[n], o)) {
                    if (b->field_3a && (objects[i].field_3d & 8) != 8) {
                        if (o->field_3a != -1)
                            o->field_3a = b->field_3a;
                        if (o->state != 0x17)
                            o->field_47 = o->state;
                        o->state = 0x17;
                        b->state = 0xa;
                    } else {
                        fn_408eb0(i, b->creator, n);
                    }
                    return;
                }
            } else if (k == 5) {
                if (fn_407cc0((Player *)&objects[n], o) && o->vx == 0 && o->vy == 0) {
                    o->vx = b->vx / 2;
                    o->vy = b->vy / 2;
                    o->direction = b->direction;
                }
            }
        }
    }
}

/* 0x407ba0: pixels from (x, y) down to the first solid one, looking h pixels far; 0 outside the level */
int fn_407ba0(int x, int y, int h)
{
    int cur = y;
    int end = y + h;
    int hit = 0;
    int first = 1;
    int tx = x / 32;
    int bit = x & 31;
    int tile;

    if (tx < 0 || tx > level_4d82e0.map_w) {
        last_event_4b00f0 = 0;
        return 0;
    }
    do {
        int row = cur & 31;
        if (row == 0 || first) {
            int ty = cur / 32;
            if (ty >= 0 && ty <= level_4d82e0.map_h)
                tile = layer_words[layer_rows[ty][tx >> 2] * 4 + (tx & 3)];
            else
                tile = 0;
            if (tile) {
                first = 0;
                last_event_4b00f0 = event_get(tx, ty);
            }
        }
        if (tile)
            hit = (tile_mask_4ad3e4[tile][row] & (1 << bit)) != 0;
        cur++;
    } while (!hit && cur <= end);
    return cur - y;
}

/* 0x407a40: is any pixel of the row (x..x+w, y) solid */
int fn_407a40(int x, int w, int y)
{
    int cx = x;
    int hit = 0;
    int ty = y / 32;
    int row = y & 31;

    if (ty < 0 || ty > level_4d82e0.map_h)
        return 0;
    do {
        int bit = cx & 31;
        int tx = cx / 32;
        int tile;
        if (tx >= 0 && tx <= level_4d82e0.map_w)
            tile = layer_words[layer_rows[ty][tx >> 2] * 4 + (tx & 3)];
        else
            tile = 0;
        if (tile)
            last_event_4b00f0 = event_get(tx, ty);
        if (bit + w >= 31) {
            if (tile)
                hit = (tile_mask_4ad3e4[tile][row] & (0xffffffff << bit)) != 0;
            w = bit + w - 32;
            cx += 32 - bit;
        } else {
            int e = bit + w;
            if (bit == 0) {
                if (tile)
                    hit = (tile_mask_4ad3e4[tile][row] & (0xffffffffu >> (31 - e))) != 0;
            } else {
                if (tile)
                    hit = (tile_mask_4ad3e4[tile][row] & (0xffffffffu >> (31 - e)) & (0xffffffff << bit)) != 0;
            }
            w = 0;
        }
    } while (!hit && w > 0);
    return hit;
}

/* 0x40bd00: player a touches object n: an enemy (class 0), a hazard (2) or an item (5); returns what happened */
int fn_40bd00(int n, int a, int b)
{
    Object *o = &objects[n];
    int sound = 0;
    Player *p = &players[a];
    int ret = 0;
    unsigned char k = o->kind & 0xf;

    if ((o->kind & 0xf) == 0) {
        ((void (*)(int, int))nothing_401560)(a, n);
        ret = 7;
    } else if (k == 2) {
        players[0].field_060 -= 1400;
        players[0].field_11c = 35;
        ret = 8;
        sound_play(0, 0, 3, 0, 0);
        o->state = 0xa;
        fn_409880(&players[0], 0x16, 1);
    } else if (k == 8) {
        ret = 0;
    } else if (k == 5) {
        switch (o->event) {
        case 0x33:
            break;
        case 0x3c:
            sound = 0x2e;
            p->field_118++;
            o->state = 0x1f;
            o->kind = 6;
            break;
        case 0x3e:
            p->field_140++;
            sound = 0x2c;
            o->state = 0x1f;
            o->kind = 6;
            break;
        case 0x3f:
            p->field_144++;
            o->state = 0x1f;
            o->kind = 6;
            sound = 0x2d;
            break;
        }
        ret = 9;
        if (sound)
            sound_play(o->x, o->y, sound, 0, 0);
    }
    return ret;
}

/* 0x4239a0: is word a whole option in s; with cut, remove it from s and from the same place in the saved command line */
unsigned char fn_4239a0(char *s, char *word, char cut)
{
    char *p;
    int len;

    len = strlen(word);
    p = strstr(s, word);

    while (p) {
        char c = p[(unsigned int)len];
        if (c == ' ' || c == '\t' || c == 0) {
            if (cut) {
                int off = p - s;
                char *q;
                if (c == ' ' || c == '\t')
                    len++;
                memmove(p, p + len, strlen(p));
                q = str_4db268 + off;
                memmove(q, str_4db268 + off + len, strlen(q));
            }
            return 1;
        }
        p = strstr(p + 1, word);
    }
}

typedef struct LayerFlags {
    unsigned int tile_x : 1;
    unsigned int flag_1 : 1;
    unsigned int flag_2 : 1;
    unsigned int textured : 1;
    unsigned int flag_4 : 1;
} LayerFlags;

typedef struct LevelLayers {            /* the layer part of the level header */
    LayerFlags flags[8];                /* 0x00 */
    char field_20[8];                   /* 0x20 */
    char visible[8];                    /* 0x28 */
    char pad_30[0x50 - 0x30];
    unsigned int width[8];              /* 0x50: in tiles */
    int height[8];                      /* 0x70 */
    int field_90[8];                    /* 0x90 */
    char field_b0[8];                   /* 0xb0 */
    char pad_b8[0xf8 - 0xb8];
    int field_f8[8];                    /* 0xf8 */
    int field_118[8];                   /* 0x118 */
    int autox[8];                       /* 0x138: movement per tick, 16.16 */
    int autoy[8];                       /* 0x158 */
} LevelLayers;

extern LevelLayers lvl_layers_4a1513;   /* 0x4a1513 */
extern int layer_46ee20[8];             /* 0x46ee20 */
extern int layer_46ee40[8];             /* 0x46ee40 */
extern char layer_452708[8];            /* 0x452708 */
extern int layer_452718[8];             /* 0x452718 */
extern char layer_452740[8];            /* 0x452740 */
extern int layer_46eec0[8];             /* 0x46eec0 */
extern unsigned int layer_tw_46ef00[8]; /* 0x46ef00: per-layer width in tiles */
extern char layer_452700[8];            /* 0x452700 */
extern char layer_470f68[8];            /* 0x470f68 */

/* 0x414f80: copy the 8 layers' settings from the level header into the renderer's tables and clear its state */
void fn_414f80(void)
{
    int i = 0;

    memset(layer_grid_46ef40, 0xff, sizeof(layer_grid_46ef40));
    memcpy(layer_46ee20, lvl_layers_4a1513.field_118, 32);
    memcpy(layer_46ee40, lvl_layers_4a1513.field_f8, 32);
    memcpy(layer_452708, lvl_layers_4a1513.field_b0, 8);
    memcpy(layer_452718, lvl_layers_4a1513.field_90, 32);
    memcpy(layer_452740, lvl_layers_4a1513.field_20, 8);
    memcpy(layer_vis_46eda8, lvl_layers_4a1513.visible, 8);
    memcpy(layer_h_470f40, lvl_layers_4a1513.height, 32);
    memset(layer_map_46ee60, 0, 32);
    memset(layer_46eec0, 0, 32);
    memset(layer_scrolly_46eea0, 0, 32);
    memset(layer_scrollx_46eee0, 0, 32);
    while (i < 8) {
        unsigned int w = lvl_layers_4a1513.width[i];
        layer_tilex_4526c8[i] = lvl_layers_4a1513.flags[i].tile_x;
        layer_flag_4526c0[i] = lvl_layers_4a1513.flags[i].flag_1;
        layer_452700[i] = lvl_layers_4a1513.flags[i].flag_2;
        layer_tex_flag_46ef28[i] = lvl_layers_4a1513.flags[i].textured;
        layer_470f68[i] = lvl_layers_4a1513.flags[i].flag_4;
        layer_tw_46ef00[i] = w;
        layer_w_4526d0[i] = (w + 3) >> 2;
        i++;
    }
}

extern unsigned int tile_count_4a8be0;  /* 0x4a8be0 */
extern unsigned char tile_type_4a2aad[1024]; /* 0x4a2aad */

/* 0x4150c0: build one 32-bit strip of all tiles of type 4 and up and hand it to 0x41c040
 *
 * differs: 30 rows: the game keeps the tile_gfx pointer in edi and spills d */
void fn_4150c0(void)
{
    unsigned int i;
    int n = 0;
    int k;
    int stride;
    unsigned int *buf;
    unsigned int *dst;

    for (i = 0; i < tile_count_4a8be0; i++)
        if (tile_type_4a2aad[i & 0x3ff] >= 4)
            n++;
    if (n == 0) {
        fn_41c040(0, 0);
        return;
    }
    buf = (unsigned int *)fn_42a9e0(0, n << 12);
    stride = n * 32;
    k = 0;
    dst = buf;
    for (i = 0; i < tile_count_4a8be0; i++) {
        if (tile_type_4a2aad[i & 0x3ff] >= 4) {
            unsigned int *d = buf + k * 32;
            unsigned int y;
            for (y = 0; y < 0x400; y += 32) {
                unsigned int x;
                unsigned int *e = d;
                for (x = 0; x < 32; x++, e++)
                    *e = *(unsigned int *)&pal_4d7900[tile_gfx_4a93e4[i][x + y]];
                d += stride;
            }
            k++;
            dst += 32;
        }
    }
    for (i = 0; i < (unsigned int)k * 1024; i++) {
        unsigned int c = buf[i];
        buf[i] = ((unsigned char *)&c)[2] + (c & 0xff00) + ((c & 0xff) << 16);
    }
    fn_41c040((int)buf, k * 32);
}

typedef struct MouseEvent {             /* 6 bytes */
    unsigned char type;                 /* 0: 1 = moved, 2/4/6 = button down, 3/5/7 = up */
    unsigned char buttons;              /* 1 */
    unsigned short x;                   /* 2 */
    unsigned short y;                   /* 4 */
} MouseEvent;

extern int win_w_4533a0;                /* 0x4533a0 */
extern int win_h_4533a4;                /* 0x4533a4 */
extern int mouse_x_44b9f0;              /* 0x44b9f0 */
extern int mouse_y_44b9f4;              /* 0x44b9f4 */
extern int mouse_buttons_452e80;        /* 0x452e80 */
extern int mouse_prev_453c10;           /* 0x453c10 */
extern int mouse_head_452e84;           /* 0x452e84 */
extern int mouse_tail_452e88;           /* 0x452e88 */
extern MouseEvent mouse_queue_452e8c[64]; /* 0x452e8c */

/* 0x424770: mouse message: scale the position to the screen, note moves and buttons, queue an event */
void fn_424770(unsigned int wParam, unsigned int lParam)
{
    unsigned char type = 0;
    int x = lParam & 0xffff;
    int y = lParam >> 16;
    int b = ((wParam >> 2) & 4) | (wParam & 3);

    if (!flag_453bd4) {
        int diff;
        int i;
        if (x != 0xffff && video_system == 4) {
            x = x * screen_width / (win_w_4533a0 + 1);
            y = y * screen_height / (win_h_4533a4 + 1);
        }
        mouse_buttons_452e80 = b;
        if (x != mouse_x_44b9f0 || y != mouse_y_44b9f4) {
            type = 1;
            mouse_x_44b9f0 = x;
            mouse_y_44b9f4 = y;
        }
        diff = b ^ mouse_prev_453c10;
        mouse_prev_453c10 = b;
        for (i = 0; i < 3; i++) {
            if (diff & (1 << i)) {
                type = i * 2 - ((b >> i) & 1) + 3;
                break;
            }
        }
        if (type) {
            MouseEvent *e;
            if (mouse_head_452e84 > mouse_tail_452e88 && mouse_queue_452e8c[(mouse_head_452e84 - 1) & 0x3f].type == 1)
                mouse_head_452e84--;
            e = &mouse_queue_452e8c[mouse_head_452e84 & 0x3f];
            e->type = type;
            e->buttons = b;
            e->x = x;
            e->y = y;
            mouse_head_452e84++;
        }
    }
}

typedef struct PalCand {                /* 0x10 bytes */
    int r, g, b;                        /* 0x0 */
    unsigned char index;                /* 0xc */
    char pad_d[3];
} PalCand;

extern unsigned char lut_b_452300[256]; /* 0x452300 */
extern unsigned char lut_r_452400[256]; /* 0x452400 */
extern unsigned char lut_g_452500[256]; /* 0x452500 */
extern unsigned char lum_first_4522c0[64]; /* 0x4522c0 */
extern unsigned char lum_count_452600[64]; /* 0x452600 */
extern PalCand pal_cand_4810a0[];       /* 0x4810a0 */
extern int square_44b3f4[];             /* 0x44b3f4: squares, index -255..255 */
extern unsigned char rgb555_lut_4790a0[]; /* 0x4790a0 */

/* 0x4110b0: find the palette colour nearest to (r, g, b) among those of like luminance, store it in the RGB555 table and return it
 *
 * differs: 26 rows: b is in ebp and g on the stack in the game */
int fn_4110b0(int r, int g, int b)
{
    int best = 0x70000000;
    int lum = (lut_b_452300[b] + lut_g_452500[g] + lut_r_452400[r]) >> 2;
    PalCand *p = &pal_cand_4810a0[lum_first_4522c0[lum]];
    int n = lum_count_452600[lum];
    int c = g;

    do {
        int d = square_44b3f4[b - p->b] + square_44b3f4[g - p->g] + square_44b3f4[r - p->r];
        if (d < best) {
            best = d;
            c = p->index;
            if (d < 0x6c)
                break;
        }
        p++;
    } while (--n);
    rgb555_lut_4790a0[((((r & 0xf8) << 5) | (g & 0xf8)) << 2) | ((b >> 3) & 0x1f)] = c;
    return c;
}

/* 0x41fcd0: milliseconds since the game's timer base, by the performance counter or timeGetTime */
unsigned int fn_41fcd0(void)
{
    if (timer_qpc_ok) {
        LARGE_INTEGER cnt;
        QueryPerformanceCounter(&cnt);
        __asm {
            mov edx, cnt.HighPart
            mov eax, cnt.LowPart
            div timer_freq_452e74
            mov cnt.LowPart, eax
        }
        return cnt.LowPart - timer_base_4539d0;
    }
    return timeGetTime() - timer_base_4539d0;
}

extern int galaxy_438642(void);         /* 0x438642 */

/* 0x425490: start the loaded music and set both volumes; 0 when sound is off or no music is loaded */
char music_start(void)
{
    char ret = 1;
    int err;

    if (!sound_on)
        return 0;
    err = galaxy_438642();
    if (err == 3)
        ret = 0;
    else if (err)
        error_dialog("Could not start music - %s", galaxy_err_str_4255b0(err));
    galaxy_438d52((unsigned char)(byte_44b8a8 * byte_44b89c), 0x2f);
    galaxy_438da1((unsigned char)(byte_44b8a4 * byte_44b898), 0x2f);
    return ret;
}

extern unsigned int flip_times_454468[256]; /* 0x454468 */
extern int flip_pos_454358;             /* 0x454358 */

/* 0x4271d0: frames per second: how many of the last 256 flips fell in the last 1000 ms
 * (the counting loop is assembly in the original too: an unrolled sbb chain) */
int fps_get(void)
{
    unsigned int t = fn_41fcd0() - 1000;
    unsigned int *p = flip_times_454468;

    __asm {
        mov ebx, t
        mov eax, 256
        xor edx, edx
        mov esi, p
        lea edi, [esi + 1024]
    again:
        cmp [esi], ebx
        sbb eax, edx
        cmp [esi + 4], ebx
        sbb eax, edx
        cmp [esi + 8], ebx
        sbb eax, edx
        cmp [esi + 12], ebx
        sbb eax, edx
        cmp [esi + 16], ebx
        sbb eax, edx
        cmp [esi + 20], ebx
        sbb eax, edx
        cmp [esi + 24], ebx
        sbb eax, edx
        cmp [esi + 28], ebx
        sbb eax, edx
        add esi, 32
        cmp esi, edi
        jb again
        mov t, eax
    }
    return t;
}

extern unsigned char pal_lum_4c57e0[256]; /* 0x4c57e0 */
extern unsigned char pal_lum6_4b1300[256]; /* 0x4b1300 */

/* 0x40e8f0: luminance of each palette colour, 8 and 6 bits, then set the palette */
void fn_40e8f0(void)
{
    int i;
    unsigned char l;
    unsigned char *p = pal_4d7900[0];

    for (i = 0; i < 256; i++, p += 4) {
        pal_lum_4c57e0[i] = (p[0] * 19591 + p[1] * 38446 + p[2] * 7499) >> 16;
        pal_lum6_4b1300[i] = pal_lum_4c57e0[i] >> 2;
    }
    fn_427000(pal_4d7900, 1);
}

/* 0x426560: qsort order of video modes: by driver, then colour depth, then area, largest first */
int __cdecl fn_426560(const void *va, const void *vb)
{
    const VideoMode *a = va;
    const VideoMode *b = vb;

    if (a->driver != b->driver)
        return b->driver < a->driver ? -1 : 1;
    if (a->bpp != b->bpp)
        return b->bpp < a->bpp ? -1 : 1;
    if (a->width * a->height != b->width * b->height)
        return b->width * b->height < a->width * a->height ? -1 : 1;
    return 0;
}

/* 0x42a4a0: free a heap block and merge it with free neighbours */
void mem_free_tagged(int tag, void *p, int flag)
{
    if (p) {
        MemBlock *b;
        WaitForSingleObject(heap_mutex_4561b0, INFINITE);
        b = (MemBlock *)p - 1;
        b->tag = 0;
        b->size = (char *)b->next - (char *)b - sizeof(MemBlock);
        if (b->prev && b->prev->tag == 0) {
            b->prev->next = b->next;
            b->next->prev = b->prev;
            b->prev->size = (char *)b->next - (char *)b->prev - sizeof(MemBlock);
            b = b->prev;
        }
        if (b->next && b->next->tag == 0) {
            b->next = b->next->next;
            b->next->prev = b;
            b->size = (char *)b->next - (char *)b - sizeof(MemBlock);
        }
        ReleaseMutex(heap_mutex_4561b0);
    }
}

extern HANDLE log_mutex_453bc0;         /* 0x453bc0 */
extern char log_flush_453bb4;           /* 0x453bb4 */
extern void galaxy_42d170(char *);      /* 0x42d170 */

/* 0x42a3c0: allocate size bytes, zeroed, from the smallest free block that fits; split off the rest */
void *mem_alloc(int tag, unsigned int size)
{
    MemBlock *b = mem_blocks;
    MemBlock *best = 0;
    unsigned int best_size = 0xffffffff;
    unsigned int n = (size + 7) & ~7;

    WaitForSingleObject(heap_mutex_4561b0, INFINITE);
    while (b) {
        if (b->tag == 0 && b->size >= n && b->size < best_size) {
            best_size = b->size;
            best = b;
        }
        b = b->next;
    }
    if (best) {
        void *p = best + 1;
        best->tag = tag;
        best->size = size;
        memset(p, 0, size);
        if ((char *)best->next - (char *)best - n - sizeof(MemBlock) >= 0x18) {
            MemBlock *r = (MemBlock *)((char *)best + n + sizeof(MemBlock));
            r->next = best->next;
            r->prev = best;
            best->next->prev = r;
            r->tag = 0;
            r->size = (char *)best->next - (char *)r - sizeof(MemBlock);
            best->next = r;
        }
        ReleaseMutex(heap_mutex_4561b0);
        return p;
    }
    ReleaseMutex(heap_mutex_4561b0);
    error_dialog("memAlloc() Amnesia Error: Out of memory");
    return 0;
}

/* 0x42a530: resize a heap block in place, up to the next used block; returns the new size */
int fn_42a530(void *p, int size, int need)
{
    MemBlock *b = (MemBlock *)p - 1;
    unsigned int old = b->size;

    if (old != size) {
        MemBlock *n;
        MemBlock *r;
        unsigned int left;
        WaitForSingleObject(heap_mutex_4561b0, INFINITE);
        for (n = b->next; n->tag == 0; n = n->next)
            ;
        if ((unsigned int)size < old) {
            b->size = size;
            r = (MemBlock *)((char *)b + ((size + 7) & ~7) + sizeof(MemBlock));
            left = (char *)n - (char *)r;
            if (left >= 0x18) {
                r->tag = 0;
                r->next = n;
                r->prev = b;
                n->prev = r;
                if (b)
                    b->next = r;
                r->size = left - sizeof(MemBlock);
            }
            ReleaseMutex(heap_mutex_4561b0);
            return size;
        }
        left = (char *)n - (char *)p;
        if (left < (unsigned int)need)
            return old;
        if (left < (unsigned int)size)
            size = left;
        b->size = size;
        memset((char *)b + old, 0, size - old);
        r = (MemBlock *)((char *)b + ((size + 7) & ~7) + sizeof(MemBlock));
        left = (char *)n - (char *)r;
        if (left >= 0x18) {
            r->tag = 0;
            r->next = n;
            r->prev = b;
            n->prev = r;
            if (b)
                b->next = r;
            r->size = left - sizeof(MemBlock);
        }
        ReleaseMutex(heap_mutex_4561b0);
    }
    return size;
}

/* 0x42a8a0: take size bytes (rounded up to 8) from pool idx, adding a 128 KB block when none has room */
void *fn_42a8a0(int idx, int size)
{
    unsigned char tag = idx | 0x80;
    Pool454970 *p;
    int n, cnt, i;
    void *ret;

    size = (size + 7) & ~7;
    n = size;
    p = &pool_454970[idx];
    cnt = p->count;
    for (i = 0; i < cnt; i++)
        if (p->free_size[i] >= n)
            break;
    if (i < cnt) {
        int off = p->total_size[i] - p->free_size[i];
        dword_454958 = i;
        dword_454960 = off;
        ret = (char *)p->ptr[i] + off;
        p->free_size[i] -= n;
    } else {
        int sz = (n + 0x1ffff) & ~0x1ffff;
        ret = mem_alloc(tag, sz);
        p->ptr[cnt] = ret;
        p->total_size[cnt] = sz;
        p->free_size[cnt] = sz - n;
        p->count++;
        dword_454958 = cnt;
        dword_454960 = 0;
    }
    return ret;
}

/* 0x410200: read comp_len bytes from f and uncompress them to dst; 0, -9 read error, -6 bad data, -8 other */
int fn_410200(File *f, void *dst, int dst_len, int comp_len)
{
    void *buf;
    int err;

    fn_420420();
    buf = mem_alloc1(comp_len);
    file_set_flag5(f);
    file_read(f, buf, comp_len);
    if (file_take_flag6(f)) {
        mem_free1(buf);
        return -9;
    }
    err = uncompress(dst, (unsigned long *)&dst_len, buf, comp_len);
    mem_free1(buf);
    fn_420420();
    if (err != -3)
        return err ? -8 : 0;
    return -6;
}

/* 0x427a80: unlock a surface (0: the screen) */
unsigned char fn_427a80(void *surf)
{
    SurfaceWrap *s = surf;

    if (!s) {
        if (!dword_4db264)
            return 0;
        fn_427a80(surfaces_454910[0]);
        dword_4db264 = 0;
        dword_4db260 = 0;
        return 1;
    }
    if (!s->pixels)
        return 0;
    if (s->kind == 5)
        ddraw_check_in(((int (__stdcall **)(void *, void *))(*(void ***)s->ddsurf))[32](s->ddsurf, s->pixels));
    s->pixels = 0;
    s->pitch = 0;
    return 1;
}

/* 0x427810: note the time of this flip and flip the primary surface */
int fn_427810(void)
{
    int hr;
    unsigned int ok;
    flip_times_454468[flip_pos_454358] = fn_41fcd0();
    if (++flip_pos_454358 == 256)
        flip_pos_454358 = 0;
    hr = ((int (__stdcall **)(void *, void *, int))(*(void ***)surface_454900->ddsurf))[11](surface_454900->ddsurf, 0, 1);
    if (hr == 0) { *(unsigned char *)&ok = 1; return ok & 0xff; }
    if (!ddraw_err_silent) {
        unsigned int i;
        for (i = 0; i < 96; i++)
            if (ddraw_errors[i].code == hr)
                break;
        if (i == 96) {
            sprintf(ddraw_err_buf, "Unknown DirectDraw error code %08X", hr);
            ddraw_err_str = ddraw_err_buf;
            *(unsigned char *)&ok = 0; return ok & 0xff;
        }
        ddraw_err_str = ddraw_errors[i].msg;
        
    }
    *(unsigned char *)&ok = 0; return ok & 0xff;
}

/* 0x427e30: set a surface's source colour key */
unsigned char fn_427e30(void *surf, int key)
{
    SurfaceWrap *s = surf;
    unsigned char ok = 0;
    int hr;

    if (s->ddsurf != (void *)0xdeadbeaf) {
        int ck[2];
        ck[0] = key;
        ck[1] = key;
        ok = ddraw_check_in(((int (__stdcall **)(void *, int, int *))(*(void ***)s->ddsurf))[29](s->ddsurf, 8, ck));
    }
    return ok;
}

/* 0x402940: destroy every obj_401f50 and obj_404250 in the 32 x 36 pixel box 64 pixels under object n */
void fn_402940(int n)
{
    Object *b = &objects[n];
    Object *o = &objects[1];
    int i;

    for (i = 1; i < object_count; i++, o++) {
        if (o->behavior == obj_401f50 || o->behavior == obj_404250) {
            if (o->y > b->y + 0x400000 && o->y < b->y + 0x640000 && o->x > b->x - 0x100000 && o->x < b->x + 0x100000) {
                sound_play(o->x, o->y, 0x26, 0x64, 0);
                fn_416850(i, 2);
                object_free(i);
            }
        }
    }
}

/* 0x4095a0: before an object's behaviour: bullets (class 1) hit things, others touch the player and ride belts (event 0xa)
 *
 * differs: 6 rows: the game adds objects to n * 128 before it reads kind */
void object_pre_update(int n)
{
    Object *o = &objects[n];

    if ((o->kind & 0xf) == 1) {
        if (objects[n].state != 0 && objects[n].state != 0xa)
            fn_407870(n);
    } else {
        fn_40be70(n);
        if (event_get(o->x / 0x200000, o->y / 0x200000 + 1) == 0xa)
            o->x += event_param(o->x / 0x200000, o->y / 0x200000, 0, -8) << 16;
    }
}

/* 0x4083b0: drop object n onto the ground under it, from 15 pixels above its place */
void fn_4083b0(int n)
{
    Object *o = &objects[n];
    int frame, x, h;
    Frame *f;

    frame = anims[o->anim].frames[0];
    o->frame = frame;
    o->y -= 0xf0000;
    x = frames_481f80[o->frame].pad_08 + (frames_481f80[o->frame].width / 2);
    x <<= 16;
    x += o->x;
    h = frames_481f80[o->frame].field_0a - frames_481f80[o->frame].field_06;
    h <<= 16;
    while (o->y < level_4d82e0.fx_h && !fn_407990(x, o->y + h))
        o->y += 0x10000;
}

extern File *log_file_453bb0;           /* 0x453bb0 */

/* 0x420d00: write a line to the log */
void log_printf(const char *fmt, ...)
{
    char text[0x800];
    char line[0x800];
    va_list va;

    WaitForSingleObject(log_mutex_453bc0, INFINITE);
    va_start(va, fmt);
    vsprintf(text, fmt, va);
    sprintf(line, "%s\r\n", text);
    galaxy_42d170(text);
    if (log_file_453bb0) {
        file_write(log_file_453bb0, line, strlen(line));
        if (log_flush_453bb4)
            file_flush(log_file_453bb0);
    }
    ReleaseMutex(log_mutex_453bc0);
}

/* 0x4166b0: spawn a type-7 particle falling slowly */
void fn_4166b0(int x, int y)
{
    int idx = slots_advance();
    Slot *s;

    if (idx >= 512)
        return;
    s = &slots[idx];
    s->x = x;
    s->y = y;
    s->vx = (rnd() & 0x3fff) - 0x1fff;
    s->vy = (rnd() & 0x3fff) + 0x8000;
    s->field_16 = 1;
    s->used = 7;
    s->field_15 = 0;
    s->field_17 = 0;
    s->field_18 = 0;
    s->field_19 = 1;
}

/* 0x416780: spawn a bubble (type 8) rising in water object id */
void water_bubble(int x, int y, int id)
{
    int idx = slots_advance();
    Slot *s;

    if (idx >= 512)
        return;
    s = &slots[idx];
    s->x = x;
    s->y = y;
    s->vx = (rnd() & 0x3fff) - 0x1fff;
    s->vy = (-0x2000 - (rnd() & 0x7fff)) * 2;
    s->field_16 = 1;
    s->used = 8;
    s->field_15 = 0;
    s->field_17 = id;
    s->field_18 = 0;
    s->field_19 = 0x23;
}

/* 0x4165d0: spawn a type-7 particle falling fast, unless (x, y) is solid */
void particle_spawn(int x, int y)
{
    int idx;
    Slot *s;

    if (fn_407990(x, y))
        return;
    idx = slots_advance();
    if (idx >= 512)
        return;
    s = &slots[idx];
    s->x = x;
    s->y = y;
    s->vx = 0x7ff - (rnd() & 0xfff);
    s->vy = (rnd() & 0x7fff) * 8 + 0x50000;
    s->field_16 = 1;
    s->used = 7;
    s->field_15 = 0;
    s->field_17 = 0;
    s->field_18 = 0;
    s->field_19 = 0;
}

/* 0x418f90: keep a looping sound going on its channel, or start it on a free one; returns the channel, -1 without sound */
int sound_loop(int x, int y, int sample, int volume, int freq, int channel)
{
    SoundChanFull *c;
    int i;

    if (!byte_44c618)
        return -1;
    if ((sound_channels_base[channel].active == 8 || sound_channels_base[channel].active == 7) && sound_channels_base[channel].field_0c == sample && channel >= 0) {
        sound_channels_base[channel].active = 7;
        i = channel;
    } else {
        for (i = 0; i < 32; i++)
            if (sound_channels_base[i].active == 0)
                break;
        if (i >= 32)
            return -1;
        sound_channels_base[i].active = 6;
    }
    sound_channels_base[i].field_00 = x;
    sound_channels_base[i].field_04 = y;
    sound_channels_base[i].field_0c = sample;
    c = &sound_channels_base[i];
    if (volume == 0)
        c->volume = 63;
    else
        c->volume = volume;
    if (y > level_4d82e0.snd_far_y)
        c->field_10 = 5000;
    else
        c->field_10 = freq;
    return i;
}

/* 0x418ea0: play a sound once on a free channel; x = 0 is not placed in the level */
void sound_play(int x, int y, int sample, int volume, int freq)
{
    int i;

    if (!byte_44c618)
        return;
    for (i = 0; i < 32; i++)
        if (sound_channels_base[i].active == 0)
            break;
    if (i >= 32 && level_4d82e0.snd_steal)
        for (i = 0; i < 32; i++)
            if (sound_channels_base[i].active >= 9)
                break;
    if (i >= 32)
        return;
    sound_channels_base[i].field_00 = x;
    sound_channels_base[i].field_04 = y;
    sound_channels_base[i].field_0c = sample;
    if (volume == 0)
        sound_channels_base[i].volume = 63;
    else
        sound_channels_base[i].volume = volume;
    if (x && y > level_4d82e0.snd_far_y) {
        sound_channels_base[i].active = 4;
        sound_channels_base[i].field_10 = 5000;
    } else {
        sound_channels_base[i].field_10 = freq;
        if (level_4d82e0.snd_steal && x)
            sound_channels_base[i].active = 4;
        else
            sound_channels_base[i].active = 1;
    }
}

extern HPALETTE gdi_pal_454948;         /* 0x454948 */
extern HDC gdi_dc_45494c;               /* 0x45494c */

/* 0x429b50: GDI present: stretch the back bitmap over the window and frame it */
unsigned char __fastcall fn_429b50(BltArgs *blt)
{
    RECT rc;
    HDC dc = GetDC(main_window);
    HPALETTE old;

    SaveDC(dc);
    old = SelectPalette(dc, gdi_pal_454948, 0);
    SelectObject(dc, GetStockObject(NULL_BRUSH));
    SelectObject(dc, GetStockObject(BLACK_PEN));
    RealizePalette(dc);
    GetClientRect(main_window, &rc);
    rc.right--;
    rc.bottom--;
    StretchBlt(dc, 0, 0, rc.right, rc.bottom, gdi_dc_45494c, 0, 0, screen_width, screen_height, SRCCOPY);
    Rectangle(dc, rc.left - 1, rc.top - 1, rc.right + 1, rc.bottom + 1);
    RestoreDC(dc, -1);
    SelectPalette(dc, old, 0);
    ReleaseDC(main_window, dc);
    return 1;
}

typedef struct DrawEnt {                /* 0x10 bytes, 256 of them at 0x4b0120 */
    int x;                              /* 0x0: screen pixels */
    int y;                              /* 0x4 */
    unsigned short frame;               /* 0x8 */
    unsigned char field_0a;             /* 0xa */
    unsigned char field_0b;             /* 0xb */
    unsigned char field_0c : 5;         /* 0xc */
    unsigned char pad_0c : 3;
    unsigned char pad_0d;
    unsigned char layer : 3;            /* 0xe */
    unsigned char pad_0e : 5;
    unsigned char field_0f;             /* 0xf */
} DrawEnt;

extern DrawEnt draw_ents_4b0120[256];   /* 0x4b0120 */

/* 0x40e210: queue a sprite for drawing on layer a */
void fn_40e210(int x, int y, int a, int b, int n, int c)
{
    if (!level_4d82e0.skip_frame) {
        table_452218[a] = 1;
        if (table_452218_count < 256) {
            DrawEnt *e = &draw_ents_4b0120[table_452218_count++];
            e->x = x / 65536 - players[0].view_x / 65536;
            e->y = y / 65536 - players[0].view_y / 65536;
            e->layer = a;
            e->field_0c = b;
            e->field_0b = 0;
            e->field_0f = 0;
            e->field_0a = c;
            e->frame = n;
        }
    }
}

/* 0x40e080: queue a sprite frame at (x, y) for a layer when it is on the screen; dir < 0 mirrors it */
void sprite_draw(int x, int y, int layer, int dir, int a, int b, int frame)
{
    Frame *f;
    int sx, sy;
    long w, h;

    if (level_4d82e0.skip_frame || frame <= 0)
        return;
    f = &frames_481f80[frame];
    if (!f->data)
        return;
    h = f->height;
    w = f->width;
    table_452218[layer] = 1;
    sx = x / 65536 - players[0].view_x / 65536;
    sy = f->field_0a - players[0].view_y / 65536 + y / 65536;
    if (dir < 0) {
        sx -= f->pad_08;
        if (sx - w >= screen_width || sy >= screen_height || sx <= 0 || h + sy < 0)
            return;
    } else {
        sx += f->pad_08;
        if (sx >= screen_width || sy >= screen_height || w + sx < 0 || h + sy < 0)
            return;
    }
    if (table_452218_count < 256) {
        DrawEnt *e;
        if (a == 0 && (((unsigned char *)f->data)[1] & 0x80))
            a = 1;
        e = &draw_ents_4b0120[table_452218_count++];
        e->x = sx;
        e->y = sy;
        e->layer = layer;
        e->field_0b = dir;
        e->field_0c = a;
        e->field_0f = 0;
        e->field_0a = b;
        e->frame = frame;
    }
}

typedef struct JoyDev {                 /* 0x20 bytes, at 0x4daba0 */
    char pad_00[0x14];
    int x;                              /* 0x14: -1, 0, 1 */
    int y;                              /* 0x18 */
    int buttons;                        /* 0x1c */
} JoyDev;

#define joy_devs_4daba0 ((JoyDev *)&dword_4daba0)

/* 0x40f100: is one of the two joystick bindings of an action held */
int fn_40f100(int player, int action)
{
    int key;

    if (joystick_found) {
        JoyDev *j = &joy_devs_4daba0[joystick_found];
        int s = joystick_found + 1;
        int buttons = joy_devs_4daba0[joystick_found].buttons;
        key = key_binds_4c5440[s * 16 + action];
        if (key >= 0x400) {
            if (key >= 0x800) {
                key -= 0x800;
                if ((buttons & key) == key)
                    return 1;
            } else {
                if (key == 0x401 && j->x == -1)
                    return 1;
                if (key == 0x402 && j->x == 1)
                    return 1;
                if (key == 0x403 && j->y == -1)
                    return 1;
                if (key == 0x404 && j->y == 1)
                    return 1;
            }
        }
        key = key_binds_4c5440[s * 16 + action + 1];
        if (key >= 0x400) {
            if (key >= 0x800) {
                key -= 0x800;
                if ((buttons & key) == key)
                    return 1;
            } else {
                if (key == 0x401 && j->x == -1)
                    return 1;
                if (key == 0x402 && j->x == 1)
                    return 1;
                if (key == 0x403 && j->y == -1)
                    return 1;
                if (key == 0x404 && j->y == 1)
                    return 1;
            }
        }
    }
    return 0;
}

extern unsigned int heap_want_449ad0;   /* 0x449ad0 */
extern unsigned int heap_left_4561c0;   /* 0x4561c0 */
extern MemBlock *heap_first_4561b8;     /* 0x4561b8 */
extern MemBlock *heap_last_454968;      /* 0x454968 */

/* 0x42a230: allocate the game's memory pool: one free block and an end block that is always used
 *
 * differs: 9 rows: scheduling where the end block's address is made from the size */
void mem_init(void)
{
    mem_heap = mem_alloc_zero(heap_want_449ad0);
    if (!mem_heap)
        error_dialog("Cannot allocate %u.%u MB memory pool", heap_want_449ad0 >> 20, heap_want_449ad0 / 104858 % 10);
    heap_left_4561c0 = heap_want_449ad0;
    heap_mutex_4561b0 = CreateMutexA(0, TRUE, 0);
    heap_left_4561c0 -= 16;
    mem_heap_size = heap_left_4561c0;
    mem_blocks = heap_first_4561b8 = (MemBlock *)(((unsigned int)mem_heap + 15) & ~15);
    heap_last_454968 = (MemBlock *)((char *)mem_blocks + mem_heap_size - 16);
    heap_end_45495c = (char *)mem_blocks + mem_heap_size;
    mem_blocks->next = heap_last_454968;
    mem_blocks->prev = 0;
    mem_blocks->size = (char *)heap_last_454968 - (char *)mem_blocks - sizeof(MemBlock);
    mem_blocks->tag = 0;
    heap_last_454968->next = 0;
    heap_last_454968->prev = mem_blocks;
    heap_last_454968->size = 0;
    heap_last_454968->tag = 0x7f;
    memset(pool_454970, 0, 0x1840);
    ReleaseMutex(heap_mutex_4561b0);
}

extern int galaxy_434c70(File *, int);  /* 0x434c70 */

/* 0x4250f0: load a music file (.am unless the name has an extension) */
char music_open(const char *name)
{
    char path[260];
    char *ext;
    File *f;
    int err;

    if (!byte_44c618)
        return 0;
    galaxy_435100();
    strcpy(path, name);
    ext = strrchr(path, '.');
    if (ext <= strrchr(path, '\\'))
        strcat(path, ".am");
    f = fn_42ab10(path);
    if (!f)
        return 0;
    galaxy_435240(music_fread, music_fseek, music_ftell, music_fwrite);
    err = galaxy_434c70(f, 4);
    if (err)
        error_dialog("Could not load music - %s", galaxy_err_str_4255b0(err));
    file_close(f);
    return 1;
}

#pragma pack(push, 1)
typedef struct AnimDef {                /* 0x89 bytes: an animated tile as it is in the file, at 0x4a32ad */
    unsigned short wait;                /* 0x00: extra frames on the last tile */
    unsigned short wait_random;         /* 0x02: plus or minus so much */
    unsigned short turn_wait;           /* 0x04: extra frames before going back */
    unsigned char ping_pong;            /* 0x06 */
    unsigned char fps;                  /* 0x07 */
    unsigned char count;                /* 0x08 */
    unsigned short frames[64];          /* 0x09: replaced by a pointer to the unrolled list */
} AnimDef;

typedef struct LevelInfo {              /* 0x49f440: the first unpacked block of a level */
    char pad_00[9];
    unsigned char field_09;             /* 0x09 */
    unsigned char field_0a;             /* 0x0a */
    unsigned short anim_count;          /* 0x0b */
    unsigned char split_vert;           /* 0x0d */
    char pad_0e[0x33 - 0x0e];
    char tileset[0x226b - 0x33];        /* 0x33 */
    unsigned short anim_first;          /* 0x226b: tile number of the first animated tile */
    char pad_226d[0x366d - 0x226d];
    unsigned char tile_type[1024];      /* 0x366d */
    char pad_3a6d[0x3e6d - 0x3a6d];
    AnimDef anim[128];                  /* 0x3e6d */
} LevelInfo;
#pragma pack(pop)

extern LevelInfo level_info_49f440;     /* 0x49f440 */
extern unsigned short anim_tile_now_470f80[]; /* 0x470f80 */
extern void *tile_alt_4ab3e4[];         /* 0x4ab3e4 */
extern unsigned char tile_flag_4a8be4[]; /* 0x4a8be4 */

typedef struct TsetInfo {               /* 0x6c04 bytes: a tileset's first part, as in the file */
    unsigned char pal[0x400];           /* 0x0000 */
    unsigned int count;                 /* 0x0400: 0x4a8be0 */
    unsigned char flag[0x400];          /* 0x0404: 0x4a8be4 */
    unsigned char pad_0804[0x400];
    int gfx[0x800];                     /* 0x0c04: 0x4a93e4, the second half mirrored */
    int alt[0x800];                     /* 0x2c04: 0x4ab3e4 */
    int mask[0x800];                    /* 0x4c04: 0x4ad3e4 */
} TsetInfo;

extern TsetInfo tset_info_4a87e0;       /* 0x4a87e0 */

/* 0x414e50: point each animated tile at the frame of this moment */
void fn_414e50(void)
{
    unsigned int now = fn_41fcd0();
    unsigned int i;
    int t = level_info_49f440.anim_first;

    for (i = 0; i < level_info_49f440.anim_count; t++, i++) {
        unsigned int k = level_info_49f440.anim[i].fps * now / 1000 % level_info_49f440.anim[i].count;
        unsigned int s = (*(unsigned short **)level_info_49f440.anim[i].frames)[k];

        anim_tile_now_470f80[i] = s;
        level_info_49f440.tile_type[t] = level_info_49f440.tile_type[s];
        tset_info_4a87e0.gfx[t] = tset_info_4a87e0.gfx[s];
        tset_info_4a87e0.gfx[t | 0x400] = tset_info_4a87e0.gfx[s | 0x400];
        tset_info_4a87e0.alt[t] = tset_info_4a87e0.alt[s];
        tset_info_4a87e0.alt[t | 0x400] = tset_info_4a87e0.alt[s | 0x400];
        tset_info_4a87e0.mask[t] = tset_info_4a87e0.mask[s];
        tset_info_4a87e0.mask[t | 0x400] = tset_info_4a87e0.mask[s | 0x400];
        tset_info_4a87e0.flag[t] = tset_info_4a87e0.flag[s];
    }
}

extern unsigned int cache_tick_4527e0;  /* 0x4527e0 */
/* 0x415710: give cache entry n a free slot, taking back those of the oldest entries when none is left */
void __fastcall fn_415710(int n)
{
    TileCache1c *e = &tile_cache_4527e8.tbl[n];

    if (tile_cache_4527e8.free_count == 0) {
        unsigned int old = cache_tick_4527e0 - 4000;
        unsigned char found = 0;
        do {
            int i;
            for (i = 0; i < tile_cache_4527e8.count; i++) {
                if (tile_cache_4527e8.tbl[i].slot_b != -1 && tile_cache_4527e8.tbl[i].timestamp <= old) {
                    found = 1;
                    tile_cache_4527e8.free_slots[tile_cache_4527e8.free_count].slot_b = tile_cache_4527e8.tbl[i].slot_b;
                    tile_cache_4527e8.free_slots[tile_cache_4527e8.free_count].slot_a = tile_cache_4527e8.tbl[i].slot_a;
                    tile_cache_4527e8.tbl[i].slot_a = 0;
                    tile_cache_4527e8.tbl[i].slot_b = -1;
                    tile_cache_4527e8.free_count++;
                }
            }
            old += 750;
        } while (!found);
    }
    tile_cache_4527e8.free_count--;
    e->slot_b = tile_cache_4527e8.free_slots[tile_cache_4527e8.free_count].slot_b;
    e->slot_a = tile_cache_4527e8.free_slots[tile_cache_4527e8.free_count].slot_a;
    e->timestamp = cache_tick_4527e0;
    e->flag_18 = 0;
    e->field_0c = -1;
    memset(e, -1, 8);
    fn_415840(n, 0xf);
}

/* 0x427940: lock a surface (0: the screen) and note its pixels and pitch */
unsigned char fn_427940(void *surf)
{
    SurfaceWrap *s = surf;
    DdSurfaceDesc sd;
    void *dd;
    int hr;

    if (!s) {
        if (dword_4db264)
            return 0;
        fn_427940(surfaces_454910[0]);
        dword_4db264 = (int)((SurfaceWrap *)surfaces_454910[0])->pixels;
        dword_4db260 = ((SurfaceWrap *)surfaces_454910[0])->pitch;
        return 1;
    }
    if (s->pixels)
        return 0;
    if (s->kind == 5) {
        dd = s->ddsurf;
        memset(&sd, 0, sizeof(sd));
        sd.dwSize = sizeof(sd);
        hr = ((int (__stdcall **)(void *, RECT *, DdSurfaceDesc *, int, HANDLE))(*(void ***)dd))[25](dd, 0, &sd, 0x801, 0);
        if (hr == E_INVALIDARG)
            hr = ((int (__stdcall **)(void *, RECT *, DdSurfaceDesc *, int, HANDLE))(*(void ***)dd))[25](dd, 0, &sd, 1, 0);
        if (hr != 0) {
    if (!ddraw_err_silent) {
        unsigned int i;
        for (i = 0; i < 96; i++)
            if (ddraw_errors[i].code == hr)
                break;
        if (i == 96) {
            sprintf(ddraw_err_buf, "Unknown DirectDraw error code %08X", hr);
            ddraw_err_str = ddraw_err_buf;
            
        } else {
        ddraw_err_str = ddraw_errors[i].msg;
        return 0;
    } }
    return 0;
        }
        s->pixels = sd.lpSurface;
        s->pitch = sd.lPitch;
        return 1;
    }
    s->pixels = s->ddsurf;
    s->pitch = s->sw_pitch;
    return 1;
}

extern char triple_ok_44a764;           /* 0x44a764 */
extern unsigned char byte_45488e;       /* 0x45488e */

extern int val_4b00f4;                  /* 0x4b00f4 */
extern int val_4b12e4;                  /* 0x4b12e4 */
extern int val_4d7da0;                  /* 0x4d7da0 */
extern char macro_name_4b1140[];        /* 0x4b1140 */
extern int no_mask_44ab68;              /* 0x44ab68 */

/* 0x42a620: free a heap block and take the best fit again, moving the bytes and zeroing what is new */
void *mem_realloc(void *p, unsigned int size)
{
    MemBlock *b = mem_blocks;
    MemBlock *best = 0;
    unsigned int best_size = 0xffffffff;
    MemBlock *old = (MemBlock *)p - 1;
    unsigned int n = (size + 7) & ~7;
    unsigned int old_size;
    unsigned char grow;

    if (!p)
        error_dialog("memReAlloc() can't resize NULL memory block");
    old_size = old->size;
    if (old_size == size)
        return p;
    grow = old_size < size;
    WaitForSingleObject(heap_mutex_4561b0, INFINITE);
    mem_free_tagged(1, p, 0);
    while (b) {
        if (b->tag == 0 && b->size >= n && b->size < best_size) {
            best_size = b->size;
            best = b;
        }
        b = b->next;
    }
    if (best) {
        best->tag = 1;
        best->size = size;
        if ((char *)best->next - (char *)best - n - sizeof(MemBlock) >= 0x18) {
            MemBlock *r = (MemBlock *)((char *)best + n + sizeof(MemBlock));
            r->next = best->next;
            r->prev = best;
            best->next->prev = r;
            r->tag = 0;
            r->size = (char *)best->next - (char *)r - sizeof(MemBlock);
            best->next = r;
        }
        if (old != best) {
            if (grow) {
                fnptr_44b860(best + 1, old + 1, old_size);
                memset((char *)(best + 1) + old_size, 0, size - old_size);
            } else {
                fnptr_44b860(best + 1, old + 1, size);
            }
        } else if (grow) {
            memset((char *)(best + 1) + old_size, 0, size - old_size);
        }
        ReleaseMutex(heap_mutex_4561b0);
        return best + 1;
    }
    ReleaseMutex(heap_mutex_4561b0);
    error_dialog("Amnesia Error: Out of memory");
    return 0;
}

/* 0x40b6b0: object n is a platform w pixels wide, h above its place: player 0 stands on it (standing_on) or steps off */
void object_platform(int n, int w, int h, int a)
{
    Object *o = &objects[n];
    int dx, dy;

    if (players[0].field_10c == 0) {
        dx = (players[0].x - o->x) / 65536;
        dy = (players[0].y - o->y) / 65536;
        if (players[0].standing_on == n) {
            if (dx > -(w / 2) && dx < w / 2 && dy > -4 - h && dy < 0) {
                players[0].field_170 = -h << 16;
                players[0].field_174 = 0;
                players[0].field_178 = 0;
            } else {
                players[0].standing_on = 0;
                players[0].field_164 = 0;
                players[0].field_174 = 0;
                players[0].field_178 = 0;
            }
        } else if (dx > -(w / 2) && dx < w / 2 && dy > -4 - h && dy < 4 - h && players[0].yspeed > o->vy - 0x10000) {
            players[0].field_170 = -h << 16;
            players[0].field_16c = players[0].x - o->x;
            players[0].field_164 = a;
            players[0].standing_on = n;
            players[0].field_174 = 0;
            players[0].field_178 = 0;
        }
    }
}

#pragma pack(push, 1)
typedef struct TgaHdr {                 /* 0x12 bytes */
    unsigned char id_len;
    unsigned char map_type;
    unsigned char type;                 /* 0x02: 2 = true colour */
    unsigned char map[5];
    unsigned short x;
    unsigned short y;
    unsigned short width;               /* 0x0c */
    unsigned short height;              /* 0x0e */
    unsigned char bpp;                  /* 0x10 */
    unsigned char desc;
} TgaHdr;
#pragma pack(pop)

/* 0x418ba0: write 16-bit pixels as a 24-bit Targa file */
void fn_418ba0(char *path, void *pixels, int w, int h, int pitch)
{
    File *f = ((File *(*)(const char *, int))fn_42ab90)(path, 0);
    TgaHdr hdr;
    unsigned char *line, *p;
    unsigned short *s;
    int x, y;

    memset(&hdr, 0, sizeof(hdr));
    hdr.type = 2;
    hdr.width = w;
    hdr.height = h;
    hdr.bpp = 24;
    file_write(f, &hdr, sizeof(hdr));
    line = malloc(w * 3);
    for (y = 0; y < h; y++) {
        s = (unsigned short *)((char *)pixels + (h - y - 1) * pitch);
        p = line;
        for (x = 0; x < w; x++) {
            unsigned int c = *s++;
            *p++ = (c >> bshift_454868) << (8 - bbits_44c894);
            *p++ = (c >> gshift_44c89c) << (8 - gbits_44c8a0);
            *p++ = (c >> rshift_44c8a8) << (8 - rbits_44c8ac);
        }
        file_write(f, line, w * 3);
    }
    free(line);
    file_close(f);
}

extern BltArgs flip_blt_44cda0;         /* 0x44cda0 */
extern int (*fnptr_453cd4)(void);       /* 0x453cd4 */

static __inline void flip_note_in(void)
{
    flip_times_454468[flip_pos_454358] = fn_41fcd0();
    if (++flip_pos_454358 == 256)
        flip_pos_454358 = 0;
}

static __inline unsigned char flip_in(void)
{
    flip_note_in();
    return ddraw_check_in(((int (__stdcall **)(void *, void *, int))(*(void ***)surface_454900->ddsurf))[11](surface_454900->ddsurf, 0, 1));
}

static __inline SurfaceWrap *surface_get_in(int i)
{
    if (i == 0 && video_system == 4)
        return surface_454900;
    if (i >= count_44c8d6)
        return 0;
    return (&surface_454900)[i];
}

/* 0x428ca0: do blit b; 0: bring the back buffer to the screen, flipping when the system is 5 */
unsigned char fn_428ca0(BltArgs *b)
{
    if (!b) {
        unsigned char flip;
        flip = video_system == 5;
        flip_blt_44cda0.src = surfaces_454910[0];
        flip_blt_44cda0.dst = surface_get_in(flip);
        if (flip) {
            unsigned char a = ((unsigned char (__fastcall *)(BltArgs *))fn_ptr_4db244)(&flip_blt_44cda0);
            int ok = flip_in();
            a &= ok;
            return a;
        }
        flip_note_in();
        b = &flip_blt_44cda0;
    }
    if (b->dst->ddsurf == (void *)0xdeadbeaf)
        return ((unsigned char (__fastcall *)(BltArgs *))fnptr_453cd4)(b);
    if (!(&val_4db240)[b->field_10])
        return 0;
    return ((unsigned char (__fastcall *)(BltArgs *))(&val_4db240)[b->field_10])(b);
}

/* 0x416360: spawn a type-9 particle: a < 0 upward and fast, else downward with a random frame */
void fn_416360(int x, int y, int a)
{
    int idx = slots_advance();
    Slot *s;

    if (idx >= 512)
        return;
    s = &slots[idx];
    s->x = x;
    s->y = y;
    s->field_16 = 1;
    s->used = 9;
    s->field_15 = 0;
    s->field_17 = 0;
    if (a < 0) {
        s->vy = -(rnd() & 0x7fff) * 4;
        s->vx = (rnd() & 0x7fff) * 4 - 0xfffc;
    } else {
        s->vy = (rnd() & 0x7fff) * 4;
        s->vx = (rnd() & 0x7fff) - 0x3fff;
        s->field_17 = rnd() & 7;
    }
}

extern int val_4db220;                  /* 0x4db220 */

extern LOGPALETTE log_pal_44c918;       /* 0x44c918 */

/* 0x427000: set the 256 colours; the 20 system colours keep their places (system 4, or with keep = 1) */
void fn_427000(void *colours, char keep)
{
    unsigned char (*pal)[4] = colours;
    HDC dc;
    HPALETTE old;
    int i;

    if (dword_4db264)
        return;
    for (i = 0; i < 256; i++) {
        log_pal_44c918.palPalEntry[i].peRed = pal[i][0];
        log_pal_44c918.palPalEntry[i].peGreen = pal[i][1];
        log_pal_44c918.palPalEntry[i].peBlue = pal[i][2];
    }
    if (video_system == 4 || keep == 1) {
        dc = GetDC(main_window);
        GetSystemPaletteEntries(dc, 0, 10, dd_pal_entries_44c91c);
        GetSystemPaletteEntries(dc, 246, 10, &dd_pal_entries_44c91c[246]);
        ReleaseDC(main_window, dc);
    }
    if (video_system == 4) {
        dc = GetDC(main_window);
        SetSystemPaletteUse(dc, SYSPAL_NOSTATIC);
        SetSystemPaletteUse(dc, SYSPAL_STATIC);
        ReleaseDC(main_window, dc);
        for (i = 0; i < 256; i++)
            dd_pal_entries_44c91c[i].peFlags = i < 10 || i > 245 ? 0 : PC_NOCOLLAPSE;
        if (video_system == 4) {
            RGBQUAD rgb[256];
            SelectPalette(gdi_dc_45494c, 0, TRUE);
            if (gdi_pal_454948)
                DeleteObject(gdi_pal_454948);
            gdi_pal_454948 = CreatePalette(&log_pal_44c918);
            old = SelectPalette(gdi_dc_45494c, gdi_pal_454948, FALSE);
            RealizePalette(gdi_dc_45494c);
            SelectPalette(gdi_dc_45494c, old, TRUE);
            for (i = 0; (unsigned int)i < 256; i++) {
                rgb[i].rgbRed = dd_pal_entries_44c91c[i].peRed;
                rgb[i].rgbGreen = dd_pal_entries_44c91c[i].peGreen;
                rgb[i].rgbBlue = dd_pal_entries_44c91c[i].peBlue;
                rgb[i].rgbReserved = 0;
            }
            SetDIBColorTable(gdi_dc_45494c, 0, 256, rgb);
        }
    } else if (video_system == 5) {
        fn_4294d0();
    }
}

#pragma pack(push, 1)
typedef struct TsetHdr {                /* 0x52 bytes */
    char magic[8];                      /* 0x00 */
    char pad_08[0x2a - 8];
    int file_len;                       /* 0x2a */
    int crc;                            /* 0x2e: of the rest */
    int info_comp;                      /* 0x32 */
    int info_len;                       /* 0x36 */
    int gfx_comp;                       /* 0x3a */
    int gfx_len;                        /* 0x3e */
    int alt_comp;                       /* 0x42 */
    int alt_len;                        /* 0x46 */
    int mask_comp;                      /* 0x4a */
    int mask_len;                       /* 0x4e */
} TsetHdr;
#pragma pack(pop)

extern char tset_magic_44ae0c[8];       /* 0x44ae0c */

/* 0x4104c0: load a tileset of len bytes: palette, tile pictures, masks; 0 or an error */
int fn_4104c0(File *f, int len)
{
    int *gfx = tset_info_4a87e0.gfx;
    int *alt = tset_info_4a87e0.alt;
    int *mask = tset_info_4a87e0.mask;
    TsetHdr hdr;
    unsigned int i;
    int gfx_buf, alt_buf, mask_buf, err;

    file_read(f, &hdr, sizeof(hdr));
    if (memcmp(hdr.magic, tset_magic_44ae0c, 8) != 0)
        return -3;
    if (hdr.file_len != len)
        return -5;
    if (hdr.crc != fn_410170(f, len - sizeof(hdr)))
        return -6;
    err = fn_410200(f, &tset_info_4a87e0, 0x6c04, hdr.info_comp);
    if (err)
        return err;
    gfx_buf = ((int)fn_42a830(0, hdr.gfx_len + 32) + 31) & ~31;
    alt_buf = ((int)fn_42a830(0, hdr.alt_len + 32) + 31) & ~31;
    mask_buf = ((int)fn_42a830(0, hdr.mask_len + 32) + 31) & ~31;
    err = fn_410200(f, (void *)gfx_buf, hdr.gfx_len, hdr.gfx_comp);
    if (err)
        return err;
    err = fn_410200(f, (void *)alt_buf, hdr.alt_len, hdr.alt_comp);
    if (err)
        return err;
    err = fn_410200(f, (void *)mask_buf, hdr.mask_len, hdr.mask_comp);
    if (err)
        return err;
    fnptr_44b860(pal_4d7900, tset_info_4a87e0.pal, 0x400);
    for (i = 0; i < tset_info_4a87e0.count; i++)
        *gfx++ += gfx_buf;
    for (i = 0; i < tset_info_4a87e0.count; i++)
        *alt++ += alt_buf;
    for (i = 0; i < 0x800; i++)
        *mask++ += mask_buf;
    return 0;
}

extern void fn_414cb0(char *, int, int, int, int, int, int); /* 0x414cb0 */
extern void fn_411c80(int, int, char *, int); /* 0x411c80 */
extern void fn_411b60(int, char *, int); /* 0x411b60 */
extern void fn_411dc0(int, int, char *, int); /* 0x411dc0 */
extern void fn_411ee0(int, int, int, int, char *, int); /* 0x411ee0 */
extern void fn_412040(int, int, int, int, char *, int); /* 0x412040 */

/* 0x411960: draw the four tiles of a layer word, clipped at the top (yclip -1) or bottom (1), left (xclip -1) or right (1) */
void fn_411960(int *word, int *masks, char *dst, int yclip, int yoff, int xclip, int xoff, int x)
{
    unsigned short *cell;
    int i;

    if (*word == 0)
        return;
    cell = &layer_words[*word * 4];
    for (i = 0; i < 4; i++, dst += 32, cell++, masks++) {
        if (xclip != 0 && x >= vp_w_471080)
            return;
        if (xclip != 0 && x <= -32) {
            xoff -= 32;
            x += 32;
            continue;
        }
        {
            int mask = *masks;
            if (mask) {
                int tile = *cell;
                if (tile) {
                    if (tile_type_4a2aad[tile & 0x3ff] == 1 && byte_452748 == 0) {
                        fn_414cb0(dst, yclip, yoff, xclip, xoff, x, tile);
                    } else if (xclip == 0 || (xclip == -1 && xoff <= 0) || (xclip == 1 && xoff >= 32)) {
                        if (yclip == -1)
                            fn_411c80(yoff, tile, dst, mask);
                        else if (yclip == 0)
                            fn_411b60(tile, dst, mask);
                        else if (yclip == 1)
                            fn_411dc0(yoff, tile, dst, mask);
                    } else if (xclip == -1) {
                        if (yclip == -1)
                            fn_411ee0(yoff, 32 - yoff, xoff, tile, dst, mask);
                        else if (yclip == 0)
                            fn_411ee0(0, 32, xoff, tile, dst, mask);
                        else if (yclip == 1)
                            fn_411ee0(0, yoff, xoff, tile, dst, mask);
                    } else if (xclip == 1) {
                        if (yclip == -1)
                            fn_412040(yoff, 32 - yoff, xoff, tile, dst, mask);
                        else if (yclip == 0)
                            fn_412040(0, 32, xoff, tile, dst, mask);
                        else if (yclip == 1)
                            fn_412040(0, yoff, xoff, tile, dst, mask);
                    }
                }
            }
        }
        if (xclip != 0) {
            xoff -= 32;
            x += 32;
        }
    }
}

/* 0x40dec0: queue object n's frame for drawing on layer 3 when it is on the screen */
void object_draw(int n)
{
    Object *o;
    Frame *f;
    int sx, sy;
    long w, h;
    int frame;

    if (level_4d82e0.skip_frame)
        return;
    o = &objects[n];
    frame = o->frame;
    if (frame <= 0 || frame >= 5000)
        return;
    f = &frames_481f80[frame];
    if (!f->data)
        return;
    h = f->height;
    w = f->width;
    table_452218[3] = 1;
    sx = o->x / 65536 - players[0].view_x / 65536;
    sy = f->field_0a + (o->y / 65536 - players[0].view_y / 65536);
    if (o->direction < 0) {
        sx -= f->pad_08;
        if (sx - w >= screen_width || sy >= screen_height || sx <= 0 || (int)(h + sy) < 0)
            return;
    } else {
        sx += f->pad_08;
        if (sx >= screen_width || sy >= screen_height || (int)(w + sx) < 0 || (int)(h + sy) < 0)
            return;
    }
    if (table_452218_count < 256) {
        DrawEnt *e = &draw_ents_4b0120[table_452218_count++];
        e->x = sx;
        e->y = sy;
        e->layer = 3;
        e->field_0b = o->direction;
        e->frame = frame;
        e->field_0f = 0;
        if (o->field_46) {
            e->field_0a = 15;
            e->field_0c = 5;
        } else if (((unsigned char *)f->data)[1] & 0x80) {
            e->field_0c = 1;
        } else {
            e->field_0c = 0;
        }
    }
}

extern unsigned char shade_4d5900[32][256]; /* 0x4d5900 */
extern int cache_work_452834;           /* 0x452834 */
extern int layer_masks_4710a0[8][32][32]; /* 0x4710a0: 4 row masks per layer word */
extern void fn_40e3f0(int, int);        /* 0x40e3f0 */
extern int val_4db250;                  /* 0x4db250 */
extern int fps_on_4c542c;               /* 0x4c542c */
extern int dword_4c1408;                /* 0x4c1408 */
extern int slots_drawn_452840;          /* 0x452840 */
extern void __fastcall tile_draw_quarter(int, int, int, int); /* 0x415cb0 */
extern void fn_41ad70(int, int, int, int); /* 0x41ad70 */
extern char flag_454920;                /* 0x454920 */
extern void *ddclip_45493c;             /* 0x45493c */
extern int pause_held_45227c;           /* 0x45227c */
extern int cheat_len_4af540;            /* 0x4af540 */
extern char cheat_buf_4af520[32];       /* 0x4af520 */

/* 0x40edf0: set video mode m, with two buffers or, if the card has the memory, three; no change when it is set already */
char video_try_mode(VideoMode *vm)
{
    VideoMode38 *m = (VideoMode38 *)vm;
    unsigned int mem[4];
    int ok;
    unsigned int caps;

    fn_415c50();
    if (m->kind == 5 || m->kind == 2) {
        m->flag_1d = 1;
    } else {
        m->flag_1d = 0;
        m->flag_1f = 0;
        m->flag_1e = 0;
    }
    if (screen_width == m->width && screen_height == m->height && dword_4db224 == m->bpp && byte_45488c == m->kind
        && byte_45488d == m->flag_1d && byte_45488e == m->flag_1e) {
        ok = 1;
    } else if (m->flag_1d == 1) {
        m->flag_1e = 2;
        m->flag_1f = 1;
        if (triple_ok_44a764 && fn_429800(mem)
            && ((unsigned int)(m->bpp * m->height * m->width * 3) >> 2 & ~1) < (mem[0] & ~1))
            m->flag_1e = 3;
        if (!fn_427240(vm)) {
            log_printf("Could not set Mode!");
            ok = 0;
        } else {
            ok = 1;
        }
    } else {
        m->flag_1e = 0;
        ok = fn_427240(vm);
    }
    caps = fn_4267f0(5);
    byte_45274c = 1;
    if ((caps & 2) || !(caps & 1) || !(caps & 8))
        byte_45274c = 0;
    if (!flag_452210)
        fn_40e8f0();
    return ok;
}

extern void __fastcall fn_414b80(int, int, int, RECT *); /* 0x414b80 */
extern void fn_40beb0(int);             /* 0x40beb0 */

/* 0x401650: draw player n's view into the screen: layers, sprites, then what lies over them */
void fn_401650(int n)
{
    Player *p = &players[n];
    RECT r;

    save_w_4dac40 = screen_width;
    save_h_4dabb0 = screen_height;
    save_pixels_4c1400 = dword_4db264;
    fn_4195d0(dword_4db224);
    r.left = p->vp_x0;
    r.top = p->vp_y0;
    r.right = r.left + vp_w_4b0104;
    r.bottom = r.top + vp_h_4b0100;
    if (dword_4d7d00) {
        p->vp_x = p->vp_x0 + dword_4d7d00 / 2;
        p->vp_y = p->vp_y0 + dword_4d7d00 / 4;
        screen_width = vp_w_4b0104 - dword_4d7d00;
        screen_height = (vp_h_4b0100 - dword_4d7d00 / 2) & ~1;
        dword_4db264 += dword_4db260 * p->vp_y + p->vp_x;
        vp_bytes_4c5428 = (screen_height - 1) * dword_4db260 + screen_width;
        vp_end_4b12e0 = vp_bytes_4c5428 + dword_4db264 - 1;
    } else {
        p->vp_x = p->vp_x0;
        p->vp_y = p->vp_y0;
        screen_width = vp_w_4b0104;
        screen_height = vp_h_4b0100;
        dword_4db264 += dword_4db260 * p->vp_y + p->vp_x;
        vp_bytes_4c5428 = (screen_height - 1) * dword_4db260 + screen_width;
        vp_end_4b12e0 = vp_bytes_4c5428 + dword_4db264 - 1;
    }
    if (level_4d82e0.won_ticks < 0x8000 && p->field_1c0 < 70) {
        dword_4db264 += (p->vp_x << val_4db220) - p->vp_x;
        fn_414b80(n, p->view_x, p->view_y, &r);
        fn_411450(n, &r);
        fn_40beb0(n);
        if (p->field_1a4)
            nothing_401560(n);
    }
    dword_4db264 = save_pixels_4c1400;
    screen_height = save_h_4dabb0;
    screen_width = save_w_4dac40;
}

typedef struct QuadVert {
    int x, y;                           /* screen, 8 bits of fraction */
    int u, v;                           /* picture, 16.16 */
} QuadVert;

typedef struct Quad {                   /* 0x50 bytes */
    int dx;                             /* 0x00 */
    int dy;                             /* 0x04 */
    int colour;                         /* 0x08 */
    void *data;                         /* 0x0c */
    QuadVert v[4];                      /* 0x10 */
} Quad;

extern void fn_418230(Quad *);          /* 0x418230 */
extern void fn_417cc0(Quad *);          /* 0x417cc0 */

/* 0x4187f0: draw queued sprite n turned by field_0b / 256 of a circle and scaled by field_0a / 64
 *
 * differs: 127 rows: registers from the first loads on; the eight products are as in the game */
void fn_4187f0(int n)
{
    DrawEnt *e = &draw_ents_4b0120[n];
    Frame *f = &frames_481f80[e->frame];
    int a = (signed char)e->field_0b * 4;
    int c = sine[(a + 0x100) & 0x3ff];
    int s = sine[a & 0x3ff];
    int ex = e->x;
    int ey = e->y;
    int w = f->width;
    int h = f->height;
    int x0 = f->pad_08;
    int y0 = f->field_0a;
    int scale = e->field_0a << 10;
    int sx0, cx0, sx1, cx1, sy0, cy0, sy1, cy1;
    Quad q;

    w--;
    h--;
    scale /= 256;
    q.dx = scale * c / 256;
    q.dy = scale * s / 256;
    c = (c << 8) / scale;
    s = (s << 8) / scale;
    sx0 = s * x0;
    cx0 = c * x0;
    sx1 = s * (x0 + w);
    cx1 = c * (x0 + w);
    sy0 = s * y0;
    cy0 = c * y0;
    sy1 = s * (y0 + h);
    cy1 = c * (y0 + h);
    q.v[0].x = ex + sy0 + cx0;
    q.v[0].y = ey - sx0 + cy0;
    q.v[0].u = 0;
    q.v[0].v = 0;
    q.v[1].x = ex + sy0 + cx1;
    q.v[1].y = ey - sx1 + cy0;
    q.v[1].u = w << 16;
    q.v[1].v = 0;
    q.v[2].x = ex + sy1 + cx1;
    q.v[2].y = ey - sx1 + cy1;
    q.v[2].u = w << 16;
    q.v[2].v = h << 16;
    q.v[3].x = ex + sy1 + cx0;
    q.v[3].y = ey - sx0 + cy1;
    q.v[3].u = 0;
    q.v[3].v = h << 16;
    q.data = f->data;
    if (((unsigned char *)e)[0xd] & 1) {
        q.colour = 15;
        fn_418230(&q);
    } else {
        fn_417cc0(&q);
    }
}

extern int lock_off_452838;             /* 0x452838 */
extern int cache_miss_45282c;           /* 0x45282c */

static __inline unsigned int timer_now_in(void)
{
    unsigned int now;

    if (timer_qpc_ok) {
        LARGE_INTEGER cnt;
        QueryPerformanceCounter(&cnt);
        __asm {
            mov edx, cnt.HighPart
            mov eax, cnt.LowPart
            div timer_freq_452e74
            mov cnt.LowPart, eax
        }
        now = cnt.LowPart;
    } else {
        now = timeGetTime();
    }
    return now - timer_base_4539d0;
}

/* 0x420420: idle work: sound, the periodic callback, window messages, lost surfaces */
void fn_420420(void)
{
    MSG msg;

    if (busy_453bf4)
        return;
    busy_453bf4 = 1;
    fn_425350();
    fn_42d050();
    if (timer_cb_453b98) for (;;) {
        unsigned int now = timer_now_in();
        if (now <= timer_last_453010 + timer_period_453b9c)
            break;
        ((void (*)(unsigned int))timer_cb_453b98)(timer_last_453010);
        if (timer_flag_453ba0) {
            timer_last_453010 += (now - timer_last_453010) / timer_period_453b9c * timer_period_453b9c;
            break;
        }
        timer_last_453010 += timer_period_453b9c;
    }
    while (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    if (lost_453ba8)
        fn_4285f0();
    else if (lost_453ba4 || fn_428e20())
        fn_4283d0();
    lost_453ba4 = 0;
    lost_453ba8 = 0;
    busy_453bf4 = 0;
}

/* 0x41ce20: get size bytes of zeroed memory from Windows; when there is none a dialog lets the user free some */
void *mem_alloc_zero(unsigned int size)
{
    void *p = LocalAlloc(LPTR, size);
    unsigned int t;
    unsigned char full;

    if (p)
        return p;
    log_printf("WIN: Could not allocate %u KB memory block, negotiating with user");
    t = timer_now_in();
    full = video_system == 5;
    if (full)
        fn_428650(0);
    size = DialogBoxParamA(hinst_453b60, MAKEINTRESOURCE(0x8f), main_window, dlg_memory_proc, size);
    if (full)
        fn_4289c0();
    timer_pause_453b80 += timer_now_in() - t;
    if (size) {
        log_printf("WIN: Memory block succesfully allocated");
        return (void *)size;
    }
    log_printf("WIN: Amnesia Error: Out of memory, user canceled memory request");
    fn_41fde0();
    return 0;
}

/* 0x41fa50: leave full screen, show an error in a dialog, and quit */
void error_dialog(const char *fmt, ...)
{
    char text[0x200];
    va_list va;
    unsigned int t;

    if (in_error_453b70)
        return;
    in_error_453b70 = 1;
    va_start(va, fmt);
    vsprintf(text, fmt, va);
    log_printf("WIN: Application notified error: %s", text);
    if (video_system == 5)
        fn_427f60(0);
    fn_42ded0();
    ShowWindow(main_window, SW_HIDE);
    t = timer_now_in();
    fn_427f60(0);
    ShowWindow(main_window, SW_HIDE);
    DialogBoxParamA(hinst_453b60, MAKEINTRESOURCE(0x7b), 0, (DLGPROC)fn_422430, (LPARAM)text);
    timer_pause_453b80 += timer_now_in() - t;
    fn_41fde0();
}

/* 0x41aa50: write text in font anims[set]; x > 0x4000 centres it (0x8000 = middle of the screen), 0x10000 aligns it right;
 * the section sign and a digit change the letter spacing
 *
 * differs: 65 rows: the game keeps x in ebp and s on the stack, ours the other way round */
void fn_41aa50(int x, int y, const char *s, int set)
{
    int len = strlen(s);
    int spacing = 1;
    int g, c, w, i;

    if (x > 0x4000) {
        w = 0;
        for (i = 0; i < len; i++) {
            if ((unsigned char)s[i] == 0xa7) {
                i++;
                spacing = '0' - (unsigned char)s[i];
            } else {
                c = (unsigned char)s[i] - 32;
                if (c > 0) {
                    g = anims[set].frames[c];
                    if (frames_481f80[g].data)
                        w += frames_481f80[g].width + spacing + frames_481f80[g].pad_08 - 6;
                    else
                        w += spacing + 7;
                } else {
                    w += spacing + 7;
                }
            }
        }
        if (x == 0x10000)
            x = screen_width - w;
        else
            x += screen_width / 2 - w / 2 - 0x8000;
    }
    y -= 10;
    i = 0;
    spacing = 1;
    if (s[0] == '#')
        i = 1;
    for (; i < len; i++) {
        if ((unsigned char)s[i] == 0xa7) {
            i++;
            spacing = '0' - (unsigned char)s[i];
        } else {
            c = (unsigned char)s[i] - 32;
            if (c > 0) {
                g = anims[set].frames[c];
                if (frames_481f80[g].data) {
                    ((void (*)(void *, int, int))fnptr_46ed90)(frames_481f80[g].data, x + frames_481f80[g].pad_08, frames_481f80[g].field_0a + y);
                    x += frames_481f80[g].pad_08 + spacing + frames_481f80[g].width - 6;
                } else {
                    x += spacing + 7;
                }
            } else {
                x += spacing + 7;
            }
        }
    }
}

extern int __cdecl compare_byte_0d(const void *, const void *); /* 0x411090 */

/* 0x410e60: make the luminance tables and the candidate lists that fn_4110b0 searches */
void fn_410e60(void)
{
    unsigned char t[2][64];
    int i, c, n, a;
    unsigned char *p = pal_4d7900[0];
    PalCand *q;
    int last = -1;

    log_printf("MakePaletteTables");
    *(int *)pal_4d7900[0] = 0;
    *(int *)pal_4d7900[15] = -1;
    *(int *)pal_4d7900[255] = -1;
    for (i = 0; i < 256; i++, p += 4) {
        pal_lum_4c57e0[i] = (p[0] * 19591 + p[1] * 38446 + p[2] * 7499) >> 16;
        pal_lum6_4b1300[i] = pal_lum_4c57e0[i] >> 2;
    }
    memset(t[1], 0, sizeof(t[1]));
    memset(t[0], 0xff, sizeof(t[0]));
    memset(rgb555_lut_4790a0, 1, 0x8000);
    for (i = 0; i < 237; i++) {
        c = i == 0 ? 0 : i + 9;
        pal_cand_4810a0[i].r = pal_4d7900[c][0];
        pal_cand_4810a0[i].g = pal_4d7900[c][1];
        pal_cand_4810a0[i].b = pal_4d7900[c][2];
        pal_cand_4810a0[i].pad_d[0] = pal_lum6_4b1300[c];
        pal_cand_4810a0[i].index = c;
    }
    qsort(pal_cand_4810a0, 237, sizeof(PalCand), compare_byte_0d);
    for (i = 0, q = pal_cand_4810a0; i < 237; q++, i++) {
        c = (unsigned char)q->pad_d[0];
        while (c > last)
            t[0][++last] = i;
        t[1][c]++;
    }
    for (i = 0; i < 64; i++) {
        n = t[1][i];
        c = t[0][i];
        if (n < 48) {
            c = t[0][i] + n / 2 - 24;
            c = c <= 0 ? 0 : c;
            n = 48;
        }
        if (n + c > 237)
            c = 237 - n;
        lum_first_4522c0[i] = c;
        lum_count_452600[i] = n;
    }
    if (luts_todo_44ae74) {
        for (a = 0, i = 0; i < 256; i++, a += 19591)
            lut_r_452400[i] = a >> 16;
        for (a = 0, i = 0; i < 256; i++, a += 38446)
            lut_g_452500[i] = a >> 16;
        for (a = 0, i = 0; i < 256; i++, a += 7499)
            lut_b_452300[i] = a >> 16;
        luts_todo_44ae74 = 0;
    }
}

/* 0x41b450: read a saved game; -1 SAVEGAME.TMP, 256 and up also the level's state; 0, or -1 when there is none */
int fn_41b450(int slot)
{
    int ver = *(int *)(ver_str_449ac8 + 2);
    char fname[40];
    File *f;
    int i, v;

    if (slot < 0)
        memcpy(fname, str_44afc8, 13);
    else if (slot >= 256)
        sprintf(fname, "SAVEGAME.%03u", slot - 256);
    else
        sprintf(fname, "SAVEGAME.%03u", slot);
    f = fn_42ab10(fname);
    if (!f)
        return -1;
    file_read(f, &v, 4);
    if (v != ver) {
        file_close(f);
        return -1;
    }
    file_read(f, level_4d82e0.name, 32);
    file_read(f, lvl_name_49f453, 32);
    file_read(f, &game_ticks, 4);
    fn_41b1e0(f, &players[0], sizeof(Player));
    fn_41b1e0(f, &level_4d82e0.field_00, 0xa0);
    if (slot >= 256 || slot < -1) {
        file_read(f, &object_count, 4);
        for (i = 1; i < object_count; i++) {
            int rel;
            file_read(f, &rel, 4);
            if (rel) {
                objects[i].behavior = (void (*)(int))((char *)nothing_401560 + rel);
                file_read(f, (char *)&objects[i] + 4, sizeof(Object) - 4);
            }
        }
        fn_41b1e0(f, event_map_rows[0], event_map_size_470f60);
        fn_41b1e0(f, layer_words, dword_4a87c8);
        fn_41b1e0(f, flags_4b11e0, 0x100);
        fn_41b1e0(f, triggers_4d7dc0, 0x100);
        fn_41b1e0(f, id_objects, 0x400);
        fn_41b1e0(f, water_ids, 0x80);
    }
    if (file_take_flag6(f))
        log_printf("Warning: file load error");
    file_close(f);
    return 0;
}

/* restore DirectDraw surface x (IDirectDrawSurface IsLost, Restore) and mark it as lost */
#define SURF_RESTORE(x, check) \
    { \
        SurfaceWrap *q = x; \
        if ((x)->kind == 5) { \
            void *dd = (x)->ddsurf; \
            if (((int (__stdcall **)(void *))(*(void ***)dd))[24](dd)) { \
                *(char *)&q->pad_38 = 1; \
                check(((int (__stdcall **)(void *))(*(void ***)dd))[27](dd)); \
            } \
        } \
    }

/* 0x4289c0: back to full screen after 0x428650: window, mode, lost surfaces, palette, music */
void fn_4289c0(void)
{
    SurfaceWrap *s;

    flags_4548e0 |= 2;
    if (video_system == 5) {
        SetWindowLongA(main_window, GWL_EXSTYLE, 8);
        ShowWindow(main_window, SW_RESTORE);
    }
    s = (SurfaceWrap *)list_4548f8;
    if (ddraw_454934 && video_system == 5) {
        {
            int flags = 0x11;
            if (!flag_4548d8)
                flags = 0x13;
            ddraw_check_in(((int (__stdcall **)(void *, HWND, int))(*(void ***)ddraw_454934))[20](ddraw_454934, main_window, flags));
            ddraw_check_in(((int (__stdcall **)(void *, int, int, int, int, int))(*(void ***)ddraw_454934))[21](ddraw_454934, mode_w_44c8bc, mode_h_44c8c0, dd_fmt_44c8c4.bpp, 0, 0));
        }
        SURF_RESTORE(surface_454900, ddraw_check_in)
        fn_4294d0();
        for (; s; s = s->next)
            SURF_RESTORE(s, ddraw_check_in)
        if ((&surface_454900)[1])
            SURF_RESTORE((&surface_454900)[1], ddraw_check)
        if ((&surface_454900)[2])
            SURF_RESTORE((&surface_454900)[2], ddraw_check)
    }
    if (flag_4548f4)
        music_4255b0();
    flags_4548e0 &= ~2;
    flag_453bd4 = 0;
}

/* 0x428e60: take the screen back when DirectDraw had lost it: mode (with set), surfaces, palette */
void fn_428e60(char set)
{
    SurfaceWrap *s = (SurfaceWrap *)list_4548f8;

    if (ddraw_454934 && video_system == 5) {
        if (set) {
            int flags = 0x11;
            if (!flag_4548d8)
                flags = 0x13;
            ddraw_check_in(((int (__stdcall **)(void *, HWND, int))(*(void ***)ddraw_454934))[20](ddraw_454934, main_window, flags));
            ddraw_check_in(((int (__stdcall **)(void *, int, int, int, int, int))(*(void ***)ddraw_454934))[21](ddraw_454934, mode_w_44c8bc, mode_h_44c8c0, dd_fmt_44c8c4.bpp, 0, 0));
        }
        SURF_RESTORE(surface_454900, ddraw_check_in)
        fn_4294d0();
        for (; s; s = s->next)
            SURF_RESTORE(s, ddraw_check_in)
        if ((&surface_454900)[1])
            SURF_RESTORE((&surface_454900)[1], ddraw_check_in)
        if ((&surface_454900)[2])
            SURF_RESTORE((&surface_454900)[2], ddraw_check_in)
    }
}

/* 0x428650: leave the full screen; with back, wait until the window is opened again and restore it */
void __fastcall fn_428650(unsigned char back)
{
    unsigned int t0;
    SurfaceWrap *s;

    flags_4548e0 |= 1;
    t0 = fn_41fcd0();
    flag_453bd4 = 1;
    if (ddraw_454934 && video_system == 5) {
        ShowWindow(main_window, SW_HIDE);
        SetWindowLongA(main_window, GWL_EXSTYLE, 0x300);
        ddraw_check_in(((int (__stdcall **)(void *, HWND, int))(*(void ***)ddraw_454934))[20](ddraw_454934, main_window, 8));
        ((int (__stdcall **)(void *))(*(void ***)ddraw_454934))[10](ddraw_454934);
    }
    ShowWindow(main_window, SW_SHOWMINIMIZED);
    flags_4548e0 &= ~1;
    flag_4548f4 = flag_45ce9b;
    if (flag_4548f4)
        galaxy_436110();
    if (back) {
        fn_420bc0(0x112, 0xf120, 0xfff0, 0, 0, 1);
        flags_4548e0 |= 2;
        if (video_system == 5) {
            SetWindowLongA(main_window, GWL_EXSTYLE, 8);
            ShowWindow(main_window, SW_RESTORE);
        }
        s = (SurfaceWrap *)list_4548f8;
        if (ddraw_454934 && video_system == 5) {
            {
                int flags = 0x11;
                if (!flag_4548d8)
                    flags = 0x13;
                ddraw_check_in(((int (__stdcall **)(void *, HWND, int))(*(void ***)ddraw_454934))[20](ddraw_454934, main_window, flags));
                ddraw_check_in(((int (__stdcall **)(void *, int, int, int, int, int))(*(void ***)ddraw_454934))[21](ddraw_454934, mode_w_44c8bc, mode_h_44c8c0, dd_fmt_44c8c4.bpp, 0, 0));
            }
            SURF_RESTORE(surface_454900, ddraw_check)
            fn_4294d0();
            for (; s; s = s->next)
                SURF_RESTORE(s, ddraw_check)
            if ((&surface_454900)[1])
                SURF_RESTORE((&surface_454900)[1], ddraw_check)
            if ((&surface_454900)[2])
                SURF_RESTORE((&surface_454900)[2], ddraw_check)
        }
        if (flag_4548f4)
            music_4255b0();
        flags_4548e0 &= ~2;
        flag_453bd4 = 0;
    }
    timer_pause_453b80 += fn_41fcd0() - t0;
}

/* 0x42af10: is there a file (not a directory) of this name */
unsigned char file_exists(const char *name)
{
    unsigned int attr = GetFileAttributesA(name);
    unsigned char a;

    if (attr == 0xffffffff)
        return 0;
    a = ~attr;
    a = a >> 4;
    a &= 1;
    return a;
}

/* 0x40c2f0: draw line row of a menu picture: its left part, dimmed or lit (alt), and the blinking mark when it is chosen (sel) */
void fn_40c2f0(int alt, int row, int sel)
{
    int y, src, mark, i;

    if (row == 0)
        y = 0xa9;
    else if (row == 1)
        y = 0xe1;
    else
        y = row == 2 ? 0x119 : 0x150;
    if (alt)
        src = (row + 4) * 47;
    else
        src = row * 47;
    if (sel == row)
        mark = ((fn_41fcd0() >> 7) & 1) * 93;
    else
        mark = 46;
    if (alt && row == 3) {
        for (i = 0; i < 46; i++, src++, y++)
            memcpy((char *)dword_4db264 + y * dword_4db260 + 0x18f, pic_452200 + src * 640 + 0x40c, 202);
    } else {
        for (i = 0; i < 46; i++, src++, mark++, y++) {
            char *dst = (char *)dword_4db264 + y * dword_4db260 + 0x18f;
            memcpy(dst, pic_452200 + src * 640 + 0x40c, 151);
            memcpy(dst + 151, pic_452200 + mark * 640 + 0x4a3, 48);
        }
    }
}

/* 0x4091c0: read the command line: options, then the level to start with (binnen.j2l when there is none) */
void fn_4091c0(void)
{
    int i;
    unsigned char ok;

    dword_4c5424 = 0;
    if (str_4db268 && strlen(str_4db268)) {
        _strupr(str_4db268);
        record_4dac44 = 0;
        if (fn_409440("-RECORD"))
            record_4dac44 = 1;
        val_4b00f4 = 0;
        level_4d82e0.field_40 = 2;
        game_mode_4c5430 = 0;
        dword_4daba4 = 1;
        if (fn_409440("-NOTRIPLE"))
            triple_ok_44a764 = 0;
        if (fn_409440("-MAXCACHE128"))
            max_cache_44ae98 = 128;
        if (fn_409440("-MAXCACHE32"))
            max_cache_44ae98 = 32;
        if (fn_409440("-MAXCACHE8"))
            max_cache_44ae98 = 8;
        if (fn_409440("-MAXCACHE2"))
            max_cache_44ae98 = 2;
        strcpy(level_4d82e0.name, str_4db268);
        _strupr(level_4d82e0.name);
        i = strlen(level_4d82e0.name);
        while (i > 0 && level_4d82e0.name[i - 1] == ' ') {
            level_4d82e0.name[i - 1] = 0;
            i--;
        }
        if (!strstr(level_4d82e0.name, ".J2L"))
            strcat(level_4d82e0.name, ".J2L");
        if (file_exists(level_4d82e0.name)) {
            dword_4c5424 = 1;
            val_4b12e4 = 0;
            dword_4c55c0 = dword_4daba4;
        } else {
            dword_4c5424 = 1;
            val_4b12e4 = 0;
        }
        if (val_4b00f4) {
            val_4d7da0 = 0;
            strcpy(macro_name_4b1140, str_4db268);
            if (!strstr(_strupr(macro_name_4b1140), ".J2M"))
                strcat(macro_name_4b1140, ".J2M");
        }
    } else {
        strcpy(level_4d82e0.name, "binnen.j2l");
        val_4b12e4 = 0;
    }
}

typedef struct AnimSetHdr {             /* 0x2c bytes, in the animation library */
    char magic[4];                      /* 0x0: "ANIM" */
    unsigned char anims;                /* 0x4 */
    unsigned char samples;              /* 0x5 */
    unsigned short frames;              /* 0x6 */
    int first_sample;                   /* 0x8 */
    int anims_comp, anims_len;          /* 0xc */
    int frames_comp, frames_len;        /* 0x14 */
    int data_comp, data_len;            /* 0x1c */
    int samples_comp, samples_len;      /* 0x24 */
} AnimSetHdr;

extern int sound_num_4a87c0;            /* 0x4a87c0 */
extern int sound_bytes_4a87c4;          /* 0x4a87c4 */

extern int flag_4d7ec0;                 /* 0x4d7ec0 */
extern char next_level_49f4b3[];        /* 0x49f4b3 */
extern char level_magic_44ac74[8];      /* 0x44ac74 */
extern char byte_454950;                /* 0x454950 */
extern char byte_4548dc;                /* 0x4548dc */
extern int pixfmt_453c98[8];            /* 0x453c98: DDPIXELFORMAT */
extern int val_4af43c;                  /* 0x4af43c */
extern int val_4af444;                  /* 0x4af444 */
extern int val_4af448;                  /* 0x4af448 */
extern int val_4af494;                  /* 0x4af494 */
extern int val_4af4a4;                  /* 0x4af4a4 */
extern int d3d_ok_44c908;               /* 0x44c908 */
extern void *d3d_454940;                /* 0x454940 */
extern unsigned char exiting_453bf0;    /* 0x453bf0 */
extern unsigned char flag_453b74;       /* 0x453b74 */
extern HANDLE main_thread_4db274;       /* 0x4db274 */
extern int saved_zoomed_4db290;         /* 0x4db290 */
extern unsigned char flag_453bbc;       /* 0x453bbc */
extern int spy_on_44b868;               /* 0x44b868 */
extern HWND spy_window_45ae98;          /* 0x45ae98 */
extern HANDLE handle_453bac;            /* 0x453bac */

/* 0x40fc80: load animation set n of the library into memory pool idx (with skip: only its samples) */
int fn_40fc80(int n, int idx, unsigned char skip)
{
    AnimSetHdr h;
    unsigned short *list;
    char *data;
    int i, end;

    if (!anims_file_4522b8)
        fn_40ff60();
    file_seek(anims_file_4522b8, ((unsigned int *)(anims_hdr_4522b4 + 1))[n]);
    file_read(anims_file_4522b8, &h, sizeof(h));
    if (memcmp(h.magic, "ANIM", 4))
        error_reinstall("The Animation library file '%s' is incomplete, corrupt or of an unknown version.", &anims_info_446408);
    if (!skip) {
        anim_sets[n] = dword_4a77ac;
        if ((unsigned int)(h.anims + dword_4a77ac) >= 0x200)
            error_internal("Out of Tanimations");
        if ((unsigned int)(h.frames + dword_4af3e4) >= 5000)
            error_internal("Out of Tframes");
        fn_410200(anims_file_4522b8, &anims[dword_4a77ac], h.anims_len, h.anims_comp);
        fn_410200(anims_file_4522b8, &frames_481f80[dword_4af3e4], h.frames_len, h.frames_comp);
        list = fn_42a830(idx, h.frames * 2);
        for (i = 0; i < h.frames; i++)
            list[i] = dword_4af3e4 + i;
        for (i = dword_4a77ac; i < dword_4a77ac + h.anims; i++) {
            anims[i].frames = list;
            list += anims[i].count;
        }
        data = fn_42a830(idx, h.data_len);
        fn_410200(anims_file_4522b8, data, h.data_len, h.data_comp);
        end = h.frames + dword_4af3e4;
        for (i = dword_4af3e4; i < end; i++) {
            frames_481f80[i].data = (char *)frames_481f80[i].data + (int)data;
            frames_481f80[i].pad_14 = frames_481f80[i].pad_14 == no_mask_44ab68 ? 0 : frames_481f80[i].pad_14 + (int)data;
        }
        dword_4af3e4 += h.frames;
        dword_4a77ac += h.anims;
    } else {
        file_skip(anims_file_4522b8, h.anims_comp + h.frames_comp + h.data_comp);
    }
    if (byte_44c618) {
        char *buf = mem_alloc1(h.samples_len);
        char *s = buf;
        fn_410200(anims_file_4522b8, buf, h.samples_len, h.samples_comp);
        for (i = 0; i < h.samples; i++) {
            int size = *(int *)s;
            sounds_loaded[h.first_sample + i] = fn_425d30(s + 4, 1);
            s += size;
            sound_num_4a87c0++;
            sound_bytes_4a87c4 += size;
        }
        mem_free1(buf);
    }
    return 0;
}

/* the palette colour nearest to (r, g, b): from the RGB555 table, or searched for when that has none yet */
static __inline int pal_near(int r, int g, int b)
{
    int c = rgb555_lut_4790a0[((((r & 0xf8) << 5) | (g & 0xf8)) << 2) | ((b >> 3) & 0x1f)];

    if (c != 1)
        return c;
    return fn_4110b0(r, g, b);
}

extern char cpu_vendor_44f2e0[];        /* 0x44f2e0 */
extern unsigned int cpu_features_44f2f0; /* 0x44f2f0 */

void fn_411180(void);

/* 0x415840: bring the four tiles of cache entry n up to date in its surface */
void __fastcall fn_415840(int n, int mask)
{
    TileCache1c *e = &tile_cache_4527e8.tbl[n];
    unsigned char *dst;
    int i, bit;

    if (e->slot_b == -1)
        return;
    fn_427940((void *)e->slot_a);
    dst = (unsigned char *)((SurfaceWrap *)e->slot_a)->pixels + ((SurfaceWrap *)e->slot_a)->pitch * e->slot_b;
    for (i = 0, bit = 1; i < 4; i++, bit += bit) {
        unsigned short tile = layer_words[n * 4 + i];
        unsigned char *d = dst + (i << (val_4db220 + 5));
        if (!(mask & !bit)) {
            unsigned short t = tile & 0xfbff;
            int flip = tile & 0x400;
            if (t >= level_info_49f440.anim_first) {
                tile = anim_tile_now_470f80[t - level_info_49f440.anim_first] | flip;
                e->field_0c = cache_tick_4527e0;
                e->flag_18 |= bit;
            }
            if (((unsigned short *)e)[i] != tile) {
                unsigned char *p;
                int x, y;
                ((unsigned short *)e)[i] = tile;
                cache_work_452834++;
                if (tile_flag_4a8be4[t])
                    e->pad[0] |= bit;
                else
                    e->pad[0] &= ~bit;
                p = (unsigned char *)tile_gfx_4a93e4[t];
                if (p && t) {
                    if (flip) {
                        d += 31;
                        for (y = 0; y < 32; y++) {
                            for (x = 0; x < 32; x++)
                                *d-- = *p++;
                            d += ((SurfaceWrap *)e->slot_a)->pitch + 32;
                        }
                    } else {
                        for (y = 0; y < 32; y++) {
                            memcpy(d, p, 32);
                            p += 32;
                            d += ((SurfaceWrap *)e->slot_a)->pitch;
                        }
                    }
                } else {
                    for (y = 0; y < 32; y++) {
                        memset(d, 0, 32);
                        d += ((SurfaceWrap *)e->slot_a)->pitch;
                    }
                }
            }
        }
    }
    e->pad[1] = e->pad[0] == 15 ? 1 : 2;
    fn_427a80((void *)e->slot_a);
}

/* 0x409880: ask for animation a of player p; b: 1 play once, 2 keep the frame, 4 stop resting, 8 by speed, 0x10 resting */
void fn_409880(Player *p, int a, int b)
{
    int speed, r;

    if (a == p->field_041)
        return;
    p->field_047 = p->field_041;
    p->field_058 = a;
    if (b & 1)
        p->field_100 = 1;
    else
        p->field_100 = 0;
    if (!(b & 2)) {
        p->field_03c = 0;
        p->field_0fc = 0;
        p->field_104 = 0;
    }
    if (b & 4) {
        if (p->field_05c) {
            if (p->field_060 <= 0x41a)
                p->field_058 = 0x26;
            else
                p->field_058 = p->field_060 <= 0xdac ? 0x25 : 0x27;
            p->field_05c = 0;
            p->field_03c = 0;
            p->field_0fc = 0;
            p->field_100 = 0;
        } else {
            p->field_05c = 0;
            if (p->field_060 <= 0x41a)
                p->field_058 = 0x3c;
            else
                p->field_058 = p->field_060 <= 0xdac ? 0x38 : 0x40;
            if (p->field_058 != p->field_041) {
                p->field_03c = 0;
                p->field_0fc = 0;
            }
            p->field_100 = 1;
        }
    }
    if (b & 8) {
        speed = p->xspeed / 65536 > 0 ? p->xspeed / 65536 : -(p->xspeed / 65536);
        if (p->field_0b0) {
            if (p->xspeed)
                fn_409880(p, 0x2b, 0);
            else
                fn_409880(p, 0x49, 0);
        } else if (p->field_041 != 0x35 && p->field_041 != 0x36 && p->field_041 != 0x37 && p->field_041 != 0x23) {
            if (speed >= 6) {
                p->field_058 = 0x37;
                sound_play(0, 0, 0x3c, 0x14, 0);
            } else if (speed >= 4) {
                p->field_058 = 0x36;
            } else if (speed >= 2) {
                p->field_058 = 0x35;
            } else {
                p->field_05c = 1;
                p->field_058 = 0x23;
            }
            p->field_03c = 0;
            p->field_0fc = 0;
            p->field_100 = 0;
        }
    }
    if (b & 0x10) {
        if (p->field_05c == 0) {
            p->field_0d8 = 0x21;
            p->field_100 = 0;
            if (p->field_0bc) {
                p->field_0d8 = 0;
                p->field_100 = 1;
            } else if (p->field_060 > 0x41a) {
                p->field_0d8 = 0x22;
            }
            p->field_05c = 1;
            p->field_03c = 0;
            p->field_0fc = 0;
            p->field_0d4 = 0;
        } else {
            p->field_100 = 1;
            p->field_0d4++;
            if (p->field_060 <= 0x41a) {
                p->field_0d8 = 0x21;
            } else if (p->field_104) {
                r = rnd() & 0x3f;
                p->field_104 = 0;
                if (r > 0x32) {
                    p->field_0d8 = 0x23;
                } else if (p->field_0d4 > 0x46) {
                    if (r < 10) {
                        p->field_0d8 = 0x1b;
                        sound_play(p->x, p->y, 0x14, 0, 0);
                    } else if (r < 20) {
                        p->field_0d8 = 0x1e;
                        sound_play(p->x, p->y, 0x15, 0, 0);
                    } else if (r < 30 && fn_40bbe0()) {
                        p->field_0d8 = 0x32;
                    } else {
                        p->field_0d8 = 0x24;
                    }
                } else {
                    p->field_0d8 = 0x24;
                }
            } else if (p->field_0bc == 0 && p->field_0d8 == 0) {
                p->field_0d8 = 0x23;
            }
        }
        p->field_058 = p->field_0d8;
    }
}

/* 0x419100: once per tick: volume and panning of each sound channel from the players' places, start, stop and echo them */
void fn_419100(void)
{
    int i, p, dx, dy, v, vol, pan, freq, dur, t;

    if (!byte_44c618)
        return;
    for (i = 0; i < 32; i++) {
        SoundChanFull *c = &sound_channels_base[i];

        if (!c->active)
            continue;
        if (c->field_00 == 0) {
            vol = c->volume;
            pan = 32;
        } else {
            pan = 0;
            vol = 0;
            for (p = 0; p < dword_4daba4; p++) {
                dx = (c->field_00 - players[p].x) / 0x80000;
                dy = (c->field_04 - players[p].y) / 0x80000;
                v = dx * dx + dy * dy;
                if (v > 16)
                    v = c->volume - v / 16;
                else
                    v = c->volume;
                if (v > vol)
                    vol = v;
                if (v > 0) {
                    v = vol * dx / 128;
                    if (v < -31)
                        v = -31;
                    else if (v > 31)
                        v = 31;
                    pan += v;
                }
            }
            if (pan < -32)
                pan = 0;
            else if (pan > 32)
                pan = 64;
            else
                pan += 32;
        }
        if (vol > 63)
            vol = 63;
        else if (vol < 0)
            vol = 0;
        freq = c->field_10;
        if (freq == 0)
            freq = -1;
        dur = c->field_04 > level_4d82e0.snd_far_y ? 20 : level_4d82e0.snd_steal;
        switch (c->active) {
        case 6:
            if (vol < 4) {
                c->active = 0;
                break;
            }
            c->sample = sound_425da0(sounds_loaded[c->field_0c], freq, vol, pan, 0);
            c->active = 7;
            break;
        case 1:
            if (vol < 4) {
                c->active = 0;
                break;
            }
            c->sample = sound_425da0(sounds_loaded[c->field_0c], freq, vol, pan, 0);
            c->active = 2;
            break;
        case 5:
            if (vol < 4) {
                c->active = 0;
                break;
            }
            c->sample = sound_425da0(sounds_loaded[c->field_0c], freq, vol, 63 - pan, 0);
            c->active = 2;
            break;
        case 7:
            sound_425e30(c->sample, freq, vol, pan);
            c->active = 8;
            break;
        case 8:
            sound_425e60(c->sample);
            c->active = 0;
            break;
        case 3:
            sound_425e60(c->sample);
            c->active = 0;
            break;
        case 4:
            if (vol < 4) {
                c->active = 0;
                break;
            }
            c->sample = sound_425da0(sounds_loaded[c->field_0c], freq, vol, pan, 0);
            c->active = 9;
            c->field_18 = game_ticks & 0xff;
            break;
        case 9:
            t = (game_ticks & 0xff) - c->field_18;
            if (t < 0)
                t += 256;
            if (t > dur) {
                fn_419070(i, 2);
                if (dur / 2 > 0) {
                    c->active = 10;
                    c->field_18 = game_ticks & 0xff;
                } else {
                    c->active = 2;
                }
            }
            break;
        case 10:
            t = (game_ticks & 0xff) - c->field_18;
            if (t < 0)
                t += 256;
            if (t > dur / 2) {
                fn_419070(i, 4);
                if (dur / 4 > 0) {
                    c->active = 11;
                    c->field_18 = game_ticks & 0xff;
                } else {
                    c->active = 2;
                }
            }
            break;
        case 11:
            t = (game_ticks & 0xff) - c->field_18;
            if (t < 0)
                t += 256;
            if (t > dur / 4) {
                fn_419070(i, 8);
                c->active = 2;
            }
            break;
        case 2:
            break;
        default:
            c->active = 0;
            break;
        }
    }
}

/* 0x4115a0: draw all layers into s in software, last one first, and after each the sprites that lie on it
 *
 * differs: 299 rows: same structure, other registers and spills */
void fn_4115a0(SurfaceWrap *s)
{
    char *d, *dst;
    int x, i, y;
    int *word, *mask, *m, *w;

    for (i = 7; i >= 0;) {
        y = layer_offy_46edc0[i];
        word = layer_grid_46ef40[i][0];
        x = layer_offx_46ede0[i];
        mask = layer_masks_4710a0[i][0];
        dst = x + vp_rect_471090.left + (char *)s->pixels + pitch_4526f8 * (y + vp_rect_471090.top);
        if (layer_vis_46eda8[i]) {
            if (layer_tex_flag_46ef28[i] && flag_44ae94) {
                fn_40c9a0(7, vp_cur_4526f4);
            } else {
                if (y < 0) {
                    int yo = -y;
                    mask = layer_masks_4710a0[i][0];
                    word = layer_grid_46ef40[i][0];
                    if (y > -32) {
                        d = dst + yo * pitch_4526f8;
                        if (x < 0) {
                            fn_411960(word, mask, d, -1, yo, -1, -x, x);
                            x += 128;
                            mask += 4;
                            word++;
                            d += 128;
                        }
                        while (x <= vp_w_m128_46ee80) {
                            fn_411960(word, mask, d, -1, yo, 0, 0, 0);
                            mask += 4;
                            word++;
                            x += 128;
                            d += 128;
                        }
                        if (x < vp_w_471080)
                            fn_411960(word, mask, d, -1, yo, 1, vp_w_471080 - x, x);
                    }
                    dst += pitch32_4526f0;
                    word = layer_grid_46ef40[i][1];
                    y += 32;
                    mask = layer_masks_4710a0[i][1];
                }
                while (y <= vp_h_m32_46ee00) {
                    w = word;
                    m = mask;
                    x = layer_offx_46ede0[i];
                    d = dst;
                    if (x < 0) {
                        fn_411960(w, m, d, 0, 0, -1, -x, x);
                        x += 128;
                        w++;
                        m += 4;
                        d += 128;
                    }
                    while (x <= vp_w_m128_46ee80) {
                        fn_411960(w, m, d, 0, 0, 0, 0, 0);
                        w++;
                        m += 4;
                        x += 128;
                        d += 128;
                    }
                    if (x < vp_w_471080)
                        fn_411960(w, m, d, 0, 0, 1, vp_w_471080 - x, x);
                    dst += pitch32_4526f0;
                    word += 8;
                    mask += 32;
                    y += 32;
                }
                if (y < vp_h_470f70) {
                    int h = vp_h_470f70 - y;
                    w = word;
                    m = mask;
                    x = layer_offx_46ede0[i];
                    if (x < 0) {
                        fn_411960(w, m, dst, 1, h, -1, -x, x);
                        x += 128;
                        w++;
                        m += 4;
                        dst += 128;
                    }
                    while (x <= vp_w_m128_46ee80) {
                        fn_411960(w, m, dst, 1, h, 0, 0, 0);
                        m += 4;
                        dst += 128;
                        w++;
                        x += 128;
                    }
                    if (x < vp_w_471080)
                        fn_411960(w, m, dst, 1, h, 1, vp_w_471080 - x, x);
                }
            }
        }
        fn_40e3f0(i--, vp_cur_4526f4);
    }
}

/* 0x426960: list the video modes that fit want (all of them without one) into out, at most max; returns how many */
int fn_426960(VideoMode38 *want, VideoMode38 *out, int max)
{
    enum_video_modes_inline(fnptr_4548d0);
    if (want) {
        VideoMode38 *m = modes_4548e4;
        int n = 0, i;

        for (i = 0; i < mode_cnt_4548e8; i++, m++) {
            if (!max)
                break;
            switch (want->kind) {
            case 0:
                break;
            case 1:
                if (m->kind != 4)
                    continue;
                break;
            case 2:
                if (m->kind != 5)
                    continue;
                break;
            default:
                if (m->kind != want->kind)
                    continue;
                break;
            }
            if (want->flag_1d == 1 && !m->flag_1d)
                continue;
            if (want->width && want->width != m->width)
                continue;
            if (want->height && want->height != m->height)
                continue;
            if (want->bpp && want->bpp != m->bpp)
                continue;
            if (want->has_masks && (want->r_mask != m->r_mask || want->g_mask != m->g_mask || want->b_mask != m->b_mask))
                continue;
            out[0] = *m;
            n++;
            out++;
            max--;
        }
        return n;
    } else {
        int n = max < mode_cnt_4548e8 ? max : mode_cnt_4548e8;

        fnptr_44b860(out, modes_4548e4, n * sizeof(VideoMode38));
        return n;
    }
}

typedef struct DibInfo {
    BITMAPINFOHEADER h;
    union {
        RGBQUAD rgb[256];
        unsigned short index[256];
        unsigned int mask[3];
    } u;
} DibInfo;

extern DibInfo dib_453cd8;              /* 0x453cd8 */
extern HBITMAP gdi_bmp_454944;          /* 0x454944 */

static __inline void surf_link_in(SurfaceWrap *s)
{
    if (list_4548f8) {
        list_4548f8->prev = (ListNode *)s;
        s->next = (SurfaceWrap *)list_4548f8;
    }
    list_4548f8 = (ListNode *)s;
}

/* 0x429c40: set up video mode m on GDI: one DIB section that holds all buffers, and a surface for each
 *
 * differs: 6 rows: one load in the index loop stands elsewhere, and an add in the surfaces loop is scheduled later */
void fn_429c40(VideoMode38 *m)
{
    int i;
    unsigned int pitch, size;
    int usage = 0;
    char *bits = 0;

    memset(&dib_453cd8.h, 0, sizeof(BITMAPINFOHEADER));
    dib_453cd8.h.biSize = sizeof(BITMAPINFOHEADER);
    dib_453cd8.h.biWidth = (m->width + 3) & ~3;
    dib_453cd8.h.biHeight = -(m->flag_1f * m->height);
    dib_453cd8.h.biPlanes = 1;
    dib_453cd8.h.biBitCount = m->bpp;
    dib_453cd8.h.biCompression = 0;
    pitch = (unsigned int)(((m->width + 3) & ~3) * m->bpp) >> 3;
    size = pitch * m->height;
    if (m->bpp == 8) {
        if (GetDeviceCaps(hdc_453b64, BITSPIXEL) == 8) {
            unsigned short *q = dib_453cd8.u.index;

            usage = DIB_PAL_COLORS;
            for (i = 0; i < 256; i++)
                *q++ = i;
        } else {
            RGBQUAD *q = dib_453cd8.u.rgb;
            for (i = 0; i < 256; q++, i++) {
                (*q).rgbRed = dd_pal_entries_44c91c[i].peRed;
                (*q).rgbGreen = dd_pal_entries_44c91c[i].peGreen;
                (*q).rgbReserved = 0;
                (*q).rgbBlue = dd_pal_entries_44c91c[i].peBlue;
            }
        }
    } else if (m->bpp > 8) {
        unsigned int masks[2][3] = { { 0xf800, 0x7e0, 0x1f }, { 0xff0000, 0xff00, 0xff } };
        unsigned char k = (m->bpp >> 4) - 1;
        dd_fmt_44c8c4.flags = 1;
        dib_453cd8.h.biCompression = BI_BITFIELDS;
        dd_fmt_44c8c4.r_mask = masks[k][0];
        dd_fmt_44c8c4.g_mask = masks[k][1];
        dd_fmt_44c8c4.b_mask = masks[k][2];
        dib_453cd8.u.mask[0] = dd_fmt_44c8c4.r_mask;
        dib_453cd8.u.mask[1] = dd_fmt_44c8c4.g_mask;
        dib_453cd8.u.mask[2] = dd_fmt_44c8c4.b_mask;
    }
    if (gdi_dc_45494c)
        DeleteDC(gdi_dc_45494c);
    gdi_dc_45494c = CreateCompatibleDC(0);
    if (m->bpp == 8) {
        if (!gdi_pal_454948)
            gdi_pal_454948 = CreatePalette(&log_pal_44c918);
        SelectPalette(gdi_dc_45494c, gdi_pal_454948, 0);
        RealizePalette(gdi_dc_45494c);
    }
    gdi_bmp_454944 = CreateDIBSection(gdi_dc_45494c, (BITMAPINFO *)&dib_453cd8, usage, (void **)&bits, 0, 0);
    if (!gdi_bmp_454944)
        error_dialog("Could not create DIBSection");
    memset(bits, 0, size * m->flag_1f);
    SelectObject(gdi_dc_45494c, gdi_bmp_454944);
    for (i = 0; i < m->flag_1f; i++) {
        SurfaceWrap **s = (SurfaceWrap **)&surfaces_454910[i];
        *s = mem_alloc_zero(sizeof(SurfaceWrap));
        fnptr_44b860(*s, m, 0x1c);
        (*s)->mem_type = 3;
        (*s)->pixels = 0;
        (*s)->pitch = 0;
        (*s)->kind = 4;
        (*s)->ddsurf = bits + i * size;
        (*s)->sw_pitch = pitch;
        surf_link_in(*s);
    }
    surface_454900 = mem_alloc_zero(sizeof(SurfaceWrap));
    fnptr_44b860(surface_454900, m, 0x1c);
    surface_454900->mem_type = 1;
    surface_454900->pixels = 0;
    surface_454900->pitch = 0;
    surface_454900->kind = 4;
    surface_454900->ddsurf = (void *)0xdeadbeaf;
    surf_link_in(surface_454900);
    val_4db240 = 0;
    fn_ptr_4db244 = fn_429fc0;
    fn_ptr_4db248 = 0;
    val_4db254 = 0;
    fn_ptr_4db24c = 0;
    val_4db250 = 0;
    fnptr_453cd4 = (int (*)(void))fn_429b50;
}

#define SEG16(x, y) (((unsigned short *)(p + (y) * dword_4db260))[x] = 0xffff)
#define SEG8(x, y) (p[(y) * dword_4db260 + (x)] = 15)

/* 0x40db00: write digits and a few letters as seven-segment figures of 5 by 7 pixels */
void text_draw_40db00(int x, int y, const char *s)
{
    int seg;
    char *p;
    int px;
    const unsigned char *c;

    if (!*s)
        return;
    c = (const unsigned char *)s;
    px = x;
    do {
        p = (char *)dword_4db264 + y * dword_4db260 + (px << val_4db220);
        seg = 0;
        switch (*c) {
        case '0': seg = 0x7d; break;
        case '1': seg = 0x50; break;
        case '2': seg = 0x37; break;
        case '3': seg = 0x57; break;
        case '4': seg = 0x5a; break;
        case '6': seg = 0x6f; break;
        case '7': seg = 0x51; break;
        case '8': seg = 0x7f; break;
        case '9': seg = 0x5f; break;
        case 'F': seg = 0x2b; break;
        case 'P': seg = 0x3b; break;
        case '5':
        case 'S': seg = 0x4f; break;
        case 'U': seg = 0x7c; break;
        case 'D': seg = 0x76; break;
        case 'L': seg = 0x2c; break;
        case 'R': seg = 0x7b; break;
        case '-': seg = 2; break;
        case '.':
            if (dword_4db224 == 16)
                SEG16(2, 6);
            else
                SEG8(2, 6);
        default:
            seg = 0;
            break;
        }
        if (dword_4db224 == 16) {
            if (seg & 1) {
                SEG16(3, 0);
                SEG16(2, 0);
                SEG16(1, 0);
            }
            if (seg & 2) {
                SEG16(3, 3);
                SEG16(2, 3);
                SEG16(1, 3);
            }
            if (seg & 4) {
                SEG16(3, 6);
                SEG16(2, 6);
                SEG16(1, 6);
            }
            if (seg & 8) {
                SEG16(0, 2);
                SEG16(0, 1);
            }
            if (seg & 0x10) {
                SEG16(4, 2);
                SEG16(4, 1);
            }
            if (seg & 0x20) {
                SEG16(0, 5);
                SEG16(0, 4);
            }
            if (seg & 0x40) {
                SEG16(4, 5);
                SEG16(4, 4);
            }
        } else {
            if (seg & 1) {
                SEG8(3, 0);
                SEG8(2, 0);
                SEG8(1, 0);
            }
            if (seg & 2) {
                SEG8(3, 3);
                SEG8(2, 3);
                SEG8(1, 3);
            }
            if (seg & 4) {
                SEG8(3, 6);
                SEG8(2, 6);
                SEG8(1, 6);
            }
            if (seg & 8) {
                SEG8(0, 2);
                SEG8(0, 1);
            }
            if (seg & 0x10) {
                SEG8(4, 2);
                SEG8(4, 1);
            }
            if (seg & 0x20) {
                SEG8(0, 5);
                SEG8(0, 4);
            }
            if (seg & 0x40) {
                SEG8(4, 5);
                SEG8(4, 4);
            }
        }
        px += 6;
        c++;
    } while (*c);
}

/* 0x40beb0: draw what lies over player n's view: items, lives, scores, the clock figures and the energy bar
 *
 * differs: 8 rows: registers in one frame draw (screen_width - 50) */
void fn_40beb0(int n)
{
    char text[80];
    Player *p = &players[n];
    int font, f, t;
    int w;

    p->field_12c = fade_tick_4c57c0;
    font = anim_sets[9] + 1;
    fn_40e800(20, screen_height - 30, 1, 0, anims[anim_sets[16] + 1].frames[((unsigned int)game_ticks >> 3) % anims[anim_sets[16] + 1].count]);
    if (p->field_118 <= 0)
        strcpy(text, "X 0");
    else
        sprintf(text, "X %i", p->field_118);
    fn_41aa50(40, screen_height - 30, text, font);
    t = (unsigned int)game_ticks >> 2;
    f = anims[anim_sets[16] + 2].frames[t % anims[anim_sets[16] + 2].count];
    fn_40e800(frames_481f80[f].pad_08 + screen_width - 100, screen_height - 50, 1, 0, f);
    if (p->field_144 <= 0)
        strcpy(text, "X 0");
    else
        sprintf(text, "X %i", p->field_144);
    fn_41aa50(screen_width - 60, screen_height - 30, text, font);
    if (!dword_4c1408) {
        fn_40e800(50, 30, 1, 0, anims[anim_sets[5] + 5].frames[0]);
        fn_40e800(50, 30, 1, 0, anims[anim_sets[5] + 6].frames[p->field_140 / 10]);
        fn_40e800(50, 30, 1, 0, anims[anim_sets[5] + 7].frames[p->field_140 % 10]);
        w = screen_width;
        fn_40e800(w - 50, 30, 1, 0, anims[anim_sets[5]].frames[0]);
        fn_40e800(screen_width - 50, 30, 1, 0, anims[anim_sets[5] + 1].frames[p->batteries / 10]);
        fn_40e800(screen_width - 50, 30, 1, 0, anims[anim_sets[5] + 2].frames[p->batteries % 10]);
    }
    fn_40e800(screen_width / 2, 30, 1, 0, anims[anim_sets[5] + 3].frames[0]);
    if (p->field_060 > 0) {
        int save;
        int x;

        f = anims[anim_sets[5] + 4].frames[0];
        save = screen_width;
        x = frames_481f80[f].pad_08 + screen_width / 2;
        screen_width = frames_481f80[f].width * p->field_060 / 7000 + x;
        ((void (*)(void *, int, int))fnptr_46ed90)(frames_481f80[f].data, x, frames_481f80[f].field_0a + 30);
        screen_width = save;
    }
    if (fps_on_4c542c)
        fps_draw();
}

/* 0x4178a0: draw the particles, seen from player n
 *
 * differs: 16 rows: registers for kind and one frame number. The loop over &slots[i] ends on the pointer as in the game; a kept
 * pointer that is stepped had 13 rows but ends on i */
void fn_4178a0(int n)
{
    int i, x, y;
    Player *p = &players[n];
    unsigned char *q;

    slots_drawn_452840 = 1;
    for (i = 0; i < 512; i++) {
        Slot *s = &slots[i];
        int kind;

        kind = s->used;
        if (!s->used)
            continue;
        x = (s->x - p->view_x) / 65536;
        y = (s->y - p->view_y) / 65536;
        if (kind >= 0x40) {
            if (x >= -64 && y >= -128 && x < screen_width + 48 && y < screen_height + 48) {
                tile_draw_quarter(x, y, s->pad_10, s->field_17);
                s->field_16++;
            }
        } else if (kind == 6) {
            if (y >= 0 && x >= -64 && x <= screen_width) {
                fn_41aa50(x, y, &s->field_17, anim_sets[9] + 1);
                s->field_16++;
            }
        } else if (kind == 5) {
            if (x >= -16 && y >= -16 && x < screen_width + 16 && y < screen_height + 16) {
                fn_40e800(x, y, 1, 0, anims[anim_sets[13] + 61].frames[((unsigned int)(game_ticks + i) >> 2) % kind]);
                s->field_16++;
            }
        } else if (kind == 9) {
            if (x >= -16 && y >= -16 && x < screen_width + 16 && y < screen_height + 16) {
                fn_40e800(x, y, 1, 0, anims[anim_sets[23]].frames[s->field_17]);
                s->field_16++;
            }
        } else if (kind == 7) {
            int a = anim_sets[8];
            if (s->field_19)
                a++;
            fn_40e800(x, y, 1, 0, anims[a].frames[s->field_17]);
            s->field_16++;
        } else if (kind == 8) {
            fn_40e800(x, y, 1, 0, anims[anim_sets[24]].frames[s->field_18]);
            s->field_16++;
        } else if ((unsigned int)x < (unsigned int)(screen_width - 4) && (unsigned int)y < (unsigned int)(screen_height - 3)) {
            s->field_16++;
            if (dword_4db224 == 8)
                q = (unsigned char *)(y * dword_4db260 + x + dword_4db264);
            else
                q = (unsigned char *)(y * dword_4db260 + dword_4db264 + x * 2);
            if (kind == 1) {
                if (s->field_15 == 0) {
                    q[0] = ((unsigned char *)&s->field_17)[0];
                } else if (s->field_15 == 1) {
                    q[0] = ((unsigned char *)&s->field_17)[0];
                    if (((unsigned char *)&s->field_17)[1])
                        q[1] = ((unsigned char *)&s->field_17)[1];
                    q += dword_4db260;
                    if (((unsigned char *)&s->field_17)[2])
                        q[0] = ((unsigned char *)&s->field_17)[2];
                    if (((unsigned char *)&s->field_17)[3])
                        q[1] = ((unsigned char *)&s->field_17)[3];
                } else {
                    q[0] = ((unsigned char *)&s->field_17)[0];
                    if (((unsigned char *)&s->field_17)[1])
                        q[1] = ((unsigned char *)&s->field_17)[1];
                    if (((unsigned char *)&s->field_17)[2])
                        q[2] = ((unsigned char *)&s->field_17)[2];
                    q += dword_4db260;
                    if (((unsigned char *)&s->field_17)[3])
                        q[0] = ((unsigned char *)&s->field_17)[3];
                    if (((unsigned char *)&s->field_17)[4])
                        q[1] = ((unsigned char *)&s->field_17)[4];
                    if (((unsigned char *)&s->field_17)[5])
                        q[2] = ((unsigned char *)&s->field_17)[5];
                    q += dword_4db260;
                    if (((unsigned char *)&s->field_17)[6])
                        q[0] = ((unsigned char *)&s->field_17)[6];
                    if (((unsigned char *)&s->field_17)[7])
                        q[1] = ((unsigned char *)&s->field_17)[7];
                    if (((unsigned char *)&s->field_17)[8])
                        q[2] = ((unsigned char *)&s->field_17)[8];
                }
            } else if (kind == 2) {
                fn_417810(x, y, s->field_15, s->field_17);
            } else if (kind == 3) {
                fn_417700(x, y, s->field_15, 0xee);
            } else if (kind == 4) {
                int dx;
                q[0] = s->field_17;
                dx = rnd() & 1;
                q += rnd() & 1 ? 0 : dword_4db260;
                q[dx] = s->field_17;
            }
        }
    }
}

#define BLIT(fn, e, y) ((void (*)(void *, int, int))fn)(frames_481f80[(e)->frame].data, (e)->x, y)
#define BLIT4(fn, e) ((void (*)(void *, int, int, int))fn)(frames_481f80[(e)->frame].data, (e)->x, (e)->y, (e)->field_0a)
#define MIRRORED(e) ((char)(e)->field_0b < 0)

/* 0x40e3f0: draw the queued sprites that lie on this layer; on layer 3 the water, shadows and particles too */
void fn_40e3f0(int layer, int player)
{
    int i;
    DrawEnt *e;

    if (!table_452218[layer] || !table_452218_count)
        return;
    if (table_452218_count >= 256)
        table_452218_count = 256;
    if (layer == 3) {
        for (i = 0; i < table_452218_count; i++) {
            e = &draw_ents_4b0120[i];
            if (e->field_0c == 4) {
                fn_41ad70(e->x, e->y, e->frame, 0);
            } else if (e->field_0c == 10) {
                if (MIRRORED(e))
                    BLIT(fnptr_46ed84, e, e->y);
                else
                    BLIT(fnptr_46ed90, e, e->y);
            }
        }
    }
    for (i = 0; i < table_452218_count; i++) {
        e = &draw_ents_4b0120[i];
        if (e->layer != layer)
            continue;
        switch (e->field_0c) {
        case 0:
            if (MIRRORED(e))
                BLIT(fnptr_46ed84, e, e->y);
            else
                BLIT(fnptr_46ed90, e, e->y);
            break;
        case 1:
            if (MIRRORED(e))
                BLIT(fnptr_46ed8c, e, e->y);
            else
                BLIT(fnptr_46ed9c, e, e->y);
            break;
        case 2:
            if (MIRRORED(e))
                BLIT4(fnptr_46ed94, e);
            else
                BLIT4(fnptr_46ed88, e);
            break;
        case 5:
            if (MIRRORED(e))
                BLIT4(fnptr_46eda4, e);
            else
                BLIT4(fnptr_46ed98, e);
            break;
        case 3:
            fn_4187f0(i);
            break;
        case 8: {
            int h = screen_height;
            int base = dword_4db264;
            int t = e->y + e->field_0a;

            if (t < screen_height) {
                if (t >= 0) {
                    dword_4db264 = t * dword_4db260 + base;
                    screen_height -= t;
                } else {
                    t = 0;
                }
                if (MIRRORED(e))
                    BLIT(fnptr_46ed84, e, e->y - t);
                else
                    BLIT(fnptr_46ed90, e, e->y - t);
                dword_4db264 = base;
                screen_height = h;
            }
            break;
        }
        }
    }
    if (layer == 3) {
        for (i = 0; i < table_452218_count; i++) {
            e = &draw_ents_4b0120[i];
            if (e->field_0c == 9) {
                if (MIRRORED(e))
                    BLIT(fnptr_46ed84, e, e->y);
                else
                    BLIT(fnptr_46ed90, e, e->y);
            }
        }
        fn_4178a0(player);
        for (i = 0; i < table_452218_count; i++) {
            e = &draw_ents_4b0120[i];
            if (e->field_0c == 4)
                fn_41ad70(e->x, e->y, e->frame, 1);
        }
    }
}

static __inline unsigned char unlock_in(SurfaceWrap *s)
{
    if (!s) {
        if (!dword_4db264)
            return 0;
        fn_427a80(surfaces_454910[0]);
        dword_4db264 = 0;
        dword_4db260 = 0;
        return 1;
    }
    if (!s->pixels)
        return 0;
    if (s->kind == 5)
        ddraw_check(((int (__stdcall **)(void *, void *))(*(void ***)s->ddsurf))[32](s->ddsurf, s->pixels));
    s->pixels = 0;
    s->pitch = 0;
    return 1;
}

static __inline void surf_free_in(SurfaceWrap *s)
{
    if (!s || !s->kind)
        return;
    if (s->pixels) {
        if (s->kind == 5)
            fn_4296e0(s);
        s->pixels = 0;
        s->pitch = 0;
    }
    switch (s->kind) {
    case 4:
        break;
    case 5:
        fn_429310(s);
        break;
    }
    if (s->extra_buf)
        mem_release(s->extra_buf);
    list_remove_4548f8((ListNode *)s);
    memset(s, 0, sizeof(SurfaceWrap));
    mem_release(s);
}

static __inline void surf_free2_in(SurfaceWrap *s)
{
    int *kind = &s->kind;

    if (!s || !*kind)
        return;
    if (s->pixels)
        fn_427a80(s);
    switch (*kind) {
    case 4:
        break;
    case 5:
        ddraw_check(((int (__stdcall **)(void *))(*(void ***)s->ddsurf))[2](s->ddsurf));
        break;
    }
    if (s->extra_buf)
        mem_release(s->extra_buf);
    list_remove_4548f8((ListNode *)s);
    memset(s, 0, sizeof(SurfaceWrap));
    mem_release(s);
}

/* 0x427f60: close the display: free all surfaces and give the screen back (not when it is only resized)
 *
 * differs: 6 rows: kind is read through a kept pointer in the last release */
void __fastcall fn_427f60(unsigned char resize)
{
    unsigned int w;
    char text[128] = "VID: ";
    SurfaceWrap *s;
    unsigned int i;
    int kind;

    strcat(text, resize ? "Resizing display " : "Closing display ");
    if ((flags_4548e0 & 8) || !surface_454900)
        return;
    kind = surface_454900->kind;
    for (i = 0; i < 3; i++) {
        surf_free_in((SurfaceWrap *)surfaces_454910[i]);
        if ((&surface_454900)[i] && kind == 5) {
            unsigned int y;
            int off;
            int pitch;

            s = (&surface_454900)[i];
            if (!s) {
                if (dword_4db264)
                    continue;
                fn_427940(surfaces_454910[0]);
                dword_4db264 = (int)((SurfaceWrap *)surfaces_454910[0])->pixels;
                dword_4db260 = ((SurfaceWrap *)surfaces_454910[0])->pitch;
            } else {
                if (s->pixels)
                    continue;
                if (s->kind == 5) {
                    if (!fn_429610(s))
                        continue;
                } else {
                    s->pixels = s->ddsurf;
                    s->pitch = s->sw_pitch;
                }
            }
            s = surface_454900;
            w = ((unsigned int)s->width * s->bpp) >> 3;
            pitch = (&surface_454900)[i]->pitch;
            for (y = 0; y < (unsigned int)surface_454900->height; y++)
                memset((char *)(&surface_454900)[i]->pixels + y * pitch, 0, w);
            unlock_in((&surface_454900)[i]);
        }
    }
    surf_free2_in(surface_454900);
    for (i = 0; i < 3; i++) {
        (&surface_454900)[i] = 0;
        surfaces_454910[i] = 0;
    }
    flags_4548e0 |= 8;
    switch (kind) {
    case 5:
        strcat(text, "(DirectDraw)");
        log_printf(text);
        if (!resize && !flag_454920) {
            ((int (__stdcall **) (void *, HWND, int))*(void ***)ddraw_454934)[20](ddraw_454934, main_window, 8);
            ((int (__stdcall **) (void *))*(void ***)ddraw_454934)[10](ddraw_454934);
        }
        if (ddclip_45493c) {
            ((int (__stdcall **) (void *))*(void ***)ddclip_45493c)[2](ddclip_45493c);
            ddclip_45493c = 0;
        }
        if (ddpal_454938) {
            ((int (__stdcall **) (void *))*(void ***)ddpal_454938)[2](ddpal_454938);
            ddpal_454938 = 0;
        }
        break;
    case 4:
        strcat(text, "(DIBSection)");
        log_printf(text);
        if (gdi_bmp_454944) {
            DeleteObject(gdi_bmp_454944);
            if (gdi_pal_454948)
                DeleteObject(gdi_pal_454948);
            if (gdi_dc_45494c)
                DeleteDC(gdi_dc_45494c);
            gdi_bmp_454944 = 0;
            gdi_pal_454948 = 0;
            gdi_dc_45494c = 0;
        }
        break;
    }
    flags_4548e0 &= ~8;
}

extern const char *cheat_words_44a9b8[12]; /* 0x44a9b8 */

/* 0x40f570: the keys of a running level (pause, escape, F1, tab, F12) and the typed cheat words
 *
 * differs: 41 rows: the typed letter is in eax and spilled in the game, in edx here */
void fn_40f570(int n)
{
    int key, c, i, k;

    key = (unsigned short)key2_queue_pop();
    fn_40f2a0(n);
    if (keys_4db2c0[VK_PAUSE]) {
        if (!pause_held_45227c) {
            dword_4d58e4 = !dword_4d58e4;
            pause_held_45227c = 1;
        }
    } else if (pause_held_45227c) {
        pause_held_45227c = 0;
        dword_4d58e4 = !dword_4d58e4;
    }
    if (key == VK_ESCAPE)
        dword_4daba0 = 1;
    else if (key == VK_F1)
        flag_4d7ec0 = 1;
    else if (key == VK_TAB)
        fps_on_4c542c = !fps_on_4c542c;
    else if (key == VK_F12)
        dword_4c1404 = 1;
    c = key_queue_pop();
    if (cheat_len_4af540 <= 1) {
        if (c == 'h') {
            cheat_buf_4af520[cheat_len_4af540] = key;
            cheat_len_4af540++;
            cheat_buf_4af520[cheat_len_4af540] = 0;
        } else if (c >= 'a' && c <= 'z') {
            cheat_len_4af540 = 0;
            memset(cheat_buf_4af520, 0, 32);
        } else if (key == VK_BACK && cheat_len_4af540 > 0) {
            cheat_len_4af540--;
            cheat_buf_4af520[cheat_len_4af540] = 0;
        }
        return;
    }
    if (key == VK_SPACE || key == VK_RETURN) {
        cheat_len_4af540 = 0;
        memset(cheat_buf_4af520, 0, 32);
    } else if (key == VK_BACK) {
        cheat_len_4af540--;
        cheat_buf_4af520[cheat_len_4af540] = 0;
    }
    if (c < 'a' || c > 'z')
        return;
    if (c == 'h' && cheat_buf_4af520[cheat_len_4af540 - 1] == 'h') {
        memset(cheat_buf_4af520, 0, 32);
        cheat_buf_4af520[0] = 'h';
        cheat_buf_4af520[1] = 'h';
        cheat_len_4af540 = 2;
        return;
    }
    cheat_buf_4af520[cheat_len_4af540] = c;
    cheat_len_4af540++;
    cheat_buf_4af520[cheat_len_4af540] = 0;
    for (i = 0; i < 12; i++) {
        if (_stricmp(cheat_buf_4af520, cheat_words_44a9b8[i]) != 0)
            continue;
        players[0].cheats_used++;
        if (i == 0) {
            players[0].field_070 = !players[0].field_070;
        } else if (i == 1) {
            players[0].field_060 = -1;
        } else if (i == 2) {
            players[0].field_120 = players[0].field_120 > 0 ? 0 : 21000;
        } else if (i == 3) {
            dword_4daba8 = 6;
            strcpy(level_4d82e0.name, next_level_49f4b3);
        } else if (i == 4) {
            players[0].field_144 = 4;
        } else if (i == 5) {
            players[0].field_060 = 7000;
            if (players[0].field_118 < 0)
                players[0].field_118 = 0;
        } else if (i == 6) {
            players[0].field_140 = 15;
        } else if (i == 7) {
            for (k = 1; k < object_count; k++) {
                if (objects[k].behavior == obj_4056e0) {
                    if (near_player(objects[k].x, objects[k].y)) {
                        sound_play(objects[k].x, objects[k].y, 0x26, 100, 0);
                        fn_416850(k, 2);
                    }
                    object_free(k);
                }
            }
        } else if (i == 8) {
            for (k = 1; k < object_count; k++) {
                if (objects[k].behavior == obj_401f50 || objects[k].behavior == obj_404250) {
                    if (near_player(objects[k].x, objects[k].y)) {
                        sound_play(objects[k].x, objects[k].y, 0x26, 100, 0);
                        fn_416850(k, 2);
                    }
                    object_free(k);
                }
            }
        } else if (i == 9) {
            k = 0;
            memset(flags_4b11e0, 0xff, 256);
            for (; k < 256; k++)
                triggers_4d7dc0[k]++;
        } else if (i == 10) {
            players[0].field_1dc = !players[0].field_1dc;
        } else if (i == 11) {
            players[0].field_118++;
        }
        cheat_len_4af540 = 0;
        memset(cheat_buf_4af520, 0, 32);
    }
}

#pragma pack(push, 1)
typedef struct LevelFileHdr {           /* 0x52 bytes at the start of a .j2l file */
    char magic[8];                      /* 0x00 */
    char name[32];                      /* 0x08 */
    unsigned short version;             /* 0x28: 0x202 */
    int file_len;                       /* 0x2a */
    unsigned int crc;                   /* 0x2e: of the rest */
    int info_comp;                      /* 0x32 */
    int info_len;                       /* 0x36 */
    int events_comp;                    /* 0x3a */
    int events_len;                     /* 0x3e */
    int words_comp;                     /* 0x42 */
    int words_len;                      /* 0x46 */
    int map_comp;                       /* 0x4a */
    int map_len;                        /* 0x4e */
} LevelFileHdr;

#pragma pack(pop)

extern void fn_410cf0(void);            /* 0x410cf0 */
extern int memcmp(const void *, const void *, size_t);

/* 0x4106a0: load a level of len bytes: header, events, tile words, layer maps, animated tiles and its tileset; 0 or an error
 *
 * differs: 6 rows: the ping-pong copy starts from edi + 9 in the game, from the spilled offset here */
int fn_4106a0(File *f, char *path, int len)
{
    LevelFileHdr hdr;
    char title[128];
    unsigned short *map, *buf;
    int i, j, wait, total, count, err;
    unsigned int k, n;
    AnimDef *a;

    level_4d82e0.snd_far = level_4d82e0.snd_far_y = 0x7fffffff;
    memset(flags_4b11e0, 0, 256);
    memset(triggers_4d7dc0, 0, 256);
    level_4d82e0.won = 0;
    level_4d82e0.won_ticks = 0;
    level_4d82e0.field_34 = 0;
    sound_num_4a87c0 = 0;
    sound_bytes_4a87c4 = 0;
    file_read(f, &hdr, 8);
    fn_420420();
    if (memcmp(hdr.magic, level_magic_44ac74, 8) != 0)
        return -3;
    file_read(f, hdr.name, sizeof(hdr) - 8);
    if (hdr.version != 0x202) {
        log_printf("LEVEL: Level \"%s\" has version %u.%02x, not compatible with newest version %u.%02x", path, (unsigned char)(hdr.version >> 8), hdr.version & 0xff, 2, 2);
        return -4;
    }
    sprintf(title, "%s - %s", title_449ac4, hdr.name);
    window_set_title(title);
    if (hdr.file_len != len)
        return -5;
    if (hdr.crc != fn_410170(f, len - sizeof(hdr)))
        return -6;
    err = fn_410200(f, &level_info_49f440, hdr.info_len, hdr.info_comp);
    if (err)
        return err;
    level_4d82e0.field_4c = level_info_49f440.field_09;
    level_4d82e0.field_54 = level_4d82e0.field_50 = level_info_49f440.field_0a;
    level_4d82e0.split_vert = level_info_49f440.split_vert;
    level_4d82e0.field_58 = 1;
    fn_414f80();
    event_map_size_470f60 = hdr.events_len;
    event_map_rows = fn_42a830(0, layer3_h_470f4c * 4);
    event_map_rows[0] = fn_42a830(0, event_map_size_470f60);
    err = fn_410200(f, event_map_rows[0], hdr.events_len, hdr.events_comp);
    if (err)
        return err;
    for (i = 1; i < layer3_h_470f4c; i++)
        event_map_rows[i] = event_map_rows[i - 1] + layer3_w_46ef0c;
    layer_words = fn_42a830(0, hdr.words_len);
    dword_4a87c8 = hdr.words_len;
    err = fn_410200(f, layer_words, hdr.words_len, hdr.words_comp);
    if (err)
        return err;
    map = fn_42a830(0, hdr.map_len);
    err = fn_410200(f, map, hdr.map_len, hdr.map_comp);
    if (err)
        return err;
    for (i = 0; i < 8; i++) {
        int w = (int)(layer_tw_46ef00[i] + 3) >> 2;
        int h = layer_h_470f40[i];

        layer_46eec0[i] = (int)map;
        if (layer_vis_46eda8[i])
            map += h * w;
        layer_map_46ee60[i] = fn_42a830(0, h * 4);
        for (j = 0; j < h; j++)
            layer_map_46ee60[i][j] = j * w + (unsigned short *)layer_46eec0[i];
        fn_420420();
    }
    for (i = 0; i < level_info_49f440.anim_count; i++) {
        n = level_info_49f440.anim[i].wait_random ? 4 : 1;
        count = level_info_49f440.anim[i].count;
        buf = fn_42a9e0(0, 0x1000);
        total = 0;
        if (!(i & 0xf))
            fn_420420();
        for (k = 0; k < n; k++) {
            AnimDef *q = &level_info_49f440.anim[i];

            j = ((rnd() & 0x7fff) - 0x3fff) * level_info_49f440.anim[i].wait_random / 0x4000;
            if (j + q->wait < 0)
                wait = 0;
            else
                wait = j + level_info_49f440.anim[i].wait;
            for (j = 0; j < count; j++, total++)
                buf[total] = level_info_49f440.anim[i].frames[j];
            if (level_info_49f440.anim[i].ping_pong) {
                for (j = 0; j < level_info_49f440.anim[i].turn_wait; j++, total++)
                    buf[total] = buf[total - 1];
                for (j = count - 1; j >= 0; j--, total++)
                    buf[total] = level_info_49f440.anim[i].frames[j];
            }
            for (j = 0; j < wait; j++) {
                buf[total] = buf[total - 1];
                total++;
            }
        }
        *(unsigned short **)level_info_49f440.anim[i].frames = buf;
        level_info_49f440.anim[i].count = total;
        fn_42aa40(0, total * 2);
    }
    err = fn_410410(level_info_49f440.tileset);
    if (err)
        return err;
    fn_4150c0();
    fn_411180();
    fn_410cf0();
    fn_410be0();
    return 0;
}

extern VideoMode38 video_mode_cur_44c8b8; /* 0x44c8b8 */

typedef struct SurfDesc {               /* the first 0x1c bytes of a SurfaceWrap or VideoMode38 */
    unsigned char mem_type;
    char pad_01[0x1b];
} SurfDesc;

static __inline unsigned char dd_open_in(VideoMode38 *m, unsigned char same)
{
    int i, level;
    SurfaceWrap **s;

    if (!same) {
        level = 0x11;
        if (!flag_4548d8)
            level = 0x13;
        if (!ddraw_check_in(((int (__stdcall **)(void *, HWND, int))(*(void ***)ddraw_454934))[20](ddraw_454934, main_window, level)))
            return 0;
    }
    if (!ddraw_check(((int (__stdcall **)(void *, int, int, int, int, int))(*(void ***)ddraw_454934))[21](ddraw_454934, m->width, m->height, m->bpp, 0, 0)))
        return 0;
    for (i = 0, s = &surface_454900; (int)s < (int)(&surface_454900 + 3); s++, i++) {
        if (i < m->flag_1e) {
            (*s) = mem_alloc_zero(sizeof(SurfaceWrap));
            fnptr_44b860((*s), m, 0x1c);
            (*s)->kind = 5;
            (*s)->mem_type = 1;
            (*s)->pixels = 0;
            (*s)->pitch = 0;
            (*s)->kind = 5;
        } else {
            (*s) = 0;
        }
    }
    fn_429190(surface_454900, m->flag_1e);
    list_push_4548f8((ListNode *)surface_454900);
    fn_429380(m);
    fn_4294d0();
    if (m->bpp > 8) {
        memset(pixfmt_453c98, 0, 32);
        pixfmt_453c98[0] = 32;
        ((int (__stdcall **)(void *, void *))(*(void ***)surface_454900->ddsurf))[21](surface_454900->ddsurf, pixfmt_453c98);
        video_mode_cur_44c8b8.has_masks = 1;
        video_mode_cur_44c8b8.r_mask = pixfmt_453c98[4];
        video_mode_cur_44c8b8.g_mask = pixfmt_453c98[5];
        video_mode_cur_44c8b8.b_mask = pixfmt_453c98[6];
    }
    fn_4298e0();
    fnptr_453cd4 = 0;
    return 1;
}

/* 0x427240: open the display in mode m; false when that fails */
unsigned char fn_427240(VideoMode *m)
{
    VideoMode38 v;
    SurfDesc desc;
    unsigned char same;
    int i;

    flags_4548e0 |= 4;
    if (!fn_426960((VideoMode38 *)m, &v, 1)) {
        flags_4548e0 &= ~4;
        return 0;
    }
    if (dword_4db264) {
        fn_427a80(surfaces_454910[0]);
        dword_4db264 = 0;
        dword_4db260 = 0;
    }
    same = (unsigned char)video_system == v.kind;
    if (((VideoMode38 *)m)->flag_1d == 0) {
        v.flag_1f = 1;
        if (v.kind == 5)
            v.flag_1e = 2;
        else if (v.kind == 4)
            v.flag_1e = 0;
    } else if (((VideoMode38 *)m)->flag_1d == 1) {
        v.flag_1e = ((VideoMode38 *)m)->flag_1e;
        v.flag_1f = ((VideoMode38 *)m)->flag_1f;
    }
    if (!byte_454950) {
        fn_42ded0();
        byte_454950 = 1;
    }
    screen_width = m->width;
    screen_height = m->height;
    dword_4db224 = m->bpp;
    val_4db220 = dword_4db224 >> 4;
    video_mode_default = *m;
    video_mode_cur_44c8b8 = v;
    fn_427f60(same);
    switch (v.kind) {
    case 4:
        fn_429c40(&v);
        fn_41fb80();
        fn_41dab0(0, 1);
        break;
    case 5:
        fn_41dab0(1, 1);
        if (!dd_open_in(&v, same)) {
            if (same) {
                if (ddclip_45493c) {
                    ((int (__stdcall **)(void *))(*(void ***)ddclip_45493c))[2](ddclip_45493c);
                    ddclip_45493c = 0;
                }
                if (ddpal_454938) {
                    ((int (__stdcall **)(void *))(*(void ***)ddpal_454938))[2](ddpal_454938);
                    ddpal_454938 = 0;
                }
            }
            flags_4548e0 &= ~4;
            return 0;
        }
        break;
    }
    fn_427640();
    if (v.kind != 4) {
        desc = *(SurfDesc *)&video_mode_cur_44c8b8;
        desc.mem_type = 3;
        for (i = 0; i < v.flag_1f; i++) {
            surfaces_454910[i] = (void *)fn_427b80(&desc, v.kind == 5);
            if (!surfaces_454910[i]) {
                flags_4548e0 &= ~4;
                return 0;
            }
        }
    }
    SetForegroundWindow(main_window);
    flags_4548e0 &= ~4;
    byte_4548dc = 1;
    return 1;
}

/* one row at a time: walk both bit masks, A and B each UP or DOWN */
#define NEXT_UP(p) *p++
#define NEXT_DOWN(p) *p--
#define BIT_UP(m, v, p) m <<= 1; if (!m) { m = 1; v = *p++; }
#define BIT_DOWN(m, v, p) m >>= 1; if (!m) { m = 0x80000000; v = *p--; }
#define COLLIDE_ROWS(A, B)                                                    \
    for (y = top; y < bottom; y++) {                                          \
        pa = (unsigned int *)fa->pad_14 + (ia >> 5);                          \
        pb = (unsigned int *)fb->pad_14 + (ib >> 5);                          \
        ma = 1 << (ia & 31);                                                  \
        mb = 1 << (ib & 31);                                                  \
        va = NEXT_##A(pa);                                                    \
        vb = NEXT_##B(pb);                                                    \
        x = w;                                                                \
        do {                                                                  \
            unsigned int hit = vb & mb;                                       \
            if ((va & ma) && hit) {                                           \
                if (++hits > 7)                                               \
                    return hits;                                              \
            }                                                                 \
            BIT_##A(ma, va, pa)                                               \
            BIT_##B(mb, vb, pb)                                               \
            x--;                                                              \
        } while (x > 0);                                                      \
        ia += aw;                                                             \
        ib += bw;                                                             \
    }

/* 0x407cc0: do the player's and the object's pictures overlap? The number of common pixels, up to 8
 *
 * differs: 215 rows: same steps, other registers and stack slots */
int fn_407cc0(Player *p, Object *o)
{
    Frame *fa, *fb;
    unsigned int hits = 0;
    int adir, bdir, ax, ay, bx, by, abottom, bbottom, top, bottom, y, x, w;
    unsigned int aw, ah, bw, bh, aleft, aright, bleft, bright, left, right;
    unsigned int ia, ib, ma, mb, va, vb;
    unsigned int *pa, *pb;

    if ((unsigned int)p->frame <= 0 || (unsigned int)p->frame >= 5000)
        return 0;
    if ((unsigned int)o->frame <= 0 || (unsigned int)o->frame >= 5000)
        return 0;
    fa = &frames_481f80[p->frame];
    fb = &frames_481f80[o->frame];
    ax = p->x / 65536;
    adir = p->field_045;
    ay = p->y / 65536 + fa->field_0a;
    aw = fa->width;
    ah = fa->height;
    bx = o->x / 65536;
    bw = fb->width;
    bdir = o->direction;
    by = o->y / 65536 + fb->field_0a;
    bh = fb->height;
    if (adir < 0) {
        ax -= fa->pad_08;
        aleft = ax - aw;
    } else {
        adir = 1;
        ax += fa->pad_08;
        aleft = ax;
    }
    if (bdir < 0) {
        bx -= fb->pad_08;
        bleft = bx - bw;
    } else {
        bdir = 1;
        bx += fb->pad_08;
        bleft = bx;
    }
    aright = aleft + aw;
    if (aright <= bleft)
        return 0;
    bright = bleft + bw;
    if (aleft >= bright)
        return 0;
    abottom = ay + ah;
    if (abottom <= by)
        return 0;
    bbottom = by + bh;
    if (ay >= bbottom)
        return 0;
    right = aright < bright ? aright : bright;
    top = ay > by ? ay : by;
    left = aleft > bleft ? aleft : bleft;
    bottom = abottom < bbottom ? abottom : bbottom;
    if (adir < 0)
        ia = (top - ay) * aw - left + ax;
    else
        ia = (top - ay) * aw - ax + left;
    if (bdir < 0)
        ib = (top - by) * bw - left + bx;
    else
        ib = (top - by) * bw - bx + left;
    if (adir > 0 && bdir > 0) {
        w = right - left;
        COLLIDE_ROWS(UP, UP);
    } else if (adir > 0 && bdir < 0) {
        w = right - left;
        COLLIDE_ROWS(UP, DOWN);
    } else if (adir < 0 && bdir > 0) {
        w = right - left;
        COLLIDE_ROWS(DOWN, UP);
    } else if (adir < 0 && bdir < 0) {
        w = right - left;
        COLLIDE_ROWS(DOWN, DOWN);
    }
    return hits;
}

/* 0x416ce0: what does this projectile hit? An object's index, -1 for the player (who loses energy), or 0 */
int fn_416ce0(Slot *s)
{
    Object it, pl;
    Object *o;
    int i;

    for (i = 1, o = objects + 1; i < object_count; i++, o++) {
        if (o->behavior == obj_water) {
            if (o->field_6c > 0 && s->x > o->x && s->x < (o->xspeed << 16) + o->x && s->y > o->y && s->y < (o->field_68 << 16) + o->y)
                return i;
        } else if (o->behavior && o->frame) {
            if (s->y >= (frames_481f80[o->frame].field_0a << 16) + o->y && s->y < ((frames_481f80[o->frame].height + frames_481f80[o->frame].field_0a) << 16) + o->y) {
                if (o->behavior == obj_405aa0) {
                    if (s->x >= o->x && s->x < (o->field_60 << 16) + o->x)
                        return i;
                } else if (o->direction >= 0) {
                    if (s->x >= (frames_481f80[o->frame].pad_08 << 16) + o->x && s->x < ((frames_481f80[o->frame].width + frames_481f80[o->frame].pad_08) << 16) + o->x)
                        return i;
                } else {
                    if (s->x >= o->x - (frames_481f80[o->frame].width + frames_481f80[o->frame].pad_08) * 65536 && s->x < o->x - (frames_481f80[o->frame].pad_08 << 16))
                        return i;
                }
            }
        }
    }
    pl.x = players[0].x;
    pl.y = players[0].y;
    pl.frame = players[0].frame;
    pl.direction = players[0].field_045;
    it.x = s->x;
    it.y = s->y;
    it.frame = anims[s->field_19 ? anim_sets[8] + 1 : anim_sets[8]].frames[s->field_17];
    it.direction = 1;
    if (fn_407cc0((Player *)&pl, &it)) {
        players[0].field_060 -= rain_rate;
        sound_play(s->x, s->y, 0x1f, 0x20, 0);
        fn_4162a0(s->x, s->y, 0);
        fn_4162a0(s->x, s->y, 0);
        fn_4161b0(s->x, s->y);
        fn_4161b0(s->x, s->y);
        fn_4161b0(s->x, s->y);
        return -1;
    }
    return 0;
}

typedef struct Span {                   /* 8 bytes: one of the slanted top rows of a translucent box */
    int x;
    int w;
} Span;

extern Span spans_46ec80[32];           /* 0x46ec80 */

extern int cache_hit_452830;            /* 0x452830 */
extern int menu_modes_452c70[64];       /* 0x452c70 */
extern unsigned char cursor_mode_44b8ac; /* 0x44b8ac: 0 hides the pointer over the window, 2 hides it in full screen */
extern unsigned char in_menu_453bb8;    /* 0x453bb8: a menu is open */
extern char *no_browser_449af4;         /* 0x449af4 */
extern unsigned char pause_key_453bec;  /* 0x453bec */
extern int mem_need_452e7c;             /* 0x452e7c: the size asked for */
extern char num_buf_453420[];           /* 0x453420 */
extern char cpu_detect_44b864;          /* 0x44b864: 0 when the check is switched off */
extern char has_fpu_453b5c;             /* 0x453b5c */
extern unsigned char cpu_family_44f2da; /* 0x44f2da */
extern unsigned char cpu_fpu_44f2db;    /* 0x44f2db: 0 none, 2 287, 3 387 */
extern char cpu_has_id_44f2dc;          /* 0x44f2dc */
extern unsigned char cpu_step_44f2dd;   /* 0x44f2dd */
extern unsigned char cpu_model_44f2de;  /* 0x44f2de */

/* 0x41ad70: tint the box of water object n at (x, y), the part above y or (below set) the part under it
 *
 * differs: 106 rows: y stays in memory in the game, in ebp here */
void fn_41ad70(int x, int y, int n, int below)
{
    int base = dword_4db264;
    int height = screen_height;
    unsigned char *top_lut = trans_lut_4c58e0[event_value_4dac4c];
    unsigned char *lut = trans_lut_4c58e0[event_value_4c5420];
    Object *o;
    unsigned char *row, *q;
    int w, h, right, k, i, phase, a, b, t, v, sx, sw;

    if (below) {
        if (y >= screen_height)
            goto done;
        if (y > 0) {
            screen_height -= y;
            dword_4db264 += y * dword_4db260;
            y = 0;
        }
    } else {
        if (y >= screen_height || y <= 0)
            goto done;
        screen_height = y;
    }
    y -= 16;
    if (y >= screen_height)
        goto done;
    o = &objects[n];
    w = o->xspeed;
    h = o->field_68 + 16;
    if (x > screen_width)
        goto done;
    right = x + w;
    if (right + 40 < 0)
        goto done;
    if (!(o->field_60 & 3)) {
        t = (o->yspeed << 16) - o->field_64;
        a = 31 - (t + o->y) / 65536;
        b = w - (t + o->y) / 0xcccc;
    }
    phase = o->field_60;
    for (i = 0; i < 32; i++) {
        v = 39 - i * 40 / 32;
        if (phase < 4)
            spans_46ec80[i].x = x + v;
        else
            spans_46ec80[i].x = x;
        if ((phase & 3) == 1)
            spans_46ec80[i].w = w - v;
        else if ((phase & 3) == 2)
            spans_46ec80[i].w = w;
        else if (i <= a)
            spans_46ec80[i].w = b;
        else
            spans_46ec80[i].w = w - v;
    }
    k = 0;
    if (y + h >= screen_height)
        h = screen_height - y;
    row = (unsigned char *)dword_4db264;
    if (y < 0)
        k = -y;
    else
        row += y * dword_4db260;
    for (; k < h; k++) {
        if (k < 32) {
            sx = spans_46ec80[k].x;
            sw = spans_46ec80[k].w;
            if (sx >= screen_width || sx + sw <= 0)
                continue;
            if (sx < 0) {
                sw += sx;
                sx = 0;
            }
            if (sx + sw > screen_width)
                sw = screen_width - sx;
            q = row + sx;
            do {
                *q = top_lut[*q];
                q++;
            } while (--sw);
            row += dword_4db260;
        } else {
            sx = x;
            sw = w;
            if (sx >= screen_width || right <= 0)
                break;
            if (sx < 0) {
                sw = right;
                sx = 0;
            }
            if (sx + sw > screen_width)
                sw = screen_width - sx;
            q = row + sx;
            do {
                *q = lut[*q];
                q++;
            } while (--sw);
            row += dword_4db260;
        }
    }
    done:
    dword_4db264 = base;
    screen_height = height;
}

extern void fn_41b680(void *, void *);  /* 0x41b680: unpack a picture */

/* 0x416850: break object n's picture up into flying pixels; kind 0 slow, 1 falling drops, 2 fast */
void fn_416850(int n, int kind)
{
    Object *o = &objects[n];
    Frame *f = &frames_481f80[o->frame];
    int i;
    int m;
    int y;
    unsigned char *q;
    int tries;
    int w;
    int size;
    Slot *s;
    int x;
    int left;
    int pos;
    unsigned char c;
    unsigned char *p;
    int col;
    unsigned char *buf;

    if (!f->data)
        return;
    w = f->width;
    size = f->height * w;
    buf = fn_42a9e0(0, size + 0x400);
    fn_41b680(f->data, buf);
    if (o->direction > 0)
        x = (f->pad_08 << 16) + o->x;
    else
        x = o->x - (f->pad_08 + f->width) * 65536;
    y = (f->field_0a << 16) + o->y;
    left = size >> 2;
    do {
        i = slots_advance();
        if (i >= 512)
            return;
        tries = 0;
        do {
            pos = rand() % size;
            c = buf[pos];
            if (++tries > 16)
                return;
        } while (!c);
        p = buf + pos;
        col = pos % w;
        *p = 0;
        if (o->direction < 0)
            col = w - col;
        s = &slots[i];
        s->x = (col << 16) + x;
        s->y = ((pos / w) << 16) + y;
        if (kind == 0) {
            s->vx = ((rnd() & 0x7fff) - 0x3fff) * 4;
            s->vy = (-0x4000 - (rnd() & 0x7fff)) * 4;
            s->used = 1;
        } else if (kind == 1) {
            s->vy = rnd() & 0x7fff;
            s->used = 2;
            s->field_15 = rnd() & 3;
            s->field_17 = 0x28;
            m = rnd() & 7;
            if ((unsigned char)m == kind)
                fn_416120(s->x, s->y - 0x10000, 3);
        } else if (kind == 2) {
            s->vx = ((rnd() & 0x7fff) - 0x3fff) * 8;
            s->vy = (-0x4000 - (rnd() & 0x7fff)) * 8;
            s->used = 1;
            s->field_15 = rnd() & 3;
        }
        s->field_16 = 1;
        if (kind != 1) {
            s->field_15 = rnd() & 3;
            if (s->field_15 == 0) {
                s->field_17 = c;
            } else if (s->field_15 == 1) {
                s->field_17 = c;
                s->field_18 = p[1];
                s->field_19 = p[w];
                s->pad_1a[0] = p[w + 1];
            } else {
                m = rnd() & 0x1ff;
                q = &buf[pos];
                s->field_17 = c;
                if ((m & 2) == 2)
                    s->field_18 = q[1];
                if ((m & 4) == 4)
                    s->field_19 = q[2];
                q += w;
                if ((m & 8) == 8)
                    s->pad_1a[0] = q[0];
                if ((m & 0x10) == 0x10)
                    s->pad_1a[1] = q[1];
                if ((m & 0x20) == 0x20)
                    s->pad_1a[2] = q[2];
                q += w;
                if ((m & 0x40) == 0x40)
                    s->pad_1a[3] = q[0];
                if ((m & 0x80) == 0x80)
                    s->pad_1a[4] = q[1];
                if ((m & 0x100) == 0x100)
                    s->pad_1a[5] = q[2];
            }
        }
    } while (--left > 0);
}

void fn_401000(int n);

/* 0x40c4f0: the main menu; in_game leaves out one line. Sets dword_4daba8 to what was chosen */
void fn_40c4f0(int in_game)
{
    int done;
    int sel, key;

    memcpy(pal_save_4afce0, pal_4d7900, 0x400);
    dword_4c5424 = 0;
    fn_40e390();
    fn_40e390();
    memset(pal_4d7900, 0, 0x400);
    fn_427000(pal_4d7900, 1);
    fn_420420();
    pic_452200 = (char *)fn_40fa70((int)"Picture.texten", 10);
    img_452204 = (unsigned char *)fn_40fa70((int)"Picture.basisscherm", 10);
    fn_420420();
    memcpy(pal_4d7900, pic_452200 + 12, 0x400);
    dword_4daba8 = 0;
    while (key2_queue_pop())
        fn_420420();
    while (key_queue_pop())
        fn_420420();
    if (in_game && byte_44c618) {
        fn_40fc60(14, 10);
        music_425460(8);
        music_4255b0();
        sleep_ms(dword_44c624);
        sound_425da0(val_4af43c, -1, 0xff, 0x20, 0);
    }
    sel = 0;
    fn_40c430(in_game, 0);
    fn_40c200(1);
    done = 0;
    do {
        fn_420420();
        fn_40c430(in_game, sel);
        key = (unsigned short)key2_queue_pop();
        key_queue_pop();
        if (key == 0x126) {
            sel--;
            if (sel < 0)
                sel = 0;
            sound_425da0(in_game ? val_4af444 : val_4af494, -1, 0xff, 0x20, 0);
        } else if (key == 0x128) {
            sel++;
            if (sel >= 3 - in_game)
                sel = 3 - in_game;
            sound_425da0(in_game ? val_4af444 : val_4af494, -1, 0xff, 0x20, 0);
        } else if (key == VK_ESCAPE) {
            if (sel != 3 - in_game) {
                sel = 3 - in_game;
            } else {
                done = 1;
                if (in_game)
                    dword_4daba8 = 4;
            }
        } else if (key == VK_RETURN) {
            done = 1;
            sound_425da0(in_game ? val_4af448 : val_4af4a4, -1, 0xff, 0x20, 0);
            if (in_game) {
                if (sel == 0) {
                    strcpy(level_4d82e0.name, "binnen.j2l");
                } else if (sel == 1) {
                    if (file_exists("SAVEGAME.000")) {
                        fn_41b450(0);
                        dword_4b00f8 = 0x100;
                    } else {
                        done = 0;
                    }
                } else if (sel == 2) {
                    dword_4daba8 = 4;
                }
            } else {
                if (sel == 0) {
                    fn_41b240(0);
                } else if (sel == 1) {
                    if (file_exists("SAVEGAME.000")) {
                        fn_41b450(0);
                        dword_4b00f8 = 0x100;
                        dword_4daba8 = 6;
                    } else {
                        done = 0;
                    }
                } else if (sel == 2) {
                    dword_4daba8 = 4;
                }
            }
        } else if (quit_flag_453bd0) {
            done = 1;
            dword_4daba8 = 4;
        }
    } while (!done);
    if (dword_4daba8 == 4 && in_game) {
        fn_40c200(-1);
        fn_40c840();
    }
    fn_42a970(10);
    dword_4daba0 = 0;
    fn_40c200(-1);
    fn_40e390();
    fn_40e390();
    memcpy(pal_4d7900, pal_save_4afce0, 0x400);
    fn_40e8f0();
}

extern int (__stdcall *dd_create_45435c)(void *, void **, void *); /* 0x45435c */
extern const GUID iid_dd2_446460;       /* 0x446460 */
extern const GUID iid_d3d2_446450;      /* 0x446450 */

/* 0x425fa0: look for DirectDraw and Direct3D, log what is found, and list the video modes
 *
 * differs: 11 rows: the language pointer and its length have swapped stack slots */
void fn_425fa0(void)
{
    unsigned char ok;
    unsigned int len;
    unsigned int vid[4];
    DWORD dummy;
    unsigned int size;
    void *info;
    unsigned short *lang;
    char text[128];
    char path[260];
    char key1[512];
    char key2[512];
    char version[512];

    log_printf("VID: Checking for available video modes");
    if (dd_ok_44c904 == -1) {
        hmod_ddraw_454360 = LoadLibraryA("ddraw.dll");
        if (hmod_ddraw_454360) {
            dd_create_45435c = (int (__stdcall *)(void *, void **, void *))GetProcAddress(hmod_ddraw_454360, "DirectDrawCreate");
            GetModuleFileNameA(hmod_ddraw_454360, path, 259);
            size = GetFileVersionInfoSizeA(path, &dummy);
            if (size) {
                char *value;

                info = mem_alloc_zero(size + 32);
                GetFileVersionInfoA(path, 0, size + 32, info);
                VerQueryValueA(info, "\\VarFileInfo\\Translation", (void **)&lang, &len);
                sprintf(key1, "\\StringFileInfo\\%04X04E4\\ProductVersion", *lang);
                sprintf(key2, "\\StringFileInfo\\%04X04B0\\ProductVersion", *lang);
                if (VerQueryValueA(info, key1, (void **)&value, &len) || VerQueryValueA(info, key2, (void **)&value, &len))
                    sprintf(version, " v%s", value);
                mem_release(info);
            }
        }
        if (hmod_ddraw_454360 && dd_create_45435c && !dd_create_45435c(0, &ddobj_454930, 0)
            && !((int (__stdcall **)(void *, const GUID *, void **))(*(void ***)ddobj_454930))[0](ddobj_454930, &iid_dd2_446460, &ddraw_454934)) {
            log_printf("VID:     DirectDraw%s found", version);
            if (fn_429800(vid)) {
                sprintf(text, "VID:     Video memory %uKb (%uKb Free), AGP memory", vid[0] >> 10, vid[1] > 10);
                if (vid[2])
                    sprintf(text + strlen(text), " %uKb (%uKb Free)", vid[2] >> 10, vid[3] >> 10);
                else
                    strcat(text, " N/A");
                log_printf(text);
            }
            ok = 1;
        } else {
            log_printf("VID:     DirectDraw not found or too old - Disabled");
            FreeLibrary(hmod_ddraw_454360);
            hmod_ddraw_454360 = 0;
            ok = 0;
        }
        dd_ok_44c904 = ok;
        if (ddraw_454934 && !((int (__stdcall **)(void *, const GUID *, void **))(*(void ***)ddraw_454934))[0](ddraw_454934, &iid_d3d2_446450, &d3d_454940)) {
            log_printf("VID:     Direct3D found");
            ok = 1;
        } else {
            log_printf("VID:     Direct3D not found - Disabled");
            ok = 0;
        }
        dd_alt_44c8fc = 0;
        d3d_ok_44c908 = ok;
    } else {
        log_printf("VID: DirectDraw check skipped on user request");
    }
    enum_video_modes_inline(fnptr_4548d0);
}

/* 0x417cc0: draw a textured quad (128 by 128 picture, colour 0 see-through)
 *
 * differs: 8 rows: with v >= 0 the game works out the row of the picture before the column */
void fn_417cc0(Quad *q)
{
    int i, first, y, y0, y1, ly, ry, left, right, k, n, x, w;
    int lx, rx, u, v, dlx, drx, du, dv, tu, tv, dx, dy;
    unsigned char *row, *d, *data, *s, c;

    first = 0;
    y = q->v[0].y;
    for (i = 1; i < 4; i++) {
        if (q->v[i].y < y) {
            first = i;
            y = q->v[i].y;
        }
    }
    y0 = y / 65536;
    if (y0 >= screen_height)
        return;
    y = q->v[0].y;
    for (i = 1; i < 4; i++) {
        if (q->v[i].y > y)
            y = q->v[i].y;
    }
    y1 = y / 65536;
    if (y1 < 0)
        return;
    if (y1 > screen_height)
        y1 = screen_height;
    y = y0;
    row = (unsigned char *)(y0 * dword_4db260 + dword_4db264);
    ly = y0 - 255;
    ry = y0 - 255;
    dx = q->dx;
    left = right = first;
    dy = q->dy;
    data = q->data;
    if (dy == 0) {
        do {
            if (y > ly) {
                k = left;
                left--;
                if (left < 0)
                    left += 4;
                ly = q->v[left].y / 65536;
                if (ly >= 0) {
                    lx = q->v[k].x;
                    u = q->v[k].u;
                    v = q->v[k].v;
                    n = ly - y;
                    if (n > 0)
                        dv = (q->v[left].v - v) / n;
                    x = lx >> 16;
                    if (x < 0)
                        u -= dx * x;
                }
            }
            if (y > ry) {
                k = right;
                right++;
                if (right >= 4)
                    right -= 4;
                ry = q->v[right].y / 65536;
                rx = q->v[k].x;
            }
            if (y >= 0) {
                x = lx >> 16;
                if (x < screen_width) {
                    w = (rx >> 16) - x;
                    if (w > 0) {
                        if (w + x > screen_width)
                            w = screen_width - x;
                        if (x < 0) {
                            w += x;
                            if (w < 0)
                                goto next1;
                            x = 0;
                        }
                        d = row + x;
                        tu = u;
                        s = ((v >> 9) & 0x7f80) + data;
                        do {
                            c = s[(tu >> 16) & 0x7f];
                            if (c)
                                *d = c;
                            d++;
                            tu += dx;
                            w--;
                        } while (w > 0);
                    }
                }
            }
            next1:
            v += dv;
            y++;
            row += dword_4db260;
        } while (y < y1);
    } else {
        do {
            if (y > ly) {
                k = left;
                left--;
                if (left < 0)
                    left += 4;
                ly = q->v[left].y / 65536;
                if (ly >= 0) {
                    lx = q->v[k].x;
                    u = q->v[k].u;
                    v = q->v[k].v;
                    n = ly - y;
                    if (n > 0) {
                        dlx = q->v[left].x - lx;
                        if (dlx)
                            dlx /= n;
                        du = q->v[left].u - u;
                        if (du)
                            du /= n;
                        dv = (q->v[left].v - v) / n;
                    }
                }
            }
            if (y > ry) {
                k = right;
                right++;
                if (right >= 4)
                    right -= 4;
                ry = q->v[right].y / 65536;
                if (ry >= 0) {
                    rx = q->v[k].x;
                    n = ry - y;
                    if (n > 0) {
                        drx = q->v[right].x - rx;
                        if (drx)
                            drx /= n;
                    }
                }
            }
            if (y >= 0) {
                x = lx >> 16;
                if (x < screen_width) {
                    w = (rx >> 16) - x;
                    if (w > 0) {
                        tu = u;
                        tv = v;
                        if (w + x > screen_width)
                            w = screen_width - x;
                        if (x < 0) {
                            w += x;
                            if (w < 0)
                                goto next2;
                            tu -= dx * x;
                            tv -= dy * x;
                            x = 0;
                        }
                        d = row + x;
                        do {
                            if (tv < 0)
                                c = data[(tu >> 16) & 0x7f];
                            else
                                c = data[((tu >> 16) & 0x7f) + ((tv >> 9) & 0x7f80)];
                            if (c)
                                *d = c;
                            d++;
                            tu += dx;
                            tv += dy;
                            w--;
                        } while (w > 0);
                    }
                }
            }
            next2:
            lx += dlx;
            u += du;
            v += dv;
            rx += drx;
            y++;
            row += dword_4db260;
        } while (y < y1);
    }
}

/* 0x401000: move player n's camera: over the level at the start and the end, behind the player otherwise.
 * The volatile reads are ours: view_x and view_y are taken last in the four / 32 sums, and only this form gives that. */
void fn_401000(int n)
{
    int step = 0x10000;
    Player *p = &players[n];
    int w = vp_w_4b0104 - dword_4d7d00;
    int goal = 0;
    int h = vp_h_4b0100 - dword_4d7d00 / 2;

    if (level_4d82e0.won) {
        if (level_4d82e0.won_ticks < 0x40) {
            p->view_x += (p->x - w * 0x8000 - p->view_x) / 4;
            p->view_y += (p->y - h * 0x8000 - p->view_y) / 4;
        } else {
            p->view_x = p->x - w * 0x8000;
            p->view_y = p->y - h * 0x8000;
        }
        if (p->view_x < 0)
            p->view_x = 0;
        else if (p->view_x > level_4d82e0.fx_w - w * 65536)
            p->view_x = level_4d82e0.fx_w - w * 65536;
        if (p->view_y < 0)
            p->view_y = 0;
        else if (p->view_y > level_4d82e0.fx_h - h * 65536)
            p->view_y = level_4d82e0.fx_h - h * 65536;
        return;
    } else if (p->field_1c4) {
        if (p->field_1c4 < 0) {
            if (p->field_1c4 <= -100) {
                p->field_1c4 = -31;
                p->field_1c8 = (p->x - w * 0x8000 - *(volatile int *)&p->view_x) / 32;
                p->field_1cc = (p->y - h * 0x8000 - *(volatile int *)&p->view_y) / 32;
            } else {
                p->field_1c4++;
                p->view_x += p->field_1c8;
                p->view_y += p->field_1cc;
            }
        } else if (p->field_1c4 == 1) {
            p->field_1c4 = 2;
            p->field_1c8 = (p->field_1c8 - w * 0x8000 - *(volatile int *)&p->view_x) / 32;
            p->field_1cc = (p->field_1cc - h * 0x8000 - *(volatile int *)&p->view_y) / 32;
        } else if (p->field_1c4 > 1) {
            p->field_1c4++;
            if (p->field_1c4 < 33) {
                p->view_x += p->field_1c8;
                p->view_y += p->field_1cc;
            }
        }
        if (p->view_x < 0)
            p->view_x = 0;
        else if (p->view_x > level_4d82e0.fx_w - w * 65536)
            p->view_x = level_4d82e0.fx_w - w * 65536;
        if (p->view_y < 0)
            p->view_y = 0;
        else if (p->view_y > level_4d82e0.fx_h - h * 65536)
            p->view_y = level_4d82e0.fx_h - h * 65536;
        return;
    }
    if (p->xspeed > 0x8000) {
        if (p->field_0d0 > 0) {
            goal = p->xspeed * 8;
            if (p->field_198 < 0)
                step = 0x20000;
        } else {
            step = p->field_045 < 0 ? 0x40000 : 0x20000;
        }
    } else if (p->xspeed < -0x8000) {
        if (p->field_0d0 < 0) {
            goal = p->xspeed * 8;
            if (p->field_198 > 0)
                step = 0x20000;
        } else {
            step = p->field_045 > 0 ? 0x40000 : 0x20000;
        }
    }
    if (p->field_198 == 0) {
        if ((goal > 0 ? goal : -goal) < step * 2)
            goal = 0;
    }
    if (p->field_198 < goal) {
        p->field_198 += step;
        if (p->field_198 > goal)
            p->field_198 = goal;
    } else if (p->field_198 > goal) {
        p->field_198 -= step;
        if (p->field_198 < goal)
            p->field_198 = goal;
    }
    if (p->field_17c > 0) {
        p->field_17c--;
        p->field_180 = (rnd() & 0x7fff) * 4;
        p->field_184 = (rnd() & 0x7fff) * p->field_17c * 4;
    } else if (p->field_17c < 0) {
        if (p->field_07c == 0) {
            p->field_17c++;
            p->field_180 = (rnd() & 0x7fff) * 4;
            p->field_184 = (rnd() & 0x7fff) * p->field_17c * 4;
        }
    } else {
        p->field_180 = 0;
        p->field_184 = 0;
    }
    p->view_x = p->field_180 - (w << 15) + p->x + p->field_198;
    if (!p->field_1a8) {
        if (p->view_x < 0)
            p->view_x = 0;
        else if (p->view_x > level_4d82e0.fx_w - w * 65536 + 0x10000)
            p->view_x = level_4d82e0.fx_w - w * 65536 + 0x10000;
    } else {
        if (p->field_1ac > level_4d82e0.fx_w - w * 65536)
            p->field_1ac = level_4d82e0.fx_w - w * 65536;
        if (p->field_1ac < p->field_1a8 - 0x10000)
            p->field_1ac += 0x10000;
        else
            p->field_1ac = p->field_1a8;
        if (p->view_x < p->field_1ac)
            p->view_x = p->field_1ac;
        else if (p->view_x > level_4d82e0.fx_w - w * 65536 + 0x10000)
            p->view_x = level_4d82e0.fx_w - w * 65536 + 0x10000;
    }
    step = 0x10000;
    goal = 0;
    if (p->yspeed > 0x10000) {
        goal = p->yspeed * 4;
        if (p->field_19c < 0)
            step = 0x20000;
    } else if (p->yspeed < -0x10000) {
        goal = p->yspeed * 4;
        if (p->field_19c > 0)
            step = 0x20000;
    }
    if (p->field_19c < goal) {
        p->field_19c += step;
        if (p->field_19c > goal)
            p->field_19c = goal;
    } else if (p->field_19c > goal) {
        p->field_19c -= step;
        if (p->field_19c < goal)
            p->field_19c = goal;
    }
    p->field_19c = 0;
    p->view_y = ((p->field_07c - h / 2) << 16) + p->field_184 + p->y + p->field_19c;
    if (p->view_y < 0)
        p->view_y = 0;
    else if (p->view_y > level_4d82e0.fx_h - h * 65536 + 0x10000)
        p->view_y = level_4d82e0.fx_h - h * 65536 + 0x10000;
    if (!p->field_1a0) {
        p->view_x = p->field_190 / 2 + p->view_x / 2;
        p->view_y = p->field_194 / 2 + p->view_y / 2;
    } else {
        p->field_1a0--;
    }
    p->field_190 = p->view_x;
    p->field_194 = p->view_y;
}
/* 0x418230: draw a textured quad (128 by 128 picture, colour 0 see-through) through the translucency table of its colour
 *
 * differs: 10 rows: as in its twin fn_417cc0 */
void fn_418230(Quad *q)
{
    int i, first, y, y0, y1, ly, ry, left, right, k, n, x, w;
    int lx, rx, u, v, dlx, drx, du, dv, tu, tv, dx, dy;
    unsigned char *row, *d, *data, *s, c, *lut;

    first = 0;
    y = q->v[0].y;
    for (i = 1; i < 4; i++) {
        if (q->v[i].y < y) {
            first = i;
            y = q->v[i].y;
        }
    }
    y0 = y / 65536;
    if (y0 >= screen_height)
        return;
    y = q->v[0].y;
    for (i = 1; i < 4; i++) {
        if (q->v[i].y > y)
            y = q->v[i].y;
    }
    y1 = y / 65536;
    if (y1 < 0)
        return;
    if (y1 > screen_height)
        y1 = screen_height;
    y = y0;
    row = (unsigned char *)(y0 * dword_4db260 + dword_4db264);
    ly = y0 - 255;
    ry = y0 - 255;
    dx = q->dx;
    left = right = first;
    dy = q->dy;
    data = q->data;
    lut = trans_lut_4c58e0[q->colour];
    if (dy == 0) {
        do {
            if (y > ly) {
                k = left;
                left--;
                if (left < 0)
                    left += 4;
                ly = q->v[left].y / 65536;
                if (ly >= 0) {
                    lx = q->v[k].x;
                    u = q->v[k].u;
                    v = q->v[k].v;
                    n = ly - y;
                    if (n > 0)
                        dv = (q->v[left].v - v) / n;
                    x = lx >> 16;
                    if (x < 0)
                        u -= dx * x;
                }
            }
            if (y > ry) {
                k = right;
                right++;
                if (right >= 4)
                    right -= 4;
                ry = q->v[right].y / 65536;
                rx = q->v[k].x;
            }
            if (y >= 0) {
                x = lx >> 16;
                if (x < screen_width) {
                    w = (rx >> 16) - x;
                    if (w > 0) {
                        if (w + x > screen_width)
                            w = screen_width - x;
                        if (x < 0) {
                            w += x;
                            if (w < 0)
                                goto next1;
                            x = 0;
                        }
                        d = row + x;
                        tu = u;
                        s = ((v >> 9) & 0x7f80) + data;
                        do {
                            c = s[(tu >> 16) & 0x7f];
                            if (c)
                                *d = lut[c];
                            d++;
                            tu += dx;
                            w--;
                        } while (w > 0);
                    }
                }
            }
            next1:
            v += dv;
            y++;
            row += dword_4db260;
        } while (y < y1);
    } else {
        do {
            if (y > ly) {
                k = left;
                left--;
                if (left < 0)
                    left += 4;
                ly = q->v[left].y / 65536;
                if (ly >= 0) {
                    lx = q->v[k].x;
                    u = q->v[k].u;
                    v = q->v[k].v;
                    n = ly - y;
                    if (n > 0) {
                        dlx = q->v[left].x - lx;
                        if (dlx)
                            dlx /= n;
                        du = q->v[left].u - u;
                        if (du)
                            du /= n;
                        dv = (q->v[left].v - v) / n;
                    }
                }
            }
            if (y > ry) {
                k = right;
                right++;
                if (right >= 4)
                    right -= 4;
                ry = q->v[right].y / 65536;
                if (ry >= 0) {
                    rx = q->v[k].x;
                    n = ry - y;
                    if (n > 0) {
                        drx = q->v[right].x - rx;
                        if (drx)
                            drx /= n;
                    }
                }
            }
            if (y >= 0) {
                x = lx >> 16;
                if (x < screen_width) {
                    w = (rx >> 16) - x;
                    if (w > 0) {
                        tu = u;
                        tv = v;
                        if (w + x > screen_width)
                            w = screen_width - x;
                        if (x < 0) {
                            w += x;
                            if (w < 0)
                                goto next2;
                            tu -= dx * x;
                            tv -= dy * x;
                            x = 0;
                        }
                        d = row + x;
                        do {
                            if (tv < 0)
                                c = data[(tu >> 16) & 0x7f];
                            else
                                c = data[((tu >> 16) & 0x7f) + ((tv >> 9) & 0x7f80)];
                            if (c)
                                *d = lut[c];
                            d++;
                            tu += dx;
                            tv += dy;
                            w--;
                        } while (w > 0);
                    }
                }
            }
            next2:
            lx += dlx;
            u += du;
            v += dv;
            rx += drx;
            y++;
            row += dword_4db260;
        } while (y < y1);
    }
}

extern int fn_416ce0(Slot *s);

/* 0x416fa0: move all particle slots one tick; what each kind does is in the branches
 *
 * differs: 103 rows: the game adds y and vy with a lea in kind 2; from there on other registers in the random generator */
void fn_416fa0(void)
{
    int i, hit;
    unsigned int t;
    Slot *s;

    for (i = 0; i < 512; i++) {
        s = &slots[i];
        if (slots[i].used == 0)
            continue;
        if (!s->field_16 && slots_drawn_452840) {
            slot_free(i);
            continue;
        }
        if (s->used == 1) {
            if (s->vx > 0x100)
                s->vx -= 0x100;
            else if (s->vx < -0x100)
                s->vx += 0x100;
            else
                s->vx = 0;
            s->x += s->vx;
            if (fn_407990(s->x, s->y)) {
                s->x -= s->vx;
                s->vx = -(s->vx * 7) / 8;
            }
            s->y += s->vy;
            if (s->y > level_4d82e0.snd_far_y)
                s->vy += level_4d82e0.field_00 / 8;
            else
                s->vy += level_4d82e0.field_00 / 2;
            if (fn_407990(s->x, s->y)) {
                s->vy = -(s->vy / 2);
                if ((s->vy > 0 ? s->vy : -s->vy) < 0x4000)
                    slot_free(i);
                else
                    s->y += s->vy;
            }
        } else if (s->used == 2) {
            if (!(rnd() & 7)) {
                s->field_17++;
                if (!(rnd() & 7))
                    fn_416120(s->x, s->y - 0x10000, 3);
            }
            if (s->field_17 > 0x2f) {
                slot_free(i);
                continue;
            }
            if (s->y > level_4d82e0.snd_far_y) {
                s->vy += level_4d82e0.field_00 / 32;
                s->y += s->vy;
            } else {
                s->vy += level_4d82e0.field_00 / 8;
                s->y += s->vy;
            }
            if (fn_407990(s->x, s->y)) {
                s->y -= s->vy;
                s->vy = -(s->vy / 2);
            }
        } else if (s->used == 3) {
            s->y += -(rnd() & 0x7fff) * 2;
            s->x += sine[rnd() & 0x3ff];
            if (!(rnd() & 0xf))
                s->field_17--;
            if (s->field_17 < 0x40)
                slot_free(i);
        } else if (s->used == 4) {
            if (!(rnd() & 7))
                s->field_17++;
            if (s->field_17 > 0x27) {
                slot_free(i);
                continue;
            }
            if (s->y > level_4d82e0.snd_far_y) {
                s->vy += level_4d82e0.field_00 / 16;
                s->y += s->vy;
            } else {
                s->vy += level_4d82e0.field_00 / 4;
                s->y += s->vy;
            }
        } else if (s->used == 9) {
            if (!(rnd() & 3))
                s->field_17++;
            if (s->field_17 > 10) {
                slot_free(i);
                continue;
            }
            s->vy += 0x1000;
            s->y += s->vy;
            s->x += s->vx;
        } else if (s->used == 5) {
            s->vy += 0x1000;
            s->y += s->vy;
            s->x += s->vx;
        } else if (s->used == 6) {
            s->y += s->vy;
            s->x += s->vx;
            s->vy += s->vy / 16;
            s->vx += s->vx / 16;
        } else if (s->used == 8) {
            if (s->field_18 >= 8) {
                if (!((i ^ game_ticks) & 7))
                    s->field_18++;
                if (s->field_18 > 11)
                    slot_free(i);
            } else {
                Object *o;

                s->y += s->vy;
                s->x += s->vx;
                o = &objects[(unsigned short)water_ids[s->field_17]];
                s->field_18 = (((unsigned int)game_ticks >> 2) + i) & 7;
                if (s->y < o->y + 0xa0000 || s->x < o->x + 0x80000 || s->x > ((o->xspeed - 8) << 16) + o->x)
                    s->field_18 = 8;
            }
        } else if (s->used == 7) {
            if (!s->field_18) {
                s->x += s->vx;
                s->y += s->vy;
                s->vx += (rnd() & 0x3ff) - 0x1ff;
                if (s->field_19)
                    s->vy += (rnd() & 0x3ff) + 0x1000;
                else
                    s->vy += (rnd() & 0x3ff) - 0x1ff;
                t = (unsigned int)game_ticks >> 2;
                s->field_17 = t & 1;
                if (fn_407990(s->x, s->y)) {
                    sound_play(s->x, s->y, 0x2b, 10, 0);
                    s->field_18 = 1;
                    s->vx = 0;
                    s->vy = 0;
                    s->pad_10 = 0;
                } else {
                    hit = fn_416ce0(s);
                    if (hit < 0) {
                        slot_free(i);
                    } else if (hit > 0) {
                        sound_play(s->x, s->y, 0x2b, 10, 0);
                        s->field_18 = 1;
                        s->pad_10 = hit;
                        s->vx = s->x - objects[hit].x;
                        s->vy = s->y - objects[hit].y;
                    }
                }
            } else {
                s->field_18++;
                if (s->pad_10) {
                    s->x = objects[s->pad_10].x + s->vx;
                    s->y = objects[s->pad_10].y + s->vy;
                }
                if (!(s->field_18 & 7)) {
                    if (s->field_17 < 4)
                        s->field_17++;
                    else
                        slot_free(i);
                }
            }
        } else if (s->used >= 0x40) {
            s->y += s->vy;
            s->x += s->vx;
            if (s->y > level_4d82e0.snd_far_y)
                s->vy += level_4d82e0.field_00 / 8;
            else
                s->vy += level_4d82e0.field_00 / 2;
        }
        s->field_16 = 0;
    }
    slots_drawn_452840 = 0;
}

static __inline void reg_set_in(const char *subkey, const char *name, int val)
{
    fn_4248a0(subkey);
    RegSetValueExA(reg_key, name, 0, REG_BINARY, (const BYTE *)&val, 4);
}

static __inline void reg_set_data_in(const char *subkey, const char *name, const void *data, int size)
{
    fn_4248a0(subkey);
    RegSetValueExA(reg_key, name, 0, REG_BINARY, (const BYTE *)data, size);
}

static __inline void reg_set_data2_in(const char *subkey, const char *name, const void *data, int size)
{
    reg_open_inline(subkey);
    RegSetValueExA(reg_key, name, 0, REG_BINARY, (const BYTE *)data, size);
}

extern DWORD main_thread_id_4db26c;     /* 0x4db26c */
extern void fn_435b10(void);            /* 0x435b10 */
extern void fn_42c920(void);            /* 0x42c920 */
extern void fn_42d290(void);            /* 0x42d290 */
extern void fn_42d130(void);            /* 0x42d130 */

/* 0x41fde0: leave the program: sound, settings in the registry, display, window, memory */
void fn_41fde0(void)
{
    RECT rc;
    HKEY key;
    DWORD disp;
    char path[256];
    int mix;

    if (exiting_453bf0)
        return;
    exiting_453bf0 = 1;
    if (GetCurrentThreadId() != main_thread_id_4db26c)
        SuspendThread(main_thread_4db274);
    flag_453b74 = 1;
    log_printf(reg_class_4522bc);
    log_printf("---- Exiting program");
    if (byte_44c618) {
        log_printf("SND: Closing sound system");
        galaxy_4387c2();
        galaxy_436110();
        fn_435b10();
        galaxy_435100();
    }
    fn_42c920();
    GetWindowRect(main_window, &rc);
    if (video_system == 4) {
        saved_rect_ok_4db2a8 = 1;
        saved_zoomed_4db290 = IsZoomed(main_window);
        if (!saved_zoomed_4db290 && !IsIconic(main_window)) {
            saved_x_4db280 = rc.left;
            saved_y_4db284 = rc.top;
            saved_w_4db288 = rc.right - rc.left;
            saved_h_4db28c = rc.bottom - rc.top;
        }
    }
    fn_42d290();
    mix = (-dword_44b8a0 << 31) + dword_44c61c;
    if (flag_453bbc) {
        log_printf("WIN: Writing registry");
        if (video_system == 4 || video_system == 5)
            reg_set_in("System", "Last VideoMode", (unsigned char)*(int *)&byte_45488c);
        reg_set_in("System", "Free Scale", dword_4548c0);
        reg_set_in("System", "Music Active", (unsigned char)*(int *)&byte_44b89c);
        reg_set_in("System", "Music Volume", *(int *)&byte_44b8a8);
        reg_set_in("System", "Sound FX Active", (unsigned char)*(int *)&byte_44b898);
        reg_set_in("System", "Sound FX Volume", *(int *)&byte_44b8a4);
        reg_set_in("System", "Sound Mixing Options", mix);
        reg_set_in("System", "Sound Mixing Rate", dword_44c620);
        reg_set_in("System", "Spy", spy_on_44b868);
        reg_set_in("System", "Window Snap Presets", scale_count_453bd8);
        reg_set_data_in("System", "Window Snap Data", scales_453660, scale_count_453bd8 * 8);
        if (saved_rect_ok_4db2a8)
            reg_set_data2_in("System", "Window Position", &saved_x_4db280, 0x2c);
        sprintf(path, "Software\\%s\\%s\\%s", app_company_449ad4, app_name_449ad8, app_ver_449adc);
        RegCreateKeyExA(HKEY_LOCAL_MACHINE, path, 0, reg_class_4522bc, 0, KEY_ALL_ACCESS, 0, &key, &disp);
        RegCloseKey(key);
    }
    fn_4264f0();
    UnhookWindowsHookEx(kbd_hook_453788);
    if (spy_window_45ae98) {
        log_printf("SPY: Closing spy");
        if (spy_window_45ae98)
            SendMessageA(spy_window_45ae98, WM_CLOSE, 0, 0);
    }
    while (DeleteMenu(hmenu_453b94, 0, MF_BYPOSITION))
        ;
    log_printf("WIN: Closing window");
    if (main_window)
        DestroyWindow(main_window);
    if (hmenu_453b94)
        DestroyMenu(hmenu_453b94);
    if (hdc_453b64)
        DeleteDC(hdc_453b64);
    if (reg_key)
        RegCloseKey(reg_key);
    if (handle_453bac)
        CloseHandle(handle_453bac);
    fn_42d130();
    if (str_4db268) {
        LocalFree(str_4db268);
        str_4db268 = 0;
    }
    if (log_file_453bb0) {
        file_close(log_file_453bb0);
        log_file_453bb0 = 0;
    }
    mem_shutdown();
    log_printf("WIN: All done! Have a nice day");
    if (main_thread_4db274)
        CloseHandle(main_thread_4db274);
    if (log_mutex_453bc0)
        CloseHandle(log_mutex_453bc0);
    ExitProcess(0);
}

/* 0x40b800: make object n solid for player 0 in the box at x, y of w by h pixels: stop at its sides (kind 1), stand on top */
void fn_40b800(int n, int x, int y, int w, int h, int kind)
{
    Object *o = &objects[n];
    Player *p = &players[0];
    int where = 0;
    int left, right, top, bottom;

    if (p->field_10c || p->field_150)
        return;
    left = x - 20*65536;
    top = y - 44*65536;
    right = x + ((w + 20) << 16);
    bottom = y + ((h + 16) << 16);
    if (p->y > bottom && p->y < bottom + 32*65536 && p->x > left && p->x < right && p->yspeed < 0) {
        p->yspeed = 0;
        p->field_14c = n;
    } else if (p->field_14c == n) {
        p->field_14c = 0;
    }
    if (kind == 1 && p->y > top && p->y < bottom) {
        if (p->xspeed >= 0 && p->x <= left && players[0].x + players[0].xspeed >= left - 0x8000) {
            p->x = left - 0x8000;
            if (p->field_01c > 0)
                p->field_01c = 0;
            p->xspeed = 0;
            where = 1;
        } else if (p->xspeed <= 0 && p->x >= right && players[0].x + players[0].xspeed <= right + 0x8000) {
            p->x = right + 0x8000;
            if (p->field_01c < 0)
                p->field_01c = 0;
            p->xspeed = 0;
            where = 1;
        }
    }
    if (!where) {
        if (o->behavior != obj_405db0 && o->behavior != obj_4029f0) {
            if (p->y >= top - 4*65536 && p->x > left + 0x8000 && p->x < right - 0x8000 && p->y < bottom && p->yspeed >= 0)
                where = 2;
        } else if (o->vy > 0 && p->x > left + 16*65536 && p->x < right - 16*65536 && p->y > top + 32*65536 && p->y < bottom + 64*65536) {
            where = 1;
            if (p->field_150 != n)
                sound_play(0, 0, 0x1a, 0, 0);
            p->field_150 = n;
        } else if (p->y >= top - 4*65536 && p->x > left + 0x8000 && p->x < right - 0x8000 && p->y < top + 62*65536) {
            where = 2;
        }
    }
    if (where == 0) {
        if (p->standing_on == n) {
            if (o->behavior == obj_405aa0 && p->field_174) {
                p->field_15c = 35;
                p->xspeed += p->field_174 / 2;
            }
            p->standing_on = 0;
            p->field_164 = 0;
            p->field_174 = 0;
            p->field_178 = 0;
            p->field_050 = 0;
        }
        if (p->field_050 == n)
            p->field_050 = 0;
    } else if (where == 1) {
        p->field_050 = n;
        p->standing_on = 0;
        p->field_164 = 0;
        p->field_174 = 0;
        p->field_178 = 0;
        p->xspeed = 0;
        if (p->field_048 < 60)
            p->field_048 = 60;
        if (p->field_150 == 0)
            fn_409880(p, 0, 0x12);
    } else {
        p->field_170 = top - o->y;
        if (p->standing_on != n)
            p->field_16c = p->x - o->x;
        p->standing_on = n;
        p->field_164 = kind;
        p->field_174 = 0;
        p->field_178 = 0;
        p->field_050 = 0;
    }
}

extern RECT tile_src_44aea0;            /* 0x44aea0 */

static __inline void blt_in(SurfaceWrap *dst, RECT *dr, SurfaceWrap *src, RECT *sr, int mode, int flag)
{
    BltArgs b;

    b.dst = dst;
    b.dst_rect = dr;
    b.src = src;
    b.src_rect = sr;
    b.field_10 = mode;
    b.field_14 = flag;
    if (video_system == 5)
        ((unsigned char (__fastcall *)(BltArgs *))(&val_4db240)[b.field_10])(&b);
    else
        fn_428ca0(&b);
}

/* 0x415230: draw the 8 layers, back to front, from the tile cache surfaces, with the objects of each layer after it
 *
 * differs: 64 rows. The locals neg, w, off and o6 are ours: they bring the registers closer (236 rows
 * without them), what the original had there is not known */
void __fastcall fn_415230(SurfaceWrap *s, int player)
{
    int i, x, y;
    int w;
    int o6;
    int off;
    int neg;

    lock_off_452838 = dword_4db264 - (int)s->pixels;
    fn_427a80(s);
    dword_4db264 = 0;
    dword_4db260 = 0;
    cache_tick_4527e0 = fn_41fcd0();
    for (i = 7; i >= 0; i--) {
        if (layer_vis_46eda8[i]) {
            if (layer_tex_flag_46ef28[i] && flag_44ae94) {
                fn_427940(s);
                dword_4db264 = lock_off_452838 + (int)s->pixels;
                dword_4db260 = s->pitch;
                fn_40c9a0(7, player);
                lock_off_452838 = dword_4db264 - (int)s->pixels;
                fn_427a80(s);
                dword_4db264 = 0;
                dword_4db260 = 0;
            } else {
                int row = 0;

                for (y = layer_offy_46edc0[i]; y < vp_h_470f70; y += 32, row++) {
                    int *grid = layer_grid_46ef40[i][row];
                    int col = 0;
                    unsigned char part = (unsigned int)y >= (unsigned int)vp_h_m32_46ee00;

                    for (x = layer_offx_46ede0[i]; x <= vp_w_471080; x += 128, col += 4) {
                        int k = *grid++;

                        if (k && (layer_masks_4710a0[i][row][col] || layer_masks_4710a0[i][row][col + 1] || layer_masks_4710a0[i][row][col + 2] || layer_masks_4710a0[i][row][col + 3])) {
                            TileCache1c *e = &tile_cache_4527e8.tbl[k];

                            if (e->slot_a == 0) {
                                cache_miss_45282c++;
                                fn_415710(k);
                                e = &tile_cache_4527e8.tbl[k];
                            } else {
                                if (*(char *)&((SurfaceWrap *)e->slot_a)->pad_38) {
                                    fn_415c50();
                                    fn_415a30();
                                }
                                cache_hit_452830++;
                            }
                            e->timestamp = cache_tick_4527e0;
                            if (cache_tick_4527e0 > (unsigned int)e->field_0c)
                                fn_415840(k, e->flag_18);
                            if (!part && (unsigned int)x < (unsigned int)vp_w_m128_46ee80) {
                                RECT dr;

                                dr.left = vp_rect_471090.left + x;
                                dr.top = vp_rect_471090.top + y;
                                dr.right = dr.left + 128;
                                dr.bottom = dr.top + 32;
                                tile_src_44aea0.top = e->slot_b;
                                tile_src_44aea0.bottom = e->slot_b + 32;
                                blt_in(s, &dr, (SurfaceWrap *)e->slot_a, &tile_src_44aea0, e->pad[1], 0);
                            } else {
                                RECT sr, dr;
                                int l, t, r, bt;

                                sr.left = 0;
                                sr.top = e->slot_b;
                                sr.right = 128;
                                sr.bottom = e->slot_b + 32;
                                l = x;
                                t = y;
                                neg = l < 0;
                                w = -128;
                                r = l - w;
                                bt = t + 32;
                                if (neg) {
                                    sr.left = -x;
                                    l = 0;
                                }
                                if (t < 0) {
                                    sr.top -= t;
                                    t = 0;
                                }
                                if (r > vp_w_471080) {
                                    sr.right += vp_w_471080 - r;
                                    r = vp_w_471080;
                                }
                                if (bt > vp_h_470f70) {
                                    sr.bottom += screen_height - bt;
                                    bt = screen_height;
                                }
                                if (l < r && t < bt) {

                                    dr.top = t + vp_rect_471090.top;
                                    dr.bottom = bt + vp_rect_471090.top;
                                    dr.left = l + vp_rect_471090.left;
                                    dr.right = r + vp_rect_471090.left;
                                    blt_in(s, &dr, (SurfaceWrap *)e->slot_a, &sr, e->pad[1], 0);
                                }
                            }
                        }
                    }
                }
            }
        }
        fn_427940(s);
        off = lock_off_452838;
        dword_4db264 = (int)s->pixels + off;
        dword_4db260 = s->pitch;
        fn_40e3f0(i, player);
        o6 = dword_4db264;
        lock_off_452838 = o6 - (int)s->pixels;
        fn_427a80(s);
        dword_4db264 = 0;
        dword_4db260 = 0;
    }
    fn_427940(s);
    dword_4db264 = lock_off_452838 + (int)s->pixels;
    dword_4db260 = s->pitch;
}

/* 0x40af90: move player n: speed limits, the water, the platform stood on, then the level's masks in 8 small steps */
void fn_40af90(int n)
{
    int dy;
    int x;
    int ty;
    int dx;
    int nx;
    int tx;
    int hit;
    int i;
    int dyt;
    int y;
    int v;
    int ny;
    int max;
    Player *p = &players[n];

    if (p->field_150)
        return;
    if (p->field_01c == 0) {
        if (p->xspeed > 0x4000)
            p->xspeed -= 0x4000;
        else if (p->xspeed < -0x4000)
            p->xspeed += 0x4000;
        else
            p->xspeed = 0;
    } else {
        p->xspeed += p->field_01c;
    }
    if (p->in_water) {
        max = 0x20000;
    } else {
        max = p->field_060 > 3500 ? 0x60000 : p->field_060 > 1050 ? 0x40000 : p->field_060 > 0 ? 0x20000 : 0;
        if (p->field_108 > 0)
            max += (p->field_108 + 16) << 12;
        if (p->field_15c > 0) {
            max += 0x30000;
            if (p->field_0b0)
                p->field_15c--;
        }
    }
    if (p->xspeed > max)
        p->xspeed = max;
    else if (p->xspeed < -max)
        p->xspeed = -max;
    if (p->field_070) {
        p->x += p->xspeed;
        p->y += p->yspeed;
        return;
    }
    if (p->field_108 == 0) {
        if (p->field_0b0)
            p->yspeed += 0x4000;
        else if (p->yspeed > 0)
            p->yspeed = 0;
    }
    if (p->yspeed > 0x80000)
        p->yspeed = 0x80000;
    else if (p->yspeed < -0xa0000)
        p->yspeed = -0xa0000;
    dx = p->field_174 + p->xspeed;
    dyt = p->field_178 + p->yspeed;
    if (p->yspeed > 0x40000) {
        int f;

        p->field_0ec++;
        v = p->field_0ec - 16;
        if (v > 0) {
            if (v > 32)
                v = 32;
            f = 44100 - (p->field_0ec * 128);
            if (f < 11025)
                f = 11025;
            p->field_0e8 = sound_loop(0, 0, 0x2f, v, f, p->field_0e8);
        }
    } else {
        p->field_0ec = 0;
    }
    nx = p->x + dx;
    ny = p->y + dyt;
    if (p->field_164 > 0) {
        if (p->field_164 == 2) {
            p->field_16c += p->xspeed;
            nx = objects[p->standing_on].x + p->field_16c;
        }
        if (p->yspeed > -0x10000)
            ny = objects[p->standing_on].y + p->field_170;
    }
    if (p->in_water > 0) {
        Object *o = &objects[p->in_water];

        if (p->field_060 < 0 && p->field_03c >= anims[p->anim].count - 4) {
            int lim = o->field_64 + sine[(game_ticks * 4) & 0x3ff] * 4 - 68 * 65536;

            if (ny < lim)
                ny += 0x4000;
            if (ny > lim)
                ny = lim;
        } else if (p->yspeed > -0x10000) {
            ny = o->y;
        }
        if (p->field_060 > -350)
            fn_4161b0(((rnd() & 0x7fff) - 0x3fff) * 96 + p->x, ny);
    }
    if (p->field_1a8 < 0x100000)
        p->field_1a8 = 0x100000;
    if (nx < p->field_1a8)
        nx = p->field_1a8;
    else if (nx > level_4d82e0.fx_w)
        nx = level_4d82e0.fx_w;
    if (ny < 0)
        ny = 0;
    else if (ny > level_4d82e0.fx_h)
        ny = level_4d82e0.fx_h;
    if (p->field_10c > 0) {
        p->x = nx;
        p->y = ny;
        p->field_0ac = 1;
        return;
    }
    x = p->x;
    y = p->y;
    dx = (nx - x) / 8;
    dy = (ny - y) / 8;
    for (i = 0; i < 8; i++) {
        tx = x / 65536 - 20;
        ty = y / 65536 - 16;
        hit = fn_407ba0(tx - 1, ty, 0x3a);
        if (hit > 0x3a)
            hit = 0;
        p->field_0b4 = hit == 0;
        hit = fn_407ba0(tx + 41, ty, 0x3a);
        if (hit > 0x3a)
            hit = 0;
        p->field_0b8 = hit == 0;
        hit = fn_407a40(tx, 40, ty + 61);
        if (last_event_4b00f0 == 1 && hit && dy < 0)
            hit = 0;
        p->field_0b0 = hit == 0;
        hit = fn_407a40(tx, 40, ty);
        if (last_event_4b00f0 == 1 && hit && dy < 0)
            hit = 0;
        p->field_0ac = hit == 0;
        if (!p->field_0b4 && dx < 0)
            dx = 0;
        if (!p->field_0b8 && dx > 0)
            dx = 0;
        if (!p->field_0ac && dy < 0)
            dy = 0;
        if (!p->field_0b0 && dy > 0)
            dy = 0;
        if (!dx && !dy)
            break;
        x += dx;
        y += dy;
    }
    p->x = x;
    p->y = y;
    if (!dx)
        p->xspeed = 0;
    if (!dy)
        p->yspeed = 0;
    if (p->field_164 == 1 && dy == 0 && p->field_0ac == 0 && (objects[p->standing_on].behavior == obj_4029f0 || objects[p->standing_on].behavior == obj_405db0))
        p->field_150 = p->standing_on;
    if (p->field_050 > 0) {
        if (x < objects[p->field_050].x && p->field_045 > 0)
            p->field_0b8 = 0;
        else if (x > objects[p->field_050].x && p->field_045 < 0)
            p->field_0b4 = 0;
    }
    tx = x / 65536 - 20;
    ty = y / 65536 - 16;
    p->field_0bc = 0;
    if (p->field_14c)
        p->field_0ac = 0;
    if (p->in_water > 0) {
        if (p->field_041 == 0x41 || (p->field_041 == 0x1a && p->field_03c > 2))
            p->field_0b0 = 0;
    } else {
        if (p->field_164 > 0)
            p->field_0b0 = 0;
        if (p->field_0b0 == 0 && dyt > 0x10000)
            sound_play(0, 0, 0x30, dyt / 32768 + 10, 0);
        if (p->field_0b0 == 0 && p->field_164 <= 0) {
            if (p->field_045 < 0 && p->field_0b4) {
                if (fn_407ba0(tx + 8, ty, 0x7c) > 0x78)
                    p->field_0bc = 1;
            } else if (p->field_045 > 0 && p->field_0b8) {
                if (fn_407ba0(tx + 32, ty, 0x7c) > 0x78)
                    p->field_0bc = 1;
            }
        }
    }
    if (event_get(p->x / 0x200000, p->y / 0x200000) == 0x11 && !level_4d82e0.won) {
        log_printf("einde vh level");
        dword_4daba8 = 6;
        strcpy(level_4d82e0.name, next_level_49f4b3);
        level_4d82e0.won = 1;
        level_4d82e0.won_ticks = 1;
        players[0].field_1d8++;
    }
}

/* the bits at Player 0x1d0 (xdir to jump), as the game's helper below takes them */
typedef struct InputBits {
    signed char xdir : 4;
    signed char ydir : 4;
    unsigned char bit0 : 1;
    unsigned char fire : 1;
    unsigned char bit2 : 1;
    unsigned char jump : 1;
    unsigned char bits4 : 4;
} InputBits;

/* is a direction or button pressed? */
static __inline int any_key(InputBits *in)
{
    return in->xdir || in->ydir || in->fire || in->jump;
}

/* 0x409f00: player n's input and animation: what the keys start, then a state per animation, its energy use and frame */
void player_input_anim(int n)
{
    Player *p = &players[n];
    int drain, i, k;
    char ud;
    Object *o;

    if (p->field_041 != 1 && p->field_041 != 5) {
        if (p->field_10c > 0) {
            o = &objects[p->field_10c];
            p->xdir = 0;
            p->ydir = 0;
            p->xspeed = 0;
            p->field_01c = 0;
            p->field_020 = 0;
            p->standing_on = 0;
            p->field_164 = 0;
            p->field_178 = 0;
            p->field_174 = 0;
            p->field_045 = 1;
            p->field_041 = p->field_058;
            if (p->field_041 == 0x3b) {
                p->x = o->x + 16*65536;
                p->y = o->y + 44*65536;
                if (p->field_104) {
                    p->yspeed = -o->field_5c << 16;
                    fn_409880(p, 0x39, 1);
                }
            } else if (p->field_041 == 0x39) {
                p->x = o->x + 23*65536;
                k = o->y - (o->xspeed << 16);
                p->yspeed = -o->field_5c << 16;
                if (p->y < k) {
                    fn_409880(p, 0x3a, 0);
                    p->yspeed = 0;
                }
            } else if (p->field_041 == 0x3a) {
                p->x = o->x + 23*65536;
                p->y = o->y - (o->xspeed + 39) * 65536;
                if (p->field_03c == 10 && p->field_0fc == 0)
                    sound_play(0, 0, 0x1c, 0, 0);
                p->yspeed = 0;
                if (p->field_104) {
                    p->field_108 = 0;
                    p->yspeed = o->field_5c * -40000;
                    fn_409880(p, 0x47, 1);
                }
            } else {
                p->field_10c = 0;
                fn_409880(p, 0x23, 0x10);
            }
        } else if (p->field_150) {
            p->field_060 -= 350;
            if (p->standing_on)
                fn_409880(p, 10, 0);
            else if (objects[p->field_150].behavior == obj_4029f0)
                fn_409880(p, 9, 0);
            else
                fn_409880(p, 11, 0);
            fn_409e30(1);
        } else if (!p->field_154 && !p->station) {
            if (p->field_060 <= 0 && !p->field_0b0) {
                if (p->in_water > 0) {
                    if (p->field_041 != 0xe && p->field_041 != 0xf)
                        fn_409880(p, 0xe, 0);
                    else
                        fn_409e30(0);
                } else {
                    p->xspeed = 0;
                    p->field_01c = 0;
                    if (p->field_041 != 0xc && p->field_041 != 0xd) {
                        sound_play(0, 0, 0x27, 0, 0);
                        fn_409880(p, 0xc, 0);
                    } else {
                        fn_409e30(1);
                    }
                }
            } else if (p->field_108 > 0) {
                p->field_108--;
            } else if (p->field_070) {
                p->field_045 = p->xdir;
                p->xspeed = p->xdir * (8*65536);
                p->yspeed = p->ydir * (8*65536);
            } else {
                if (p->xdir < 0) {
                    p->field_01c = -0x4000;
                    if (p->xspeed < 0)
                        p->field_045 = -1;
                } else if (p->xdir > 0) {
                    p->field_01c = 0x4000;
                    if (p->xspeed > 0)
                        p->field_045 = 1;
                } else {
                    p->field_01c = 0;
                }
                if (p->jump && !p->field_0b0 && p->field_0ac && p->field_060 > 0) {
                    p->yspeed = -8*65536;
                    if (p->standing_on && objects[p->standing_on].behavior == obj_405aa0 && p->field_174)
                        p->yspeed = -10*65536;
                    sound_play(0, 0, 0x13, 0x20, 0);
                    if (p->xdir) {
                        fn_409880(p, 0x28, 2);
                    } else {
                        fn_409880(p, 0x46, 2);
                        p->yspeed += 65536;
                    }
                    if (p->in_water) {
                        p->xspeed = 0;
                        p->yspeed += 2*65536;
                    }
                    p->field_060 -= 17;
                }
                if (p->fire && !p->field_0b0 && p->field_060 > 0
                    && ((dword_4c1408 && p->field_144 > 0) || (!dword_4c1408 && p->field_140 > 0))) {
                    k = fn_408c60(p->x, p->y, 8100, 0x21, 0x1c);
                    if (k > 0 && p->field_045 == objects[k].direction
                        && ((objects[k].direction > 0 && p->x < objects[k].x - 8*65536)
                            || (objects[k].direction < 0 && p->x > objects[k].x + 8*65536))) {
                        objects[k].state = 0x10;
                        objects[k].counter = -40;
                        if (dword_4c1408) {
                            fn_409880(p, 5, 0);
                            p->field_144--;
                        } else {
                            fn_409880(p, 1, 0);
                            p->field_140--;
                        }
                        p->field_060 -= 140;
                        p->batteries++;
                    }
                }
            }
        } else if (p->field_154 && p->station) {
            p->station = 0;
        }
    }
    ud = p->ydir << 4;
    if (!ud) {
        if (p->field_07c > 8)
            p->field_07c -= 8;
        else if (p->field_07c < -8)
            p->field_07c += 8;
        else
            p->field_07c = 0;
    }
    if (p->field_10c < 0)
        p->field_10c = 0;
    if (p->field_124 > 0)
        p->field_124--;
    else if (p->field_124 < 0)
        p->field_124++;
    if (p->field_11c > 0)
        p->field_11c--;
    p->field_0f8 = 7;
    p->field_041 = p->field_058;
    p->anim = anim_sets[13] + p->field_041;
    drain = 0;
    switch (p->field_041) {
    case 0xd:
    case 0xf:
        if (p->field_104) {
            p->x = p->start_x;
            p->y = p->start_y;
            p->field_150 = 0;
            p->field_060 = 7000;
            p->in_water = 0;
            fn_409880(p, 0x3e, 0);
        }
        break;
    case 0x3e:
        if (!p->field_104)
            break;
        fn_409880(p, 0x22, 0);
        break;
    case 0x39:
    case 0x3a:
    case 0x3b:
        break;
    case 7:
        if (p->field_060 < 7000)
            p->field_060 += 70;
        k = p->field_060;
        p->field_03c = k / 700 + (((unsigned)game_ticks >> 2) & 1);
        if (p->field_03c < 0)
            p->field_03c = 0;
        else if (p->field_03c > 9)
            p->field_03c = 9;
        p->frame = anims[p->anim].frames[p->field_03c];
        if (k < 7000)
            return;
        p->field_060 = 7000;
        p->station = 0;
        fn_409880(p, 0x23, 0x10);
        break;
    case 0x18:
        p->field_0e4 = sound_loop(0, 0, 0x1d, 0, 0, p->field_0e4);
        p->field_0f8 = 7;
        if (p->field_104) {
            p->field_154 = 0;
            fn_409880(p, 0x23, 0x10);
        }
        break;
    case 0x17:
        p->field_0e4 = sound_loop(0, 0, 0x1d, 0, 0, p->field_0e4);
        p->field_0f8 = 7;
        if (p->field_104) {
            p->field_154 = 0;
            fn_409880(p, 0x23, 0x10);
        }
        break;
    case 0xa:
        p->y = objects[p->field_150].y0 - 130*65536;
        p->field_0f8 = 14;
        break;
    case 9:
    case 0xb:
        p->field_0f8 = 7;
        break;
    case 0x1b:
        p->field_0f8 = 4;
        if (p->field_104) {
            p->field_0d4 = 1;
            fn_409880(p, 0x1c, 1);
        }
        break;
    case 0x1c:
        p->field_0f8 = 4;
        p->field_0d4++;
        if (any_key((InputBits *)((char *)p + 0x1d0)) || p->field_0d4 >= anims[p->anim].count * 12)
            fn_409880(p, 0x1d, 0);
        break;
    case 0x1e:
        p->field_0f8 = 4;
        if (p->field_104) {
            p->field_0d4 = 1;
            fn_409880(p, 0x1f, 1);
        }
        break;
    case 0x1f:
        p->field_0f8 = 4;
        p->field_0d4++;
        if (any_key((InputBits *)((char *)p + 0x1d0)) || p->field_0d4 >= anims[p->anim].count * 12)
            fn_409880(p, 0x1d, 0);
        break;
    case 0x32:
        if (p->field_0fc == 0) {
            if (p->field_03c == 11)
                sound_play(0, 0, 0x34, 0, 0);
            else if (p->field_03c == 15 || p->field_03c == 35)
                sound_play(0, 0, 0x35, 0, 0);
        }
        p->field_0f8 = 3;
        if (p->field_104) {
            fn_409c00(p);
        } else if (!any_key((InputBits *)((char *)p + 0x1d0))) {
            if (p->field_03c > 8 && p->field_03c < 40)
                p->xspeed = -p->field_045 << 16;
        } else {
            p->xspeed = 0;
            fn_409c00(p);
        }
        break;
    case 1:
    case 5:
        p->xspeed = 0;
        p->yspeed = 0;
        p->field_0f8 = 2;
        if (p->field_104)
            fn_409c00(p);
        break;
    case 0x41:
        p->field_0e4 = sound_loop(0, 0, 0x17, 0, 0, p->field_0e4);
        drain = 25;
        fn_409c00(p);
        break;
    case 0x42:
        p->field_0e4 = sound_loop(0, 0, 0x17, 0, 0, p->field_0e4);
        drain = 25;
        fn_409c00(p);
        break;
    case 0x19:
        p->field_0f8 = 7;
        if (p->in_water > 0)
            fn_409880(p, 0x1a, 0);
        else if (p->standing_on || !p->near_water || !p->field_0b0)
            fn_409c00(p);
        break;
    case 0x1a:
        p->field_0f8 = 3;
        if (p->field_104) {
            if (p->xspeed == 0)
                fn_409880(p, 0x42, 1);
            else
                fn_409880(p, 0x41, 1);
        }
        break;
    case 0xe:
        p->field_0e4 = sound_loop(0, 0, 0x18, 0, 0, p->field_0e4);
        fn_409e30(1);
        break;
    case 0x20:
        if (p->field_03c == 8 && p->field_0fc == 0)
            sound_play(0, 0, 0x31, 0, 0);
        fn_409c00(p);
        break;
    case 0x21:
        if (p->field_03c == 8 && p->field_0fc == 0)
            sound_play(0, 0, 0x31, 0, 0);
        fn_409c00(p);
        break;
    case 0:
        fn_409c00(p);
        if (!p->field_0bc)
            fn_409880(p, 0x23, 0x10);
        break;
    case 0x25:
    case 0x26:
    case 0x27:
        p->field_0f8 = 3;
        if (p->field_104) {
            p->field_05c = 0;
            fn_409880(p, 0, 4);
        }
        break;
    case 0x28:
        drain = 3;
        p->field_0f8 = 3;
        if (p->field_104)
            fn_409880(p, 0x29, 1);
        break;
    case 0x29:
        drain = 4;
        if (p->yspeed >= -0x10000)
            fn_409880(p, 0x2a, 0);
        break;
    case 0x2a:
        drain = 1;
        p->field_0f8 = 3;
        if (p->field_104) {
            if (p->near_water > 0)
                fn_409880(p, 0x19, 0);
            else
                fn_409880(p, 0x2b, 0);
        }
        break;
    case 0x2b:
        drain = -1;
        if (p->near_water > 0) {
            fn_409880(p, 0x19, 0);
        } else if (p->in_water > 0) {
            fn_409880(p, 0x1a, 0);
        } else if (!p->field_0b0) {
            if (p->xspeed == 0)
                fn_409880(p, 0x2c, 0);
            else
                fn_409880(p, 0, 4);
        }
        break;
    case 0x46:
        drain = 3;
        p->field_0f8 = 3;
        if (p->field_104)
            fn_409880(p, 0x47, 1);
        break;
    case 0x47:
        drain = 4;
        if (p->yspeed >= -0x10000)
            fn_409880(p, 0x48, 0);
        break;
    case 0x48:
        drain = 1;
        p->field_0f8 = 3;
        if (p->field_104) {
            if (p->near_water > 0)
                fn_409880(p, 0x19, 0);
            else
                fn_409880(p, 0x49, 0);
        }
        break;
    case 0x49:
        drain = -1;
        if (p->near_water > 0) {
            fn_409880(p, 0x19, 0);
        } else if (p->in_water > 0) {
            fn_409880(p, 0x19, 0);
        } else if (!p->field_0b0) {
            if (p->xspeed == 0)
                fn_409880(p, 0x4a, 0);
            else
                fn_409880(p, 0, 4);
        }
        break;
    case 0x4a:
        p->field_0f8 = 3;
    case 0x2c:
        drain = -1;
        if (p->xspeed)
            fn_409880(p, 0, 4);
        else if (p->field_104)
            fn_409880(p, 0, 0x10);
        break;
    case 0x3c:
        p->field_0f8 = 6;
        drain = 1;
        fn_409c00(p);
        break;
    case 0x38:
        p->field_0f8 = 9 - (p->xspeed > 0 ? p->xspeed : -p->xspeed) / 65536;
        drain = 1;
        fn_409c00(p);
        break;
    case 0x40:
        p->field_0f8 = 9 - (p->xspeed > 0 ? p->xspeed : -p->xspeed) / 65536;
        drain = 1;
        fn_409c00(p);
        break;
    case 0x1d:
    case 0x35:
    case 0x36:
    case 0x37:
        p->field_0f8 = 3;
        if (p->field_104)
            fn_409c00(p);
        break;
    case 0xc:
        p->field_0f8 = 10;
        if (p->field_03c == 19 && p->field_0fc == 0)
            sound_play(0, 0, 0x28, 0, 0);
        fn_409e30(1);
        break;
    case 0x43:
        if (p->field_104)
            fn_409880(p, 0x44, 1);
        break;
    case 0x44:
        if (p->field_07c > 0)
            p->field_07c -= 4;
        else if (p->field_07c > -150)
            p->field_07c -= 4;
        if (ud > -16)
            fn_409880(p, 0x22, 0);
        fn_409c00(p);
        break;
    case 0x45:
        p->field_07c /= 2;
        if (p->field_104) {
            p->field_07c = 0;
            fn_409880(p, 0x23, 0);
        }
        if (p->ydir > -1)
            fn_409880(p, 0x22, 0);
        break;
    case 0x10:
        if (p->field_104)
            fn_409880(p, 0x11, 1);
        break;
    case 0x11:
        if (p->field_07c < 0)
            p->field_07c += 8;
        else if (p->field_07c < 150)
            p->field_07c += 4;
        if (ud < 16)
            fn_409880(p, 0x22, 0);
        fn_409c00(p);
        break;
    case 0x12:
        p->field_07c /= 2;
        if (p->field_104) {
            p->field_07c = 0;
            fn_409880(p, 0x23, 0);
        }
        if (p->ydir < 1)
            fn_409880(p, 0x22, 0);
        break;
    case 0x16:
        if (p->field_11c)
            break;
    case 0x22:
    case 0x23:
    case 0x24:
        fn_409c00(p);
        break;
    default:
        fn_409880(p, 0x22, 0);
        break;
    }
    if (players[0].field_1dc) {
        i = (rnd() & 7) + 4;
        do {
            fn_4161b0((((rnd() & 0x1f) - 15) * 65536) + players[0].x, players[0].y - (rnd() & 7) * 65536);
        } while (--i > 0);
    }
    if (drain >= 0) {
        if (drain == 0) {
            if (game_ticks & 1)
                p->field_060--;
        } else {
            p->field_060 -= drain;
        }
    }
    if (p->field_064 > 0 && p->field_060 <= 0) {
        p->field_060 = -1;
        p->field_118--;
    }
    p->field_064 = p->field_060;
    p->field_0fc++;
    if (p->field_0fc > p->field_0f8) {
        p->field_0fc = 0;
        p->field_03c++;
        if (p->anim == anim_sets[13] + 0x40 || p->anim == anim_sets[13] + 0x38 || p->anim == anim_sets[13] + 0x3c) {
            if (p->field_03c == 4)
                sound_play(0, 0, 0x24, 0x10, 0);
            else if (p->field_03c == 8)
                sound_play(0, 0, 0x25, 0x10, 0);
        }
        if (p->field_03c >= anims[p->anim].count) {
            if (p->field_100 == 0) {
                p->field_03c = anims[p->anim].count - 1;
                p->field_104++;
            } else {
                p->field_03c = 0;
                p->field_104++;
            }
        }
    } else if (p->field_03c >= anims[p->anim].count) {
        p->field_03c = 0;
    }
    p->frame = anims[p->anim].frames[p->field_03c];
}

typedef struct MenuDef {                /* 0x10 bytes: an entry of the window's menu */
    unsigned short id;                  /* 0x00: low byte: 1 opens a submenu, 2 closes it, 0x10 a line, 0x11 the end, 0x22-0x25 a tick on a variable,
                                         * others a command; 0x1000 grey, 0x2000/0x4000 ticked, 0x4000 with a dot, 0x8000 left out */
    unsigned short group;               /* 0x02 */
    char *text;                         /* 0x04 */
    void *ptr;                          /* 0x08: the variable behind 0x22-0x25 */
    int value;                          /* 0x0c: its bit or value */
} MenuDef;

extern MenuDef *menu_44b870;            /* 0x44b870 */

/* 0x41dc90: build the window's menu from its table: submenus, ticks, and the colour depths and sizes the display can do */
void menu_build(void)
{
    MenuDef *item = menu_44b870;
    int last = -1;
    int n = 0;
    MENUITEMINFO mii;
    HMENU menus[8];
    int pos[8];
    char buf[128];
    int depth, type, i;
    VideoMode38 *m;
    UINT state;

    if (video_system == 5)
        return;
    if (value_453b8c)
        ((void (*)(int))value_453b8c)(0);
    while (DeleteMenu(hmenu_453b94, 0, MF_BYPOSITION))
        ;
    if (flag_4548b0)
        return;
    depth = 0;
    menus[0] = hmenu_453b94;
    pos[0] = 0;
    for (; (item->id & 0xff) != 0x11; item++) {
        if (item->id & 0x8000)
            continue;
        memset(&mii, 0, sizeof(mii));
        mii.cbSize = sizeof(mii);
        mii.fMask = MIIM_STATE | MIIM_ID | MIIM_TYPE;
        mii.fType = 0;
        mii.wID = (item - menu_44b870) + 0x9dd0;
        type = item->id & 0xff;
        if (type != 2 && type != 0x10) {
            mii.dwTypeData = item->text;
            mii.cch = strlen(item->text);
        }
        if (item->id & 0x1000)
            mii.fState |= 3;
        if (item->id & 0x6000)
            mii.fState |= 8;
        if (item->id & 0x4000)
            mii.fType = 0x200;
        if (type == 0x10 && last == 0x10)
            type = 0;
        switch (type) {
        case 0:
            break;
        case 1:
            menus[depth + 1] = CreateMenu();
            pos[depth + 1] = 0;
            mii.hSubMenu = menus[depth + 1];
            mii.fMask |= MIIM_SUBMENU;
            InsertMenuItem(menus[depth], pos[depth]++, 1, &mii);
            depth++;
            last = 1;
            break;
        case 2:
            if (last == 0x10)
                RemoveMenu(menus[depth], --pos[depth], MF_BYPOSITION);
            last = 2;
            depth--;
            break;
        case 0x10:
            mii.fType = MFT_SEPARATOR;
            InsertMenuItem(menus[depth], pos[depth]++, 1, &mii);
            last = 0x10;
            break;
        case 0x22:
            if (*(char *)item->ptr)
                mii.fState |= 8;
            InsertMenuItem(menus[depth], pos[depth]++, 1, &mii);
            last = 0x22;
            break;
        case 0x23:
            if (*(char *)item->ptr & (char)item->value)
                mii.fState |= 8;
            InsertMenuItem(menus[depth], pos[depth]++, 1, &mii);
            last = 0x23;
            break;
        case 0x24:
            if (*(int *)item->ptr & item->value)
                mii.fState |= 8;
            InsertMenuItem(menus[depth], pos[depth]++, 1, &mii);
            last = 0x24;
            break;
        case 0x25:
            if (*(int *)item->ptr == item->value)
                mii.fState |= 8;
            mii.fType |= 0x200;
            InsertMenuItem(menus[depth], pos[depth]++, 1, &mii);
            last = 0x25;
            break;
        case 0x42:
            if (!byte_44c618)
                mii.fState |= 3;
            InsertMenuItem(menus[depth], pos[depth]++, 1, &mii);
            last = 0x42;
            break;
        case 0x43:
            if (!byte_44c618)
                mii.fState |= 3;
            if (!byte_44b89c)
                mii.fState |= 8;
            InsertMenuItem(menus[depth], pos[depth]++, 1, &mii);
            last = 0x43;
            break;
        case 0x44:
            if (!byte_44c618)
                mii.fState |= 3;
            if (!byte_44b898)
                mii.fState |= 8;
            InsertMenuItem(menus[depth], pos[depth]++, 1, &mii);
            last = 0x44;
            break;
        case 0x46:
            if (byte_453bcc) {
                mii.fState |= 8;
                InsertMenuItem(menus[depth], pos[depth]++, 1, &mii);
                last = 0x46;
            } else {
                InsertMenuItem(menus[depth], pos[depth]++, 1, &mii);
                last = 0x46;
            }
            break;
        case 0x30:
            if (!fnptr_4548cc)
                break;
            state = mii.fState;
            mii.fType |= 0x200;
            mii.dwTypeData = buf;
            for (i = 0; i < 4; i++) {
                if (dword_4548c4 & (1 << i)) {
                    mii.fState = state | (dword_4db224 / 8 - 1 == i) * 8;
                    if (!(dword_4548c8 & (1 << i)))
                        mii.fState |= 3;
                    mii.wID = 0xa028 + i;
                    sprintf(buf, item->text, (i + 1) * 8);
                    mii.cch = strlen(buf);
                    InsertMenuItem(menus[depth], pos[depth]++, 1, &mii);
                    last = 0x30;
                }
            }
            break;
        case 0x31:
            if (!fnptr_4548d0)
                break;
            state = mii.fState;
            mii.fType |= 0x200;
            mii.dwTypeData = buf;
            mii.fMask |= MIIM_DATA;
            for (i = mode_cnt_4548e8 - 1, m = &modes_4548e4[i]; i >= 0; i--, m--) {
                if (m->kind == 4 && dd_alt_44c8fc)
                    break;
                if (m->kind == 4 && m->bpp == dword_4db224 && fnptr_4548d0(m)) {
                    if (n == 64)
                        break;
                    sprintf(buf, item->text, m->width, m->height);
                    mii.dwItemData = gdi_res_44cd20[i];
                    mii.fState = state | ((m->width == screen_width && m->height == screen_height) << 3);
                    mii.cch = strlen(buf);
                    mii.wID = 0xa032 + n;
                    menu_modes_452c70[n++] = (((unsigned char)*(int *)&video_system << 12 | (unsigned short)m->height) << 16) | (unsigned short)m->width;
                    InsertMenuItem(menus[depth], pos[depth]++, 1, &mii);
                    last = 0x31;
                }
            }
            break;
        case 0x32:
            if (!fnptr_4548d0)
                break;
            mii.dwTypeData = buf;
            for (i = mode_cnt_4548e8 - 1, m = &modes_4548e4[i]; i >= 0; i--, m--) {
                if (m->kind == 5 && m->bpp == dword_4db224 && fnptr_4548d0(m)) {
                    if (n == 64)
                        break;
                    sprintf(buf, item->text, m->width, m->height, "DirectDraw");
                    mii.wID = 0xa032 + n;
                    mii.cch = strlen(buf);
                    menu_modes_452c70[n++] = ((m->kind << 12 | (unsigned short)m->height) << 16) | (unsigned short)m->width;
                    InsertMenuItem(menus[depth], pos[depth]++, 1, &mii);
                    last = 0x32;
                }
            }
            break;
        case 0x33:
            if (dword_44c910 != 3)
                break;
            if (dword_4548c0)
                mii.fState |= 8;
            InsertMenuItem(menus[depth], pos[depth]++, 1, &mii);
            last = 0x33;
            break;
        default:
            InsertMenuItem(menus[depth], pos[depth]++, 1, &mii);
            last = type;
            break;
        }
    }
    SetMenu(main_window, hmenu_453b94);
    DrawMenuBar(main_window);
}

extern RECT win_rect_453398;            /* 0x453398 */
extern BOOL CALLBACK dlg_sound_proc(HWND, UINT, WPARAM, LPARAM); /* 0x420dc0 */
extern BOOL CALLBACK dlg_viewer_proc(HWND, UINT, WPARAM, LPARAM); /* 0x423bf0 */

#define WINSTATE (*(TitleState *)window_state)
#define VIDEO_SET(m) (((void (*)(VideoMode *))fnptr_4548cc)(m))

static __inline int dialog_in(int id, DLGPROC proc, LPARAM arg)
{
    unsigned int t = timer_now_in();
    unsigned char full = video_system == 5;
    int r;

    if (full)
        fn_428650(0);
    r = DialogBoxParamA(hinst_453b60, MAKEINTRESOURCE(id), main_window, proc, arg);
    if (full)
        fn_4289c0();
    timer_pause_453b80 += timer_now_in() - t;
    return r;
}

/* 0x41e610: the window procedure: title bar, cursor, keys and mouse into their queues, menu commands, sizing in whole multiples
 *
 * differs: 10 rows: the order of the terms in three sums of WM_SIZING, and one lea scheduled earlier */
LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    extern int screen_height;           /* 0x4db258 */
    RECT rc;
    LRESULT res;
    RECT work;
    VideoMode m;

    if (flag_453b74)
        return DefWindowProc(hwnd, LOWORD(msg), wParam, lParam);
    switch (LOWORD(msg)) {
    case WM_CREATE:
        WINSTATE.pad_08[0] = 0;
        WINSTATE.pad_08[1] = 0;
        WINSTATE.field_00 = (int)hicon_453b68;
        WINSTATE.field_04 = 7;
        WINSTATE.field_19 = 1;
        buf_4533f4 = 0;
        window_update_title(hwnd, window_state);
        break;
    case WM_SIZE:
        GetClientRect(hwnd, &win_rect_453398);
        GetWindowRect(hwnd, &rc);
        if (rc.right - rc.left != WINSTATE.width) {
            window_update_title(hwnd, window_state);
            WINSTATE.width = rc.right - rc.left;
        }
        if (video_system == 4 && !IsIconic(main_window) && !(flags_4548e0 & 3) && dword_44c910 == 4) {
            m = video_mode_default;
            m.width = win_w_4533a0 - 1;
            m.height = win_h_4533a4 - 1;
            VIDEO_SET(&m);
        }
        return 0;
    case WM_KILLFOCUS:
        memset(keys_4db2c0, 0, 0x200);
        break;
    case WM_SETFOCUS: {
        int i;

        memset(keys_4db2c0, 0, 0x203);
        for (i = 2; i < 0x100; i++)
            keys_4db2c0[i] = ((unsigned)GetAsyncKeyState(i) >> 15) & 1;
        keys_4db2c0[0x200] = GetKeyState(VK_CAPITAL) & 1;
        keys_4db2c0[0x202] = GetKeyState(VK_SCROLL) & 1;
        keys_4db2c0[0x201] = GetKeyState(VK_NUMLOCK) & 1;
        break;
    }
    case WM_CLOSE:
        quit_flag_453bd0 = 1;
        return 0;
    case WM_ACTIVATEAPP:
        byte_453bcc = wParam == 0;
        break;
    case WM_SETTEXT:
        if (win_mode_453bc4 == 2 || !WINSTATE.active_flag)
            break;
        LockWindowUpdate(hwnd);
        DefWindowProc(hwnd, WM_SETTEXT, wParam, lParam);
        LockWindowUpdate(0);
        fn_42ba30(hwnd, window_state, GetActiveWindow() == hwnd, 0);
        return 1;
    case WM_SYSCOLORCHANGE:
    case WM_WININICHANGE:
    case WM_DEVMODECHANGE:
        bpp_453b7c = GetDeviceCaps(hdc_453b64, BITSPIXEL);
        win_border_w = GetSystemMetrics(SM_CXFRAME) * 2 + 5;
        win_border_h = GetSystemMetrics(SM_CYFRAME) * 2 + GetSystemMetrics(SM_CYCAPTION) + 5;
        if (!flag_4548b0)
            win_border_h += GetSystemMetrics(SM_CYMENU);
        fn_41fb80();
        fn_4265b0();
        window_update_title(hwnd, window_state);
        return 0;
    case WM_PAINT:
        if (video_system == 5) {
            PAINTSTRUCT ps;

            BeginPaint(hwnd, &ps);
            EndPaint(hwnd, &ps);
            return 1;
        }
        fn_427ed0(hwnd);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_SETCURSOR: {
        unsigned short hit = (unsigned short)lParam;

        if (hit == HTCLIENT) {
            if (cursor_mode_44b8ac && (cursor_mode_44b8ac != 2 || video_system != 5)) {
                if (cursor_cnt_453b88 < 0)
                    cursor_cnt_453b88 = ShowCursor(1);
                SetCursor(LoadCursor(0, IDC_ARROW));
                return 1;
            }
            if (cursor_cnt_453b88 >= 0)
                cursor_cnt_453b88 = ShowCursor(0);
            return 1;
        }
        if (cursor_cnt_453b88 < 0)
            cursor_cnt_453b88 = ShowCursor(1);
        if (hit == HTBOTTOM || hit == HTTOP)
            SetCursor(LoadCursor(0, IDC_SIZENS));
        else if (hit == HTLEFT || hit == HTRIGHT)
            SetCursor(LoadCursor(0, IDC_SIZEWE));
        else if (hit == HTTOPLEFT || hit == HTBOTTOMRIGHT)
            SetCursor(LoadCursor(0, IDC_SIZENWSE));
        else if (hit == HTTOPRIGHT || hit == HTBOTTOMLEFT)
            SetCursor(LoadCursor(0, IDC_SIZENESW));
        else
            SetCursor(LoadCursor(0, IDC_ARROW));
        return 1;
    }
    case WM_GETMINMAXINFO:
        if (screen_width <= 0 || screen_height <= 0)
            return 1;
        if (dword_44c910 != 4) {
            ((MINMAXINFO *)lParam)->ptMinTrackSize.x = win_border_w + screen_width;
            ((MINMAXINFO *)lParam)->ptMinTrackSize.y = win_border_h + screen_height;
        }
        return 0;
    case WM_NCPAINT:
        if (video_system != 4 || IsIconic(main_window) || (flags_4548e0 & 3))
            return 0;
        GetWindowRect(hwnd, &rc);
        if (rc.right - rc.left != WINSTATE.width) {
            window_update_title(hwnd, window_state);
            WINSTATE.width = rc.right - rc.left;
        }
        if (!WINSTATE.active_flag)
            break;
        if (wParam <= 1) {
            HRGN rgn = CreateRectRgnIndirect(&rc);

            fn_42ba30(hwnd, window_state, GetActiveWindow() == hwnd, rgn);
            res = DefWindowProc(hwnd, WM_NCPAINT, (WPARAM)rgn, lParam);
            DeleteObject(rgn);
        } else {
            fn_42ba30(hwnd, window_state, GetActiveWindow() == hwnd, (HRGN)wParam);
            res = DefWindowProc(hwnd, WM_NCPAINT, wParam, lParam);
        }
        return res;
    case WM_NCACTIVATE:
        if (video_system != 4 || IsIconic(main_window) || (flags_4548e0 & 3))
            break;
        if (!WINSTATE.active_flag)
            break;
        fn_42ba30(hwnd, window_state, wParam, 0);
        return 1;
    case WM_NCLBUTTONDOWN:
        if (win_mode_453bc4 == 2 || !WINSTATE.active_flag)
            break;
        DefWindowProc(hwnd, WM_NCLBUTTONDOWN, wParam, lParam);
        fn_42ba30(hwnd, window_state, GetActiveWindow() == hwnd, 0);
        return 1;
    case WM_CHAR:
    case WM_DEADCHAR:
        if (!in_menu_453bb8)
            key_queue[key_queue_count++ & 0xff] = (char)wParam;
        return 0;
    case WM_COMMAND: {
        unsigned int cmd = wParam & 0xffff;
        VideoMode m;

        if (cmd >= 0xa032 && cmd <= 0xa095) {
            if (fnptr_4548cc) {
                unsigned int dim = menu_modes_452c70[cmd - 0xa032];
                m = video_mode_default;

                m.width = dim & 0xffff;
                m.height = (dim >> 16) & 0xfff;
                m.driver = (dim >> 28) & 0xf;
                VIDEO_SET(&m);
            }
        } else if (cmd >= 0x9dd0 && cmd < 0x9ed0) {
            MenuDef *item = &menu_44b870[cmd - 0x9dd0];

            switch (item->id & 0xff) {
            case 0x46:
                byte_453bcc ^= 4;
                break;
            case 0x45:
                quit_flag_453bd0 = 3;
                break;
            case 0x40:
                if ((unsigned int)ShellExecuteA(main_window, "open", (char *)item->ptr, reg_class_4522bc, reg_class_4522bc, SW_SHOWNORMAL) <= 32)
                    info_dialog(no_browser_449af4);
                break;
            case 0x41:
                dialog_in(0x89, dlg_viewer_proc, (LPARAM)item->ptr);
                break;
            case 0x42: {
                unsigned int t = timer_now_in();

                dialog_in(0x77, dlg_sound_proc, 0);
                timer_pause_453b80 += timer_now_in() - t;
                break;
            }
            case 0x43:
                byte_44b89c ^= 1;
                fn_425420();
                break;
            case 0x44:
                byte_44b898 ^= 1;
                fn_425420();
                break;
            case 0x21:
                ((void (*)(int))item->ptr)(item->value);
                break;
            case 0x22:
                *(char *)item->ptr = !*(char *)item->ptr;
                break;
            case 0x23:
                *(char *)item->ptr ^= (char)item->value;
                break;
            case 0x24:
                *(int *)item->ptr ^= item->value;
                break;
            case 0x25:
                *(int *)item->ptr = item->value;
                break;
            case 0x33:
                dword_4548c0 ^= 1;
                if (!dword_4548c0)
                    fn_41fb80();
                break;
            }
        } else {
            switch (cmd) {
            case 0xa028:
            case 0xa029:
            case 0xa02b: {
                cmd = (cmd - 0xa027) * 8;
                log_printf("WIN: Switch to bit depth %u BPP", cmd);
                m = video_mode_default;
                m.bpp = (unsigned char)cmd;
                m.has_masks = 0;
                VIDEO_SET(&m);
                break;
            }
            }
        }
        break;
    }
    case WM_SYSCOMMAND:
        switch (wParam & 0xfff0) {
        case SC_MINIMIZE:
            if (flag_4548bc && video_system == 4)
                break;
            fn_428650(1);
            return 0;
        case SC_KEYMENU:
            if (!flag_4548b4)
                break;
            return 0;
        case SC_MONITORPOWER:
            if ((dword_4539c8 & 1) || timer_now_in() < pwr_next_452c6c)
                return 0;
            log_printf("WIN: Monitor low-power activating");
            lost_453ba8 = 1;
            break;
        case SC_SCREENSAVE:
            if ((dword_4539c8 & 1) || timer_now_in() < ss_next_453760)
                return 0;
            log_printf("WIN: Screensaver activating");
            lost_453ba8 = 1;
            break;
        }
        break;
    case WM_INITMENU:
        menu_build();
        return 0;
    case WM_ENTERMENULOOP:
        in_menu_453bb8 = 1;
        return 0;
    case WM_EXITMENULOOP: {
        int i;

        in_menu_453bb8 = 0;
        for (i = 0; i < 0x200; i++) {
            if (keys_4db2c0[i]) {
                keys_4db2c0[i] = 0;
                ((unsigned short *)key2_queue)[key2_queue_count++ & 0xff] = i | 0x8000;
            }
        }
        return 0;
    }
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
        SetForegroundWindow(hwnd);
    case WM_MOUSEMOVE:
    case WM_LBUTTONUP:
    case WM_RBUTTONUP:
    case WM_MBUTTONUP:
        fn_424770(wParam, lParam);
        break;
    case WM_SIZING: {
        RECT *r = (RECT *)lParam;
        unsigned int sx, sy, i;
        int w, h;

        if (dword_4548c0 == 1 || screen_width <= 0 || screen_height <= 0)
            return 1;
        SystemParametersInfo(SPI_GETWORKAREA, 0, &work, 0);
        if (dword_44c910 == 0) {
            if (wParam == WMSZ_LEFT || wParam == WMSZ_BOTTOMLEFT || wParam == WMSZ_TOPLEFT)
                r->left = r->right - win_border_w - screen_width;
            if (wParam == WMSZ_RIGHT || wParam == WMSZ_BOTTOMRIGHT || wParam == WMSZ_TOPRIGHT)
                r->right = r->left + win_border_w + screen_width;
            if (wParam == WMSZ_TOP || wParam == WMSZ_TOPLEFT || wParam == WMSZ_TOPRIGHT)
                r->top = r->bottom - win_border_h - screen_height;
            if (wParam == WMSZ_BOTTOM || wParam == WMSZ_BOTTOMLEFT || wParam == WMSZ_BOTTOMRIGHT)
                r->bottom = r->top + win_border_h + screen_height;
            return 1;
        }
        if (dword_44c910 == 4)
            return 1;
        if (wParam == WMSZ_LEFT || wParam == WMSZ_BOTTOMLEFT || wParam == WMSZ_TOPLEFT) {
            w = (r->right - r->left - win_border_w + screen_width / 2) / (unsigned int)screen_width * screen_width + win_border_w;
            while (r->right - w < work.left)
                w -= screen_width;
            r->left = r->right - w;
        }
        if (wParam == WMSZ_RIGHT || wParam == WMSZ_BOTTOMRIGHT || wParam == WMSZ_TOPRIGHT) {
            w = (r->right - r->left - win_border_w + screen_width / 2) / (unsigned int)screen_width * screen_width + win_border_w;
            while (r->left + w > work.right)
                w -= screen_width;
            r->right = r->left + w;
        }
        if (wParam == WMSZ_TOP || wParam == WMSZ_TOPLEFT || wParam == WMSZ_TOPRIGHT) {
            h = (r->bottom - r->top - win_border_h + screen_height / 2) / (unsigned int)screen_height * screen_height + win_border_h;
            while (r->bottom - h < work.top)
                h -= screen_height;
            r->top = r->bottom - h;
        }
        if (wParam == WMSZ_BOTTOM || wParam == WMSZ_BOTTOMLEFT || wParam == WMSZ_BOTTOMRIGHT) {
            h = (r->bottom - r->top - win_border_h + screen_height / 2) / (unsigned int)screen_height * screen_height + win_border_h;
            while (r->top + h > work.bottom)
                h -= screen_height;
            r->bottom = r->top + h;
        }
        sx = (r->right - win_border_w - r->left) / (unsigned int)screen_width;
        sy = (r->bottom - r->top - win_border_h) / (unsigned int)screen_height;
        if (sx == 1 && sy == 1) {
            for (i = 0; i < scale_count_453bd8; i++) {
                if (MAKELONG(screen_width, screen_height) == scales_453660[i].dim) {
                    if (i != scale_count_453bd8 - 1)
                        scales_453660[i] = scales_453660[scale_count_453bd8 - 1];
                    scale_count_453bd8--;
                }
            }
        } else {
            for (i = 0; i < scale_count_453bd8; i++) {
                if (MAKELONG(screen_width, screen_height) == scales_453660[i].dim) {
                    scales_453660[i].scale = MAKELONG(sx, sy);
                    break;
                }
            }
            if (i == scale_count_453bd8 && scale_count_453bd8 < 32) {
                scales_453660[i].dim = MAKELONG(screen_width, screen_height);
                scales_453660[i].scale = MAKELONG(sx, sy);
                scale_count_453bd8++;
            }
        }
        return 1;
    }
    }
    return DefWindowProc(hwnd, LOWORD(msg), wParam, lParam);
}


static __inline LRESULT key_in(WPARAM wParam, LPARAM lParam)
{
    unsigned char down;
    unsigned int key;

    down = lParam >= 0;
    key = (lParam >> 16) & 0x100;
    if (flag_453bd4)
        down = 0;
    if (down == 1) {
        unsigned int t = timer_now_in();

        ss_next_453760 = t + ss_timeout_453a24;
        pwr_next_452c6c = t + pwr_timeout_4537b8;
        if (wParam == VK_F4 && (GetAsyncKeyState(VK_MENU) & 0x8000))
            quit_flag_453bd0 = 2;
    }
    if (wParam < 0x100 && !in_menu_453bb8) {
        if (wParam == VK_PAUSE) {
            if (!pause_key_453bec)
                keys_4db2c0[key | wParam] ^= 1;
            pause_key_453bec ^= 1;
            return 0;
        }
        if (wParam == VK_RETURN && down == 1 && !flag_4548b8 && (keys_4db2c0[VK_MENU] || keys_4db2c0[0x100 | VK_MENU])) {
            lost_453ba4 ^= 1;
            return 0;
        }
        key |= wParam;
        if (key == VK_CAPITAL)
            keys_4db2c0[0x200] = GetKeyState(key) & 1;
        else if (key == VK_SCROLL)
            keys_4db2c0[0x202] = GetKeyState(key) & 1;
        else if (key == (0x100 | VK_NUMLOCK))
            keys_4db2c0[0x201] = GetKeyState(VK_NUMLOCK) & 1;
        key2_queue[key2_queue_count++ & 0xff] = key | (down ? 0 : 0x8000);
        keys_4db2c0[key] = down;
    }
    return 0;
}

/* 0x41f810: keyboard hook: marks keys up and down, queues them for the game, Pause, Alt+F4 and Alt+Enter */
LRESULT CALLBACK keyboard_hook(int code, WPARAM wParam, LPARAM lParam)
{
    if (code < 0)
        return CallNextHookEx(kbd_hook_453788, code, wParam, lParam);
    return key_in(wParam, lParam);
}

extern HWND viewer_edit_453658;         /* 0x453658 */

typedef struct EditStream {             /* 0x0c bytes: EDITSTREAM */
    File *cookie;                       /* 0x00 */
    int error;                          /* 0x04 */
    int (__stdcall *read)(File *, void *, int, int *); /* 0x08 */
} EditStream;

/* 0x423bf0: dialog that shows a text file (lParam: its name) in a rich edit control */
BOOL CALLBACK dlg_viewer_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    RECT rc;

    switch (msg) {
    case WM_ACTIVATE:
        if (dlg_state_453a28.active_flag) {
            fn_42ba30(hwnd, &dlg_state_453a28, (wParam == 1 || wParam == 2) ? 1 : 0, 0);
            return 1;
        }
        break;
    case WM_SIZE:
        GetClientRect(hwnd, &rc);
        SetWindowPos(viewer_edit_453658, 0, 0, 0, rc.right, rc.bottom, SWP_NOZORDER);
        return 0;
    case WM_CLOSE:
        EndDialog(hwnd, 0);
        return 0;
    case WM_INITDIALOG: {
        char title[128];
        EditStream es;
        File *f;
        HANDLE icon;

        f = fn_42ab10((const char *)lParam);
        if (!f) {
            dialog_in(0x8c, fn_4242b0, lParam);
            EndDialog(hwnd, 0);
            return 1;
        }
        sprintf(title, "Viewing File: %s", (const char *)lParam);
        SendMessageA(hwnd, WM_SETTEXT, 0, (LPARAM)title);
        LoadLibraryA("RICHED32.DLL");
        GetClientRect(hwnd, &rc);
        viewer_edit_453658 = CreateWindowExA(0, "RichEdit", reg_class_4522bc, 0x50310a84, 1, 1, rc.right - 2, rc.bottom - 2,
                                             hwnd, 0, hinst_453b60, 0);
        es.cookie = f;
        es.error = 0;
        es.read = fn_424260;
        SendMessageA(viewer_edit_453658, 0x449, 2, (LPARAM)&es);
        SendMessageA(viewer_edit_453658, EM_SETREADONLY, 1, 0);
        HideCaret(viewer_edit_453658);
        icon = LoadImageA(hinst_453b60, MAKEINTRESOURCEA(0x8a), IMAGE_ICON, 16, 16, LR_SHARED);
        SendMessageA(hwnd, WM_SETICON, 1, (LPARAM)icon);
        SetWindowLongA(hwnd, GWL_EXSTYLE, 0x300);
        SetForegroundWindow(hwnd);
        while (cursor_cnt_453b88 < 0)
            cursor_cnt_453b88 = ShowCursor(1);
        memset(&dlg_state_453a28, 0, sizeof(dlg_state_453a28));
        dlg_state_453a28.field_04 = 7;
        dlg_state_453a28.field_00 = (int)icon;
        dlg_state_453a28.field_19 = 1;
        window_update_title(hwnd, &dlg_state_453a28);
        return 1;
    }
    case WM_COMMAND:
        if ((wParam & 0xffff) == 1) {
            EndDialog(hwnd, wParam & 0xffff);
            return 0;
        }
        break;
    case WM_SYSCOLORCHANGE:
    case WM_WININICHANGE:
    case WM_DEVMODECHANGE:
        bpp_453b7c = GetDeviceCaps(hdc_453b64, BITSPIXEL);
        window_update_title(hwnd, &dlg_state_453a28);
        return 1;
    case WM_NCACTIVATE:
        if (dlg_state_453a28.active_flag) {
            fn_42ba30(hwnd, &dlg_state_453a28, wParam, 0);
            return wParam;
        }
        break;
    case WM_NCPAINT:
        if (dlg_state_453a28.active_flag) {
            GetWindowRect(hwnd, &rc);
            if (rc.right - rc.left != dlg_state_453a28.width) {
                window_update_title(hwnd, &dlg_state_453a28);
                dlg_state_453a28.width = rc.right - rc.left;
            }
            if (wParam <= 1) {
                HRGN rgn = CreateRectRgnIndirect(&rc);
                fn_42ba30(hwnd, &dlg_state_453a28, GetActiveWindow() == hwnd, rgn);
                DefWindowProcA(hwnd, WM_NCPAINT, (WPARAM)rgn, lParam);
                DeleteObject(rgn);
                return 1;
            } else {
                fn_42ba30(hwnd, &dlg_state_453a28, GetActiveWindow() == hwnd, (HRGN)wParam);
                DefWindowProcA(hwnd, WM_NCPAINT, wParam, lParam);
                return 1;
            }
        }
        break;
    case WM_NCLBUTTONDOWN:
        if (dlg_state_453a28.active_flag) {
            DefWindowProcA(hwnd, WM_NCLBUTTONDOWN, wParam, lParam);
            fn_42ba30(hwnd, &dlg_state_453a28, GetActiveWindow() == hwnd, 0);
            return 1;
        }
        break;
    case WM_SETCURSOR: {
        unsigned short ht = LOWORD(lParam);
        if (ht == 0x0f || ht == 0x0c)
            SetCursor(LoadCursorA(0, IDC_SIZENS));
        else if (ht == 0x0a || ht == 0x0b)
            SetCursor(LoadCursorA(0, IDC_SIZEWE));
        else if (ht == 0x0d || ht == 0x11)
            SetCursor(LoadCursorA(0, IDC_SIZENWSE));
        else if (ht == 0x0e || ht == 0x10)
            SetCursor(LoadCursorA(0, IDC_SIZENESW));
        else
            SetCursor(LoadCursorA(0, IDC_ARROW));
        return 1;
    }
    }
    return 0;
}

/* 0x415cb0: draw one 16x16 quarter of a tile (part: 1 right, 2 lower), clipped to the view
 *
 * differs: 6 rows: which registers hold the count and the two row starts in the last loop */
void __fastcall tile_draw_quarter(int x, int y, int tile, int part)
{
    SurfaceWrap *screen = 0;
    RECT quarter, dst;
    RECT *src;

    quarter.left = 0;
    quarter.top = 0;
    quarter.right = 16;
    quarter.bottom = 16;
    src = &quarter;
    if (byte_45274c && byte_452748 && byte_45488d == 1) {
        screen = (SurfaceWrap *)fn_4278e0(1, 1);
        fn_427a80(screen);
        src = fn_415f80(tile);
    }
    if (part & 1)
        src->left += 16;
    if (part & 2)
        src->top += 16;
    src->right = src->left + 16;
    src->bottom = src->top + 16;
    dst.left = x;
    dst.top = y;
    dst.right = x + 16;
    dst.bottom = y + 16;
    if (dst.left < 0) {
        src->left -= dst.left;
        dst.left = 0;
    }
    if (dst.top < 0) {
        src->top -= dst.top;
        dst.top = 0;
    }
    if (dst.right > vp_w_471080) {
        src->right += vp_w_471080 - dst.right;
        dst.right = vp_w_471080;
    }
    if (dst.bottom > vp_h_470f70) {
        src->bottom += vp_h_470f70 - dst.bottom;
        dst.bottom = vp_h_470f70;
    }
    if (byte_45274c && byte_452748 && byte_45488d == 1) {
        if (dst.left < dst.right && dst.top < dst.bottom) {
            BltArgs blt;

            dst.left += vp_rect_471090.left;
            dst.right += vp_rect_471090.left;
            dst.top += vp_rect_471090.top;
            dst.bottom += vp_rect_471090.top;
            blt.dst = screen;
            blt.dst_rect = &dst;
            blt.src = (SurfaceWrap *)surface_4527e4;
            blt.src_rect = src;
            blt.field_10 = 2;
            blt.field_14 = 0;
            if (video_system == 5)
                ((void (__fastcall *)(BltArgs *))fn_ptr_4db248)(&blt);
            else
                fn_428ca0(&blt);
        }
        fn_427940(screen);
    } else {
        int w = dst.right - dst.left;
        int h = dst.bottom - dst.top;
        unsigned char solid = tile_flag_4a8be4[tile];

        if (w > 0 && h > 0) {
            unsigned char *d = (unsigned char *)(dst.top * dword_4db260 + dst.left + dword_4db264);
            unsigned char *s = tile_gfx_4a93e4[tile] + src->top * 32 + src->left;

            if (solid) {
                if (w == 16) {
                    __asm {
                        mov edx, h
                        mov edi, d
                        mov ecx, dword_4db260
                        mov esi, s
                    row16:
                        mov eax, [esi]
                        mov ebx, [esi + 4]
                        mov [edi], eax
                        mov [edi + 4], ebx
                        mov eax, [esi + 8]
                        mov ebx, [esi + 12]
                        mov [edi + 8], eax
                        mov [edi + 12], ebx
                        add edi, ecx
                        add esi, 32
                        dec edx
                        jne row16
                    }
                } else {
                    __asm {
                        mov edx, h
                        mov edi, d
                        mov ebx, dword_4db260
                        mov esi, s
                    row:
                        mov ecx, w
                        lea eax, [edi + ebx]
                        rep movsb
                        mov esi, s
                        mov edi, eax
                        add esi, 32
                        dec edx
                        mov s, esi
                        jne row
                    }
                }
            } else {
                int i, y;

                for (y = h; y > 0; y--) {
                    unsigned char *sn = s + 32;
                    unsigned char *dn = d + dword_4db260;

                    for (i = 0; i < w; i++) {
                        if (*s)
                            *d = *s;
                        s++;
                        d++;
                    }
                    d = dn;
                    s = sn;
                }
            }
        }
    }
}

static __inline int reg_get_in(const char *subkey, const char *name, int def)
{
    DWORD type, val, cb = 4;

    if (reg_enabled_44b880) {
        fn_4248a0(subkey);
        if (RegQueryValueExA(reg_key, name, 0, &type, (BYTE *)&val, &cb) == 0 && cb == 4 && type == REG_BINARY)
            return val;
    }
    return def;
}

static __inline void reg_get_data_in(const char *subkey, const char *name, void *data, DWORD *size)
{
    DWORD type;

    if (reg_enabled_44b880) {
        fn_4248a0(subkey);
        RegQueryValueExA(reg_key, name, 0, &type, (BYTE *)data, size);
    }
}

/* 0x420610: read the settings from the registry; when some are damaged a dialog says so and the defaults are used */
void settings_load(void)
{
    char path[0x100];
    DWORD size = 0x2c;
    HKEY key;
    unsigned int mix;

    flag_453bbc = 1;
    sprintf(path, "Software\\%s\\%s\\%s", app_company_449ad4, app_name_449ad8, app_ver_449adc);
    if (RegOpenKeyExA(HKEY_CURRENT_USER, path, 0, KEY_ALL_ACCESS, &key)) {
        log_printf("WIN: First time startup, using defaults");
        if (spy_on_44b868 == -1)
            spy_on_44b868 = 0;
        if (dword_44b8a0 == -1)
            dword_44b8a0 = 1;
        return;
    }
    if (!byte_45488c)
        byte_45488c = (unsigned char)reg_get_in("System", "Last VideoMode", 0);
    dword_4548c0 = reg_get_in("System", "Free Scale", 0);
    byte_44b89c = (char)reg_get_in("System", "Music Active", 1);
    *(int *)&byte_44b8a8 = reg_get_in("System", "Music Volume", 80);
    byte_44b898 = (char)reg_get_in("System", "Sound FX Active", 1);
    *(int *)&byte_44b8a4 = reg_get_in("System", "Sound FX Volume", 128);
    dword_44c620 = reg_get_in("System", "Sound Mixing Rate", 22050);
    mix = reg_get_in("System", "Sound Mixing Options", 0x8001);
    if (spy_on_44b868 == -1)
        spy_on_44b868 = reg_get_in("System", "Spy", 0);
    reg_get_data_in("System", "Window Position", &saved_x_4db280, &size);
    if ((dword_4548c0 != 0) == (unsigned char)dword_4548c0 && (byte_44b89c != 0) == (unsigned char)*(int *)&byte_44b89c
        && dword_44c620 % 11025 == 0) {
        DWORD len;

        scale_count_453bd8 = reg_get_in("System", "Window Snap Presets", 0);
        len = scale_count_453bd8 * 8;
        if (scale_count_453bd8)
            reg_get_data_in("System", "Window Snap Data", scales_453660, &len);
        dword_44c61c = mix & 0xff;
        if (dword_44b8a0 == -1)
            dword_44b8a0 = mix >> 31;
    } else {
        unsigned int t = timer_now_in();

        fn_424f00(0x92, fn_4229f0, 0);
        timer_pause_453b80 += timer_now_in() - t;
        spy_on_44b868 = 0;
        byte_44b898 = 1;
        byte_44b89c = 1;
        dword_44b8a0 = 1;
    }
    RegCloseKey(key);
}

extern MEMORYSTATUS mem_last_453768;    /* 0x453768 */

static __inline char *num_kb_in(int bytes)
{
    char *p = num_buf_453420;
    int k = bytes;
    unsigned int n, div = 1;

    if (k < 0) {
        *p++ = '-';
        k = -k;
    }
    n = (k + 512) >> 10;
    while (n / (div * 1000))
        div *= 1000;
    while (div) {
        if (p <= num_buf_453420 + 1)
            sprintf(p, "%u", n / div);
        else
            sprintf(p, "%03u", n / div);
        p += strlen(p);
        n %= div;
        div /= 1000;
        if (div)
            *p++ = '.';
    }
    *p = 0;
    return num_buf_453420;
}

/* 0x411180: make the colour tables: shadow, 32 shades, mixes with each colour, and eight steps to white */
void fn_411180(void)
{
    int i, j, k, r, g, b;

    fn_41fcd0();
    fn_410e60();
    fn_420420();
    ((void (*)(void))nothing_401560)();
    for (i = 0; i < 256; i++) {
        trans_lut_4c58e0[i][0] = i;
        trans_lut_4c58e0[0][i] = i;
        trans_lut_4c58e0[1][i] = i;
    }
    memset(&trans_lut_4c58e0[15][1], 15, 255);
    for (k = 0; k < 32; k++) {
        for (i = 0; i < 256; i++) {
            int c = i & 0x7f;
            int v;

            if (c >= 48 && c < 80) {
                v = ((80 - c) * (32 - k) >> 5) + c;
                if (v < 49)
                    v = 49;
                else if (v > 78)
                    v = 78;
            } else {
                v = i;
            }
            shade_4d5900[k][i] = v;
        }
    }
    fn_420420();
    for (i = 16; i < 240; i++) {
        int r0 = pal_4d7900[i][0] * 2;
        int g0 = pal_4d7900[i][1] * 2;
        int b0 = pal_4d7900[i][2] * 2;
        for (j = 0; j < 256; j++) {
            r = (pal_4d7900[j][0] + r0) / 3;
            g = (pal_4d7900[j][1] + g0) / 3;
            b = (pal_4d7900[j][2] + b0) / 3;
            trans_lut_4c58e0[i][j] = pal_near(r, g, b);
        }
    }
    fn_420420();
    for (i = 240; i < 248; i++) {
        int w = (i - 232) * 32;

        for (j = 0; j < 256; j++) {
            r = (pal_4d7900[j][0] * 7 + w) / 8;
            g = (pal_4d7900[j][1] * 7 + w) / 8;
            b = (pal_4d7900[j][2] * 7 + w) / 8;
            trans_lut_4c58e0[i][j] = pal_near(min(r, 255), min(g, 255), min(b, 255));
        }
    }
    fn_420420();
}
/* 0x41c1d0: dialog for a failed allocation: shows the memory of the machine and tries again on demand
 *
 * differs: 5 rows: the size asked for goes to ecx, not edx, in the last sum */
BOOL CALLBACK dlg_memory_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    RECT rc;

    switch (msg) {
    case WM_ACTIVATE:
        if (dlg_state_453a28.active_flag) {
            fn_42ba30(hwnd, &dlg_state_453a28, (wParam == 1 || wParam == 2) ? 1 : 0, 0);
            return 1;
        }
        break;
    case WM_CLOSE:
        EndDialog(hwnd, 0);
        return 0;
    case WM_INITDIALOG: {
        char text[0x200];

        mem_need_452e7c = lParam;
        sprintf(text, "%s has run out of memory!\nCould not allocate %s KB memory block", title_449ac4, num_kb_in(mem_need_452e7c));
        SendDlgItemMessageA(hwnd, 0x413, WM_SETTEXT, 0, (LPARAM)text);
        SendDlgItemMessageA(hwnd, 0x41b, WM_SETTEXT, 0, (LPARAM)num_kb_in(mem_need_452e7c));
        SetTimer(hwnd, 0xcafe, 250, 0);
        SetWindowLongA(hwnd, GWL_EXSTYLE, 0x300);
        SetForegroundWindow(hwnd);
        while (cursor_cnt_453b88 < 0)
            cursor_cnt_453b88 = ShowCursor(1);
        memset(&dlg_state_453a28, 0, sizeof(dlg_state_453a28));
        dlg_state_453a28.field_04 = 1;
        dlg_state_453a28.field_00 = 0;
        dlg_state_453a28.field_19 = 0;
        window_update_title(hwnd, &dlg_state_453a28);
        return 1;
    }
    case WM_TIMER:
        if (wParam == 0xcafe) {
            MEMORYSTATUS ms;
            char text[0x200];

            GlobalMemoryStatus(&ms);
            if (memcmp(&ms, &mem_last_453768, sizeof(ms))) {
                ((void (*)(void *, void *, int))fnptr_44b860)(&mem_last_453768, &ms, sizeof(ms));
                SendDlgItemMessageA(hwnd, 0x414, WM_SETTEXT, 0, (LPARAM)num_kb_in(ms.dwTotalPhys));
                SendDlgItemMessageA(hwnd, 0x417, WM_SETTEXT, 0, (LPARAM)num_kb_in(ms.dwAvailPhys));
                SendDlgItemMessageA(hwnd, 0x415, WM_SETTEXT, 0, (LPARAM)num_kb_in(ms.dwTotalPageFile));
                SendDlgItemMessageA(hwnd, 0x418, WM_SETTEXT, 0, (LPARAM)num_kb_in(ms.dwAvailPageFile));
                SendDlgItemMessageA(hwnd, 0x41a, WM_SETTEXT, 0, (LPARAM)num_kb_in(ms.dwAvailPhys + ms.dwAvailPageFile));
                {
                    int k = mem_need_452e7c;

                SendDlgItemMessageA(hwnd, 0x41c, WM_SETTEXT, 0, (LPARAM)num_kb_in(ms.dwAvailPageFile - k + ms.dwAvailPhys));
                }
                sprintf(text, "%u%%", ms.dwMemoryLoad);
                SendDlgItemMessageA(hwnd, 0x416, WM_SETTEXT, 0, (LPARAM)text);
                return 0;
            }
        }
        break;
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case 0x412: {
            void *p = LocalAlloc(LPTR, mem_need_452e7c);

            if (p)
                EndDialog(hwnd, (int)p);
            return 1;
        }
        case 0x3f2:
            EndDialog(hwnd, 0);
            return 1;
        }
        break;
    case WM_SYSCOLORCHANGE:
    case WM_WININICHANGE:
    case WM_DEVMODECHANGE:
        bpp_453b7c = GetDeviceCaps(hdc_453b64, BITSPIXEL);
        window_update_title(hwnd, &dlg_state_453a28);
        return 1;
    case WM_NCACTIVATE:
        if (dlg_state_453a28.active_flag) {
            fn_42ba30(hwnd, &dlg_state_453a28, wParam, 0);
            return wParam;
        }
        break;
    case WM_NCPAINT:
        if (dlg_state_453a28.active_flag) {
            GetWindowRect(hwnd, &rc);
            if (rc.right - rc.left != dlg_state_453a28.width) {
                window_update_title(hwnd, &dlg_state_453a28);
                dlg_state_453a28.width = rc.right - rc.left;
            }
            if (wParam <= 1) {
                HRGN rgn = CreateRectRgnIndirect(&rc);
                fn_42ba30(hwnd, &dlg_state_453a28, GetActiveWindow() == hwnd, rgn);
                DefWindowProcA(hwnd, WM_NCPAINT, (WPARAM)rgn, lParam);
                DeleteObject(rgn);
                return 1;
            } else {
                fn_42ba30(hwnd, &dlg_state_453a28, GetActiveWindow() == hwnd, (HRGN)wParam);
                DefWindowProcA(hwnd, WM_NCPAINT, wParam, lParam);
                return 1;
            }
        }
        break;
    case WM_NCLBUTTONDOWN:
        if (dlg_state_453a28.active_flag) {
            DefWindowProcA(hwnd, WM_NCLBUTTONDOWN, wParam, lParam);
            fn_42ba30(hwnd, &dlg_state_453a28, GetActiveWindow() == hwnd, 0);
            return 1;
        }
        break;
    case WM_SETCURSOR: {
        unsigned short ht = LOWORD(lParam);
        if (ht == 0x0f || ht == 0x0c)
            SetCursor(LoadCursorA(0, IDC_SIZENS));
        else if (ht == 0x0a || ht == 0x0b)
            SetCursor(LoadCursorA(0, IDC_SIZEWE));
        else if (ht == 0x0d || ht == 0x11)
            SetCursor(LoadCursorA(0, IDC_SIZENWSE));
        else if (ht == 0x0e || ht == 0x10)
            SetCursor(LoadCursorA(0, IDC_SIZENESW));
        else
            SetCursor(LoadCursorA(0, IDC_ARROW));
        return 1;
    }
    }
    return 0;
}

void cpu_id(void);                   /* 0x438edc */
void fpu_id(void);                   /* 0x438f73 */
extern void memcpy_fpu();                /* 0x439068 */

static __inline int cpu_is_in(const char *vendor)
{
    return cpu_has_id_44f2dc && strncmp(cpu_vendor_44f2e0, vendor, 12) == 0;
}

/* 0x4233d0: find out which processor the machine has, log it and pick the block copy for a Pentium */
void cpu_detect(void)
{
    char name[64] = "";
    unsigned char vendor = 0;
    char dx[2][3] = { "SX", "DX" };
    char no[2][4] = { "No ", "" };

    if (!cpu_detect_44b864)
        return;
    cpu_id();
    fpu_id();
    if (cpu_features_44f2f0 & 1)
        has_fpu_453b5c = 1;
    if (cpu_features_44f2f0 & 0x800000)
        flag_453b58 = 1;
    if (cpu_is_in("GenuineIntel")) {
        vendor = 0;
        strcpy(name, "Intel ");
    }
    if (cpu_is_in("AuthenticAMD")) {
        vendor = 1;
        strcpy(name, "AMD ");
    }
    if (cpu_is_in("AMD ISBETTER")) {
        vendor = 1;
        strcpy(name, "AMD ");
    }
    if (cpu_is_in("CyrixInstead")) {
        vendor = 3;
        strcpy(name, "Cyrix ");
    }
    if (cpu_is_in("UMC UMC UMC ")) {
        vendor = 4;
        strcpy(name, "United Microelectronics Corporation ");
    }
    if (cpu_is_in("NexGenDriven")) {
        vendor = 5;
        strcpy(name, "NexGen ");
    }
    if (cpu_family_44f2da == 3) {
        strcat(name, "386 processor ");
        if (cpu_fpu_44f2db == 2)
            strcat(name, "with 287 coprocessor unit");
        else if (cpu_fpu_44f2db == 3)
            strcat(name, "with 387 coprocessor unit");
    } else if (cpu_family_44f2da == 4) {
        if (vendor == 3)
            strcat(name, "5x86 processor");
        else
            sprintf(name + strlen(name), "486%s processor ", dx[cpu_fpu_44f2db != 0]);
    } else if (cpu_family_44f2da == 5) {
        if (vendor == 1) {
            if (cpu_model_44f2de < 6)
                sprintf(name + strlen(name), "K5 (Model %u) ", cpu_model_44f2de);
            else if (cpu_model_44f2de < 8)
                sprintf(name + strlen(name), "K6 (Model %u) ", cpu_model_44f2de);
            else if (cpu_model_44f2de < 9)
                sprintf(name + strlen(name), "K6 3D (Model %u) ", cpu_model_44f2de);
            else
                sprintf(name + strlen(name), "K6+ 3D (Model %u) ", cpu_model_44f2de);
        } else if (vendor == 3)
            strcat(name, "6x86 ");
        else if (vendor == 5)
            strcat(name, "Nx586 ");
        else
            strcat(name, "Pentium ");
        if (flag_453b58)
            strcat(name, "MMX ");
        strcat(name, "processor ");
        if (!cpu_fpu_44f2db)
            strcat(name, "(without coprocessor)");
    } else if (cpu_family_44f2da == 6) {
        if (vendor == 0 && flag_453b58)
            strcat(name, "Pentium II ");
        else if (vendor == 3 && flag_453b58)
            strcat(name, "M2-MMX ");
        else {
            strcat(name, "Pentium Pro ");
            if (flag_453b58)
                strcat(name, "MMX ");
        }
        strcat(name, "processor ");
        if (!cpu_fpu_44f2db)
            strcat(name, "(without coprocessor)");
    } else if (cpu_family_44f2da > 6)
        sprintf(name + strlen(name), "Unknown processor, type %u ", cpu_family_44f2da);
    log_printf("CPU: %sfound", name);
    if (cpu_has_id_44f2dc) {
        log_printf("CPU: Processor Vendor ID '%s', Family %u, Model %u, Stepping %u", cpu_vendor_44f2e0, cpu_family_44f2da,
                   cpu_model_44f2de, cpu_step_44f2dd);
        log_printf("CPU: Processor Features %08X (%sFPU, %sMMX)", cpu_features_44f2f0, no[cpu_features_44f2f0 & 1],
                   no[(cpu_features_44f2f0 >> 23) & 1]);
    } else
        log_printf("CPU: CPUID Not supported, no more information available");
    if (cpu_family_44f2da == 4 && cpu_fpu_44f2db)
        has_fpu_453b5c = 1;
    if (has_fpu_453b5c && cpu_family_44f2da >= 5)
        fnptr_44b860 = (void *)memcpy_fpu;
}

extern TitleState dlg_state_4533a8;     /* 0x4533a8 */
extern char err_name_4539d8[];          /* 0x4539d8: the name of the exception */

/* 0x4218b0: the crash dialog: the registers, what went wrong and where */
int __stdcall dlg_crash_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    char rw[2][16] = { "\"read\" from", "\"write\" to" };
    RECT rc;

    switch (msg) {
    case WM_ACTIVATE:
        if (dlg_state_4533a8.active_flag) {
            fn_42ba30(hwnd, &dlg_state_4533a8, (wParam == 1 || wParam == 2) ? 1 : 0, 0);
            return 1;
        }
        break;
    case WM_CLOSE:
        EndDialog(hwnd, 1);
        return 0;
    case WM_INITDIALOG: {
        CONTEXT *ctx = ((EXCEPTION_POINTERS *)lParam)->ContextRecord;
        EXCEPTION_RECORD *rec = ((EXCEPTION_POINTERS *)lParam)->ExceptionRecord;
        char text[0x200];

        sprintf(text, "%Xh\n%Xh\n%Xh\n%Xh\n%Xh\n%Xh\n%Xh", ctx->Eax, ctx->Ebx, ctx->Ecx, ctx->Edx, ctx->Esi, ctx->Edi, ctx->Ebp);
        SendDlgItemMessageA(hwnd, 0x422, WM_SETTEXT, 0, (LPARAM)text);
        sprintf(text, "%04Xh\n%04Xh\n%04Xh\n%04Xh", ctx->SegDs, ctx->SegEs, ctx->SegFs, ctx->SegGs);
        SendDlgItemMessageA(hwnd, 0x423, WM_SETTEXT, 0, (LPARAM)text);
        sprintf(text, "%04Xh:%08Xh\n%04Xh:%08Xh\n%04Xh:%08Xh", ctx->SegCs, ctx->Eip, ctx->SegSs, ctx->Esp, ctx->SegSs, ctx->Ebp);
        SendDlgItemMessageA(hwnd, 0x424, WM_SETTEXT, 0, (LPARAM)text);
        sprintf(text, "%s has ", title_449ac4);
        switch (rec->ExceptionCode) {
        case EXCEPTION_BREAKPOINT:
            strcpy(err_name_4539d8, "Breakpoint");
            strcat(text, "caused a Breakpoint Exception");
            break;
        case EXCEPTION_ACCESS_VIOLATION:
            strcpy(err_name_4539d8, "Access Violation");
            strcat(text, "caused an access violation");
            break;
        case EXCEPTION_FLT_STACK_CHECK:
            strcpy(err_name_4539d8, "Stack Overflow");
            strcat(text, "caused a (floating point) Stack Overflow");
            break;
        case EXCEPTION_STACK_OVERFLOW:
            strcpy(err_name_4539d8, "Stack Overflow");
            strcat(text, "caused a Stack Overflow");
            break;
        case EXCEPTION_IN_PAGE_ERROR:
            strcpy(err_name_4539d8, "Page Fault");
            strcat(text, "caused a Page Fault");
            break;
        case EXCEPTION_ILLEGAL_INSTRUCTION:
            strcpy(err_name_4539d8, "Illegal Opcode");
            strcat(text, "attempted to execute an Illegal Instruction");
            break;
        case EXCEPTION_PRIV_INSTRUCTION:
            strcpy(err_name_4539d8, "Private Instruction");
            strcat(text, "attempted to execute a Priviledged Instruction");
            break;
        case EXCEPTION_INT_DIVIDE_BY_ZERO:
            strcpy(err_name_4539d8, "Divide by Zero");
            strcat(text, "performed a Divide by Zero");
            break;
        case EXCEPTION_FLT_DIVIDE_BY_ZERO:
            strcpy(err_name_4539d8, "Divide by Zero");
            strcat(text, "performed a floating-point Divide by Zero");
            break;
        }
        sprintf(text + strlen(text), " at address %08Xh", rec->ExceptionAddress);
        if (rec->ExceptionCode == EXCEPTION_ACCESS_VIOLATION)
            sprintf(text + strlen(text), " by attempting to %s address %08Xh", rw[rec->ExceptionInformation[0]], rec->ExceptionInformation[1]);
        log_printf("WIN: %s", text);
        strcat(text, ".");
        SendDlgItemMessageA(hwnd, 0x421, WM_SETTEXT, 0, (LPARAM)text);
        sprintf(text, "Application Error - %s", err_name_4539d8);
        SendMessageA(hwnd, WM_SETTEXT, 0, (LPARAM)text);
        SetWindowLongA(hwnd, GWL_EXSTYLE, 0x300);
        SetForegroundWindow(hwnd);
        while (cursor_cnt_453b88 < 0)
            cursor_cnt_453b88 = ShowCursor(1);
        memset(&dlg_state_4533a8, 0, sizeof(dlg_state_4533a8));
        dlg_state_4533a8.field_04 = 1;
        dlg_state_4533a8.field_00 = 0;
        dlg_state_4533a8.field_19 = 0;
        window_update_title(hwnd, &dlg_state_4533a8);
        return 1;
    }
    case WM_DRAWITEM:
        if (wParam == 0x41e) {
            DRAWITEMSTRUCT *dis = (DRAWITEMSTRUCT *)lParam;
            HGDIOBJ old = SelectObject(dis->hDC, CreateFontA(GetDeviceCaps(dis->hDC, LOGPIXELSY) / 3, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 1, 0, 0x20, "Arial"));

            DrawTextA(dis->hDC, err_name_4539d8, strlen(err_name_4539d8), &dis->rcItem, 0x825);
            SelectObject(dis->hDC, old);
            return 1;
        }
        break;
    case WM_COMMAND:
        if (LOWORD(wParam) == 0x41f)
            EndDialog(hwnd, 0);
        return 1;
    case WM_SYSCOLORCHANGE:
    case WM_WININICHANGE:
    case WM_DEVMODECHANGE:
        bpp_453b7c = GetDeviceCaps(hdc_453b64, BITSPIXEL);
        window_update_title(hwnd, &dlg_state_4533a8);
        return 1;
    case WM_NCACTIVATE:
        if (dlg_state_4533a8.active_flag) {
            fn_42ba30(hwnd, &dlg_state_4533a8, wParam, 0);
            return wParam;
        }
        break;
    case WM_NCPAINT:
        if (dlg_state_4533a8.active_flag) {
            GetWindowRect(hwnd, &rc);
            if (rc.right - rc.left != dlg_state_4533a8.width) {
                window_update_title(hwnd, &dlg_state_4533a8);
                dlg_state_4533a8.width = rc.right - rc.left;
            }
            if (wParam <= 1) {
                HRGN rgn = CreateRectRgnIndirect(&rc);
                fn_42ba30(hwnd, &dlg_state_4533a8, GetActiveWindow() == hwnd, rgn);
                DefWindowProcA(hwnd, WM_NCPAINT, (WPARAM)rgn, lParam);
                DeleteObject(rgn);
                return 1;
            } else {
                fn_42ba30(hwnd, &dlg_state_4533a8, GetActiveWindow() == hwnd, (HRGN)wParam);
                DefWindowProcA(hwnd, WM_NCPAINT, wParam, lParam);
                return 1;
            }
        }
        break;
    case WM_NCLBUTTONDOWN:
        if (dlg_state_4533a8.active_flag) {
            DefWindowProcA(hwnd, WM_NCLBUTTONDOWN, wParam, lParam);
            fn_42ba30(hwnd, &dlg_state_4533a8, GetActiveWindow() == hwnd, 0);
            return 1;
        }
        break;
    case WM_SETCURSOR: {
        unsigned short ht = LOWORD(lParam);
        if (ht == 0x0f || ht == 0x0c)
            SetCursor(LoadCursorA(0, IDC_SIZENS));
        else if (ht == 0x0a || ht == 0x0b)
            SetCursor(LoadCursorA(0, IDC_SIZEWE));
        else if (ht == 0x0d || ht == 0x11)
            SetCursor(LoadCursorA(0, IDC_SIZENWSE));
        else if (ht == 0x0e || ht == 0x10)
            SetCursor(LoadCursorA(0, IDC_SIZENESW));
        else
            SetCursor(LoadCursorA(0, IDC_ARROW));
        return 1;
    }
    }
    return 0;
}

extern char lock_off_4521f4;            /* 0x4521f4: set when a second copy may run */
extern const char *log_default_449af0;  /* 0x449af0 */
extern char log_name_452d70[];          /* 0x452d70 */
extern LARGE_INTEGER timer_hz_453650;   /* 0x453650 */
extern char log_on_449ae0;              /* 0x449ae0 */
extern char network_on_44b86c;          /* 0x44b86c */
extern char err_trap_44b87c;            /* 0x44b87c */
extern char exe_path_453548[];          /* 0x453548 */
extern char is_nt_453b78;               /* 0x453b78 */
extern int saved_field_4db294;          /* 0x4db294 */
extern int saved_field_4db298;          /* 0x4db298 */
extern int saved_field_4db29c;          /* 0x4db29c */
extern int saved_field_4db2a0;          /* 0x4db2a0 */
extern int saved_field_4db2a4;          /* 0x4db2a4 */
void fn_42dcc0(void);                   /* 0x42dcc0 */
void fn_42d0e0(void);                   /* 0x42d0e0 */
void fn_42c5d0(void);                   /* 0x42c5d0 */
__declspec(dllimport) void WINAPI InitCommonControls(void);

static __inline unsigned int timer_ms_in(void)
{
    if (timer_qpc_ok) {
        LARGE_INTEGER c;

        QueryPerformanceCounter(&c);
        __asm {
            mov edx, c.HighPart
            mov eax, c.LowPart
            div timer_freq_452e74
            mov c.LowPart, eax
        }
        return c.LowPart;
    }
    return timeGetTime();
}

static __inline unsigned int timer_70_in(void)
{
    if (timer_qpc_ok) {
        LARGE_INTEGER c;

        QueryPerformanceCounter(&c);
        __asm {
            mov edx, c.HighPart
            mov eax, c.LowPart
            div timer_qpc_div
            mov c.LowPart, eax
        }
        return c.LowPart;
    }
    return timeGetTime() / 14;
}

/* 0x41cfb0: start of the program: one copy only, the clock, the command line, the log, the Windows version, the window, then the game */
int WINAPI WinMain(HINSTANCE hinst, HINSTANCE prev, LPSTR cmd_line, int show)
{
    int at;
    char os_name[64];
    int i;
    DWORD style;

    hinst_453b60 = hinst;
    if (!lock_off_4521f4) {
        char lock[MAX_PATH];

        sprintf(lock, "Lock_%s", app_name_449ad8);
        handle_453bac = CreateFileMappingA((HANDLE)-1, 0, PAGE_READONLY, 0, 32, lock);
        if (handle_453bac && GetLastError() == ERROR_ALREADY_EXISTS)
            ExitProcess(1);
    }
    fn_42dcc0();
    strcpy(log_name_452d70, log_default_449af0);
    main_thread_id_4db26c = GetCurrentThreadId();
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &main_thread_4db274, 0, 0, DUPLICATE_SAME_ACCESS);
    mem_init();
    QueryPerformanceFrequency(&timer_hz_453650);
    timer_qpc_ok = (timer_hz_453650.LowPart >= 1000 && timer_hz_453650.HighPart == 0) ? 1 : 0;
    if (timer_qpc_ok)
        timer_freq_452e74 = timer_hz_453650.LowPart / 1000;
    if (timer_qpc_ok)
        timer_qpc_div = timer_hz_453650.LowPart / 70;
    timer_base_4539d0 = timer_ms_in();
    timer_base = timer_70_in();

    {
    char cmd[512];

    str_4db268 = (char *)mem_alloc_zero(strlen(cmd_line) + 2);
    strcpy(str_4db268, cmd_line);
    strcpy(cmd, cmd_line);
    _strlwr(cmd);
    if (strstr(cmd, "-log=")) {
        int n = 5;
        char c;
        char *p;

        at = strstr(cmd, "-log=") - cmd;
        do {
            c = str_4db268[at + n];
            log_name_452d70[n - 5] = c;
            n++;
        } while (c && c != ' ');
        log_name_452d70[n - 6] = 0;
        memmove(cmd + at, cmd + at + n, strlen(cmd) - at);
        memmove(str_4db268 + at, str_4db268 + at + n, strlen(str_4db268) - at);
    }
    if (fn_4239a0(cmd, "-safe", 1))
        flag_453bc8 = 1;
    if (fn_4239a0(cmd, "-windowed", 1))
        byte_45488c = 1;
    if (fn_4239a0(cmd, "-fullscreen", 1))
        byte_45488c = 2;
    if (fn_4239a0(cmd, "-log", 1))
        log_on_449ae0 = 1;
    if (fn_4239a0(cmd, "-nolog", 1))
        log_on_449ae0 = 0;
    if (fn_4239a0(cmd, "-safelog", 1))
        log_flush_453bb4 = 1;
    if (fn_4239a0(cmd, "-spy", 1))
        spy_on_44b868 = 1;
    if (fn_4239a0(cmd, "-nospy", 1))
        spy_on_44b868 = 0;
    if (fn_4239a0(cmd, "-nosound", 1))
        byte_44c618 = 0;
    if (fn_4239a0(cmd, "-nodsound", 1))
        dword_44b8a0 = 0;
    if (fn_4239a0(cmd, "-nonetwork", 1))
        network_on_44b86c = 0;
    if (fn_4239a0(cmd, "-noddrawwin", 1))
        dd_alt_44c8fc = 0;
    if (fn_4239a0(cmd, "-noddraw", 1))
        dd_ok_44c904 = 0;
    if (fn_4239a0(cmd, "-noddrawmemcheck", 1))
        byte_44c90c = 0;
    if (fn_4239a0(cmd, "-noreg", 1))
        reg_enabled_44b880 = 0;
    if (fn_4239a0(cmd, "-nojoy", 1))
        joystick_enabled = 0;
    if (fn_4239a0(cmd, "-noerrtrap", 1))
        err_trap_44b87c = 0;
    if (fn_4239a0(cmd, "-nocpucheck", 1))
        cpu_detect_44b864 = 0;
    if (flag_453bc8) {
        log_printf("WIN: Safe mode startup");
        byte_45488c = 4;
        byte_44c618 = 0;
        spy_on_44b868 = 0;
        dword_44b8a0 = 0;
        network_on_44b86c = 0;
        joystick_enabled = 0;
        dd_ok_44c904 = 0;
        dd_alt_44c8fc = 0;
        cpu_detect_44b864 = 0;
        err_trap_44b87c = 0;
    }
    }
    if (strstr(str_4db268, "/?")) {
        fn_424da0(0x87, fn_422ea0);
        ExitProcess(0);
    }
    log_mutex_453bc0 = CreateMutexA(0, 0, 0);
    if (log_on_449ae0)
        log_file_453bb0 = ((File *(*)(const char *, int))fn_42ab90)(log_name_452d70, 1);
    GetModuleFileNameA(0, exe_path_453548, MAX_PATH);
    log_printf("LOG: GRADE (Build 98-98W), Executable: %s", exe_path_453548);
    log_printf("LOG: %s version %s", title_449ac4, version_449ac8);
    log_printf("");
    InitCommonControls();
    if (err_trap_44b87c)
        SetUnhandledExceptionFilter((LPTOP_LEVEL_EXCEPTION_FILTER)fn_41d8e0);
    memset(&mouse_buttons_452e80, 0, 0x18c);
    {
        OSVERSIONINFO os;
        HDC dc;

        os.dwOSVersionInfoSize = sizeof(os);
        GetVersionExA(&os);
        if (os.dwPlatformId == VER_PLATFORM_WIN32s) {
            MessageBoxA(main_window, "This program cannot be run under Win32s.\nYou must this program under Windows 95 or Windows NT.", 0,
                        MB_ICONERROR | MB_SETFOREGROUND);
            exit(3);
        }
        dc = GetDC(0);
        bpp_453b7c = GetDeviceCaps(dc, BITSPIXEL);
        ReleaseDC(0, dc);
        if (bpp_453b7c < 8) {
            MessageBoxA(main_window, "This program requires a 256 color display mode.", 0, MB_ICONERROR | MB_SETFOREGROUND);
            exit(2);
        }
        switch (os.dwPlatformId) {
        case VER_PLATFORM_WIN32_WINDOWS:
            strcpy(os_name, "Microsoft Windows");
            break;
        case VER_PLATFORM_WIN32_NT:
            is_nt_453b78 = 1;
            strcpy(os_name, "Microsoft Windows NT");
            break;
        default:
            strcpy(os_name, "an unknown operating system");
            break;
        }
        if (strlen(os.szCSDVersion)) {
            strcat(os_name, " ");
            strcat(os_name, os.szCSDVersion);
        }
        log_printf("WIN: Running %s version %u.%u, Build %u", os_name, os.dwMajorVersion, os.dwMinorVersion, LOWORD(os.dwBuildNumber));
    }
    for (i = 0; i < 260; i++)
        rnd_table[i] = rnd_seed_table[i & 0xff];
    rnd_index = 0;
    fn_41f770();
    hdc_453b64 = CreateCompatibleDC(0);
    fn_424cd0();
    cpu_detect();
    fn_41fc90();
    fn_41d9f0();
    saved_x_4db280 = saved_y_4db284 = CW_USEDEFAULT;
    saved_rect_ok_4db2a8 = 0;
    saved_field_4db294 = saved_field_4db298 = 0x90000000;
    saved_w_4db288 = win_border_w + 320;
    saved_h_4db28c = win_border_h + 240;
    saved_field_4db29c = saved_field_4db2a0 = 0x90000000;
    saved_zoomed_4db290 = saved_field_4db2a4 = 0;
    settings_load();
    style = WS_OVERLAPPEDWINDOW;
    if (saved_zoomed_4db290)
        style |= WS_MAXIMIZE;
    main_window = CreateWindowExA(0x300, "DDWndClass", title_449ac4, style & ~WS_VISIBLE, saved_x_4db280, saved_y_4db284,
                                  saved_w_4db288, saved_h_4db28c, 0, 0, hinst_453b60, 0);
    if (main_window) {
        fn_425fa0();
        fn_42d0e0();
        memset(joy_prev_453018, 0, 0x280);
        fn_42c5d0();
        fn_424fe0();
        log_printf("---- Starting execution: invoke MainProg()");
        log_printf("");
        fn_401c80();
        fn_41fde0();
    }
    return 0;
}

extern int snd_icon_on_44b9d0;          /* 0x44b9d0: which icon the dialog shows, -1 before the first */
extern int mus_icon_on_44b9d4;          /* 0x44b9d4 */
extern HICON snd_icons_453c00[2];       /* 0x453c00: sound off, on */
extern HICON mus_icons_453c08[2];       /* 0x453c08: music off, on */
extern HWND snd_dialog_453bf8;          /* 0x453bf8 */
extern char old_sound_453a18;           /* 0x453a18: the settings for Cancel */
extern char old_music_452e78;           /* 0x452e78 */
extern int old_sound_vol_45300c;        /* 0x45300c */
extern int old_music_vol_4539cc;        /* 0x4539cc */
extern int old_rate_453a50;             /* 0x453a50 */

static __inline void snd_icon_in(HWND hwnd)
{
    int on = (*(int *)&byte_44b898 & 0xff) * *(int *)&byte_44b8a4 > 0;

    if (snd_icon_on_44b9d0 != on) {
        snd_icon_on_44b9d0 = on;
        SendDlgItemMessageA(hwnd, 0x405, STM_SETIMAGE, IMAGE_ICON, (LPARAM)snd_icons_453c00[on]);
    }
}

static __inline void mus_icon_in(HWND hwnd)
{
    int on = (*(int *)&byte_44b89c & 0xff) * *(int *)&byte_44b8a8 > 0;

    if (mus_icon_on_44b9d4 != on) {
        mus_icon_on_44b9d4 = on;
        SendDlgItemMessageA(hwnd, 0x419, STM_SETIMAGE, IMAGE_ICON, (LPARAM)mus_icons_453c08[on]);
    }
}

/* 0x420dc0: dialog with the sound settings: volumes, on and off, mixing rate and options */
BOOL CALLBACK dlg_sound_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    RECT rc;

    if (snd_icon_on_44b9d0 == -1) {
        snd_icons_453c00[0] = LoadIconA(hinst_453b60, MAKEINTRESOURCEA(0x7a));
        snd_icons_453c00[1] = LoadIconA(hinst_453b60, MAKEINTRESOURCEA(0x78));
        mus_icons_453c08[0] = LoadIconA(hinst_453b60, MAKEINTRESOURCEA(0x8c));
        mus_icons_453c08[1] = LoadIconA(hinst_453b60, MAKEINTRESOURCEA(0x8b));
    }
    if (snd_dialog_453bf8 == hwnd) {
        snd_icon_in(hwnd);
        mus_icon_in(hwnd);
    }
    switch (msg) {
    case WM_ACTIVATE:
        if (dlg_state_453a28.active_flag) {
            fn_42ba30(hwnd, &dlg_state_453a28, (wParam == 1 || wParam == 2) ? 1 : 0, 0);
            return 1;
        }
        break;
    case WM_CLOSE:
        byte_44b898 = old_sound_453a18;
        byte_44b89c = old_music_452e78;
        *(int *)&byte_44b8a4 = old_sound_vol_45300c;
        *(int *)&byte_44b8a8 = old_music_vol_4539cc;
        fn_425420();
        EndDialog(hwnd, 0);
        return 0;
    case WM_SYSCOLORCHANGE:
    case WM_WININICHANGE:
    case WM_DEVMODECHANGE:
        bpp_453b7c = GetDeviceCaps(hdc_453b64, BITSPIXEL);
        window_update_title(hwnd, &dlg_state_453a28);
        return 1;
    case WM_INITDIALOG:
        old_sound_453a18 = byte_44b898;
        old_music_452e78 = byte_44b89c;
        old_sound_vol_45300c = *(int *)&byte_44b8a4;
        old_music_vol_4539cc = *(int *)&byte_44b8a8;
        old_rate_453a50 = dword_44c620;
        snd_dialog_453bf8 = hwnd;
        SendDlgItemMessageA(hwnd, 0x3f9, 0x413, 0, 0);
        SendDlgItemMessageA(hwnd, 0x3f9, 0x409, 0, 0);
        SendDlgItemMessageA(hwnd, 0x3f9, 0x406, 0, 0x800000);
        SendDlgItemMessageA(hwnd, 0x3f9, 0x414, 0x13, 0);
        SendDlgItemMessageA(hwnd, 0x3f9, 0x405, 1, 0x80 - *(int *)&byte_44b8a8);
        SendDlgItemMessageA(hwnd, 0x3fb, 0x413, 0, 0);
        SendDlgItemMessageA(hwnd, 0x3fb, 0x409, 0, 0);
        SendDlgItemMessageA(hwnd, 0x3fb, 0x406, 0, 0x800000);
        SendDlgItemMessageA(hwnd, 0x3fb, 0x414, 0x13, 0);
        SendDlgItemMessageA(hwnd, 0x3fb, 0x405, 1, 0x80 - *(int *)&byte_44b8a4);
        SendDlgItemMessageA(hwnd, 0x3fa, BM_SETCHECK, (unsigned char)*(int *)&byte_44b89c ^ 1, 0);
        SendDlgItemMessageA(hwnd, 0x3fd, BM_SETCHECK, (unsigned char)*(int *)&byte_44b898 ^ 1, 0);
        SendDlgItemMessageA(hwnd, 0x3fc, BM_SETCHECK, dword_44c620 == 11025, 0);
        SendDlgItemMessageA(hwnd, 0x3fe, BM_SETCHECK, dword_44c620 == 22050, 0);
        SendDlgItemMessageA(hwnd, 0x3ff, BM_SETCHECK, dword_44c620 == 44100, 0);
        SendDlgItemMessageA(hwnd, 0x411, BM_SETCHECK, ((unsigned int)dword_44c61c >> 2) & 1, 0);
        SendDlgItemMessageA(hwnd, 0x40f, BM_SETCHECK, ((unsigned int)dword_44c61c >> 1) & 1, 0);
        SendDlgItemMessageA(hwnd, 0x410, BM_SETCHECK, dword_44c61c & 1, 0);
        SendDlgItemMessageA(hwnd, 0x412, BM_SETCHECK, dword_44b8a0 != 0, 0);
        snd_icon_on_44b9d0 = -10;
        SetWindowLongA(hwnd, GWL_EXSTYLE, 0x300);
        SetForegroundWindow(hwnd);
        while (cursor_cnt_453b88 < 0)
            cursor_cnt_453b88 = ShowCursor(1);
        memset(&dlg_state_453a28, 0, sizeof(dlg_state_453a28));
        dlg_state_453a28.field_04 = 1;
        dlg_state_453a28.field_00 = 0;
        dlg_state_453a28.field_19 = 0;
        window_update_title(hwnd, &dlg_state_453a28);
        return 1;
    case WM_VSCROLL:
        if ((HWND)lParam == GetDlgItem(hwnd, 0x3f9)) {
            *(int *)&byte_44b8a8 = 0x80 - SendDlgItemMessageA(hwnd, 0x3f9, 0x400, 0, 0);
            fn_425420();
            mus_icon_in(hwnd);
            return 0;
        }
        if ((HWND)lParam == GetDlgItem(hwnd, 0x3fb)) {
            *(int *)&byte_44b8a4 = 0x80 - SendDlgItemMessageA(hwnd, 0x3fb, 0x400, 0, 0);
            fn_425420();
            snd_icon_in(hwnd);
            return 0;
        }
        return 1;
    case WM_COMMAND:
        switch (wParam & 0xffff) {
        case 0x3fd:
            byte_44b898 = (char)SendDlgItemMessageA(hwnd, 0x3fd, BM_GETCHECK, 0, 0) ^ 1;
            fn_425420();
            return 0;
        case 0x3fa:
            byte_44b89c = (char)SendDlgItemMessageA(hwnd, 0x3fa, BM_GETCHECK, 0, 0) ^ 1;
            fn_425420();
            return 0;
        case 0x3f2:
            byte_44b898 = old_sound_453a18;
            byte_44b89c = old_music_452e78;
            *(int *)&byte_44b8a4 = old_sound_vol_45300c;
            *(int *)&byte_44b8a8 = old_music_vol_4539cc;
            if (byte_44c618) {
                galaxy_436110();
                dword_44c620 = old_rate_453a50;
                galaxy_4383a0((unsigned short)dword_44c620);
                music_4255b0();
            }
            fn_425420();
        case 0x3f3:
            EndDialog(hwnd, 0);
            return 1;
        case 0x3ff:
            if (byte_44c618) {
                galaxy_436110();
                dword_44c620 = 44100;
                galaxy_4383a0(44100);
                music_4255b0();
                return 0;
            }
            break;
        case 0x3fe:
            if (byte_44c618) {
                galaxy_436110();
                dword_44c620 = 22050;
                galaxy_4383a0(22050);
                music_4255b0();
                return 0;
            }
            break;
        case 0x3fc:
            if (byte_44c618) {
                galaxy_436110();
                dword_44c620 = 11025;
                galaxy_4383a0(11025);
                music_4255b0();
                return 0;
            }
            break;
        case 0x411:
            if (byte_44c618) {
                galaxy_436110();
                dword_44c61c ^= 4;
                music_4255b0();
                return 0;
            }
            break;
        case 0x40f:
            if (byte_44c618) {
                galaxy_436110();
                dword_44c61c ^= 2;
                music_4255b0();
                return 0;
            }
            break;
        case 0x410:
            if (byte_44c618) {
                galaxy_436110();
                dword_44c61c ^= 1;
                music_4255b0();
                return 0;
            }
            break;
        case 0x412:
            if (byte_44c618) {
                galaxy_436110();
                dword_44b8a0 ^= 1;
                music_4255b0();
                return 0;
            }
            break;
        }
        break;
    case WM_NCACTIVATE:
        if (dlg_state_453a28.active_flag) {
            fn_42ba30(hwnd, &dlg_state_453a28, wParam, 0);
            return wParam;
        }
        break;
    case WM_NCPAINT:
        if (dlg_state_453a28.active_flag) {
            GetWindowRect(hwnd, &rc);
            if (rc.right - rc.left != dlg_state_453a28.width) {
                window_update_title(hwnd, &dlg_state_453a28);
                dlg_state_453a28.width = rc.right - rc.left;
            }
            if (wParam <= 1) {
                HRGN rgn = CreateRectRgnIndirect(&rc);
                fn_42ba30(hwnd, &dlg_state_453a28, GetActiveWindow() == hwnd, rgn);
                DefWindowProcA(hwnd, WM_NCPAINT, (WPARAM)rgn, lParam);
                DeleteObject(rgn);
                return 1;
            } else {
                fn_42ba30(hwnd, &dlg_state_453a28, GetActiveWindow() == hwnd, (HRGN)wParam);
                DefWindowProcA(hwnd, WM_NCPAINT, wParam, lParam);
                return 1;
            }
        }
        break;
    case WM_NCLBUTTONDOWN:
        if (dlg_state_453a28.active_flag) {
            DefWindowProcA(hwnd, WM_NCLBUTTONDOWN, wParam, lParam);
            fn_42ba30(hwnd, &dlg_state_453a28, GetActiveWindow() == hwnd, 0);
            return 1;
        }
        break;
    case WM_SETCURSOR: {
        unsigned short ht = LOWORD(lParam);
        if (ht == 0x0f || ht == 0x0c)
            SetCursor(LoadCursorA(0, IDC_SIZENS));
        else if (ht == 0x0a || ht == 0x0b)
            SetCursor(LoadCursorA(0, IDC_SIZEWE));
        else if (ht == 0x0d || ht == 0x11)
            SetCursor(LoadCursorA(0, IDC_SIZENWSE));
        else if (ht == 0x0e || ht == 0x10)
            SetCursor(LoadCursorA(0, IDC_SIZENESW));
        else
            SetCursor(LoadCursorA(0, IDC_ARROW));
        return 1;
    }
    }
    return 0;
}

extern int persp_shade_4af560[];        /* 0x4af560: light per row of the plane, doubled */
extern void persp_shade_build(void);            /* 0x40da00 */

/* 0x40c9d0: draw layer 'layer' as a plane seen in perspective (the 8 bit background texture), two screen rows and two pixels at a
 * time; tile rows and columns without a mask bit are skipped. The jumps from __asm to C labels turn the optimizer off */
int layer_draw_persp(int layer, int unused)
{
    int trow;
    int wy;
    int height2;
    int ybase;
    int top;
    int sy;
    int cols;
    int sx;
    char *dst;
    int t;
    int pitch32;

    dst = (char *)dword_4db264;
    pitch32 = dword_4db260 * 32;
    trow = 0;
    t = game_ticks << 16;
    sx = layer_scrollx_46eee0[4] + fixmul(t, lvl_layers_4a1513.autox[layer]);
    ybase = layer_scrolly_46eea0[4] + fixmul(t, lvl_layers_4a1513.autoy[layer]);
    height2 = vp_h_470f70 / 2;
    top = -height2;
    cols = (vp_w_471080 + 31) >> 5;
    persp_shade_build();
    sy = 0;
    wy = top;
    while (sy < vp_h_470f70) {
        char *p_e;
        int ady;
        int zoom;
        int yend;
        unsigned int m;
        int du;
        int *mask;
        int i;
        int v;
        int tex_x;
        int dx32;
        int count;
        unsigned int bits;
        int light;

        mask = layer_masks_4710a0[layer][trow];
        trow = trow + 1;
        yend = sy + 32;
        for (i = cols - 1; i >= 0; i--) {
            if (mask[i])
                goto draw_rows;
        }
        sy = yend;
        wy += 32;
        dst += pitch32;
        continue;
draw_rows:
        for (; sy < yend; sy += 2, wy += 2, dst += dword_4db260 * 2) {
            unsigned char color1;
            unsigned char color0;
            unsigned char between;
            int n;
            unsigned int org1;
            unsigned int org0;
            unsigned int mix1;
            unsigned int blend0;
            unsigned char pix[20];
            int dbl;
            int prev_v;
            int j;
            char *p2;
            int whole;
            int sum;
            int dtab[16];

            m = 0;
            for (i = cols - 1; i >= 0; i--) {
                m += m;
                if (mask[i] & 0xc0000000)
                    m++;
                mask[i] <<= 2;
            }
            ady = abs(wy);
            zoom = 0x3c0000 / (ady + 8);
            light = persp_shade_4af560[sy] >> 1;
            __asm {
                mov edi, vp_w_471080
                mov esi, sx
                shr edi, 1
                mov ecx, wy
                imul edi, zoom
                imul ecx, zoom
                shl ecx, 5
                sub esi, edi
                mov tex_x, esi
                add ecx, ybase
                mov v, ecx
                mov eax, zoom
                mov ebx, eax
                shl ebx, 5
                mov du, eax
                mov dx32, ebx
            }
            bits = m;
            count = vp_w_471080;
            p_e = dst;
            p2 = dst + dword_4db260;
            prev_v = 0;
            dbl = du << 1;
            sum = dbl + 0x8000;
            for (i = 0; i < 16; i++) {
                whole = sum >> 16;
                sum += dbl;
                dtab[i] = whole - prev_v;
                prev_v = whole;
            }
            __asm {
        next:
                mov edi, tex_x
                mov eax, bits
                shr eax, 1
                mov ebx, dx32
                mov bits, eax
                jb draw
                add edi, ebx
                mov eax, p_e
                mov ebx, p2
                mov tex_x, edi
                add eax, 0x20
                mov ecx, count
                add ebx, 0x20
                mov p_e, eax
                sub ecx, 0x20
                mov p2, ebx
                mov count, ecx
                jg next
                jmp done
        draw:
                mov esi, v
                shr edi, 0x10
                xor eax, eax
                shr esi, 8
                mov ah, byte ptr light
                and esi, 0xff00
                and edi, 0xff
                add esi, offset tex_bg_4b1400
                xor edx, edx
                xor ebx, ebx
                mov dl, byte ptr [edi + esi]
                add edi, dtab
                mov bl, byte ptr [eax + edx + shade_4d5900]
                and edi, 0xff
                xor edx, edx
                xor ecx, ecx
                mov dl, byte ptr [edi + esi]
                add edi, dtab[4]
                and edi, 0xff
                mov ch, byte ptr [eax + edx + shade_4d5900]
                or ebx, ecx
                xor edx, edx
                shl ebx, 0x10
                mov dl, byte ptr [edi + esi]
                add edi, dtab[8]
                xor ecx, ecx
                and edi, 0xff
                mov cl, byte ptr [eax + edx + shade_4d5900]
                or ebx, ecx
                xor edx, edx
                mov dl, byte ptr [edi + esi]
                add edi, dtab[12]
                and edi, 0xff
                xor ecx, ecx
                mov ch, byte ptr [eax + edx + shade_4d5900]
                xor edx, edx
                or ebx, ecx
                mov dl, byte ptr [edi + esi]
                rol ebx, 0x10
                add edi, dtab[16]
                mov dword ptr pix, ebx
                and edi, 0xff
                xor ecx, ecx
                xor ebx, ebx
                mov cl, byte ptr [eax + edx + shade_4d5900]
                xor edx, edx
                or ebx, ecx
                mov dl, byte ptr [edi + esi]
                add edi, dtab[20]
                xor ecx, ecx
                and edi, 0xff
                mov ch, byte ptr [eax + edx + shade_4d5900]
                xor edx, edx
                or ebx, ecx
                mov dl, byte ptr [edi + esi]
                shl ebx, 0x10
                add edi, dtab[24]
                xor ecx, ecx
                and edi, 0xff
                mov cl, byte ptr [eax + edx + shade_4d5900]
                xor edx, edx
                or ebx, ecx
                mov dl, byte ptr [edi + esi]
                add edi, dtab[28]
                xor ecx, ecx
                mov ch, byte ptr [eax + edx + shade_4d5900]
                and edi, 0xff
                or ebx, ecx
                rol ebx, 0x10
                mov dword ptr pix[4], ebx
                xor edx, edx
                xor ebx, ebx
                mov dl, byte ptr [edi + esi]
                add edi, dtab[32]
                xor ecx, ecx
                and edi, 0xff
                mov cl, byte ptr [eax + edx + shade_4d5900]
                or ebx, ecx
                xor edx, edx
                mov dl, byte ptr [edi + esi]
                add edi, dtab[36]
                and edi, 0xff
                xor ecx, ecx
                mov ch, byte ptr [eax + edx + shade_4d5900]
                or ebx, ecx
                shl ebx, 0x10
                xor edx, edx
                mov dl, byte ptr [edi + esi]
                add edi, dtab[40]
                and edi, 0xff
                xor ecx, ecx
                mov cl, byte ptr [eax + edx + shade_4d5900]
                xor edx, edx
                or ebx, ecx
                mov dl, byte ptr [edi + esi]
                add edi, dtab[44]
                xor ecx, ecx
                and edi, 0xff
                mov ch, byte ptr [eax + edx + shade_4d5900]
                or ebx, ecx
                rol ebx, 0x10
                mov dword ptr pix[8], ebx
                xor edx, edx
                xor ebx, ebx
                mov dl, byte ptr [edi + esi]
                add edi, dtab[48]
                xor ecx, ecx
                and edi, 0xff
                mov cl, byte ptr [eax + edx + shade_4d5900]
                or ebx, ecx
                xor edx, edx
                mov dl, byte ptr [edi + esi]
                add edi, dtab[52]
                and edi, 0xff
                xor ecx, ecx
                mov ch, byte ptr [eax + edx + shade_4d5900]
                or ebx, ecx
                xor edx, edx
                shl ebx, 0x10
                mov dl, byte ptr [edi + esi]
                add edi, dtab[56]
                xor ecx, ecx
                and edi, 0xff
                mov cl, byte ptr [eax + edx + shade_4d5900]
                or ebx, ecx
                xor edx, edx
                mov dl, byte ptr [edi + esi]
                add edi, dtab[60]
                and edi, 0xff
                xor ecx, ecx
                mov ch, byte ptr [eax + edx + shade_4d5900]
                or ebx, ecx
                rol ebx, 0x10
                xor edx, edx
                mov dword ptr pix[12], ebx
                mov dl, byte ptr [edi + esi]
                mov bl, byte ptr [eax + edx + shade_4d5900]
                mov byte ptr pix[16], bl
                cmp count, 0x20
                jl clipped
                mov edi, p_e
                mov esi, p2
                mov eax, dword ptr pix
                mov ebx, dword ptr pix[4]
                mov ecx, dword ptr pix[1]
                mov edx, dword ptr pix[5]
                add ecx, eax
                add edx, ebx
                shr ecx, 1
                or eax, 0x80808080
                shr edx, 1
                or ebx, 0x80808080
                or ecx, 0x80808080
                mov org0, eax
                or edx, 0x80808080
                mov org1, ebx
                mov blend0, ecx
                mov mix1, edx
                mov al, byte ptr org0[1]
                mov cl, byte ptr org1[1]
                mov ah, byte ptr blend0[1]
                mov ch, byte ptr mix1[1]
                shl eax, 0x10
                mov bl, byte ptr org0[3]
                shl ecx, 0x10
                mov dl, byte ptr org1[3]
                mov cl, byte ptr org1
                mov bh, byte ptr blend0[3]
                shl ebx, 0x10
                mov dh, byte ptr mix1[3]
                shl edx, 0x10
                mov bl, byte ptr org0[2]
                mov ch, byte ptr mix1
                mov bh, byte ptr blend0[2]
                mov al, byte ptr org0
                mov dl, byte ptr org1[2]
                mov ah, byte ptr blend0
                mov dh, byte ptr mix1[2]
                mov dword ptr [edi + 8], ecx
                mov dword ptr [edi + 4], ebx
                mov dword ptr [edi], eax
                mov dword ptr [edi + 0xc], edx
                add eax, 0x10001
                add ebx, 0x10001
                add ecx, 0x10001
                add edx, 0x10001
                sub eax, 0x1000100
                sub ebx, 0x1000100
                sub ecx, 0x1000100
                sub edx, 0x1000100
                mov dword ptr [esi], eax
                mov dword ptr [esi + 4], ebx
                mov dword ptr [esi + 8], ecx
                mov dword ptr [esi + 0xc], edx
                mov eax, dword ptr pix[8]
                mov ebx, dword ptr pix[12]
                mov ecx, dword ptr pix[9]
                mov edx, dword ptr pix[13]
                add ecx, eax
                add edx, ebx
                shr ecx, 1
                or eax, 0x80808080
                shr edx, 1
                or ebx, 0x80808080
                or ecx, 0x80808080
                mov org0, eax
                or edx, 0x80808080
                mov org1, ebx
                mov blend0, ecx
                mov mix1, edx
                mov al, byte ptr org0[1]
                mov cl, byte ptr org1[1]
                mov ah, byte ptr blend0[1]
                mov ch, byte ptr mix1[1]
                shl eax, 0x10
                mov bl, byte ptr org0[3]
                shl ecx, 0x10
                mov dl, byte ptr org1[3]
                mov cl, byte ptr org1
                mov bh, byte ptr blend0[3]
                shl ebx, 0x10
                mov dh, byte ptr mix1[3]
                shl edx, 0x10
                mov bl, byte ptr org0[2]
                mov ch, byte ptr mix1
                mov bh, byte ptr blend0[2]
                mov al, byte ptr org0
                mov dl, byte ptr org1[2]
                mov ah, byte ptr blend0
                mov dh, byte ptr mix1[2]
                mov dword ptr [edi + 0x18], ecx
                mov dword ptr [edi + 0x14], ebx
                mov dword ptr [edi + 0x10], eax
                mov dword ptr [edi + 0x1c], edx
                add eax, 0x10001
                add ebx, 0x10001
                add ecx, 0x10001
                add edx, 0x10001
                sub eax, 0x1000100
                sub ebx, 0x1000100
                sub ecx, 0x1000100
                sub edx, 0x1000100
                mov dword ptr [esi + 0x10], eax
                mov dword ptr [esi + 0x14], ebx
                mov eax, tex_x
                mov ebx, dx32
                mov dword ptr [esi + 0x18], ecx
                mov dword ptr [esi + 0x1c], edx
                mov ecx, count
                add eax, ebx
                add edi, 0x20
                add esi, 0x20
                sub ecx, 0x20
                mov tex_x, eax
                mov p_e, edi
                mov p2, esi
                mov count, ecx
                jg next
                jmp done
            }
clipped:
            n = 0;
            for (j = 0; j < 16; j += 4)
                *(unsigned int *)&pix[j] |= 0x80808080;
            for (j = 0; j < count - 1; j += 2, n++) {
                unsigned char unused_1, unused_2;

                color0 = pix[n];
                color1 = pix[n + 1];
                between = (color0 + color1) >> 1;
                p_e[j] = color0;
                p_e[j + 1] = between;
                color0++;
                p2[j] = color0;
                between--;
                p2[j + 1] = between;
            }
            tex_x += dx32;
            p_e += 32;
            p2 += 32;
            count -= 32;
done:       ;
        }
    }
}

extern int persp_height_44a75c;         /* 0x44a75c: the height the table was made for */

static __inline int light_curve_in(int r)
{
    int v;

    __asm {
        mov eax, r
        mov ebx, 0x1340
        imul eax, eax
        mul ebx
        mov ebx, edx
        sar ebx, 31
        xor ebx, -1
        and edx, ebx
        mov v, edx
    }
    return v;
}

/* 0x40da00: the light per screen row for layer_draw_persp: dark at the horizon, smoothed, the lower half a mirror of the upper
 *
 * differs: 2 rows: the game tests i before it makes the two pointers of the mirror loop */
void persp_shade_build(void)
{
    int y = vp_h_470f70 / -2;
    int i, j, avg;

    if (persp_height_44a75c == vp_h_470f70)
        return;
    persp_height_44a75c = vp_h_470f70;
    for (i = 0; i < vp_h_470f70 / 2; i++, y++)
        persp_shade_4af560[i] = light_curve_in((abs(y) << 16) / vp_h_470f70);
    avg = persp_shade_4af560[0];
    for (i = 0; i < vp_h_470f70 / 2; i++) {
        int v;

        avg = (avg + persp_shade_4af560[i]) / 2;
        v = avg / 8;
        if (v < 0)
            v = 0;
        else if (v > 63)
            v = 63;
        persp_shade_4af560[i] = v;
    }
    j = i - 1;
    {
        int *p = &persp_shade_4af560[i];
        int *q = &persp_shade_4af560[j];

        for (; i < vp_h_470f70; i++)
            *p++ = *q--;
    }
}
