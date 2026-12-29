// from lb1 nu2api/nucore/nupad_gen.cpp

#include "../nu3d/shader_alloc_unk.h"
#include "../nufile/nufpar.h"
#include "../nufile/nupsfile.h"
#include "../numath/nufloat.h"
#include "nuapi_unk.h"
#include "nufile.h"
#include "numem.h"
#include "nupad.h"
#include "nustring.h"
#include "nuthread.h"
#include <stdarg.h>
#include <stdio.h>
#include <new>
#include <string.h>

u8 NuToLower(u8 c);

void Unk006d24b0(...);

// Second empty debug hook (get_tok_rdpf's unknown-character report).
static void Unk006d24c0(...) {
}

// Stands in for the TU's first real caller (0x006dad60 passes it a pointer),
// which is what keeps the calls to the empty hook and tells the compiler it
// clobbers nothing.
void Unk_InlineUser_nupad_gen_debug(char *p) {
    Unk006d24b0(p);
}

// Outside this file; names unknown.
void NuVideoSetBrightnessPS(void);
void NuLanguageSetPS(void);
void NuRegionSetPS(void);
void NuFileClose(int);

// 16 pads, 0x84 bytes each (memset(g_nuPads, 0, 0x840) at 0x006d5e60).
struct NuPad {
    unsigned char connected;
    unsigned char pad0[3];
    int i4;
    unsigned char pad1[0x10 - 8];
    int i10;
    int i14;
    unsigned char pad2[0x1c - 0x18];
    int i1c;
    unsigned char pad3[0x84 - 0x20];
};

extern NuPad g_nuPads[16];

// Player -> pad mapping (saga g_nupadMapping): 3 entries of 12 bytes.
struct NuPadUnk0aecb64 {
    int pad;
    int value; // port
    int valid; // is_active
};

NuPadUnk0aecb64 g_nuPadUnk0aecb64[3];

// Analogue response curve: (x, y) pairs, descending x.
struct NuPadCurvePoint {
    float x;
    float y;
};

extern NuPadCurvePoint g_nuPadCurve[1];

extern int g_nuPadUnk099f2dc;
extern int g_nuPadUnk099f308;
NUAPI nuapi;
extern short g_nuPadUnk0b03924; // CurrentStringBank

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void NuPadOpenPS(NUPAD *pad);

void Unk_006d24d0(...);

void NuLanguageInitPS(void);
int NuLanguageConsoleSelectable(int *available);

VirtualStackAllocator::VirtualStackAllocator() {
    owns_memory = 0;
    cursor = 0;
    end = 0;
    base = 0;
}

VirtualStackAllocator::VirtualStackAllocator(i32 size) {
    owns_memory = 0;
    base = cursor = (u8 *)new char[size];
    end = cursor + size;
}

VirtualStackAllocator::~VirtualStackAllocator() {
    if (owns_memory && base) {
        delete[] base;
    }
}

void VirtualStackAllocator::setExternalMemoryPool(void *pool, unsigned long size) {
    if (owns_memory && base) {
        delete[] base;
    }
    cursor = (u8 *)pool;
    base = (u8 *)pool;
    owns_memory = 0;
    end = (u8 *)pool + size;
}

// from saga-pc nu2api/nucore_includes.c
i32 NuStrCpyWC(char *dst, const char *src, const char *replacement) {
    i32 copied = 0;
    if (src == NULL) {
        *dst = '\0';
    } else {
        do {
            if (*src != '*') {
                *dst = *src;
                ++dst;
                ++copied;
            } else {
                const char *cursor = replacement;
                if (cursor != NULL) {
                    while (cursor != NULL && *cursor != '\0') {
                        *dst = *cursor;
                        ++dst;
                        ++cursor;
                        ++copied;
                    }
                }
            }
        } while (*src++ != '\0');
    }
    return copied;
}

// TCS layout, from saga-pc nu2api/nucore/nustring.h
typedef u16 NUWCHAR;

// from saga-pc nu2api/nucore_includes.c
i32 NuStrNCpyW(NUWCHAR *dst, const NUWCHAR *src, i32 n) {
    i32 count = 0;

    if (src == NULL) {
        *dst = 0;
        return 0;
    }

    do {
        n--;
        if (n <= 0) {
            *dst = 0;
            count++;
            break;
        }

        *dst = *src;
        dst++;
        count++;
    } while (*src++ != 0);

    return count - 1;
}

NUWCHAR NuToUpperW(NUWCHAR c);

// from saga-pc nu2api/nucore_includes.c
void NuStrUprW(NUWCHAR *dst, const NUWCHAR *src) {
    while (*src != 0) {
        *dst = NuToUpperW(*src);
        ++dst;
        ++src;
    }
    *dst = *src;
}

// from saga nu2api/nucore/nustring_c.cpp
f32 NuAToF(char *string) {
    f32 dividend = 0.0f;
    f32 divisor = 1.0f;

    char c = *string;
    string++;

    if (c == '-') {
        divisor = -1.0f;

        c = *string;
        string++;
    }

    while (c >= '0' && c <= '9') {
        dividend *= 10.0f;
        dividend += (f32)(c - 0x30);

        c = *string;
        string++;
    }

    if (c == '.') {
        c = *string;
        string++;

        while (c >= '0' && c <= '9') {
            divisor *= 10.0f;
            dividend *= 10.0f;
            dividend += (f32)(c - 0x30);

            c = *string;
            string++;
        }
    }

    return dividend / divisor;
}

VirtualStackAllocator::VirtualStackAllocator(void *start, i32 length) {
    cursor = (u8 *)start;
    base = (u8 *)start;
    owns_memory = 0;
    end = (u8 *)start + length;
}

VirtualStackAllocator::VirtualStackAllocator(VirtualStackAllocator &parent, i32 size) {
    owns_memory = 0;
    cursor = 0;
    end = 0;
    base = 0;
    TakeFrom(parent, size);
}

void NuStrCat(char *dst, const char *src) {
    while (*dst) {
        dst++;
    }
    if (src) {
        do {
            *dst = *src;
            dst++;
        } while (*src++);
    }
}

int NuStrCpy(char *dst, const char *src) {
    char *start = dst;
    if (src) {
        while (*src) {
            *dst++ = *src++;
        }
    }
    *dst = 0;
    return dst - start;
}

char *NuStrChr(char *s, char c) {
    for (; *s; s++) {
        if (*s == c) {
            return s;
        }
    }
    return 0;
}

