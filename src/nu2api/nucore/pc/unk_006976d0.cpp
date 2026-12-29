// from lij1 nu2api/nucore/pc/nufile_pc.cpp

#include "../../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <math.h>
#include <string.h>
#include <windows.h>
#define ORIGINAL_FILE "c:\\projects\\indy_branch\\nu2api\\nucore\\pc\\nufile_pc.cpp"
extern "C" void *NuAllocUntracked(int size, const char *file, int line);
extern "C" void NuFree(void *ptr, const char *file, int line);
extern i32 nusysdir_count;
extern char *nusysdir_names[16];
extern HANDLE nusysdir_handles[16];
extern WIN32_FIND_DATAA nusysdir_finddata[16];

i32 NuSysDirOpen(char *path) {
    char buf[200];
    i32 i;
    if (nusysdir_count == 16) {
        return 0;
    }
    for (i = 0; i < 16; i++) {
        if (nusysdir_names[i] == NULL) {
            break;
        }
    }
    if (i == 16) {
        return 0;
    }
    strcpy(buf, path);
    if (buf[strlen(buf) - 1] != '\\') {
        strcat(buf, "\\");
    }
    strcat(buf, "*.*");
    nusysdir_names[i] = (char *)NuAllocUntracked(strlen(buf) + 4, ORIGINAL_FILE, 0x22a);
    strcpy(nusysdir_names[i], buf);
    nusysdir_count++;
    nusysdir_handles[i] = FindFirstFileA(nusysdir_names[i], &nusysdir_finddata[i]);
    if (nusysdir_handles[i] == INVALID_HANDLE_VALUE) {
        NuFree(nusysdir_names[i], ORIGINAL_FILE, 0x232);
        nusysdir_count--;
        nusysdir_names[i - 1] = NULL; // sic (Mac too)
        return -1;
    }
    return i;
}
