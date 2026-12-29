// from lij1 nu2api/nucore/unk_006b4b70.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
extern "C" i64 NuPSFileLSeek(i32 fh, i64 offset, i32 whence);
struct FILEBUFINFO;

typedef struct fileinfo_s {
    u8 pad00[0x8];
    __int64 pos; // 0x8
    u8 pad10[0x8];
    __int64 file_len; // 0x18
    u8 pad20[0xc];
    int use_buf; // 0x2c
    u8 pad30[0xc];
    struct FILEBUFINFO *buf; // 0x3c
} FILEINFO;

struct FILEBUFINFO {
    static FILEINFO *file_info;
    int time;
    char data[0x400];
};

struct NuFileUnkae4ed0 {
    int *p0; // 0x0
    u8 pad04[0x4];
    __int64 i8;  // 0x8
    __int64 i10; // 0x10
    int i18;     // 0x18
    u8 pad1c[0x4];
    int i20; // 0x20
    u8 pad24[0x4];
    int i28; // 0x28
    u8 pad2c[0x4];
};

extern FILEINFO file_info[0x21];
extern struct NuFileUnk0ae3f80 g_nuFileUnk0ae3f80[];
int lij1_fn_006d2fe0(int file, int offset, int whence);
__int64 NuMemFileSeek(int file, __int64 offset, int whence);

inline __int64 NuFileSeek(int file, __int64 offset, int whence) {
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

extern volatile NuFileUnkae4ed0 *unpack_file_info;
extern volatile NUDATOPENFILEINFO *unpack_file_odi;
extern int decode_buffer_left;
extern char decode_buffer[0x8000];
extern int decode_buffer_pos;
extern char read_buffer[0x8000];
extern volatile int read_buffer_size;
extern volatile int read_buffer_decoded_size;
extern "C" int NuPSFileRead(int file, void *buf, int size);
int ExplodeBufferSize(char *buf);
int ExplodeCompressedSize(char *buf);
int ExplodeBufferNoHeader(char *in_buf, char *out_buf, int compressed_size, int orig_size);

static void NuDatFileDecodeNext(void) {
    char char_buf[12];

    NuPSFileRead(unpack_file_odi->dat_file, char_buf, 0xc);
    read_buffer_decoded_size = ExplodeBufferSize(char_buf);
    read_buffer_size = ExplodeCompressedSize(char_buf) - 0xc;
    NuPSFileRead(unpack_file_odi->dat_file, read_buffer, read_buffer_size);
    unpack_file_info->i10 += read_buffer_size + 0xc;
    unpack_file_odi->pos = unpack_file_info->i10;
}

int NuDatFileRead(int file, void *buf, int size) {
    NuFileUnkae4ed0 *info;
    NUDATOPENFILEINFO *open_file;
    int total_read;
    int bytes_read;

    file -= 0x800;
    info = &((NuFileUnkae4ed0 *)&g_nuFileUnk0ae3f80)[file];
    open_file = &((NUDATOPENFILEINFO *)info->p0)[info->i20 + 3];

    if (info->i28 == 2) {
        total_read = 0;
        while (size != 0) {
            if (decode_buffer_left == 0) {
                NuDatFileDecodeNext();
                if (read_buffer_size == read_buffer_decoded_size) {
                    memcpy(decode_buffer, read_buffer, read_buffer_size);
                } else {
                    ExplodeBufferNoHeader(read_buffer, decode_buffer, read_buffer_size, read_buffer_decoded_size);
                }
                decode_buffer_pos = 0;
                decode_buffer_left = read_buffer_decoded_size;
            }
            bytes_read = size < decode_buffer_left ? size : decode_buffer_left;
            memcpy(buf, decode_buffer + decode_buffer_pos, bytes_read);
            buf = (char *)buf + bytes_read;
            decode_buffer_pos += bytes_read;
            decode_buffer_left -= bytes_read;
            size -= bytes_read;
            total_read += bytes_read;
        }
        return total_read;
    }

    if (info->i10 != open_file->pos) {
        NuFileSeek(open_file->dat_file, info->i10, 0);
        open_file->pos = info->i10;
    }
    bytes_read = size < (0 > info->i18 + info->i8 - info->i10 ? 0 : info->i18 + info->i8 - info->i10)
                     ? size
                     : (0 > info->i18 + info->i8 - info->i10 ? 0 : info->i18 + info->i8 - info->i10);
    if (bytes_read != 0) {
        total_read = NuPSFileRead(open_file->dat_file, buf, bytes_read);
        if (total_read >= 0) {
            info->i10 += total_read;
            open_file->pos = info->i10;
            return total_read;
        }
        return total_read;
    }
    return 0;
}