int NuStrLen(const char *s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

int NuStrCmp(const char *a, const char *b) {
    if (!a) {
        return -1;
    }
    if (!b) {
        return 1;
    }
    char ca;
    char cb;
    do {
        ca = *a;
        cb = *b;
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        a++;
        b++;
    } while (ca && cb);
    return 0;
}

int NuStrNCmp(const char *a, const char *b, int n) {
    if (!a) {
        return -1;
    }
    if (!b) {
        return 1;
    }
    char ca;
    char cb;
    if (n) {
        if (n == -1) {
            n = NuStrLen(a);
        } else if (n == -2) {
            n = NuStrLen(b);
        }
        do {
            ca = *a;
            cb = *b;
            if (ca > cb) {
                return 1;
            }
            if (ca < cb) {
                return -1;
            }
            a++;
            b++;
            n--;
        } while (ca && cb && n);
    }
    return 0;
}

// from saga-pc nu2api/nucore_includes.c
int NuStrCpyW(unsigned short *dst, const unsigned short *src) {
    int count = 0;
    if (src == NULL) {
        *dst = 0;
    } else {
        do {
            *dst++ = *src;
            ++count;
        } while (*src++ != 0);
    }
    return count;
}

int NuStrLenW(const unsigned short *s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

int NuAToI(const char *s) {
    int value = 0;
    int sign = 0;
    char c = *s++;
    if (c == '-') {
        c = *s;
        sign = -1;
        s++;
    }
    while (c >= '0' && c <= '9') {
        value = value * 10 + (c - '0');
        c = *s++;
    }
    if (sign) {
        return sign * value;
    }
    return value;
}

unsigned char NuToUpper(unsigned char c) {
    if ((unsigned char)(c - 'a') <= 'z' - 'a' || c >= 0xe0) {
        c -= 0x20;
    }
    return c;
}

// from lij1 nu2api/nucore/unk_006ae2e0.cpp
#include <xmmintrin.h>

unsigned char *NuUnicodeCharFromUTF8(unsigned short *dst, unsigned char *src) {
    unsigned short c[3];

    c[0] = *src++;
    if (c[0] < 0x80) {
        *dst = c[0];
    } else if ((c[0] & 0xe0) == 0xc0) {
        c[1] = *src++;
        *dst = ((c[0] & 0x1f) << 6) | (c[1] & 0x3f);
    } else if ((c[0] & 0xf0) == 0xe0) {
        c[1] = *src++;
        c[2] = *src++;
        *dst = (c[0] << 12) | ((c[1] & 0x3f) << 6) | (c[2] & 0x3f);
    }
    return src;
}

void NuStringTableSetFormat(int value) {
    g_nuPadUnk099f308 = value;
}

struct NuPadUnk006dd5b0 {
    int a;
    int b;
};

typedef unsigned short NUWCHAR;

typedef struct nustring_s {
    char *id;
    NUWCHAR *str_utf16;
} NUSTRING;

typedef struct nustringbank_s {
    NUSTRING *strings;
    int string_count;
    int max_strings;
} NUSTRINGBANK;

extern NUSTRINGBANK StringBank[3];
extern NUWCHAR *NuBlankString;

char *NuStrRChr(char *s, char c) {
    char *p = s;
    while (*p) {
        p++;
    }
    while (p >= s) {
        if (*p == c) {
            return p;
        }
        p--;
    }
    return 0;
}

int NuAsciiToUnicode(unsigned short *dst, const char *src);
int NuStrLenW(const unsigned short *s);

int NuAsciiToUnicode(unsigned short *dst, const char *src) {
    int n = 0;
    *dst = 0;
    if (src) {
        for (; src[n] != 0; n++) {
            dst[n] = (unsigned char)src[n];
        }
        dst[n] = 0;
    }
    return n;
}

// Inline twin of NuAsciiToUnicode: the original inlines the conversion in
// NuStringTableSaveCharacterList but calls it out of line elsewhere.
static __forceinline int NuAsciiToUnicodeInl(unsigned short *dst, const char *src) {
    int n = 0;
    *dst = 0;
    if (src) {
        for (; src[n] != 0; n++) {
            dst[n] = (unsigned char)src[n];
        }
        dst[n] = 0;
    }
    return n;
}

char *NuStrStr(char *haystack, const char *needle) {
    while (*haystack) {
        char *h = haystack;
        const char *n = needle;
        while (*n && *h && *h == *n) {
            h++;
            n++;
        }
        if (!*n) {
            return haystack;
        }
        haystack++;
    }
    return 0;
}

unsigned char *NuUTF8CharFromUnicode(unsigned char *dst, unsigned short c) {
    if (c < 0x80) {
        *dst++ = (unsigned char)c;
    } else if (c < 0x800) {
        *dst++ = (unsigned char)(c >> 6) | 0xc0;
        *dst++ = (c & 0x3f) | 0x80;
    } else {
        *dst++ = (unsigned char)(c >> 12) | 0xe0;
        *dst++ = ((c >> 6) & 0x3f) | 0x80;
        *dst++ = (c & 0x3f) | 0x80;
    }
    return dst;
}

// --- probably nupad proper ---------------------------------------------------

extern "C" void NuPadSetMotorsPS(int);

extern int g_nuPadUnk099f2d8;
extern int g_nuPadUnk0b038f4;
extern int g_nuPadUnk0b038f8;

// --- probably nufile: handle tables by id range -----------------------------

// ids 1..0x3ff: saga's FILEINFO (file_info[id - 1])
struct FILEBUFINFO;

typedef struct fileinfo_s {
    int handle;              // 0x00
    __int64 pos;             // 0x08, read position
    __int64 file_pos;        // 0x10
    __int64 file_len;        // 0x18
    __int64 buf_start;       // 0x20
    int buf_len;             // 0x28
    int use_buf;             // 0x2c
    int unused;              // 0x30
    int i34;                 // 0x34
    int mode;                // 0x38
    struct FILEBUFINFO *buf; // 0x3c
} FILEINFO;

struct FILEBUFINFO {
    FILEINFO *file_info;
    int time;
    char data[0x400];
};

// ids 0x400..0x7ff
struct NuFileUnk0afa0a8 {
    int start;
    int end;
    int i8;
    int ic;
    int i10;
};

// ids 0x800..0xfff
struct NuFileUnk0ae3f80 {
    int *p0;
    int i4;
    __int64 i8;
    __int64 i10;
    int i18;
    int i1c;
    int i20;
    volatile int i24; // is_used
    int i28;
    unsigned char pad[0x30 - 0x2c];
};

// ids 0x2000..
struct NuFileUnk0b00878 {
    int i0;
    int i4;
    int i8;
    int ic;
};

FILEINFO file_info[0x21];

struct numemfile_s {
    char *buffer;
    char *end;
    char *ptr;
    i32 mode;
    i32 used;
};

extern numemfile_s memfiles[20];
NuFileUnk0ae3f80 g_nuFileUnk0ae3f80[20];
extern NuFileUnk0b00878 g_nuFileUnk0b00878[256];
extern int g_nuFileUnk0b038a4;

int Unk006d3060(int file);
int Unk006d2fe0(int file, int offset, int whence);

struct NUFILEDEVICE {
    int id;      // 0x0
    int unit_id; // 0x4
    int f08;
    int f0c;
    char separator; // 0x10
    unsigned char pad11[3];
    int f14;
    int f18;
    int f1c;
    int f20;
    unsigned char pad24[0x34 - 0x24];
    char name[16];      // 0x34
    int match_len;      // 0x44
    int name_len;       // 0x48
    char root[0x20];    // 0x4c
    char desc[0x40];    // 0x6c
    char app_dir[0x80]; // 0xac (saga cur_dir)
    char sys_dir[0x80]; // 0x12c
    char dll_dir[0x80]; // 0x1ac
    int (*format_name_fn)(NUFILEDEVICE *device, char *dst, char *path,
                          int size);             // 0x22c
    int (*interrogate_fn)(NUFILEDEVICE *device); // 0x230
};
struct NuFileDevice_s;
extern NuFileDevice_s *g_unk00e6bfb4;

extern NUFILEDEVICE devices[16];
extern int numdevices;
int NuStrNICmp(const char *a, const char *b, int n);

extern NUFILEDEVICE enum_devices[16];
extern int enum_numdevices;
extern int nufile_lasterror;

extern char *iop_image_name;

void NuFileUpCase(NUFILEDEVICE *device, char *filepath);

__int64 NuFilePos(int file);

int NuFileWrite(int file, void *data, int size);

__int64 NuFilePos(int file);

// --- more string helpers
// ------------------------------------------------------

// from saga-pc nu2api/nucore_includes.c
int NuStrNCat(char *dst, const char *src, int n) {
    int count;

    while (*dst != '\0') {
        dst++;
    }
    count = 0;

    if (src != NULL) {
        do {
            if (n == 0) {
                break;
            }
            *dst = *src;
            dst++;
            count++;
            n--;
        } while (*(src++) != '\0');
    }
    return count;
}

// from saga-pc nu2api/nucore_includes.c
int NuStrNCpy(char *dst, const char *src, int n) {
    int count = 0;

    if (src == NULL) {
        *dst = '\0';
        return 0;
    }

    do {
        n--;
        if (n <= 0) {
            *dst = '\0';
            count++;
            break;
        }

        *dst = *src;
        dst++;
        count++;
    } while (*(src++) != '\0');

    return count - 1;
}

// from saga-pc nu2api/nucore_includes.c
int NuStrLenU(u8 *str) {
    int offset = 0;
    int characters = 0;

    while (str[offset] != 0) {
        characters++;
        offset++;
        while (str[offset] >= 0x80 && str[offset] <= 0xbf) {
            offset++;
        }
    }
    return characters;
}

// from saga-pc nu2api/nucore_includes.c
int NuStrFindPosU(u8 *text, int character_index) {
    int index = 0;
    int count = 0;
    if (character_index == 0) {
        return 0;
    }
    while (text[index] != 0) {
        index++;
        count++;
        while (text[index] >= 0x80 && text[index] <= 0xbf) {
            index++;
        }
        if (character_index == count) {
            break;
        }
    }
    return index;
}

void NuPadWStrCpyLower(unsigned short *dst, const unsigned short *src) {
    while (*src) {
        unsigned short c = *src;
        if ((unsigned short)(c - 'A') <= 'Z' - 'A' || (unsigned short)(c - 0xc0) <= 0x1f) {
            c += 0x20;
        }
        *dst++ = c;
        src++;
    }
    *dst = *src;
}

int NuVSPrintf(char *buf, const char *fmt, va_list args) {
    return vsprintf(buf, fmt, args);
}

extern "C" int NuSPrintf(char *buf, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vsprintf(buf, fmt, args);
    return NuStrLen(buf);
}

int NuIsAlNum(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'G':
        case 'H':
        case 'I':
        case 'J':
        case 'K':
        case 'L':
        case 'M':
        case 'N':
        case 'O':
        case 'P':
        case 'Q':
        case 'R':
        case 'S':
        case 'T':
        case 'U':
        case 'V':
        case 'W':
        case 'X':
        case 'Y':
        case 'Z':
        case '_':
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
        case 'g':
        case 'h':
        case 'i':
        case 'j':
        case 'k':
        case 'l':
        case 'm':
        case 'n':
        case 'o':
        case 'p':
        case 'q':
        case 'r':
        case 's':
        case 't':
        case 'u':
        case 'v':
        case 'w':
        case 'x':
        case 'y':
        case 'z':
            return 1;
        default:
            return 0;
    }
}

void NuUnicodeToUTF8(unsigned char *dst, const unsigned short *src) {
    if (!src) {
        return;
    }
    if (!dst) {
        return;
    }
    *dst = 0;
    while (*src) {
        if (*src < 0x80) {
            *dst++ = (unsigned char)*src;
        } else if (*src < 0x800) {
            *dst++ = ((*src >> 6) & 0x1f) | 0xc0;
            *dst++ = (*src & 0x3f) | 0x80;
        } else {
            *dst++ = ((*src >> 12) & 0xf) | 0xe0;
            *dst++ = ((*src >> 6) & 0x3f) | 0x80;
            *dst++ = (*src & 0x3f) | 0x80;
        }
        src++;
    }
    *dst = 0;
}

void NuUTF8ToUnicode(unsigned short *dst, unsigned char *src) {
    if (src == NULL) {
        return;
    }
    if (dst == NULL) {
        return;
    }
    *dst = 0;
    while (*src != 0) {
        if (*src < 0x80) {
            *dst = *src;
            ++src;
        } else if (*src < 0xe0) {
            *dst = (*src & 0x1f) << 6;
            ++src;
            *dst |= *src & 0x3f;
            ++src;
        } else if (*src < 0xf0) {
            *dst = (*src & 0x0f) << 12;
            ++src;
            *dst |= (*src & 0x3f) << 6;
            ++src;
            *dst |= *src & 0x3f;
            ++src;
        } else {
            *dst = '?';
            ++src;
        }
        ++dst;
    }
    *dst = 0;
}

// from saga-pc nu2api/nucore_includes.c
void NuUnicodeToAscii(char *dst, const unsigned short *src) {
    i32 index = 0;

    if (src == NULL || dst == NULL) {
        return;
    }

    *dst = '\0';
    for (; src[index] != 0; index++) {
        if ((src[index] & 0xff00) != 0) {
            switch (src[index]) {
                case 0x2018:
                    dst[index] = (char)0x91;
                    break;
                case 0x2019:
                    dst[index] = (char)0x92;
                    break;
                case 0x2013:
                    dst[index] = (char)0x96;
                    break;
                case 0x2026:
                    dst[index] = (char)0x85;
                    break;
                case 0x2122:
                    dst[index] = (char)0x99;
                    break;
                default:
                    dst[index] = '?';
                    break;
            }
        } else {
            dst[index] = (char)src[index];
        }
    }
    dst[index] = '\0';
}

extern int g_nuStrUnk0b038fc;

int NuStrNICmp(const char *a, const char *b, int n);

// File extension table (saga nu2api/nufile/nufile.cpp, PC order).
typedef struct fileextinfo_s {
    char extension[13];
    char type;
    char platform;
    char len;
} FILEEXTINFO;

static FILEEXTINFO extensions[0x60];
extern "C" int num_extensions;
extern int g_unk0099f270;

bool IsUnk0094c0bbSet(void);

int Unk006d2fe0(int file, int offset, int whence);

int Unk006d3060(int file);

__int64 NuMemFileSeek(int file, __int64 offset, int whence);

__int64 NuDatFileSeek(int file, __int64 offset, int whence);

__int64 NuMemFileSeek(int file, __int64 offset, int whence);

__int64 NuFileSeek(int file, __int64 offset, int whence);

struct NUDATOPENFILEINFO {
    int dat_file; // 0x0
    int info_idx; // 0x4
    __int64 pos;  // 0x8
};

__int64 NuDatFileSeek(int file, __int64 offset, int whence);

void NuPSFileInitDevices(int device_id, int reboot_iop, int eject);
extern int file_criticalsection;
static volatile NuFileUnk0ae3f80 *unpack_file_info;
static volatile NUDATOPENFILEINFO *unpack_file_odi;
static volatile __int64 unpack_file_pos;
static int decode_buffer_left;
extern "C" char decode_buffer[0x8000];
extern "C" int decode_buffer_pos;
extern "C" char read_buffer[0x8000];
static volatile int read_buffer_size;
static volatile int read_buffer_decoded_size;

int NuFileRead(int file, void *buf, int size);
int ExplodeBufferSize(char *buf);
int ExplodeCompressedSize(char *buf);
int ExplodeBufferNoHeader(char *in_buf, char *out_buf, int compressed_size, int orig_size);

int NuDatFileRead(int file, void *buf, int size);

void NuFileClose(int file);

static FILEBUFINFO file_buff[4];
static int file_time_count;

int NuFileWrite(int file, void *data, int size);

// NuFileInitAddress's address tables (saga nufile_plain.cpp); 0x006d37a0
// frees them.
static int MAX_FILE_ADDRESS;

struct NuFileAddress {
    void *address;
    __int64 position;
};

static NuFileAddress *addr_ref;
static NuFileAddress *addr_pos;
static int pos_count;
static int ref_count;
extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

__int64 NuFilePos(int file);
int NuFileWrite(int file, void *data, int size);

struct nufile_info_s {
    unsigned char pad0[0x10];
    char second; // 0x10
    char minute; // 0x11
    char hour;   // 0x12
    char day;    // 0x13
    char month;  // 0x14
    char pad15;
    short year; // 0x16
};

extern int NuFile_SwapEndianOnWrite;

int NuFileWriteInt(int file, int value);

unsigned int NuFileWriteUnsignedInt(int file, unsigned int value);

int NuDatFileRead(int file, void *buf, int size);

int NuFileRead(int file, void *buf, int size);

// Static: NuFParGetWordW keeps line_pos in a register across the store. So
static int old_line_pos;

struct NUDATHDR;
static NUDATHDR *curr_dat;
int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet);

