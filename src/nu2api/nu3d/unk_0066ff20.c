// from lsw2 nu2api/nu3d/nutexanm.c

#include "../../nu2api/nucore/common.h"
typedef struct nufpcomjmp_s NUFPCOMJMP;
typedef struct nufpcomjmpctx_s NUFPCOMJMPCTX;

static void NuError(const char *fmt, ...) {
}

typedef int NUFILE;
struct nufile_device_s;
typedef int nufiledevFormatName(struct nufile_device_s *dev, char *fullname, char *fname, int buffsize);
typedef int nufiledevInterrogate(struct nufile_device_s *dev);

typedef struct nufile_device_s {
    int id;
    int unitid;
    int attr;
    int status;
    char dirsep;
    int maxNameSize;
    int maxExtSize;
    int maxDirEntries;
    int freeSpace;
    int params[4];
    char name[16];
    int matchlen;
    int namelen;
    char root[32];
    char desc[64];
    char curdir[128];
    char sysdir[128];
    char dlldir[128];
    nufiledevFormatName *FormatName;
    nufiledevInterrogate *Interrogate;
} NUFILE_DEVICE;

typedef int nurdpgetvarfn(char *name, float *fval, int *ival);
struct nufpar_s;
typedef void nufpcomctxfn(struct nufpar_s *fp, void *ctx);

typedef struct nufpar_s {
    char *fbuff;
    NUFILE fh;
    char fname[256];
    char lbuff[514];
    char wbuff[514];
    int line_num;
    int line_pos;
    int cpos;
    int buffstart;
    int buffend;

    union {
        NUFPCOMJMP *jmp[8];
        NUFPCOMJMPCTX *jmp_ctx[8];
    } comstack;

    int compos;
    int size;
    char unicode;
    char utf8;
    char *SeperatorList;
    char *seperator_tokens;
} NUFPAR;

int NuFParGetWord(NUFPAR *fp);

int ParGetCC(struct NuParse *fp_) {
    NUFPAR *fp = (NUFPAR *)fp_;
    NuFParGetWord(fp);
    switch (fp->wbuff[0]) {
        case '<':
            switch (fp->wbuff[1]) {
                case '=':
                    return 3;
                case '>':
                    return 5;
            }
            return 1;
        case '>':
            return fp->wbuff[1] == '=' ? 4 : 2;
        case '!':
            return 5;
        case '=':
            return 0;
    }
    NuError("unknown condition '%s' at line %d", fp->wbuff, fp->line_num);
    return 0;
}
