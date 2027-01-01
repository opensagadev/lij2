// gameapi/, file unknown: changing into someone else (the context Polyjuice),
// left over from Harry Potter.

#include "itemobj_unk.h"

#define OBJ(o) ((ItemObjIndy *)(o))

struct PolyjuiceIndy { // size 0x40, one for each player
    GameObject_s *object;
    nuvec_s position; // 0x04
    u8 pad10[0x34 - 0x10];
    f32 time;      // 0x34
    i32 into;      // 0x38
    i32 character; // 0x3c
};

extern PolyjuiceIndy g_unk01056c70[2];
extern i32 g_unk00ec7014; // the context Polyjuice
extern i16 g_unk00ec7f4c; // the animation ability_polyjuice
extern i16 g_unk00ec7f50; // the animation ability_polyjuice2
u32 NuRandInt(void);
void FUN_007a9e50(void *packet, i32 animation);
f32 FUN_007aef20(i32 character, i32 animation, f32 start, f32 end, i32 unk);

struct PolyjuiceObjIndy {
    u8 pad0000[0x870];
    u8 unk870_low : 5; // 0x870
    u8 changing : 1;   // 0x870:5
    u8 changed : 1;    // 0x870:6
    u8 unk870_high : 1;
    u8 pad0871[0x1ec8 - 0x871];
    i16 character; // 0x1ec8
};

#define POLYJUICE(o) ((PolyjuiceObjIndy *)(o))

extern i32 g_unk01056ae8;
extern i32 g_unk0105d474;
extern u32 g_unk00ec63d0; // buttons
extern u32 g_unk00ec63d4;
extern u32 g_unk00ec63f4;
extern u32 g_unk00ec6408;

// Which of the two buttons was pressed.
static __declspec(noinline) void FUN_00793b60(GameObject_s *object, i32 *out) {
    u32 first = g_unk00ec63d0;
    u32 second = g_unk00ec63d4;
    if (g_unk01056ae8 != 0) {
        first &= ~g_unk00ec6408;
        second &= ~g_unk00ec6408;
    }
    if (g_unk0105d474 != 0) {
        first &= ~g_unk00ec63f4;
        second &= ~g_unk00ec63f4;
    }
    u32 pressed = *(u32 *)((u8 *)OBJ(object)->pad + 8);
    if (first & pressed) {
        *out = 3;
    } else if (second & pressed) {
        *out = 2;
    }
}

extern i32 g_unk00962144;
extern i16 g_unk00ec7ea0; // animations
extern i16 g_unk00ec7ea4;
extern i16 g_unk00ec7ea8;
extern i16 g_unk00ec7eac;
extern void (*g_unk01056e90)(i32 *animation, GameObject_s *rider, GameObject_s *object);
void FUN_007a9ea0(void *packet, void *from);

#define MODEL_FLAGS(object) (*(u8 **)(*(u8 **)((u8 *)(object) + 0x1fd0) + 0x2c))

// The animation of a character that rides on another one.
void FUN_00793bc0(GameObject_s *rider_, GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if (*(u32 *)(MODEL_FLAGS(object) + 0x21c) & 0x800) {
        FUN_007a9ea0(OBJ(rider_)->anim_packet, object->anim_packet);
        return;
    }
    ItemObjIndy *rider = OBJ(rider_);
    i32 animation = *(i16 *)(MODEL_FLAGS(object) + 0x2d6);
    if (animation == -1 && (*(u32 *)(MODEL_FLAGS(object) + 0x214) & 0x2000000) != 0 && g_unk00962144 != 0) {
        if (PlayerItems_GetAllCarriedItemFlags(rider_) & 0x20000) {
            if ((FUN_0079a270(rider_) & 0x20000) == 0) {
                FUN_007a3500(rider_, 0x20000, 0, 0, 1);
            }
            if (*(f32 *)((u8 *)object->pad + 0x28) > 0.0f) {
                animation = g_unk00ec7eac;
            } else {
                animation = g_unk00ec7ea8;
            }
        } else {
            animation = g_unk00ec7ea4;
        }
    }
    if (g_unk01056e90 != NULL) {
        g_unk01056e90(&animation, rider_, object_);
    }
    if (FUN_007ad700(rider->model, animation)) {
        rider->animation = animation;
    } else {
        rider->animation = g_unk00ec7ea0;
    }
}

