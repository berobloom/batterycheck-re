/* A source file of the game starts at 0x411090: compare_byte_0d matches only
 * as the first function of its file, with no header before it that has
 * function bodies (<windows.h> has some). See docs/GOTCHAS.md. */

typedef struct Keyed0d {                /* records sorted by 0x411090 */
    char pad_00[0xd];
    unsigned char key;                  /* 0x0d */
} Keyed0d;

/* 0x411090: qsort comparator on the byte at 0x0d */
int compare_byte_0d(const void *a, const void *b)
{
    return ((const Keyed0d *)a)->key - ((const Keyed0d *)b)->key;
}
