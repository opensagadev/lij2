// from lij1 gameapi/ai/aisys/AIBugPit.cpp

#include "../../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <float.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Unk_AIPacketObj;
struct numtx_s;

typedef struct numtx_s {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
    f32 m30;
    f32 m31;
    f32 m32;
    f32 m33;
} NUMTX;

typedef struct numtx_s NUMTX;
struct AISYS_s;
typedef Unk_AIPacketObj *AIGETNAMEDAPIOBJECT(AISYS_s *sys, char *name);

struct AISYS_s {
    u8 pad00[0x248];
};

typedef i32 AiGameParamToFloatFn(void *, void *, char *name, f32 *value);
extern i32 ai_usepackfile;
i64 NuFileSize(char *filepath);
void *NuFilePakLoad(char *filepath, VARIPTR *buf, VARIPTR buf_end, i32 alignment);
void FUN_00aa9740(void *pak, char *path, VARIPTR *buf, VARIPTR *buf_end, AISYS_s *sys);

void AIScriptLoadAll(char *path, VARIPTR *buf, VARIPTR *buf_end, AISYS_s *sys) {
    void *pak;
    VARIPTR pak_start;
    char filepath[0x80];
    i32 pak_size;

    pak = 0;
    pak_start = *buf_end;

    if (ai_usepackfile) {
        sprintf(filepath, "%s\\ai.pak", path);

        pak_size = NuFileSize(filepath);
        if (pak_size > 0) {
            pak_start.addr = buf_end->addr - ((pak_size + 0x10) & ~0xf);
            pak = NuFilePakLoad(filepath, &pak_start, *buf_end, 0x10);
        }
    }

    FUN_00aa9740(pak, path, buf, &pak_start, sys);
}

void *AISysLoadEx(void *buffer, void *buffer_end, int storage_size, void *scene, char *directory, char *name, char *parameter,
                  char *load_directory);

void *AISysLoad(void *buffer, void *buffer_end, int storage_size, void *scene, char *directory, char *name, char *parameter) {
    return AISysLoadEx(buffer, buffer_end, storage_size, scene, directory, name, parameter, directory);
}
