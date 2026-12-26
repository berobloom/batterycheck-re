/* Types shared by the files of src/. Declarations only: a header with
 * function bodies changes VC5's code for what follows (docs/GOTCHAS.md). */
#ifndef BATTERY_H
#define BATTERY_H

typedef struct Object {                 /* 0x80 bytes */
    void (*behavior)(int n);            /* 0x00: called each tick; 0 = free slot */
    int x0;                             /* 0x04: x where it was created */
    int y0;                             /* 0x08 */
    int x;                              /* 0x0c: 16.16 pixels */
    int y;                              /* 0x10 */
    int vx;                             /* 0x14: velocity, 16.16 per tick */
    int vy;                             /* 0x18 */
    int accel;                          /* 0x1c: x acceleration (obj_4061c0) */
    int accel_y;                        /* 0x20: y acceleration (obj_406530) */
    int counter;                        /* 0x24: ticks in this state */
    int frame;                          /* 0x28: sprite frame drawn */
    char pad_2c[0x30 - 0x2c];
    int creator;                        /* 0x30: the creating object's index; 0x4000 from an event */
    unsigned short anim;                /* 0x34: index into anims */
    unsigned short anim_set;            /* 0x36: set id; anim_sets[set] is its first anim */
    char pad_38[0x3a - 0x38];
    char field_3a;                      /* 0x3a: from a bullet: puts the target in state 0x17 (0x407870); -1 = immune */
    char pad_3b;
    char anim_frame;                    /* 0x3c: frame within the animation */
    char field_3d;                      /* 0x3d: 1 in most templates */
    char field_3e;                      /* 0x3e: negative = (open) */
    char pad_3f[0x40 - 0x3f];
    char kind;                          /* 0x40: low nibble a class (0, 5, 8 seen) */
    unsigned char state;                /* 0x41 */
    unsigned short points;              /* 0x42 */
    unsigned char event;                /* 0x44: the event id it was created from (obj_406f10, 0x40bd00) */
    char direction;                     /* 0x45 */
    char field_46;                      /* 0x46: 5 set by 0x408eb0 */
    unsigned char field_47;             /* 0x47: the state before state 0x17 (0x407870) */
    char pad_48[0x50 - 0x48];
    int field_50;                       /* 0x50: a period or second counter */
    int xspeed;                         /* 0x54; width in pixels for obj_404c60 */
    int yspeed;                         /* 0x58 */
    int field_5c;                       /* 0x5c */
    int field_60;                       /* 0x60 */
    int field_64;                       /* 0x64: water: the surface y at rest */
    int field_68;                       /* 0x68: water: depth in pixels */
    int field_6c;                       /* 0x6c */
    int field_70;                       /* 0x70 */
    int field_74;                       /* 0x74: obj_403580: a second animation step */
    unsigned char sound_channel;        /* 0x78 */
    char pad_79[0x80 - 0x79];
} Object;

typedef struct Anim {                   /* 8 bytes, table at 0x4a77c0 */
    unsigned short count;               /* 0x0: frames */
    unsigned short pad_2;
    unsigned short *frames;             /* 0x4 */
} Anim;

#endif
