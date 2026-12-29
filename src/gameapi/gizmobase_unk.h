#pragma once
// The gizmo classes of Indy 2: everything in a level that can be used is a
// class of its own with a manager. Slots and offsets from the exe.

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include <stddef.h>

struct WORLDINFO_s;
struct GizmoIndy;

struct GizmoManagedIndy {
    u8 pad00[0x1f];
    u8 unk1f : 1;
};

struct GizmoIndy {
    virtual ~GizmoIndy();
    virtual i32 v1();
    virtual i32 v2(i32 output, i32 always);
    virtual void v3();
    virtual char *v4(i32 output);
    virtual void SetVisible(i32 on); // 0x14
    virtual void v6();
    virtual void SetActive(i32 on); // 0x1c
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void Reset(WORLDINFO_s *world); // 0x34
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void SetYaw(i32 yaw); // 0x74
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void GetPlace(nuvec_s *out); // 0xa8
    virtual void v43();
    virtual void v44();
    virtual struct GizmoTimerIndy *GetTimer(); // 0xb4
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73(WORLDINFO_s *world); // 0x124

    u8 pad04[0xc - 0x4];
    GizmoIndy *link_next; // 0x0c, points at the next one's link
    u8 pad10[0x3c - 0x10];
    nuvec_s position; // 0x3c
    u8 pad48[0x4a - 0x48];
    u16 yaw; // 0x4a
    u8 pad4c[0x4e - 0x4c];
    u16 active : 1;  // 0x4e:0
    u16 visible : 1; // 0x4e:1
    u16 unk4e : 14;
    u8 pad50[0x6c - 0x50];
    GizmoManagedIndy *managed; // 0x6c

    GizmoIndy *Next() {
        return link_next != NULL ? (GizmoIndy *)((u8 *)link_next - 0xc) : NULL;
    }
};

struct GizmoCountIndy {
    i32 FUN_005f07d0();
};

struct GizmoManagerIndy {
    u8 pad00[0x14];
    GizmoIndy *link_first; // 0x14
    u8 pad18[0x40 - 0x18];

    GizmoIndy *First() {
        return link_first != NULL ? (GizmoIndy *)((u8 *)link_first - 0xc) : NULL;
    }

    GizmoCountIndy *Links() {
        return (GizmoCountIndy *)&link_first;
    }
};

// One value for each gizmo of a kind, as the saved game has them.
struct GizmoSaveListIndy {
    void FUN_007de0a0(i32 count);
    void FUN_007de0f0(i32 value);
    void FUN_007de130(i32 index, i32 value);
    i32 FUN_007de170(i32 index);
    void FUN_007de1b0(i32 count);
    void FUN_007de1f0(i32 value);
    void FUN_007de220(i32 index, u8 value);
    u8 FUN_007de260(i32 index);
};

struct MemoryManager {
    void *FUN_00a32530(i32 size, i32 alignment, i32 unk);
    void Free(void *memory, i32 size, i32 unk);
};

extern MemoryManager *g_unk00f125e4;

struct GizmoSaveIndy { // size 0x10
    u8 pad00[0xc];
    GizmoSaveListIndy **lists; // 0x0c

    GizmoSaveIndy(i32 count);

    static void *operator new(size_t size) {
        return g_unk00f125e4->FUN_00a32530(size, 4, 0);
    }

    static void operator delete(void *memory) {
        g_unk00f125e4->Free(memory, 0x10, 0);
    }
};