struct NUDATFILEINFO {
    int i0;
    int i4;
    int len; // 0x8
    int ic;
};

struct NUDFNODE {
    short child_idx;   // 0x0
    short sibling_idx; // 0x2
    char *name;        // 0x4
};

struct NUDATHDR {
    int version;
    int file_count;
    NUDATFILEINFO *file_info;        // 0x8
    int tree_node_count;             // 0xc
    NUDFNODE *file_tree;             // 0x10
    int leaf_names_len;              // 0x14
    char *leaf_names;                // 0x18
    unsigned int *hash_idxs;         // 0x1c
    int hash_count;                  // 0x20
    int hashes_len;                  // 0x24
    char *hashes;                    // 0x28
    NUDATOPENFILEINFO open_files[8]; // 0x30
    short unknown;                   // 0xb0
    short mode;                      // 0xb2
    int unknown2;                    // 0xb4
    int unknown3;                    // 0xb8
    char *name;                      // 0xbc
};

extern int nufile_buffering_enabled;

int NuFileSmallFileOpen(char *path);
int NuDatFileOpen(NUDATHDR *hdr, char *filepath, int mode);
int NuFileStatus(int file);

int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet);

static __forceinline int NuStrCmpInline(const char *a, const char *b) {
    if (!a) {
        return -1;
    }
    if (!b) {
        return 1;
    }
    char ca;
    char cb;
    do {
        ca = *a;
        cb = *b;
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        a++;
        b++;
    } while (ca && cb);
    return 0;
}

extern int DontDoFileUpperCaseHack;

void NuFileUpCase(NUFILEDEVICE *device, char *filepath);

extern int datsys_offset;

extern int nufile_lsn_allowed;

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

int NuDatFileOpen(NUDATHDR *hdr, char *filepath, int mode);

__int64 NuFileSeek(int file, __int64 offset, int whence);

int NuFileRead(int file, void *buf, int size);
extern "C" void *NuMemAllocFn(int size, const char *file, int line);

static inline int NuFileReadInt(int file) {
    int v;
    NuFileRead(file, &v, 4);
    return v;
}

// The original's inlined seeks in functions after the first pointer-passing
// call to Unk006d24b0 keep a small-file bounds check that the out-of-line
// 0x006d2fe0 (and NuFilePatchAddress's inlined copy) lost; this copy of
// NuFileSeek's whence 0 path carries it.
static __forceinline int NuFileSmallSeekStart(int file, int offset) {
    if (g_nuFileUnk0b038a4 == 0) {
        return 0;
    }
    if (offset > g_nuFileUnk0b00878[file - 0x2000].ic + 1) {
        Unk006d24b0();
    }
    g_nuFileUnk0b00878[file - 0x2000].i4 = offset;
    return offset;
}

static __forceinline __int64 NuFileSeekStart(int file, __int64 offset) {
    FILEINFO *info;

    if (file >= 0x2000) {
        return NuFileSmallSeekStart(file, (int)offset);
    }
    if (file >= 0x1000) {
        return 0;
    }
    if (file >= 0x400) {
        return NuMemFileSeek(file, (int)offset, 0);
    }
    file -= 1;
    info = &file_info[file];
    if (info->use_buf) {
        info->pos = offset;
        return info->pos;
    }
    return NuPSFileLSeek(file, offset, 0);
}

// NuMemFileSeek's whence 0 path. The dat seek under it stays a call, as the
// original's recursion guard leaves it.
static __forceinline __int64 NuMemFileSeekFromDat(int file, __int64 offset) {
    if (file >= 0x800) {
        __int64 (*const seek)(int, __int64, int) = NuDatFileSeek;
        return seek(file, offset, 0);
    }
    file -= 0x400;
    ((NuFileUnk0afa0a8 *)memfiles)[file].i8 = ((NuFileUnk0afa0a8 *)memfiles)[file].start + (int)offset;
    return ((NuFileUnk0afa0a8 *)memfiles)[file].i8 - ((NuFileUnk0afa0a8 *)memfiles)[file].start;
}

static __forceinline __int64 NuFileSeekFromDat(int file, __int64 offset) {
    FILEINFO *info;

    if (file >= 0x2000) {
        return NuFileSmallSeekStart(file, (int)offset);
    }
    if (file >= 0x1000) {
        return 0;
    }
    if (file >= 0x400) {
        return NuMemFileSeekFromDat(file, (int)offset);
    }
    file -= 1;
    info = &file_info[file];
    if (info->use_buf) {
        info->pos = offset;
        return info->pos;
    }
    return NuPSFileLSeek(file, offset, 0);
}

// NuDatFileSeek's whence 0 path, inlined with the checked NuFileSeek.
static __forceinline __int64 NuDatFileSeekStart(int file, __int64 offset) {
    NuFileUnk0ae3f80 *info;
    NUDATOPENFILEINFO *open_info;
    __int64 offset_in_dat;

    file -= 0x800;
    info = &g_nuFileUnk0ae3f80[file];
    open_info = &((NUDATOPENFILEINFO *)info->p0)[info->i20 + 3];
    offset_in_dat = offset + info->i8;
    info->i10 = NuFileSeekFromDat(open_info->dat_file, offset_in_dat);
    open_info->pos = info->i10;
    return info->i10;
}

// --- NuFrameEnd (Mac order: NuRndrBeginScene, GetPCStartupMessage,
// NuMtlAnimate, NuTexAnimProcess, NuWindAnimate, NuOcclusionManagerEndFrame,
// NuDisplayList{Begin,End}CriticalSection, NuProcessSystemEvents,
// NuPCShowWinCursor, NudxInput_SetMouseExclusive, NuSoundSystem{Suspend,
// Resume}, NuIsRenderingPossible, NuTimeBarSetRender, NuRndrSwapScreenEx,
// NuTimeBarSlotSetEx, NuPostEffectTiming, NuMovieGrabFrame, NuScreenDump,
// NuRndrFrameLights::Reset).
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
i32 NuRndrBeginScene(i32);
const char *GetPCStartupMessage(void);
void PrintStartupString(int colour, char *fmt, ...);
void NuRndrEndScene(void);
void NuMtlAnimate(f32 frame_time);
void NuTexAnimProcess(f32 frame_time);
void NuWindAnimate(struct nuwind_s *wind, f32 frame_time);
extern "C" void NuOcclusionManagerEndFrame();
extern "C" void NuDisplayListBeginCriticalSection();
extern "C" void NuDisplayListEndCriticalSection();
int NuProcessSystemEvents(void);
void NuPCShowWinCursor(int show);
extern "C" i32 NudxInput_SetMouseExclusive(i32 value);
void NuSoundSystemSuspend(void);
void NuSoundSystemResume(void);
extern "C" void NuIsRenderingPossible();
extern "C" void NuTimeBarSetRender(int);
extern "C" i32 NuRndrSwapScreenEx(i32 mode, void (*callback)(void));
f32 NuTimeSeconds(NUTIME *t);
void NuTimeBarSlotSetEx(i32 bar, i32 slot, i32 a, i32 value);
void bgSuspendMain(int lines);
void NuPadUpdatePads(void);
f32 NuPostEffectTiming(int *grab);
extern "C" void NuMovieGrabFrame(void);
extern "C" void NuScreenDump(void);

