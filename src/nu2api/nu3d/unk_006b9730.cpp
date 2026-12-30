// from lij1 nu2api/nu3d/unk_006d2240.cpp

#include "../../nu2api/nucore/common.h"
#include <xmmintrin.h>
#include <stdexcept>
#include <xutility>
#include <stdarg.h>
#include <stddef.h>
#include <vector>
struct nueffecttex_s;
struct nushaderprogram_s;
struct nueffecttex_s;
struct nushaderprogram_s;

struct NuPostFilter {
    static void blurSM1(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                        nushaderprogram_s *program);
    static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                        nushaderprogram_s *program);

    static nushaderprogram_s *blurSM1Program;
};

void FUN_006b3fd0(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                  nushaderprogram_s *program);

extern "C" i32 PCDeviceHardwareVertexProcessingPC;

void NuPostFilter::blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst, i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                           nushaderprogram_s *program) {
    if (PCDeviceHardwareVertexProcessingPC >= 3) {
        FUN_006b3fd0(src, src_level, dst, dst_level, a, b, c, scale, program);
    } else {
        blurSM1(src, src_level, dst, dst_level, a, b, c, scale, blurSM1Program);
    }
}
