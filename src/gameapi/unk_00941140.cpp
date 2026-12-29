// gameapi/, file unknown: greeting somebody (the context Greet), left over from
// Harry Potter.

#include "itemobj_unk.h"

#define OBJ(o) ((ItemObjIndy *)(o))

extern f32 FRAMETIME;
extern i32 g_unk00ec7024; // the context Greet
extern i32 g_unk00ec7028;
extern i16 g_unk00ec7f9c; // the animation
f32 FUN_007aef20(i32 character, i32 animation, f32 start, f32 end, i32 unk);
void FUN_008cb290(GameObject_s *object, nuvec_s *position);
void FUN_00785dc0(GameObject_s *object);

i32 FUN_00941140(GameObject_s *object_, GameObject_s *target) {
    ItemObjIndy *object = OBJ(object_);
    if (object->context == g_unk00ec7024) {
        return 0;
    }
    if (target != NULL) {
        FUN_007afbd0(&object->cursor, g_unk00ec7024);
        object->phase = 1;
        object->animation = g_unk00ec7f9c;
        f32 time = FUN_007aef20(*(i16 *)((u8 *)object + 0x1ec8), object->animation, 0.0f, 0.0f, 1);
        object->timer = time;
        object->lock_timer = time;
        FUN_008cb290(object_, &OBJ(target)->centre);
        FUN_00785dc0(object_);
        return 1;
    }
    return 0;
}

// Remembers who to greet.
void FUN_009411e0(GameObject_s *who, GameObject_s *object) {
    if (who != NULL && object != NULL && *(GameObject_s **)((u8 *)object + 0x17dc) == NULL) {
        *(GameObject_s **)((u8 *)object + 0x17dc) = who;
    }
}

void FUN_00941200(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if (object != NULL && g_unk00ec7028 != -1 && object->context == g_unk00ec7028) {
        if (object->lock_timer <= 0.0f) {
            FUN_007afbd0(&object->cursor, -1);
        }
        object->lock_timer -= FRAMETIME;
    }
}

static f32 FUN_00941290(f32 value) {
    return value >= 0.0f ? value : -value;
}

struct GreetPadDataIndy {
    u8 pad00[0x70];
    i32 pressed; // 0x70
    u8 pad74[0x9a - 0x74];
    u8 stick_x; // 0x9a
    u8 stick_y; // 0x9b
};

struct GreetVecIndy {
    f32 x;
    f32 y;
    f32 z;
    f32 w;

    void FUN_004189d0(); // normalizes
};

struct GreetMtxIndy {
    GreetVecIndy rows[4];
};

static __declspec(noinline) void FUN_009412e0(GreetMtxIndy *out, GreetMtxIndy *in) {
    for (i32 i = 0; i < 4; i++) {
        out->rows[i].x = in->rows[i].x;
        out->rows[i].y = in->rows[i].y;
        out->rows[i].z = in->rows[i].z;
        out->rows[i].w = in->rows[i].w;
    }
}

// Whether the player does anything.
i32 FUN_00941350(GameObject_s *object) {
    if (object == NULL || OBJ(object)->pad == NULL) {
        return 0;
    }
    GreetPadDataIndy *pad = *(GreetPadDataIndy **)OBJ(object)->pad;
    if (pad == NULL) {
        return 0;
    }
    f32 y = pad->stick_y - 127.5;
    y = y * 0.007843137718737125;
    f32 x = pad->stick_x - 127.5;
    x = x * 0.007843137718737125;
    if (FUN_00941290((f32)(x > 0.10000000149011612)) != 0.0f) {
        return 1;
    }
    if (FUN_00941290((f32)(y > 0.10000000149011612)) != 0.0f) {
        return 1;
    }
    return pad->pressed != 0;
}

struct GameContextIndy { // size 0x10
    u8 pad00[8];
    u32 flags; // 0x08
    u32 flags0c;
};

struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
extern f32 g_unk00ed1c60; // how near
extern i32 g_unk00ec6eb8; // contexts in which nobody greets
extern i32 g_unk00ec6e60;
extern i32 g_unk00ec6e5c;
extern i32 g_unk00ec6f30;
extern i32 g_unk00ec6f2c;
extern i32 g_unk00ec6ee4;
extern i32 g_unk00ec6ef8;
extern i32 g_unk00ec6fa0;
extern i32 g_unk00ec6e80;
extern i32 g_unk00ec6e84;
extern i32 g_unk00ec6e88;
bool FUN_0094a120(GameObject_s *object);
f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *delta);
f32 NuVecDot(nuvec_s *a, nuvec_s *b);

// The nearest character ahead that can be greeted.
GameObject_s *FUN_00941460(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if (object == NULL || (*(u32 *)(*(u8 **)(*(u8 **)((u8 *)object + 0x1fd0) + 0x2c) + 0x220) & 0x200) == 0) {
        return NULL;
    }
    f32 best = g_unk00ed1c60 * g_unk00ed1c60;
    ItemObjIndy *found = NULL;
    ItemObjIndy *other = OBJ(Obj);
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, other = (ItemObjIndy *)((u8 *)other + 0x22d0)) {
        if (other->player != 0xff && (other->flags4c & 0x100) == 0) {
            continue;
        }
        if ((other->flags4c & 1) == 0 || other == object || (other->flags4c & 0x2000) != 0 || other->dead != 0 ||
            ((u8 *)other)[0x218b] == 0) {
            continue;
        }
        if (other->context != -1 &&
            (other->context == g_unk00ec6eb8 || other->context == g_unk00ec6e60 || other->context == g_unk00ec6e5c ||
             other->context == g_unk00ec6f30 || other->context == g_unk00ec6f2c || other->context == g_unk00ec6ee4 ||
             other->context == g_unk00ec6ef8 || other->context == g_unk00ec6fa0 || other->context == g_unk00ec6e80 ||
             other->context == g_unk00ec6e84 || other->context == g_unk00ec6e88)) {
            continue;
        }
        if ((*(u64 *)&((GameContextIndy *)CInfo)[other->context].flags & 0x8000) != 0) {
            continue;
        }
        if ((((u8 *)other)[0x1cf8] & 2) != 0 || FUN_0094a120((GameObject_s *)other)) {
            continue;
        }
        GreetVecIndy delta;
        f32 distance = NuVecDistSqr(&object->centre, &other->centre, (nuvec_s *)&delta);
        if (best > distance) {
            GreetMtxIndy matrix;
            FUN_009412e0(&matrix, (GreetMtxIndy *)((u8 *)object + 0x2024));
            GreetVecIndy ahead;
            ahead.x = matrix.rows[2].x;
            ahead.y = matrix.rows[2].y;
            ahead.z = matrix.rows[2].z;
            ahead.w = matrix.rows[2].w;
            ahead.FUN_004189d0();
            delta.FUN_004189d0();
            if (NuVecDot((nuvec_s *)&delta, (nuvec_s *)&ahead) > 0.707f) {
                found = other;
                best = distance;
            }
        }
    }
    return (GameObject_s *)found;
}