struct InstSurfSlots {
    void ReleaseAll();
};
class NuShadowLightManagerUnk;
extern NuShadowLightManagerUnk nuspecial_shadow_manager;

static f32 g_configMsgTime = 6.0f;
extern int g_nuStartupStringY;
extern i32 g_unk0094d3a0; // app active
extern i32 g_unk009d1334;
extern void (*nuapi_endframe_callbackfn)(void);
extern int nuapi_min_delay;
extern f32 elapsedShaderTimeAPI;
extern f32 nu2api_paused;

extern void NuTimeGetTicksPS(u32 *low, u32 *high);

static inline void NuTimeGetChecked(NUTIME *t) {
    NuTimeGetTicksPS(&t->low, (u32 *)&t->high);
    if (t->high < 0) {
        Unk006d24b0();
    }
}

static inline void NuTimeSubInl(NUTIME *t, NUTIME *a, NUTIME *b) {
    if (a->low >= b->low) {
        t->low = a->low - b->low;
        t->high = a->high - b->high;
    } else {
        t->low = a->low - b->low;
        t->high = a->high - b->high - 1;
    }
}

int NuFileWriteInt(int file, int value);
int NuFileWrite(int file, void *data, int size);
unsigned int NuFileWriteUnsignedInt(int file, unsigned int value);

void Unk006ddca0(char *filepath);

int NuFileWrite(int file, void *data, int size);

// --- nupad.cpp accessors (Mac order: NuPadClose, ..., NuPadGetFirstActivePad,
// NuPadGetMaxGamePads, ..., NuPadMapPortToPS2Port, ..., NuPadPortUsedByPlayer,
// NuPadInit, NuPadSetDirectMappingState, ..., NuPadRecordStart,
// NuPadRecordSetPlayEndButtons, NuPadRecordSetRecordEndButtons) -------------

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);
extern "C" void NuPadClosePS(NUPAD *pad);

typedef struct _nugenericpad_s {
    unsigned char is_valid;
    int mapped_to_pad;
    unsigned char analog_left_x;
    unsigned char analog_left_y;
    unsigned char analog_right_x;
    unsigned char analog_right_y;
    unsigned char analog_l1;
    unsigned char analog_l2;
    unsigned char analog_r1;
    unsigned char analog_r2;
    unsigned int digital_buttons;
    unsigned int digital_buttons_pressed;
    unsigned int digital_buttons_released;
    unsigned int digital_buttons_prev;
    int analog_button_flags;
    int digital_left_x;
    int digital_left_y;
    int digital_right_x;
    int digital_right_y;
    int deadzone;
    float left_x_normal;
    float left_y_normal;
    float left_x_unknown;
    float left_y_unknown;
    float left_x_unknown2;
    float left_y_unknown2;
    float right_x_unknown2;
    float right_y_unknown2;
    float right_x_normal;
    float right_y_normal;
    float right_x_unknown;
    float right_y_unknown;
    float left_up_ramp;
    float left_down_ramp;
    float left_left_ramp;
    float left_right_ramp;
    unsigned char analog_left_pad_left;
    unsigned char analog_left_pad_right;
    unsigned char analog_left_pad_up;
    unsigned char analog_left_pad_down;
    unsigned char unknown_7c;
    unsigned char unknown_7d;
    unsigned char unknown_7e;
    unsigned char unknown_7f;
    unsigned char unknown_80;
    unsigned char unknown_81;
    unsigned char unknown_82;
    unsigned char unknown_83;
} NUGENERICPAD;

extern char UseCorrectDeadZoning;
extern float ramp_rate;

void NuPadProcessReadData(NUGENERICPAD *pad);

extern "C" void PcInput_DisableAllKeyboards(void);
void PcInput_EnableKeyboards(const i16 *data, i32 size);
extern short PlayerLastPort[4];

void NuPadInitPS(NuPad *pad);
extern int g_nuPadUnk0b038f8;

extern "C" int NuPad_Interface_GetMaxDevices(void);
int GetUnk009d08d0(void);
extern "C" unsigned char NuPadReadOutputs(int port, unsigned char *lx, unsigned char *ly, unsigned char *rx, unsigned char *ry,
                                          unsigned char *l1, unsigned char *l2, unsigned char *r1, unsigned char *r2, unsigned int *buttons,
                                          unsigned char *analog_pad, int *analog_button_flags);
extern "C" int NuPadGetDeadzoneByPortPS(int port);
void Unk006ddca0(char *filepath);
void NuPadProcessReadData(NUGENERICPAD *pad);
extern int g_nuPadUnk0b03940;

void NuPadUpdatePads(void);

// --- nuptrblock.cpp ---------------------------------------------------------

// --- nuvideo.cpp (nuapi fields) ---------------------------------------------

float NuVideoGetRetraceRatePS(void);
void NuVideoSetSwapModePS(int mode);

// --- nulanguage.cpp ---------------------------------------------------------

void NuLanguageInitPS(void);

// --- nustring_c.cpp wide helpers (saga bodies; Mac order NuToUpperW,
// NuToLowerW, NuStrCatW, NuStrNCatW, NuStrCpyW, NuStrNCpyW, NuStrChrW,
// NuStrRChrW, NuStrLenW, NuStrStrW, NuStrCmpW) -------------------------------

typedef unsigned short NUWCHAR;

NUWCHAR NuToUpperW(NUWCHAR c) {
    if (c >= 0x61 && c <= 0x7a) {
        c -= 0x20;
    } else if (c > 0xdf && c < 0x100) {
        c -= 0x20;
    }

    return c;
}

NUWCHAR NuToLowerW(NUWCHAR c) {
    if (c >= 0x41 && c <= 0x5a) {
        c += 0x20;
    } else if (c > 0xbf && c < 0xe0) {
        c += 0x20;
    }

    return c;
}

void NuStrCatW(NUWCHAR *str, const NUWCHAR *ext) {
    while (*str != 0) {
        ++str;
    }
    if (ext != 0) {
        do {
            *str = *ext;
            ++str;
        } while (*ext++ != 0);
    }
}

int NuStrNCatW(NUWCHAR *str, const NUWCHAR *ext, int n) {
    while (*str != 0) {
        ++str;
    }
    int copied = 0;
    if (ext != 0) {
        do {
            if (n == 0) {
                break;
            }
            *str = *ext;
            ++str;
            ++copied;
            --n;
        } while (*ext++ != 0);
    }
    return copied;
}

NUWCHAR *NuStrChrW(NUWCHAR *str, NUWCHAR c) {
    while (*str != 0) {
        if (*str == c) {
            return str;
        }
        ++str;
    }
    return 0;
}

NUWCHAR *NuStrRChrW(NUWCHAR *str, NUWCHAR c) {
    NUWCHAR *cursor = str;
    while (*cursor != 0) {
        ++cursor;
    }
    while (cursor >= str) {
        if (*cursor == c) {
            return cursor;
        }
        --cursor;
    }
    return 0;
}

NUWCHAR *NuStrStrW(NUWCHAR *str, const NUWCHAR *sub) {
    while (*str != 0) {
        NUWCHAR *cursor = str;
        const NUWCHAR *match = sub;
        while (*match != 0) {
            if (*cursor == 0) {
                break;
            }
            if (*cursor != *match) {
                break;
            }
            ++cursor;
            ++match;
        }
        if (*match == 0) {
            return str;
        }
        ++str;
    }
    return 0;
}

int NuStrCmpW(const NUWCHAR *a, const NUWCHAR *b) {
    NUWCHAR ca;
    NUWCHAR cb;
    if (a == 0) {
        return -1;
    }
    if (b == 0) {
        return 1;
    }
    do {
        ca = *a;
        cb = *b;
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        ++a;
        ++b;
    } while (ca != 0 && cb != 0);
    return 0;
}

int NuIsAl(char c) {
    switch (c) {
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'G':
        case 'H':
        case 'I':
        case 'J':
        case 'K':
        case 'L':
        case 'M':
        case 'N':
        case 'O':
        case 'P':
        case 'Q':
        case 'R':
        case 'S':
        case 'T':
        case 'U':
        case 'V':
        case 'W':
        case 'X':
        case 'Y':
        case 'Z':
        case '_':
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
        case 'g':
        case 'h':
        case 'i':
        case 'j':
        case 'k':
        case 'l':
        case 'm':
        case 'n':
        case 'o':
        case 'p':
        case 'q':
        case 'r':
        case 's':
        case 't':
        case 'u':
        case 'v':
        case 'w':
        case 'x':
        case 'y':
        case 'z':
            return 1;
        default:
            return 0;
    }
}

char *NuIToA(i32 value, char *buffer, i32 radix) {
    char reversed[33];
    char *digit = reversed;
    char *out = buffer;
    if (value < 0) {
        value = -value;
        *out++ = '-';
    }
    do {
        *digit++ = value % radix + '0';
        value /= radix;
    } while (value != 0);
    while (digit != reversed) {
        *out++ = *--digit;
    }
    *out++ = '\0';
    return buffer;
}

