// gameapi/, file unknown: where a point is on the screen.

#include "itemobj_unk.h"

void FUN_006629e0(nuvec_s *position, nuvec_s *screen, i32 unk, i32 unk2, void *matrix);

struct CameraIndy {
    u8 pad000[0x230];
    u8 matrix[0x40]; // 0x230

    void FUN_00671ab0(nuvec_s *screen, nuvec_s *position, i32 unk, i32 unk2);
};

void CameraIndy::FUN_00671ab0(nuvec_s *screen, nuvec_s *position, i32 unk, i32 unk2) {
    FUN_006629e0(screen, position, unk, unk2, matrix);
}
