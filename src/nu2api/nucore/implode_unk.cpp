// from lb1 nu2api/nucore/implode_unk.cpp

#include <xmmintrin.h>
#include "common.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int bytes_to_copy = 0;
int file_criticalsection = 0;
extern "C" char read_buffer[0x8000] = {0};
unsigned char *implode_inbuffer = 0;
char _fparbuffers[4 * 0x1000] = {0};
unsigned char *implode_outbuffer = 0;
unsigned int implode_bitbuf = 0;
extern "C" int decode_buffer_pos = 0;
static u16 offset_table[0x100] = {0};
static unsigned int subbitbuf = 0;
static int heapsize = 0;
// Both buffers end where the next global starts.
extern "C" char decode_buffer[0x8000] = {0};
static unsigned char literal_len[0x1fe] = {0};
static unsigned int bitcount = 0;
static u16 *sortptr = 0;
static i16 heap[0x1fe + 1] = {0};
static u16 literal_table[0x1000] = {0};
// The encoder's Huffman tree builder: ar002's maketree.c (Okumura), with the
// make_len overflow message compiled out.

static int n = 0;
int numdevices = 0;
static unsigned int blocksize = 0;
static int g_implodeUnk00af41b4 = 0; // bytes left in implode_inbuffer
static unsigned char *len = 0;
static u16 *freq = 0;

// from saga nu2api/nucore/implode.cpp
void ImplodeError(char *msg, ...) {
    va_list args;
    va_start(args, msg);

    putc('\n', stderr);
    vfprintf(stderr, msg, args);
    putc('\n', stderr);

    exit(1);
}

extern "C" unsigned int getmasktbl[5];

// from saga nu2api/nucore/implode.cpp
int ImplodeGetI(void *buf, int size) {
    unsigned char *char_ptr;
    unsigned int buf_reversed;

    char_ptr = (unsigned char *)buf;
    buf_reversed = *char_ptr | *(char_ptr + 1) << 0x8 | *(char_ptr + 2) << 0x10 | *(char_ptr + 3) << 0x18;

    return buf_reversed & getmasktbl[size];
}

void *ImplodePutI(void *buf, unsigned int value, int size) {
    unsigned char *p = (unsigned char *)buf;
    for (; size != 0; size--) {
        *p++ = value;
        value >>= 8;
    }
    return buf;
}

unsigned char ImplodeGetByteFromMem(void) {
    return *implode_inbuffer++;
}

void ImplodePutByteToMem(unsigned char c) {
    *implode_outbuffer++ = c;
}

extern unsigned int implode_compsize;

// from saga nu2api/nucore/implode.cpp
void ImplodeFillBuf(int count) {
    implode_bitbuf <<= count;

    while (count > bitcount) {
        implode_bitbuf |= subbitbuf << (count -= bitcount);

        if (implode_compsize != 0) {
            implode_compsize--;

            subbitbuf = ImplodeGetByteFromMem() & 0xff;
        } else {
            subbitbuf = 0;
        }

        bitcount = 8;
    }

    implode_bitbuf |= subbitbuf >> (bitcount -= count);
}

unsigned int ImplodeGetBits(int count) {
    unsigned int value;

    if (count == 0) {
        return 0;
    }

    value = implode_bitbuf >> (0x20u - count);

    ImplodeFillBuf(count);

    return value;
}

extern unsigned int implode_origsize;

// from lij1 nu2api/nucore/implode_unk.cpp
extern unsigned char *implode_inbuffer;
extern int g_unk00fd50a0;
extern unsigned int implode_origsize;

int ImplodeFReadMem(void *buf, int size) {
    int n = size;
    if (n >= g_unk00fd50a0) {
        n = g_unk00fd50a0;
    }
    memcpy(buf, implode_inbuffer, n);
    implode_inbuffer += n;
    implode_origsize += n;
    g_unk00fd50a0 -= n;
    return n;
}

extern int n;

void ImplodeInitGetBits(void) {
    implode_bitbuf = 0;
    subbitbuf = 0;
    bitcount = 0;

    ImplodeFillBuf(0x20);
}

extern "C" int gExplodeInitialised;

extern "C" unsigned char offset_len[0x13];
extern u16 implode_left[0x3fb];
extern u16 implode_right[0x3fb];

// from saga nu2api/nucore/implode.cpp
unsigned int ImplodeDecodeOffset(void) {
    unsigned int offset;

    offset = offset_table[implode_bitbuf >> 0x18];
    if (offset >= 0xe) {
        unsigned int mask = 0x800000;

        do {
            if ((implode_bitbuf & mask) != 0) {
                offset = implode_right[offset];
            } else {
                offset = implode_left[offset];
            }
            mask >>= 1;
        } while (offset >= 0xe);
    }
    ImplodeFillBuf(offset_len[offset]);

    if (offset != 0) {
        offset = (1u << (offset - 1)) + ImplodeGetBits(offset - 1);
    }

    return offset;
}

void ImplodeHufDecodeStart(void) {
    ImplodeInitGetBits();

    blocksize = 0;
}

extern "C" u16 len_cnt[17];

static void count_len(int i) {
    static int depth = 0;

    if (i < n) {
        len_cnt[(depth < 16) ? depth : 16]++;
    } else {
        depth++;
        count_len(implode_left[i]);
        count_len(implode_right[i]);
        depth--;
    }
}