i32 NuStrToL(char *str, char **end, i32 radix) {
    i32 value = 0;
    i32 sign = 0;
    char c = *str++;
    while (c == ' ' || c == '\t') {
        c = *str++;
    }
    if (c == '-') {
        sign = -1;
        c = *str++;
    } else if (c == '+') {
        c = *str++;
    }
    if (radix == 0) {
        radix = 10;
        if (c == '0' && (*str == 'x' || *str == 'X')) {
            radix = 16;
            ++str;
            c = *str;
        }
    }
    while (1) {
        if (c >= '0' && c <= '9') {
            c -= '0';
        } else if (c >= 'A' && c <= 'Z') {
            c -= 'A' - 10;
        } else if (c >= 'a' && c <= 'z') {
            c -= 'a' - 10;
        } else {
            break;
        }
        if (c >= radix) {
            break;
        }
        value *= radix;
        value += c;
        c = *str++;
    }
    if (end != 0) {
        *end = str - 1;
    }
    if (sign) {
        return sign * value;
    }
    return value;
}

int NuIsAlW(NUWCHAR c) {
    switch (c) {
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'G':
        case 'H':
        case 'I':
        case 'J':
        case 'K':
        case 'L':
        case 'M':
        case 'N':
        case 'O':
        case 'P':
        case 'Q':
        case 'R':
        case 'S':
        case 'T':
        case 'U':
        case 'V':
        case 'W':
        case 'X':
        case 'Y':
        case 'Z':
        case '_':
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
        case 'g':
        case 'h':
        case 'i':
        case 'j':
        case 'k':
        case 'l':
        case 'm':
        case 'n':
        case 'o':
        case 'p':
        case 'q':
        case 'r':
        case 's':
        case 't':
        case 'u':
        case 'v':
        case 'w':
        case 'x':
        case 'y':
        case 'z':
            return 1;
        default:
            return 0;
    }
}

NUWCHAR *NuIToAW(i32 value, NUWCHAR *buffer, i32 radix) {
    NUWCHAR reversed[33];
    NUWCHAR *digit = reversed;
    NUWCHAR *out = buffer;
    if (value < 0) {
        value = -value;
        *out++ = '-';
    }
    do {
        *digit++ = value % radix + '0';
        value /= radix;
    } while (value != 0);
    while (digit != reversed) {
        *out++ = *--digit;
    }
    *out++ = 0;
    return buffer;
}

f32 NuAToFW(const NUWCHAR *str) {
    f32 value = 0.0f;
    f32 divisor = 1.0f;
    NUWCHAR c = *str++;
    if (c == '-') {
        divisor = -1.0f;
        c = *str++;
    }
    while (c >= '0' && c <= '9') {
        value *= 10.0f;
        value += c - '0';
        c = *str++;
    }
    if (c == '.') {
        c = *str++;
        while (c >= '0' && c <= '9') {
            divisor *= 10.0f;
            value *= 10.0f;
            value += c - '0';
            c = *str++;
        }
    }
    return value / divisor;
}

i32 NuAToIW(const NUWCHAR *str) {
    i32 value = 0;
    i32 sign = 0;
    NUWCHAR c = *str++;
    if (c == '-') {
        sign = -1;
        c = *str++;
    }
    while (c >= '0' && c <= '9') {
        value = (value << 3) + (value << 1);
        value = value + c - '0';
        c = *str++;
    }
    if (sign) {
        return sign * value;
    }
    return value;
}

i32 NuStrToLW(NUWCHAR *str, NUWCHAR **end, i32 radix) {
    i32 value = 0;
    i32 sign = 0;
    NUWCHAR c = *str++;
    while (c == ' ' || c == '\t') {
        c = *str++;
    }
    if (c == '-') {
        sign = -1;
        c = *str++;
    } else if (c == '+') {
        c = *str++;
    }
    if (radix == 0) {
        radix = 10;
        if (c == '0' && (*str == 'x' || *str == 'X')) {
            radix = 16;
            ++str;
            c = *str;
        }
    }
    while (1) {
        if (c >= '0' && c <= '9') {
            c -= '0';
        } else if (c >= 'A' && c <= 'Z') {
            c -= 'A' - 10;
        } else if (c >= 'a' && c <= 'z') {
            c -= 'a' - 10;
        } else {
            break;
        }
        if (c >= radix) {
            break;
        }
        value *= radix;
        value += c;
        c = *str++;
    }
    if (end != 0) {
        *end = str - 1;
    }
    if (sign) {
        return sign * value;
    }
    return value;
}

i32 NuStrICmpW(NUWCHAR *a, NUWCHAR *b) {
    NUWCHAR a_cursor;
    NUWCHAR b_cursor;

    if (a == 0) {
        return -1;
    }

    if (b == 0) {
        return 1;
    }

    do {
        a_cursor = NuToUpperW(*a);
        b_cursor = NuToUpperW(*b);

        if (a_cursor > b_cursor) {
            return 1;
        }

        if (a_cursor < b_cursor) {
            return -1;
        }

        a++;
        b++;
    } while (a_cursor != '\0' && b_cursor != '\0');

    return 0;
}

i32 NuStrNCmpW(const NUWCHAR *a, const NUWCHAR *b, i32 n) {
    NUWCHAR ca;
    NUWCHAR cb;
    if (a == 0) {
        return -1;
    }
    if (b == 0) {
        return 1;
    }
    if (n == 0) {
        return 0;
    }
    if (n == -1) {
        n = NuStrLenW(a);
    } else if (n == -2) {
        n = NuStrLenW(b);
    }
    do {
        ca = *a;
        cb = *b;
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        ++a;
        ++b;
        --n;
    } while (ca != 0 && cb != 0 && n != 0);
    return 0;
}

i32 NuStrNICmpW(const NUWCHAR *a, const NUWCHAR *b, i32 n) {
    NUWCHAR ca;
    NUWCHAR cb;
    if (a == 0) {
        return -1;
    }
    if (b == 0) {
        return 1;
    }
    if (n == 0) {
        return 0;
    }
    if (n == -1) {
        n = NuStrLenW(a);
    } else if (n == -2) {
        n = NuStrLenW(b);
    }
    do {
        ca = NuToUpperW(*a);
        cb = NuToUpperW(*b);
        if (ca > cb) {
            return 1;
        }
        if (ca < cb) {
            return -1;
        }
        ++a;
        ++b;
        --n;
    } while (ca != 0 && cb != 0 && n != 0);
    return 0;
}

// --- string table accessors (saga bodies; Mac order NuStringTableSetFormat,
// NuStringTableGetFormat, NuStringTableSetBank, NuStringTableUnload,
// NuStringTableGetById) -------------------------------------------------------

int NuStringTableGetFormat(void) {
    return g_nuPadUnk099f308;
}

void NuStrGetFilenameNoExt(char *dst, char *src, int size) {
    char *extension;
    char *separator;
    char *backslash;

    extension = NuStrRChr(src, '.');
    if (extension != NULL) {
        *extension = '\0';
    }
    separator = NuStrRChr(src, '/');
    backslash = NuStrRChr(src, '\\');
    if (backslash > separator) {
        separator = backslash;
    }
    if (separator != NULL) {
        separator++;
    } else {
        separator = src;
    }
    if (NuStrLen(separator) <= size) {
        NuStrCpy(dst, separator);
    }
    if (extension != NULL) {
        *extension = '.';
    }
}

void NuStrGetPath(char *dst, char *src) {
    char *separator = NuStrRChr(src, '/');
    char *backslash = NuStrRChr(src, '\\');
    if (backslash > separator) {
        separator = backslash;
    }
    if (separator == NULL) {
        *dst = 0;
    } else {
        int length = separator - src + 1;
        NuStrNCpy(dst, src, length);
    }
}

void NuStrGetExt(char *dst, char *src) {
    char *separator;
    char *extension = NuStrRChr(src, '.');
    separator = NuStrRChr(src, '/');
    char *backslash = NuStrRChr(src, '\\');
    if (backslash > separator) {
        separator = backslash;
    }
    if (extension == NULL || separator > extension) {
        *dst = 0;
    } else {
        char *end = src + NuStrLen(src);
        int length = end - extension;
        if (length == 0) {
            *dst = 0;
        } else {
            NuStrNCpy(dst, extension + 1, length);
        }
    }
}

void NuStrSubstituteString(char *dst, char *src, char *search, char *replacement) {
    int matched = 0;
    while (*src != 0) {
        while (search[matched] != 0) {
            if (NuToLower(src[matched]) != NuToLower(search[matched])) {
                matched = 0;
                break;
            }
            ++matched;
        }
        if (matched != 0) {
            src += matched;
            if (replacement != NULL) {
                matched = 0;
                while (replacement[matched] != 0) {
                    *dst = replacement[matched];
                    ++dst;
                    ++matched;
                }
            }
            matched = 0;
        } else {
            *dst = *src;
            ++dst;
            ++src;
        }
    }
    *dst = 0;
}

// --- bad word filter (saga nustring_c.cpp) ----------------------------------

static unsigned short bad_equiv[][2] = {{'a', '@'}, {'a', '4'}, {'e', '3'}, {'i', '1'}, {'l', '1'}, {'o', '0'}, {'t', '7'}, {0, 0}};
extern unsigned short *bad_fluff;
static NUWCHAR **BadWords;

static int NuStringCharEquiv(unsigned short a, unsigned short b) {
    int i = 0;
    if (a == b) {
        return 1;
    } else {
        while (bad_equiv[i][0] != 0) {
            if (bad_equiv[i][1] == a && bad_equiv[i][0] == b) {
                return 1;
            }
            if (bad_equiv[i][1] == b && bad_equiv[i][0] == a) {
                return 1;
            }
            i++;
        }
    }
    return 0;
}

static int NuStringIsFluff(unsigned short character) {
    int i = 0;
    while (bad_fluff[i] != 0) {
        if (bad_fluff[i] == character) {
            return 1;
        }
        i++;
    }
    return 0;
}

