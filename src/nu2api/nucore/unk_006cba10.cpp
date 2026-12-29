// from lij1 nu2api/nucore/unk_006b79b0.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

typedef struct nufpar_s {
    char *file_buf; // 0x0
    u8 pad04[0x90c];
    char *word_buf; // 0x910
    u8 pad914[0x18];
    int buf_end; // 0x92c
    u8 pad930[0x44];
    int size; // 0x974
    u8 pad978[0xc];
} NUFPAR;

extern "C" i64 NuPSFileLSeek(i32 fh, i64 offset, i32 whence);
void NuFileClose(int file);
extern "C" int NuFileOpen(char *path, int mode);
i32 NuStrICmp(const char *a, const char *b);
extern "C" i32 NuStrCpy(char *dst, const char *src);
void NuUnicodeToAscii(char *dst, const unsigned short *src);

static void NuFileError(...) {
}

extern int g_nuPadUnk099f308;
extern short lij1_var_b0386c;
typedef u16 NUWCHAR;

static int NuStrCpy(char *dst, const char *src) {
    char *start = dst;
    if (src) {
        while (*src) {
            *dst++ = *src++;
        }
    }
    *dst = 0;
    return dst - start;
}

int NuStrLen(const char *s);

static int NuStrCpyW(unsigned short *dst, const unsigned short *src) {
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

static int NuStrLenW(const unsigned short *s) {
    int n = 0;
    while (*s) {
        s++;
        n++;
    }
    return n;
}

typedef unsigned short NUWCHAR;

typedef struct nustring_s {
    char *id; // 0x0
    u8 pad04[0x8];
    NUWCHAR *str_utf16; // 0xc
    u8 pad10[0x4];
} NUSTRING;

typedef struct nustringbank_s {
    NUSTRING *strings; // 0x0
    int string_count;  // 0x4
    int max_strings;   // 0x8
} NUSTRINGBANK;

extern NUSTRINGBANK StringBank[3];

static char *NuStrRChr(char *s, char c) {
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

struct FILEBUFINFO;

typedef struct fileinfo_s {
    u8 pad00[0x8];
    __int64 pos; // 0x8
    u8 pad10[0x8];
    __int64 file_len; // 0x18
    u8 pad20[0xc];
    int use_buf; // 0x2c
    u8 pad30[0x8];
    int mode;                // 0x38
    struct FILEBUFINFO *buf; // 0x3c
} FILEINFO;

struct FILEBUFINFO {
    static FILEINFO *file_info;
    int time;
    char data[0x400];
};

struct NuFileUnkafaff0 {
    int start; // 0x0
    int end;   // 0x4
    int i8;    // 0x8
    int ic;    // 0xc
    int i10;   // 0x10
};

struct NuFileUnkae4ed0 {
    int *p0;     // 0x0
    int i4;      // 0x4
    __int64 i8;  // 0x8
    __int64 i10; // 0x10
    int i18;     // 0x18
    int i1c;     // 0x1c
    int i20;     // 0x20
    u8 pad24[0x4];
    int i28; // 0x28
    u8 pad2c[0x4];
};

struct NuFileUnklb1x_0b0_0878 {
    u8 pad00[0x4];
    int i4; // 0x4
    int i8; // 0x8
    int ic; // 0xc
};

extern FILEINFO file_info[0x21];
extern struct numemfile_s memfiles[];
extern NuFileUnkae4ed0 lij1_var_ae4ed0[20];
extern NuFileUnklb1x_0b0_0878 g_nuFileUnklb1x_0b0_0878[1];
extern int g_nuFileUnklb1x_0b0_38a4;
int lij1_fn_006d3060(int file);
int lij1_fn_006d2fe0(int file, int offset, int whence);

static __int64 NuFileOpenSize(int id) {
    if (id >= 0x2000) {
        return lij1_fn_006d3060(id);
    }
    if (id >= 0x1000) {
        return 0;
    }
    if (id >= 0x800) {
        NuFileUnkae4ed0 *e = &lij1_var_ae4ed0[id - 0x800];
        if (e->i28) {
            return e->i1c;
        }
        return e->i18;
    }
    if (id >= 0x400) {
        return ((NuFileUnkafaff0 *)&memfiles)[id - 0x400].end - ((NuFileUnkafaff0 *)&memfiles)[id - 0x400].start;
    }
    return file_info[id - 1].file_len;
}

extern int nufile_lasterror;
void NuUnicodeToUTF8(unsigned char *dst, const unsigned short *src);
__int64 NuMemFileSeek(int file, __int64 offset, int whence);

static __int64 NuFileSeek(int file, __int64 offset, int whence) {
    FILEINFO *info;

    if (file >= 0x2000) {
        return lij1_fn_006d2fe0(file, (int)offset, whence);
    }
    if (file >= 0x1000) {
        return 0;
    }
    if (file >= 0x400) {
        return NuMemFileSeek(file, (int)offset, whence);
    }
    file -= 1;
    info = &file_info[file];
    if (info->use_buf) {
        switch (whence) {
            default:
                info->pos = offset;
                break;
            case 1:
                info->pos += offset;
                break;
            case 2:
                info->pos = info->file_len - offset;
                break;
        }
    } else {
        return NuPSFileLSeek(file, offset, whence);
    }
    return info->pos;
}

struct NUDATOPENFILEINFO {
    int dat_file; // 0x0
    u8 pad04[0x4];
    __int64 pos; // 0x8
};

extern "C" int NuFileRead(int file, void *buf, int size);

static int NuMemFileOpen(void *buf, int buf_size, int mode) {
    int i;

    if (buf_size > 0 && (mode == 0 || mode == 1)) {
        for (i = 0; i < 20; i++) {
            if (!((NuFileUnkafaff0 *)&memfiles)[i].i10) {
                ((NuFileUnkafaff0 *)&memfiles)[i].start = (int)buf;
                ((NuFileUnkafaff0 *)&memfiles)[i].end = (int)buf + buf_size - 1;
                ((NuFileUnkafaff0 *)&memfiles)[i].i8 = ((NuFileUnkafaff0 *)&memfiles)[i].start;
                ((NuFileUnkafaff0 *)&memfiles)[i].ic = mode;
                ((NuFileUnkafaff0 *)&memfiles)[i].i10 = 1;
                return i + 0x400;
            }
        }
    }
    return 0;
}

static void NuFreeFPar(NUFPAR *parser) {
    parser->file_buf = NULL;
}

static void NuFParClose(NUFPAR *parser) {
    NuFreeFPar(parser);
}

int NuFParGetWord(NUFPAR *parser);
struct NUDATHDR;
extern NUDATHDR *curr_dat;

struct NUDATFILEINFO {
    u8 pad00[0x4];
    int i4;  // 0x4
    int len; // 0x8
    int ic;  // 0xc
};

struct NUDATHDR {
    u8 pad00[0x8];
    NUDATFILEINFO *file_info; // 0x8
    u8 pad0c[0xa6];
    short mode; // 0xb2
    u8 padb4[0xc];
};

extern "C" void lij1_fn_006a9510(...);
extern "C" int NuFileRead(int file, void *dst, int size);

static __forceinline int NuFileSmallSeekStart(int file, int offset) {
    if (g_nuFileUnklb1x_0b0_38a4 == 0) {
        return 0;
    }
    if (offset > g_nuFileUnklb1x_0b0_0878[file - 0x2000].ic + 1) {
        NuFileError();
    }
    g_nuFileUnklb1x_0b0_0878[file - 0x2000].i4 = offset;
    return offset;
}

typedef unsigned short NUWCHAR;
typedef int nurdpgetvarfn(char *name, float *fvalue, int *ivalue);
int NuFParGetLine(NUFPAR *parser);
extern "C" int NuFileExists(char *name);
NUFPAR *NuFParOpen(int file_handle);
extern "C" i32 NuFileLoadBuffer(char *name, void *buffer, i32 size);
extern int nufile_try_packed;
int NuDatFileLoadBuffer(NUDATHDR *dat, char *name, void *dest, int buf_size);

struct NUPPHEADER {
    unsigned int magic;         // 0x0
    unsigned int unpacked_size; // 0x4
    unsigned int packed_size;   // 0x8
};

#define NUPP_SWAP32(value) (((value) >> 24) | (((value) & 0x00ff0000) >> 8) | (((value) & 0x0000ff00) << 8) | ((value) << 24))
extern "C" void NuPPUnpack(void *source, void *destination);

static __forceinline __int64 NuDatFileSeekLoad(int file, __int64 offset) {
    NuFileUnkae4ed0 *info;
    NUDATOPENFILEINFO *open_info;
    __int64 offset_in_dat;

    file -= 0x800;
    info = &lij1_var_ae4ed0[file];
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
    ((NuFileUnkafaff0 *)&memfiles)[file].i8 = ((NuFileUnkafaff0 *)&memfiles)[file].start + (int)offset;
    return ((NuFileUnkafaff0 *)&memfiles)[file].i8 - ((NuFileUnkafaff0 *)&memfiles)[file].start;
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

static int NuPPLoadBuffer(int file, void *buf, int buf_size) {
    int size;
    int loaded;
    unsigned char *source;
    NUPPHEADER header;
    do {
        while (NuFileSeekLoad(file, 0) < 0) {
            lij1_fn_006a9510();
        }
        loaded = NuFileRead(file, &header, sizeof(header));
        if (loaded < 0) {
            lij1_fn_006a9510();
        }
    } while (loaded < 0);
    if (header.magic == 0x02434e52) {
        header.unpacked_size = NUPP_SWAP32(header.unpacked_size);
        header.packed_size = NUPP_SWAP32(header.packed_size) + 18;
        source = (unsigned char *)buf;
        source += header.unpacked_size + 256;
        source -= header.packed_size;
        do {
            lij1_fn_006a9510();
            while (NuFileSeekLoad(file, 4) < 0) {
                lij1_fn_006a9510();
            }
            lij1_fn_006a9510();
            loaded = NuFileRead(file, source, header.packed_size - 4);
            if (loaded < 0) {
                lij1_fn_006a9510(loaded);
            }
        } while (loaded < 0);
        NuPPUnpack(source - 4, buf);
        lij1_fn_006a9510(header.packed_size, header.unpacked_size, 0);
        size = header.unpacked_size;
    } else {
        size = (int)NuFileOpenSize(file);
        if (size > buf_size) {
            NuFileError(buf_size, size);
        }
        do {
            while (NuFileSeekLoad(file, 0) < 0) {
                lij1_fn_006a9510();
            }
            loaded = NuFileRead(file, buf, size);
            if (loaded < 0) {
                lij1_fn_006a9510();
            }
        } while (loaded < 0);
    }
    return size;
}

extern "C" inline int NuFileLoadBuffer(char *filepath, void *buf, int buf_size) {
    int file;
    int loaded;

    nufile_lasterror = 0;
    loaded = 0;
    if (curr_dat != 0) {
        loaded = NuDatFileLoadBuffer(curr_dat, filepath, buf, buf_size);
        if (nufile_lasterror == -1) {
            return 0;
        }
    }
    if (loaded == 0) {
        if (NuFileExists(filepath)) {
            file = NuFileOpen(filepath, 0);
            if (file != 0) {
                if (nufile_try_packed) {
                    loaded = NuPPLoadBuffer(file, buf, buf_size);
                } else {
                    loaded = (int)NuFileOpenSize(file);
                    if (loaded <= buf_size && loaded != 0) {
                        while (NuFileRead(file, buf, loaded) < 0) {
                            lij1_fn_006a9510();
                            while (NuFileSeek(file, 0, 0) < 0) {
                                lij1_fn_006a9510();
                            }
                        }
                    } else {
                        nufile_lasterror = -1;
                        loaded = 0;
                    }
                }
                NuFileClose(file);
            } else {
                nufile_lasterror = -3;
            }
        } else {
            nufile_lasterror = -2;
        }
    }
    return loaded;
}

int NuStringTableLoadCSV(char *filepath, VARIPTR *buf, VARIPTR buf_end, char *label, char *language, i32 unk);
int NuStringTableLoadTXT(char *filepath, VARIPTR *buf, VARIPTR buf_end);

int NuStringTableLoadTXT(char *filepath, VARIPTR *buf, VARIPTR buf_end) {
    int i;
    int max_strings;
    NUSTRING *strings = NULL;
    NUSTRINGBANK *bank = &StringBank[lij1_var_b0386c];
    char *tmp_buf = NULL;
    void *mem_buf;
    int bytes_read;
    int mem_file;
    NUFPAR *parser;
    int len;

    if (bank->strings != NULL) {
        NuFileError();
    }
    bank->strings = NULL;
    bank->max_strings = 0;
    bank->string_count = 0;
    i = max_strings = 0;
    mem_buf = (void *)(buf_end.addr - 0x108000);
    bytes_read = NuFileLoadBuffer(filepath, mem_buf, 0x108000);
    if (0x108000 - bytes_read < 0x8000) {
        NuFileError();
    }
    tmp_buf = (char *)((unsigned int)mem_buf + bytes_read);
    mem_file = NuMemFileOpen(mem_buf, bytes_read, 0);
    if (mem_file != 0) {
        parser = NuFParOpen(mem_file);
        if (parser != NULL) {
            while (NuFParGetLine(parser) != 0) {
                max_strings++;
            }
            NuFParClose(parser);
        }
        NuFileClose(mem_file);
    }

    strings = (NUSTRING *)((buf->addr + 3) & ~3);
    buf->addr = (buf->addr + 3) & ~3;
    buf->addr += max_strings * sizeof(NUSTRING);
    mem_file = NuMemFileOpen(mem_buf, bytes_read, 0);
    if (mem_file != 0) {
        parser = NuFParOpen(mem_file);
        if (parser != NULL) {
            while (NuFParGetLine(parser) != 0) {
                NuFParGetWord(parser);
                NuFParGetWord(parser);
                len = NuStrLenW((NUWCHAR *)parser->word_buf) + 1;
                strings[i].id = buf->char_ptr;
                buf->addr += len;
                NuUnicodeToAscii(strings[i].id, (NUWCHAR *)parser->word_buf);
                NuFParGetWord(parser);
                len = NuStrLenW((NUWCHAR *)parser->word_buf) + 1;
                strings[i].str_utf16 = (NUWCHAR *)((buf->addr + 1) & ~1);
                buf->addr = (buf->addr + 1) & ~1;
                buf->addr += len * 2;
                NuStrCpyW(strings[i].str_utf16, (NUWCHAR *)parser->word_buf);

                if (g_nuPadUnk099f308 == 1) {
                    len = NuStrLenW((NUWCHAR *)parser->word_buf) + 1;
                    strings[i].str_utf16 = (NUWCHAR *)((buf->addr + 1) & ~1);
                    buf->addr = (buf->addr + 1) & ~1;
                    buf->addr += len * 2;
                    // NuStrCpyW, open-coded: our cl stops inlining it here.
                    {
                        NUWCHAR *d = strings[i].str_utf16;
                        NUWCHAR *src = (NUWCHAR *)parser->word_buf;
                        if (src == NULL) {
                            *d = 0;
                        } else {
                            do {
                                *d++ = *src;
                            } while (*src++);
                        }
                    }
                } else {
                    NuUnicodeToUTF8((unsigned char *)tmp_buf, (NUWCHAR *)parser->word_buf);
                    len = NuStrLen(tmp_buf) + 1;
                    strings[i].str_utf16 = (NUWCHAR *)((buf->addr + 1) & ~1);
                    buf->addr = (buf->addr + 1) & ~1;
                    buf->addr += len;
                    NuStrCpy((char *)strings[i].str_utf16, tmp_buf);
                }
                i++;
            }
            NuFParClose(parser);
            bank->strings = strings;
            bank->string_count = i;
            bank->max_strings = max_strings;
        }
        NuFileClose(mem_file);
    }
    return bank->string_count;
}

int NuStringTableLoad(char *filepath, VARIPTR *buf, VARIPTR buf_end) {
    int is_csv = 0;
    char *extension;
    if ((extension = NuStrRChr(filepath, '.')) != NULL) {
        if (NuStrICmp(extension, ".csv") == 0) {
            is_csv = 1;
        }
    }
    if (is_csv) {
        return NuStringTableLoadCSV(filepath, buf, buf_end, "LABEL", "ENGLISH", -1);
    } else {
        return NuStringTableLoadTXT(filepath, buf, buf_end);
    }
}