static void make_len(int root) {
    int i;
    int k;
    unsigned int cum;

    for (i = 0; i <= 16; i++) {
        len_cnt[i] = 0;
    }
    count_len(root);
    cum = 0;
    for (i = 16; i > 0; i--) {
        cum += len_cnt[i] << (16 - i);
    }
    while (cum != (1U << 16)) {
        len_cnt[16]--;
        for (i = 15; i > 0; i--) {
            if (len_cnt[i] != 0) {
                len_cnt[i]--;
                len_cnt[i + 1] += 2;
                break;
            }
        }
        cum--;
    }
    for (i = 16; i > 0; i--) {
        k = len_cnt[i];
        while (--k >= 0) {
            len[*sortptr++] = i;
        }
    }
}

static void downheap(int i) {
    int j;
    int k;

    k = heap[i];
    while ((j = 2 * i) <= heapsize) {
        if (j < heapsize && freq[heap[j]] > freq[heap[j + 1]]) {
            j++;
        }
        if (freq[k] <= freq[heap[j]]) {
            break;
        }
        heap[i] = heap[j];
        i = j;
    }
    heap[i] = k;
}

// The decoder's table readers (saga implode.cpp); they sit after the
// string/file code in the exe, inside the same nupad_gen.cpp TU span.

extern "C" unsigned char buffer[0x2000];
extern unsigned int implode_origsize;

// from saga nu2api/nucore/implode.cpp
void ImplodeMakeTable(int size, unsigned char *len, int unknown, u16 *table) {
    u16 symbol_count[17];
    u16 masks[17];
    u16 offsets[18];
    unsigned int symbol;
    int shift;
    unsigned int length;
    unsigned int i;
    unsigned int j;
    unsigned int k;
    unsigned int unknown2;
    unsigned int unknown3;
    unsigned int unknown4;
    u16 *cursor;

    for (i = 1; i <= 0x10; i++) {
        symbol_count[i] = 0;
    }

    for (i = 0; i < size; i++) {
        symbol_count[len[i]]++;
    }

    offsets[1] = 0;

    for (i = 1; i <= 0x10; i++) {
        offsets[i + 1] = offsets[i] + (symbol_count[i] << (0x10 - i));
    }

    if (offsets[0x11] != 0) {
        ImplodeError("Bad table");
    }

    shift = 0x10 - unknown;

    for (i = 1; i <= unknown; i++) {
        offsets[i] >>= shift;
        masks[i] = 1 << (unknown - i);
    }

    for (; i <= 0x10; i++) {
        masks[i] = 1 << (0x10 - i);
    }

    i = (int)offsets[unknown + 1] >> shift;
    if (i != 0) {
        for (j = 1 << unknown; i != j; i++) {
            table[i] = 0;
        }
    }

    unknown2 = size;
    unknown3 = 1 << (0xf - unknown);

    for (symbol = 0; symbol < size; symbol++) {
        if ((length = len[symbol]) == 0) {
            continue;
        }

        unknown4 = offsets[length] + masks[length];
        if (length <= unknown) {
            for (i = offsets[length]; i < unknown4; i++) {
                table[i] = symbol;
            }
        } else {
            j = offsets[length];
            cursor = table + (j >> shift);

            for (k = length - unknown; k != 0; k--) {
                if (*cursor == 0) {
                    implode_left[unknown2] = 0;
                    implode_right[unknown2] = implode_left[unknown2];
                    *cursor = unknown2;

                    unknown2++;
                }

                if ((j & unknown3) != 0) {
                    cursor = implode_right + *cursor;
                } else {
                    cursor = implode_left + *cursor;
                }

                j <<= 1;
            }

            *cursor = symbol;
        }

        offsets[length] = unknown4;
    }
}

static void make_code(int n, unsigned char len[], u16 code[]) {
    int i;
    u16 start[18];

    start[1] = 0;
    for (i = 1; i <= 16; i++) {
        start[i + 1] = (start[i] + len_cnt[i]) << 1;
    }
    for (i = 0; i < n; i++) {
        code[i] = start[len[i]]++;
    }
}

int ImplodeMakeTree(int nparm, u16 freqparm[], unsigned char lenparm[], u16 codeparm[]) {
    int i;
    int j;
    int k;
    int avail;

    n = nparm;
    freq = freqparm;
    len = lenparm;
    avail = n;
    heapsize = 0;
    heap[1] = 0;
    for (i = 0; i < n; i++) {
        len[i] = 0;
        if (freq[i]) {
            heap[++heapsize] = i;
        }
    }
    if (heapsize < 2) {
        codeparm[heap[1]] = 0;
        return heap[1];
    }
    for (i = heapsize / 2; i >= 1; i--) {
        downheap(i);
    }
    sortptr = codeparm;
    do {
        i = heap[1];
        if (i < n) {
            *sortptr++ = i;
        }
        heap[1] = heap[heapsize--];
        downheap(1);
        j = heap[1];
        if (j < n) {
            *sortptr++ = j;
        }
        k = avail++;
        freq[k] = freq[i] + freq[j];
        heap[1] = k;
        downheap(1);
        implode_left[k] = i;
        implode_right[k] = j;
    } while (heapsize > 1);
    sortptr = codeparm;
    make_len(k);
    make_code(nparm, lenparm, codeparm);
    return k;
}