static unsigned short *NuStringBadSubString(const unsigned short *text, const unsigned short *word, int *length, int whole_word) {
    const unsigned short *cursor;
    const unsigned short *match;
    int boundary = 1;
    while (*text != 0) {
        cursor = text;
        match = word;
        if (boundary || !whole_word) {
            while (*match != 0) {
                if (*cursor == 0) {
                    break;
                }
                if (NuStringCharEquiv(*cursor, *match) == 0) {
                    break;
                }
                cursor++;
                while (*cursor != 0) {
                    if (!NuStringIsFluff(*cursor) && *cursor != *match) {
                        break;
                    }
                    cursor++;
                }
                match++;
            }
            if (*match == 0) {
                if (!whole_word || cursor[1] == 0 || NuStringIsFluff(cursor[1])) {
                    *length = cursor - text;
                    return (unsigned short *)text;
                }
            }
        }
        if (NuStringIsFluff(*text)) {
            boundary = 1;
        } else {
            boundary = 0;
        }
        text++;
    }
    return NULL;
}

NUWCHAR *NuStrIStrW(NUWCHAR *str, const NUWCHAR *sub) {
    while (*str != 0) {
        NUWCHAR *cursor = str;
        const NUWCHAR *match = sub;
        while (*match != 0) {
            if (*cursor == 0) {
                break;
            }
            if (NuToUpperW(*cursor) != NuToUpperW(*match)) {
                break;
            }
            ++cursor;
            ++match;
        }
        if (*match == 0) {
            return str;
        }
        ++str;
    }
    return 0;
}

u8 NuToLower(u8 c) {
    if (c >= 'A' && c <= 'Z') {
        c += 0x20;
    } else if (c > 0xbf && c < 0xe0) {
        c += 0x20;
    }

    return c;
}

// Integer expression parser (saga nu2api/nucore/nurdpi.cpp).
typedef int nurdpgetvarfn(char *name, float *fvalue, int *ivalue);

// Float expression parser (saga nu2api/nucore/nurdpf.cpp).
typedef struct rdpfctxt_s {
    int cur_tok;
    float cur_val;
    char *buf;
    int pos;
    nurdpgetvarfn *get_var_fn;
} RDPFCTXT;

// Multi-character token list (double-NUL terminated), set by
// NuRDPSetMultiCharTokens.
extern char *rdp_multichar_tokens;

static int GetMultiCharToken(char *s);

static int isnumordot(char c) {
    if ((c >= '0' && c <= '9') || c == '.') {
        return 1;
    }
    return 0;
}

static void get_tok_rdpf(RDPFCTXT *ctx) {
    char var_name_buf[256];
    float multiplier;
    int var_name_pos;
    int len;

    while (1) {
        if (ctx->buf[ctx->pos] == '\0') {
            ctx->cur_tok = 6;
            return;
        }
        if (ctx->buf[ctx->pos] == ' ') {
            ctx->buf[ctx->pos]++;
            continue;
        }
        if (ctx->buf[ctx->pos] == '\t') {
            ctx->buf[ctx->pos]++;
            continue;
        }
        break;
    }

    switch (ctx->buf[ctx->pos]) {
        case ';':
            ctx->cur_tok = 6;
            break;
        case '+':
            ctx->cur_tok = 0;
            ctx->pos++;
            break;
        case '-':
            ctx->cur_tok = 1;
            ctx->pos++;
            break;
        case '*':
            ctx->cur_tok = 2;
            ctx->pos++;
            break;
        case '/':
            ctx->cur_tok = 3;
            ctx->pos++;
            break;
        case '(':
            ctx->cur_tok = 4;
            ctx->pos++;
            break;
        case ')':
            ctx->cur_tok = 5;
            ctx->pos++;
            break;
        case '.':
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            ctx->cur_tok = 7;
            ctx->cur_val = 0.0f;
            multiplier = 0.0f;
            while (isnumordot(ctx->buf[ctx->pos])) {
                if (ctx->buf[ctx->pos] == '.') {
                    if (multiplier != 0.0f) {
                        Unk006d24b0();
                    }
                    multiplier = 0.1f;
                } else if (multiplier != 0.0f) {
                    ctx->cur_val += (float)(ctx->buf[ctx->pos] - 0x30) * multiplier;
                    multiplier /= 10.0f;
                } else {
                    ctx->cur_val *= 10.0f;
                    ctx->cur_val += (float)(ctx->buf[ctx->pos] - 0x30);
                }
                ctx->pos++;
            }
            break;
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'G':
        case 'H':
        case 'I':
        case 'J':
        case 'K':
        case 'L':
        case 'M':
        case 'N':
        case 'O':
        case 'P':
        case 'Q':
        case 'R':
        case 'S':
        case 'T':
        case 'U':
        case 'V':
        case 'W':
        case 'X':
        case 'Y':
        case 'Z':
        case '_':
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
        case 'g':
        case 'h':
        case 'i':
        case 'j':
        case 'k':
        case 'l':
        case 'm':
        case 'n':
        case 'o':
        case 'p':
        case 'q':
        case 'r':
        case 's':
        case 't':
        case 'u':
        case 'v':
        case 'w':
        case 'x':
        case 'y':
        case 'z':
            var_name_pos = 0;
            while (1) {
                len = GetMultiCharToken(&ctx->buf[ctx->pos]);
                if (len != 0) {
                    NuStrNCpy(&var_name_buf[var_name_pos], &ctx->buf[ctx->pos], len + 1);
                    ctx->pos += len;
                    var_name_pos += len;
                } else if (NuIsAlNum(ctx->buf[ctx->pos])) {
                    var_name_buf[var_name_pos] = ctx->buf[ctx->pos];
                    ctx->pos++;
                    var_name_pos++;
                } else {
                    break;
                }
            }
            var_name_buf[var_name_pos] = '\0';
            if (ctx->get_var_fn == NULL) {
                Unk006d24b0(var_name_buf);
            }
            ctx->cur_tok = 7;
            ctx->cur_val = 0.0f;
            ctx->get_var_fn(var_name_buf, &ctx->cur_val, NULL);
            return;
        default:
            Unk006d24c0(ctx->buf);
            break;
    }
}

// Default list (0x00b038c8) of the multi-character tokens.
extern char rdp_default_multichar_tokens[1];

// One register of the 68000 routine this decoder was translated from, viewed at
// each operand size.
typedef union REG {
    i32 sl;
    u8 b;
    u16 h;
    u32 l;
    u8 *b_ptr;
    u16 *h_ptr;
    u32 *l_ptr;
} REG;

// Shift the next control bit into `bit`; the marker bit refills the buffer from
// the next input byte.
static void NuPPGetBit(REG *bits, REG *bit, REG *src) {
    bits->l <<= 1;
    bit->l = bits->l >> 8;
    bit->l &= 1;
    bits->l &= 0xff;
    if (bits->l == 0) {
        bits->l = *src->b_ptr;
        src->b_ptr++;
        bits->l <<= 1;
        bits->l += bit->l;
        bit->l = bits->l >> 8;
        bit->l &= 1;
    }
}

extern "C" void NuPPUnpack(void *source, void *destination);

// Length of the multi-character token that s starts with, or 0.
static int GetMultiCharToken(char *s) {
    char *tok = rdp_multichar_tokens;

    while (*tok) {
        int len = NuStrLen(tok);
        if (NuStrNCmp(tok, s, len) == 0) {
            return len;
        }
        tok += NuStrLen(tok) + 1;
    }
    return 0;
}

static float f_expr(RDPFCTXT *ctx);

static float prim_rdpf(RDPFCTXT *ctx) {
    float expr;

    switch (ctx->cur_tok) {
        case 8:
            Unk006d24b0();
        case 7:
            get_tok_rdpf(ctx);
            return ctx->cur_val;
        case 1:
            get_tok_rdpf(ctx);
            return -prim_rdpf(ctx);
        case 4:
            get_tok_rdpf(ctx);
            expr = f_expr(ctx);
            if (ctx->cur_tok != 5) {
                Unk006d24b0();
            }
            get_tok_rdpf(ctx);
            return expr;
        case 6:
            return 1.0f;
        default:
            Unk006d24b0();
            return 0.0f;
    }
}

static float term_rdpf(RDPFCTXT *ctx) {
    float term = prim_rdpf(ctx);

    while (1) {
        switch (ctx->cur_tok) {
            case 2:
                get_tok_rdpf(ctx);
                term *= prim_rdpf(ctx);
                break;
            case 3:
                get_tok_rdpf(ctx);
                term /= prim_rdpf(ctx);
                break;
            default:
                return term;
        }
    }
}

static float f_expr(RDPFCTXT *ctx) {
    float expr = term_rdpf(ctx);

    while (1) {
        switch (ctx->cur_tok) {
            case 0:
                get_tok_rdpf(ctx);
                expr += term_rdpf(ctx);
                break;
            case 1:
                get_tok_rdpf(ctx);
                expr -= term_rdpf(ctx);
                break;
            default:
                return expr;
        }
    }
}

extern i32 g_unk00b03938;
extern volatile i32 nuapi_forced_frame_time;

typedef struct rdpictxt_s {
    int cur_tok;
    int cur_val;
    char *buf;
    int pos;
    nurdpgetvarfn *get_var_fn;
} RDPICTXT;

int NuIsAlNum(char c);

static int ishexnum(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
            return 1;
        default:
            return 0;
    }
}

static int hexcodetoint(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            return c - 0x30;
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
            return c - 0x57;
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
            return c - 0x37;
        default:
            return 0;
    }
}

static int isnum(char c) {
    switch (c) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            return 1;
        default:
            return 0;
    }
}