void FUN_00793d10(GameObject_s *object_, i32 into, i32 now) {
    ItemObjIndy *object = OBJ(object_);
    PolyjuiceIndy *state = &g_unk01056c70[(i8)object->player];
    FUN_007afbd0(&object->cursor, g_unk00ec7014);
    if ((NuRandInt() & 1) == 0) {
        FUN_007a9e50(object->anim_packet, g_unk00ec7f4c);
        object->animation = g_unk00ec7f4c;
    } else {
        FUN_007a9e50(object->anim_packet, g_unk00ec7f50);
        object->animation = g_unk00ec7f50;
    }
    object->lock_timer = FUN_007aef20(POLYJUICE(object)->character, object->animation, 0.0f, 0.0f, 1);
    object->timer = FUN_007aef20(POLYJUICE(object)->character, object->animation, 0.0f, 0.0f, 1);
    if (now) {
        object->lock_timer = 0.0f;
    }
    POLYJUICE(object)->changed = 0;
    POLYJUICE(object)->changing = 1;
    state->object = object_;
    state->position = object->centre;
    state->time = 0.0f;
    state->into = into;
    state->character = POLYJUICE(object)->character;
}

void FUN_00793cf0(GameObject_s *object) {
    if (object != NULL) {
        *(i32 *)((u8 *)object + 0x1a98) = 0;
        *(f32 *)((u8 *)object + 0x1a9c) = 0.0f;
    }
}

typedef u8 (*CheckIndy)();
extern CheckIndy g_unk00ec6500;

void FUN_00793e30(CheckIndy check) {
    g_unk00ec6500 = check;
}

u8 FUN_00793e40(void) {
    if (g_unk00ec6500 != NULL) {
        return g_unk00ec6500();
    }
    return 0;
}

struct LinkedObjIndy {
    u8 pad0000[0x17bc];
    ItemObjIndy *other; // 0x17bc
    i32 follows;        // 0x17c0
};

#define LINKED(o) ((LinkedObjIndy *)(o))

bool FUN_00793e50(GameObject_s *object) {
    if (object != NULL && LINKED(object)->other != NULL) {
        ItemObjIndy *leader = LINKED(object)->follows == 1 ? OBJ(object) : LINKED(object)->other;
        if ((*(u32 *)((u8 *)leader->character_data->config + 0x21c) & 0x8000) != 0) {
            return true;
        }
    }
    return false;
}

bool FUN_00793e90(GameObject_s *object) {
    if (object != NULL && LINKED(object)->other != NULL) {
        ItemObjIndy *leader = LINKED(object)->follows == 1 ? OBJ(object) : LINKED(object)->other;
        if ((*(u32 *)((u8 *)leader->character_data->config + 0x21c) & 0x8000) != 0 && (LINKED(object)->other->flags4c & 0x100) == 0) {
            return true;
        }
    }
    return false;
}

extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
extern i16 id_HORSE;
extern u8 g_unk01056e5c;
extern i32 g_unk00ec6ee4;
struct CHARCONTEXTINFO_s;
extern CHARCONTEXTINFO_s *CInfo;
bool FUN_00542620(GameObject_s *object);
bool FUN_0054fd80(GameObject_s *object);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
f32 NuVecMagSqr(nuvec_s *a);

struct RidePlaceIndy {
    f32 x;
    f32 y;
    f32 z;
    f32 w;

    RidePlaceIndy() {
    }

    RidePlaceIndy *FUN_00418af0(nuvec_s *from);
};

f32 FUN_00562a60(GameObject_s *object, RidePlaceIndy *place, f32 reach, f32 *height);

// from lij1 editor/edlevelall.cpp
struct numtx_sLb1;

typedef struct nuvec4_s { // size 0x10

    union { // size 0xc

        struct {   // size 0xc
            f32 x; // 0x0
            f32 y; // 0x4
            f32 z; // 0x8
        };

        NUVEC xyz;
    }; // 0x0

    f32 w; // 0xc
} NUVEC4;

typedef struct VuVec VuVec;
static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w);

struct __declspec(align(16)) VuVec : NUVEC4 { // size 0x10

    VuVec() {
    }

    VuVec(f32 x, f32 y, f32 z, f32 w) {
        VuVecSet(this, x, y, z, w);
    }

    VuVec(const VuVec *v);

    VuVec(const NUVEC4 &v);

    VuVec &SetPoint(const NUVEC &v);
    VuVec &SetPoint(const NUVEC *v);
    VuVec &Set(const VuVec &v);
    void SetXYZW(f32 new_x, f32 new_y, f32 new_z, f32 new_w);
    void NormaliseXYZ();
    f32 LengthSq() const;
    void Cross(const VuVec &a, const VuVec &b);
    f32 Dot(const VuVec &other) const;
    void Transform(VuVec *out, const struct numtx_sLb1 *matrix) const;
    VuVec &operator=(const VuVec &other);
    f32 Length();
    void SetOrigin();
    void SetUnitX();
    void SetUnitY();
    void SetUnitZ();
    f32 &Component(i32 index);
    VuVec DividedBy(f32 value) const;
    f32 DotPc(const VuVec &other) const;
    VuVec &operator*=(f32 scale);
    VuVec &operator/=(f32 scale);
    VuVec &operator+=(const VuVec &other);
    VuVec &operator-=(const VuVec &other);
    VuVec operator+(const VuVec &other) const;
    VuVec operator-(const VuVec &other) const;
    VuVec operator-() const;
    VuVec operator*(f32 scale) const;
    VuVec operator*(i32 scale) const;
};

