// from lb1 nu2api/nucore/implode_unk.cpp

int ImplodeGetI(void *buf, int size);

extern "C" int gExplodeInitialised;
int ExplodeBufferSize(char *buf);

int ExplodeBufferNoHeader(char *in_buf, char *out_buf, int compressed_size, int orig_size);

extern "C" int ExplodeBuffer(char *in_buf, char *out_buf) {
    if (gExplodeInitialised == 0) {
        return 0;
    }

    int orig_size = ExplodeBufferSize(in_buf);
    if (orig_size != 0) {
        int compressed_size = ImplodeGetI(in_buf + 8, sizeof(int));
        return ExplodeBufferNoHeader(in_buf + 12, out_buf, compressed_size, orig_size);
    }
    return 0;
}