static void get_tok_rdpi(RDPICTXT *ctx) {
    char variable[256];
    int length;
    nurdpgetvarfn *get_variable;

    for (;;) {
        if (ctx->buf[ctx->pos] == '\0') {
            ctx->cur_tok = 7;
            return;
        }
        if (ctx->buf[ctx->pos] != ' ' && ctx->buf[ctx->pos] != '\t') {
            break;
        }
        // The original increments the whitespace byte, not the position.
        ctx->buf[ctx->pos]++;
    }

    switch (ctx->buf[ctx->pos]) {
        case ';':
            ctx->cur_tok = 7;
            return;
        case '+':
            ctx->cur_tok = 0;
            ctx->pos++;
            return;
        case '-':
            ctx->cur_tok = 1;
            ctx->pos++;
            return;
        case '*':
            ctx->cur_tok = 2;
            ctx->pos++;
            return;
        case '/':
            ctx->cur_tok = 3;
            ctx->pos++;
            return;
        case '%':
            ctx->cur_tok = 4;
            ctx->pos++;
            return;
        case '(':
            ctx->cur_tok = 5;
            ctx->pos++;
            return;
        case ')':
            ctx->cur_tok = 6;
            ctx->pos++;
            return;
        case '|':
            ctx->cur_tok = 9;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '|') {
                ctx->cur_tok = 13;
                ctx->pos++;
            }
            return;
        case '&':
            ctx->cur_tok = 10;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '&') {
                ctx->cur_tok = 14;
                ctx->pos++;
            }
            return;
        case '=':
            ctx->cur_tok = 16;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '=') {
                ctx->pos++;
            }
            return;
        case '>':
            ctx->cur_tok = 19;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '=') {
                ctx->pos++;
                ctx->cur_tok = 21;
            }
            return;
        case '<':
            ctx->cur_tok = 18;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '=') {
                ctx->pos++;
                ctx->cur_tok = 20;
            }
            return;
        case '^':
            ctx->cur_tok = 12;
            ctx->pos++;
            return;
        case '!':
            ctx->cur_tok = 15;
            ctx->pos++;
            if (ctx->buf[ctx->pos] == '=') {
                ctx->cur_tok = 17;
                ctx->pos++;
            }
            return;
        case '~':
            ctx->cur_tok = 11;
            ctx->pos++;
            return;
        case '$':
            ctx->pos++;
            ctx->cur_tok = 8;
            ctx->cur_val = 0;
            while (ishexnum(ctx->buf[ctx->pos])) {
                ctx->cur_val *= 16;
                ctx->cur_val += hexcodetoint(ctx->buf[ctx->pos]);
                ctx->pos++;
            }
            return;
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            ctx->cur_tok = 8;
            ctx->cur_val = 0;
            while (isnum(ctx->buf[ctx->pos])) {
                ctx->cur_val *= 10;
                ctx->cur_val += ctx->buf[ctx->pos] - '0';
                ctx->pos++;
            }
            return;
        case 'A':
        case 'B':
        case 'C':
        case 'D':
        case 'E':
        case 'F':
        case 'G':
        case 'H':
        case 'I':
        case 'J':
        case 'K':
        case 'L':
        case 'M':
        case 'N':
        case 'O':
        case 'P':
        case 'Q':
        case 'R':
        case 'S':
        case 'T':
        case 'U':
        case 'V':
        case 'W':
        case 'X':
        case 'Y':
        case 'Z':
        case 'a':
        case 'b':
        case 'c':
        case 'd':
        case 'e':
        case 'f':
        case 'g':
        case 'h':
        case 'i':
        case 'j':
        case 'k':
        case 'l':
        case 'm':
        case 'n':
        case 'o':
        case 'p':
        case 'q':
        case 'r':
        case 's':
        case 't':
        case 'u':
        case 'v':
        case 'w':
        case 'x':
        case 'y':
        case 'z':
            length = 0;
            while (NuIsAlNum(ctx->buf[ctx->pos])) {
                variable[length++] = ctx->buf[ctx->pos++];
            }
            variable[length] = '\0';
            get_variable = ctx->get_var_fn;
            if (get_variable == 0) {
                Unk006d24b0(variable);
            }
            ctx->cur_val = 0;
            ctx->cur_tok = 8;
            get_variable(variable, 0, &ctx->cur_val);
            return;
        default:
            return;
    }
}

static int i_expr(RDPICTXT *ctx);

static int prim(RDPICTXT *ctx) {
    int expr;

    switch (ctx->cur_tok) {
        case 8:
            get_tok_rdpi(ctx);
            return ctx->cur_val;
        case 1:
            get_tok_rdpi(ctx);
            return -prim(ctx);
        case 11:
            get_tok_rdpi(ctx);
            return ~prim(ctx);
        case 15:
            get_tok_rdpi(ctx);
            return !prim(ctx);
        case 5:
            get_tok_rdpi(ctx);
            expr = i_expr(ctx);
            if (ctx->cur_tok != 6) {
                Unk006d24b0();
            }
            get_tok_rdpi(ctx);
            return expr;
        case 7:
            return 1;
        default:
            Unk006d24b0();
            return 0;
    }
}

static int term(RDPICTXT *ctx) {
    int term = prim(ctx);

    while (1) {
        switch (ctx->cur_tok) {
            case 2:
                get_tok_rdpi(ctx);
                term *= prim(ctx);
                break;
            case 3:
                get_tok_rdpi(ctx);
                term /= prim(ctx);
                break;
            case 4:
                get_tok_rdpi(ctx);
                term %= prim(ctx);
                break;
            case 16:
                get_tok_rdpi(ctx);
                term = term == prim(ctx);
                break;
            case 17:
                get_tok_rdpi(ctx);
                term = term != prim(ctx);
                break;
            case 18:
                get_tok_rdpi(ctx);
                term = term < prim(ctx);
                break;
            case 19:
                get_tok_rdpi(ctx);
                term = term > prim(ctx);
                break;
            case 20:
                get_tok_rdpi(ctx);
                term = term <= prim(ctx);
                break;
            case 21:
                get_tok_rdpi(ctx);
                term = term >= prim(ctx);
                break;
            default:
                return term;
        }
    }
}

static int i_expr(RDPICTXT *ctx) {
    int rhs;
    int expr = term(ctx);

    while (1) {
        switch (ctx->cur_tok) {
            case 0:
                get_tok_rdpi(ctx);
                expr += term(ctx);
                break;
            case 1:
                get_tok_rdpi(ctx);
                expr -= term(ctx);
                break;
            case 10:
                get_tok_rdpi(ctx);
                expr &= term(ctx);
                break;
            case 9:
                get_tok_rdpi(ctx);
                expr |= term(ctx);
                break;
            case 12:
                get_tok_rdpi(ctx);
                expr ^= term(ctx);
                break;
            case 14:
                get_tok_rdpi(ctx);
                rhs = term(ctx);
                expr = expr != 0 && rhs != 0;
                break;
            case 13:
                get_tok_rdpi(ctx);
                rhs = term(ctx);
                expr = expr != 0 || rhs != 0;
                break;
            default:
                return expr;
        }
    }
}

struct NuFileReadBlock {
    int tag;
    int size;
    __int64 position;
};

static NuFileReadBlock nufile_blkinfo[1024];
static int blkcnt = 1;

__int64 NuFilePos(int file);

struct NuFileWriteBlock {
    int tag;
    int size_sign;
    __int64 position;
};

static NuFileWriteBlock nufile_wblkinfo[1024];
static int wblkcnt = 1;
static int iff_padsize = 16;

static inline char NuFileReadChar(int file) {
    char value = 0;
    NuFileRead(file, &value, 1);
    return value;
}

NUFPAR *NuAllocFPar(void);
unsigned char NuFileReadUnsignedChar(int file);
int NuFileExists(char *name);

// --- nufilepak (saga nufilepak.cpp) -----------------------------------------

typedef struct nufilepakhdr_s {
    u32 type;
    u32 item_count;
    u32 file_size;
    u32 checksum;
    u32 flags;
    u32 decrypted_checksum;
} NUFILEPAKHDR;

typedef struct nufilepakitemattr_s {
    u32 required : 1;
    u32 removed : 1;
} NUFILEPAKITEMATTR;

typedef struct nufilepakitem_s {
    i32 name_offset;
    i32 data_offset;
    i32 size;
    i32 alignment;
    NUFILEPAKITEMATTR attr;
    void *pre_move_fn;
    void *post_move_fn;
} NUFILEPAKITEM;

static i32 fpk_err;

extern "C" i32 NuFileLoadBuffer(char *name, void *buffer, i32 size);

int NuFileSmallFileOpen(char *path);

extern int nufile_lasterror;
extern int nufile_try_packed;
int NuDatFileLoadBuffer(NUDATHDR *dat, char *name, void *dest, int buf_size);

struct NUPPHEADER {
    unsigned int magic;
    unsigned int unpacked_size;
    unsigned int packed_size;
};

extern "C" void NuPPUnpack(void *source, void *destination);

// NuFileSeek's whence 0 path as NuPPLoadBuffer has it inlined: the mem and dat
// levels are inlined too, and the dat file's own seek stays a call.
static __forceinline __int64 NuDatFileSeekLoad(int file, __int64 offset) {
    NuFileUnk0ae3f80 *info;
    NUDATOPENFILEINFO *open_info;
    __int64 offset_in_dat;

    file -= 0x800;
    info = &g_nuFileUnk0ae3f80[file];
    open_info = &((NUDATOPENFILEINFO *)info->p0)[info->i20 + 3];
    offset_in_dat = offset + info->i8;
    __int64 (*const seek)(int, __int64, int) = NuFileSeek;
    info->i10 = seek(open_info->dat_file, offset_in_dat, 0);
    open_info->pos = info->i10;
    return info->i10;
}

static __forceinline __int64 NuMemFileSeekLoad(int file, __int64 offset) {
    if (file >= 0x800) {
        return NuDatFileSeekLoad(file, offset);
    }
    file -= 0x400;
    ((NuFileUnk0afa0a8 *)memfiles)[file].i8 = ((NuFileUnk0afa0a8 *)memfiles)[file].start + (int)offset;
    return ((NuFileUnk0afa0a8 *)memfiles)[file].i8 - ((NuFileUnk0afa0a8 *)memfiles)[file].start;
}