static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w) {
    output->x = x;
    output->y = y;
    output->z = z;
    output->w = w;
}

typedef struct numtx_sLb1 { // size 0x40

    union { // size 0x40

        struct {     // size 0x40
            f32 m00; // 0x00
            f32 m01; // 0x04
            f32 m02; // 0x08
            f32 m03; // 0x0c
            f32 m10; // 0x10
            f32 m11; // 0x14
            f32 m12; // 0x18
            f32 m13; // 0x1c
            f32 m20; // 0x20
            f32 m21; // 0x24
            f32 m22; // 0x28
            f32 m23; // 0x2c

            union { // size 0xc

                struct {     // size 0xc
                    f32 m30; // 0x30
                    f32 m31; // 0x34
                    f32 m32; // 0x38
                };

                NUVEC translation;
            }; // 0x30

            f32 m33; // 0x3c
        };

        NUVEC4 rows[4];
    }; // 0x00
} NUMTXLb1;

static inline f32 VuVecDot(const VuVec &a, const VuVec &b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

f32 VuVecLengthSq(const VuVec &v) {
    return VuVecDot(v, v);
}

// The nearest character that can be used.
GameObject_s *FUN_007940b0(GameObject_s *object_, f32 reach, f32 *distance) {
    ItemObjIndy *object = OBJ(object_);
    i32 index = ((u8 *)object)[0x6f];
    if (((u8 *)object)[0x871] != 0xff) {
        ((u8 *)object)[0x871] = 0xff;
        return NULL;
    }
    ItemObjIndy *found = NULL;
    f32 best = 10000.0f;
    ItemObjIndy *ridden = *(ItemObjIndy **)((u8 *)object + 0x1768);
    i32 left = HIGHGAMEOBJECT - 1;
    ItemObjIndy *other;
    while (left > 0) {
        index++;
        if (index == HIGHGAMEOBJECT) {
            index = 0;
        }
        left--;
        other = (ItemObjIndy *)((u8 *)Obj + index * 0x22d0);
        if (left == 0 || other == object || (other->flags4c & 1) == 0 || (other->flags4c & 0x2000) != 0 || other->dead != 0 ||
            other == ridden || (other->flags4c & 0x100) != 0 || other->player != 0xff) {
            continue;
        }
        if (!FUN_00542620((GameObject_s *)other) && *(i16 *)((u8 *)other + 0x1ec8) != id_HORSE) {
            continue;
        }
        if ((MODEL_FLAGS(other)[0x204] & 0x40) == 0 || ((g_unk01056e5c & 1) != 0 && ((u8 *)other)[0x218b] != 0)) {
            continue;
        }
        if ((((u8 *)other)[0x86c] & 1) != 0 || (((u8 *)other)[0x1cfc] & 0x80) != 0 || FUN_0054fd80((GameObject_s *)other)) {
            continue;
        }
        if ((*(u64 *)((u8 *)CInfo + other->context * 0x10 + 8) & 0x8800) != 0) {
            continue;
        }
        f32 away = 1000.0f;
        if (reach > 0.0f) {
            ItemObjIndy *on = *(ItemObjIndy **)((u8 *)object + 0x1768);
            RidePlaceIndy place;
            f32 height;
            f32 near_distance =
                FUN_00562a60((GameObject_s *)other,
                             place.FUN_00418af0(on != NULL && ((*(u32 *)((u8 *)on + 0x1d04) >> 12) & 1) != 0 ? &on->centre : &object->head),
                             2.5f, &height);
            if (near_distance > reach) {
                continue;
            }
            away = near_distance * near_distance;
        }
        if (g_unk00ec6ee4 != -1 && other->context == g_unk00ec6ee4) {
            continue;
        }
        if ((((u8 *)other)[0x86c] & 1) != 0 || FUN_0054fd80((GameObject_s *)other) || ((u8 *)other)[0x1eee] != 0) {
            continue;
        }
        if ((*(u32 *)(MODEL_FLAGS(other) + 0x214) & 0x2000000) != 0 &&
            (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)other) & 0x20000) == 0) {
            continue;
        }
        if (best > away) {
            best = away;
            found = other;
        }
    }
    if (distance != NULL && found != NULL) {
        RidePlaceIndy delta;
        NuVecSub((nuvec_s *)&delta, &other->head, &found->head);
        delta.y = 0.0f;
        *distance = NuVecMagSqr((nuvec_s *)&delta);
    }
    return (GameObject_s *)found;
}