static __forceinline __int64 NuFileSeekLoad(int file, __int64 offset) {
    FILEINFO *info;

    if (file >= 0x2000) {
        return NuFileSmallSeekStart(file, (int)offset);
    }
    if (file >= 0x1000) {
        return 0;
    }
    if (file >= 0x400) {
        return NuMemFileSeekLoad(file, offset);
    }
    file -= 1;
    info = &file_info[file];
    if (info->use_buf) {
        info->pos = offset;
        return info->pos;
    }
    return NuPSFileLSeek(file, offset, 0);
}

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);

int NuFileStatus(int file);

int NuDatFileLoadBuffer(NUDATHDR *dat, char *name, void *dest, int buf_size);

// --- nuqt (saga nu2api/nucore/nuqt.cpp) -------------------------------------

struct nuqtdim_s {
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
};

struct nuqtentry_s {
    i16 count;
    i16 child;

    union {
        struct {
            u8 *data;
            u32 field_08;
        };

        u16 children[4];
    };
};

struct nuqthdr_s {
    union {
        u32 field_00[5];
        f32 bounds_values[5];
    };

    nuqtentry_s *entries;
    i32 entry_count;
    i32 entry_capacity;
    u8 *data;
    i32 data_used;
    i32 data_capacity;
    i32 element_size;
    i32 field_30;
    i32 field_34;
};

extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size);

int NuStringTableLoadCSV(char *filepath, VARIPTR *buf, VARIPTR buf_end, char *label, char *language);
int NuStringTableLoadTXT(char *filepath, VARIPTR *buf, VARIPTR buf_end);

int NuStringTableLoadCSV(char *filepath, VARIPTR *buf, VARIPTR buf_end, char *label, char *language);

int NuStringTableLoadTXT(char *filepath, VARIPTR *buf, VARIPTR buf_end);

void NuPadWStrCpyLower(unsigned short *dst, const unsigned short *src);
static int NumBadWords;

extern char *rdp_multichar_tokens;

struct nudev_s;
int DEV_FormatName(nudev_s *device, char *formatted_name, char *path, int buf_size);
int DEVHOST_Interrogate(nudev_s *dev);
extern NUFILEDEVICE g_unk00e6bfb8;
extern NuFileDevice_s *g_unk00e6bfb4;

typedef void nufpcomfn(NUFPAR *parser);
typedef void nufpcomctxfn(NUFPAR *parser, void *ctx);

typedef struct nufpcomjump_s {
    char *fn_name;
    nufpcomctxfn *fn;
} NUFPCOMJUMP;

// The same table as the context-less parser reads it.
typedef struct nufpcomjmp_noctx_s {
    char *fn_name;
    nufpcomfn *fn;
} NUFPCOMJMP;

// NuStrCpy, which the original inlines here.
static __forceinline i32 NuStrCpyInline(char *dst, const char *src) {
    char *dst_start = dst;

    if (src != 0) {
        while (*src != '\0') {
            *dst = *src;
            dst++;
            src++;
        }
    }

    *dst = '\0';
    return dst - dst_start;
}

extern nufpcomfn *fnInterpreterError;

extern int g_unk0099f270;
extern char *iop_image_name;
extern int nufile_lsn_allowed;
extern NuFileDevice_s *g_unk00e6bfb4;
extern char *rdp_multichar_tokens;
extern int nuapi_padrec_buffersize;
extern int nuapi_min_delay;
extern unsigned short *g_txt_GAMENAME;
extern unsigned short *g_txt_GAMETITLE;
extern unsigned short *g_txt_GAMESUBTITLE;
extern float ramp_rate;
extern NuPadCurvePoint g_nuPadCurve[1];
extern int g_nuPadUnk099f2d8;
extern int g_nuPadUnk099f2dc;
extern short PlayerLastPort[4];
extern "C" unsigned int getmasktbl[5];
extern "C" int gExplodeInitialised;
extern int g_nuPadUnk099f308;
extern NUWCHAR *NuBlankString;
extern unsigned short *bad_fluff;
extern NUFILEDEVICE enum_devices[16];
extern f32 elapsedShaderTimeAPI;
extern "C" unsigned short len_cnt[17];
extern NUFILEDEVICE devices[16];
extern NuPad g_nuPads[16];
extern unsigned int implode_compsize;
extern unsigned short implode_left[0x3fb];
extern unsigned short implode_right[0x3fb];
extern numemfile_s memfiles[20];
extern int g_nuStartupStringY;
extern NUFPAR _fpars[4];
extern int enum_numdevices;
extern unsigned int implode_origsize;
extern "C" unsigned char offset_len[0x13];
extern NuFileUnk0b00878 g_nuFileUnk0b00878[256];
extern "C" unsigned char buffer[0x2000];
extern int DontDoFileUpperCaseHack;
extern int nufile_buffering_enabled;
extern int nufile_try_packed;
extern int datsys_offset;
extern int NuFile_SwapEndianOnWrite;
extern int nufile_lasterror;
extern int g_nuFileUnk0b038a4;
extern NUFPAR *fpars;
extern char *fparbuffers;
extern char rdp_default_multichar_tokens[1];
extern char UseCorrectDeadZoning;
extern "C" u32 g_nuTimeStartFrame;
extern void (*nuapi_endframe_callbackfn)(void);
extern int g_nuPadUnk0b038f4;
extern int g_nuPadUnk0b038f8;
extern int g_nuStrUnk0b038fc;
extern NUSTRINGBANK StringBank[3];
extern short g_nuPadUnk0b03924;
extern i32 g_unk00b03938;
extern int g_nuPadUnk0b03940;

int g_unk0099f270 = -1;
char *iop_image_name = "ioprp300.img";
int nufile_lsn_allowed = 1;
extern NuFileDevice_s *g_unk00e6bfb4;
char *rdp_multichar_tokens = rdp_default_multichar_tokens;
int nuapi_padrec_buffersize = 5242880;
int nuapi_min_delay = 20;
unsigned short *g_txt_GAMENAME = (unsigned short *)"Game";
unsigned short *g_txt_GAMETITLE = (unsigned short *)"Game";
unsigned short *g_txt_GAMESUBTITLE = (u16 *)"";
float ramp_rate = 0.1f;
NuPadCurvePoint g_nuPadCurve[1] = {0};
int g_nuPadUnk099f2d8 = -1;
int g_nuPadUnk099f2dc = 2;
short PlayerLastPort[4] = {-1, -1, -1, -1};
extern "C" unsigned int getmasktbl[5] = {0, 0xff, 0xffff, 0xffffff, 0xffffffff};
extern "C" int gExplodeInitialised = 1;
int g_nuPadUnk099f308 = 1;
NUWCHAR *NuBlankString = (NUWCHAR *)L" ";
unsigned short *bad_fluff = (unsigned short *)L"!$%^&*()_+-={}[]@~#?<>,. ";
NUFILEDEVICE enum_devices[16] = {0};
f32 elapsedShaderTimeAPI = 0.0f;
extern "C" unsigned short len_cnt[17] = {0};
NUFILEDEVICE devices[16] = {0};
NuPad g_nuPads[16] = {0};
unsigned int implode_compsize = 0;
unsigned short implode_left[0x3fb] = {0};
unsigned short implode_right[0x3fb] = {0};
numemfile_s memfiles[20] = {0};
int g_nuStartupStringY = 0;
NUFPAR _fpars[4] = {0};
int enum_numdevices = 0;
unsigned int implode_origsize = 0;
extern "C" unsigned char offset_len[0x13] = {0};
NuFileUnk0b00878 g_nuFileUnk0b00878[256] = {0};
extern "C" unsigned char buffer[0x2000] = {0};
int DontDoFileUpperCaseHack = 0;
int nufile_buffering_enabled = 0;
int nufile_try_packed = 0;
int datsys_offset = 0;
int NuFile_SwapEndianOnWrite = 0;
int nufile_lasterror = 0;
int g_nuFileUnk0b038a4 = 0;
NUFPAR *fpars = 0;
char *fparbuffers = 0;
char rdp_default_multichar_tokens[1] = {0};
char UseCorrectDeadZoning = 0;
extern "C" u32 g_nuTimeStartFrame = 0;
void (*nuapi_endframe_callbackfn)(void) = 0;
int g_nuPadUnk0b038f4 = 0;
int g_nuPadUnk0b038f8 = 0;
int g_nuStrUnk0b038fc = 0;
NUSTRINGBANK StringBank[3] = {0};
short g_nuPadUnk0b03924 = 0; // CurrentStringBank
i32 g_unk00b03938 = 0;
int g_nuPadUnk0b03940 = 0;

int NuStringFilterBadWordsW(NUWCHAR *dest, NUWCHAR *source, NUWCHAR *replacement) {
    int i = 0;
    int changed = 0;
    int whole_word;
    NUWCHAR *word;
    NUWCHAR *match;
    int length;
    NUWCHAR lower[256];
    if (source != dest) {
        NuStrCpyW(dest, source);
    }
    NuPadWStrCpyLower(lower, dest);
    while (BadWords[i] != NULL) {
        if (BadWords[i][0] == '!') {
            word = BadWords[i] + 1;
            whole_word = 1;
        } else {
            word = BadWords[i];
            whole_word = 0;
        }
        match = NuStringBadSubString(lower, word, &length, whole_word);
        if (match != NULL) {
            NuStrCpyW(dest, replacement);
            changed = 1;
        }
        i++;
    }
    return changed;
}

int NuStringFilterBadWords(unsigned char *dest, unsigned char *source, unsigned char *replacement) {
    int changed;
    NUWCHAR text[128];
    NUWCHAR substitute[128];
    NuUTF8ToUnicode(text, source);
    NuUTF8ToUnicode(substitute, replacement);
    changed = NuStringFilterBadWordsW(text, text, substitute);
    NuUnicodeToUTF8(dest, text);
    return changed;
}
