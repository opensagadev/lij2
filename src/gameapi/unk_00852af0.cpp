// gameapi/, file unknown: shooting, and the context ShootTargetting.

#include "itemobj_unk.h"

#define OBJ(o) ((ItemObjIndy *)(o))

struct CHARCONTEXTINFO_s { // size 0x10
    char *name;
    void *unk4;
    u64 flags; // 0x8
};

extern CHARCONTEXTINFO_s *CInfo;
extern i32 g_unk00ec6eb0;
extern i32 g_unk00ec6e40;
extern i32 VehicleArea;
extern i32 Arcade;
extern nuvec_s v000;

// Standing still enough to start something with the item in the hand.
i32 FUN_00852af0(GameObject_s *object) {
    i32 context = OBJ(object)->context;
    if ((CInfo[context].flags & 0x1004) != 0 && !(g_unk00ec6eb0 != -1 && context == g_unk00ec6eb0 && OBJ(object)->phase < 1) &&
        !(g_unk00ec6e40 != -1 && context == g_unk00ec6e40)) {
        return 1;
    }
    return 0;
}

struct ShootPartIndy {
    u8 pad00[0x30];
    nuvec_s position; // 0x30
    u8 pad3c[0x80 - 0x3c];
    nuvec_s velocity; // 0x80
};

i32 FUN_0085c5d0(GameObject_s *object, ShootPartIndy *part) {
    OBJ(object)->shoot_position = part->position;
    OBJ(object)->shoot_velocity = part->velocity;
    OBJ(object)->flags1a3c |= 0x1000;
    OBJ(object)->shoot_target = VehicleArea ? NULL : part;
    return 1;
}

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 unk, i32 unk2);
extern i16 g_unk00ec7b48;
extern i16 g_unk00ec7fa4;

struct CameraIndy {
    void FUN_00671ab0(nuvec_s *screen, nuvec_s *position, i32 unk, i32 unk2);
};

extern "C" CameraIndy global_camera;

// Starts aiming a gun: the cursor begins on the character.
i32 FUN_0085cab0(GameObject_s *object_) {
    ItemObjIndy *object = OBJ(object_);
    if ((FUN_0079a270(object_) & 1) == 0) {
        ItemLinkIndy *link = FUN_007a3500(object_, 1, 0, 1, 1);
        if (link == NULL) {
            return 0;
        }
        if (FUN_007ad700(object->model, link->item->type->shoot_animation)) {
            object->shoot_animation = link->item->type->shoot_animation;
        }
    }
    void *context = &object->cursor;
    FUN_007afbd0(context, g_unk00ec6f7c);
    if (FUN_007ad700(object->model, g_unk00ec7b48)) {
        object->animation = g_unk00ec7b48;
    } else if (FUN_007ad700(object->model, g_unk00ec7fa4)) {
        object->animation = g_unk00ec7fa4;
    } else {
        object->animation = object->shoot_animation;
    }
    object->timer = 0.0f;
    object->aim_flags &= ~0x200;
    global_camera.FUN_00671ab0((nuvec_s *)context, &object->centre, 0, 1);
    object->cursor.z = 1.0f;
    object->cursor_velocity = v000;
    GameAudio_PlaySfx(0xb5, &object->centre, 0, 0);
    return 1;
}

struct BoltTypeIndy { // size 0xc8
    u8 pad00[0x10];
    f32 speed; // 0x10
    f32 time;  // 0x14
    u8 pad18[0x166 - 0x18];
    u8 category; // 0x166
};

void FUN_0078ed40(i32 *rumble, i32 a, i32 b);
void FUN_007a2fb0(GameObject_s *object, i32 unk);
void SetWeaponIn(GameObject_s *object);

// Queues a shot.
void FUN_0085d680(GameObject_s *object_, i32 type, i32 shots, BoltTypeIndy *bolt) {
    ItemObjIndy *object = OBJ(object_);
    if ((object->flags48 & 0x40000) != 0 && object->player != 0xff) {
        return;
    }
    if ((object->character_data->flags10 & 0x2000) != 0) {
        FUN_0078ed40(object->pad->rumble, 1, 0);
    } else {
        FUN_0078ed40(object->pad->rumble, 2, 0);
    }
    object->shoot_type = type;
    object->flags1cf4 |= 0x20000;
    object->shots = shots;
    if (bolt != NULL) {
        object->shoot_category = bolt->category;
        FUN_007a2fb0(object_, 1);
    }
    if ((object->character_data->config->flags214 & 0x4000) != 0) {
        SetWeaponIn(object_);
    }
}

f32 FUN_00860720(GameObject_s *object);

i32 FUN_0085d730(GameObject_s *object_, GameObject_s *enemy_) {
    ItemObjIndy *object = OBJ(object_);
    ItemObjIndy *enemy = OBJ(enemy_);
    object->shoot_position = enemy->centre;
    if ((object->character_data->flags10 & 0x2000) == 0 && (object->flags48 & 1) != 0) {
        object->shoot_position.y += FUN_00860720(enemy_);
    }
    if ((u8)enemy->use_head) {
        object->shoot_position = enemy->head;
    }
    object->shoot_velocity = v000;
    object->flags1a3c |= 0x1000;
    object->shoot_target = VehicleArea ? NULL : enemy;
    object->shoot_enemy = enemy;
    if (*(u8 *)&Arcade != 0) {
        object->flags1cf4 |= 0x800000;
        object->unk1c9c = enemy;
    }
    return 1;
}

struct WORLDINFO_s;
struct GAMESYS_s;
struct Part8380;

struct BoltSysIndy {
    u8 pad00[0x18];
    void (*aim)(GameObject_s *object, nuvec_s *direction, BoltTypeIndy *bolt); // 0x18
};

struct ShootWorldIndy {
    u8 pad000[0x354];
    void *gizmos; // 0x354
};

extern WORLDINFO_s *WORLD;
extern BoltSysIndy *g_unk00ecb160;
extern i32 g_unk00ec6f78;
extern i16 g_unk00ec7c4c;
i32 FUN_00860c20(GameObject_s *object);
BoltTypeIndy *FUN_00860550(i32 type, WORLDINFO_s *world);
GameObject_s *FUN_00789ea0(GameObject_s *object, nuvec_s *position, nuvec_s *direction, f32 range, f32 range2, i32 unk, i32 unk2, i32 unk3,
                           i32 bolt, f32 unk4, i32 unk5, i32 unk6, f32 unk7);
i32 FUN_004f9080(void *gizmos, WORLDINFO_s *world, GameObject_s *object, nuvec_s *position, nuvec_s *direction, f32 range, f32 range2,
                 i32 unk, i32 unk2, i32 bolt);
Part8380 *FUN_008fafb0(GameObject_s *object, nuvec_s *position, nuvec_s *direction, f32 range, f32 range2, i32 unk, i32 bolt);
f32 FUN_007aef20(i32 character, i32 animation, f32 start, f32 end, i32 unk);
void FUN_007a9e50(void *packet, i32 animation);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 which);
void SetWeaponOut(GameObject_s *object);

// Starts a shot: looks for something in front of the character, then plays
// the animation.
void FUN_0085d820(GameObject_s *object_, i32 animation) {
    ItemObjIndy *object = OBJ(object_);
    object->flags1a3c &= ~0x1000;
    i32 bolt = FUN_00860c20(object_);
    nuvec_s direction;
    BoltTypeIndy *type = FUN_00860550(bolt, WORLD);
    g_unk00ecb160->aim(object_, &direction, type);
    f32 range = FUN_00860550(bolt, WORLD)->time * FUN_00860550(bolt, WORLD)->speed;
    f32 range_squared = range * range;
    GameObject_s *enemy = FUN_00789ea0(object_, &object->centre, &direction, range, range_squared, 0, 1, 0, bolt, 0.0f, 0, 0, 10922.0f);
    if (enemy != NULL) {
        FUN_0085d730(object_, enemy);
    } else if ((object->flags4c & 0x100) != 0) {
        if (FUN_004f9080(((ShootWorldIndy *)WORLD)->gizmos, WORLD, object_, &object->centre, &direction, range, range_squared, 1, 0,
                         bolt) == 0) {
            Part8380 *part = FUN_008fafb0(object_, &object->centre, &direction, range, range_squared, 1, bolt);
            if (part != NULL) {
                FUN_0085c5d0(object_, (ShootPartIndy *)part);
            } else {
                enemy = FUN_00789ea0(object_, &object->centre, &direction, range, range_squared, 0x200, 1, 0, bolt, 0.0f, 0, 0, 10922.0f);
                if (enemy != NULL) {
                    FUN_0085d730(object_, enemy);
                }
            }
        }
    }
    FUN_007afbd0(&object->cursor, g_unk00ec6f78);
    object->animation = animation;
    object->lock_timer = object->timer =
        FUN_007aef20(*(i16 *)((u8 *)object + 0x1ec8), object->animation, 0.0f, 0.0f, animation == -1 || animation != g_unk00ec7c4c);
    FUN_007a9e50(object->anim_packet, -1);
    ((u8 *)object)[0x1fbc] |= 0x10;
    FUN_0085d680(object_, FUN_00860c20(object_), AnimListFrame(object->model, object->animation, 1) > 1.0f ? 3 : 1, NULL);
    object->fired++;
    object->unk1838 = 0.0f;
    SetWeaponOut(object_);
}

// What the gun's cursor is on.
struct GunTargetIndy {
    void *target;
    nuvec_s position; // 0x04
    i32 kind;         // 0x10: 1 a thing to blow up, 3 an obstacle, 4 a character, 5 an item
    u8 blocked;       // 0x14: 2 when something is in the way
    i32 part;         // 0x18
};

struct ScreensIndy {
    bool FUN_005bef40();
    void FUN_005bf890(i32 screen, nuvec_s *position, nuvec_s *out);
};

struct GunManagerIndy {
    u8 pad00[0x14];
    u8 *first; // 0x14
};

struct GunObstacleKindIndy {
    u8 pad00[0x14];
    i32 state; // 0x14
};

struct GunObstacleIndy {
    u8 pad00[0xc];
    u8 *next; // 0x0c
    u8 pad10[0x4e - 0x10];
    u16 active : 1;  // 0x4e:0
    u16 visible : 1; // 0x4e:1
    u16 unk4e : 14;
    u8 pad50[0x94 - 0x50];
    nuvec_s position;          // 0x94
    GunObstacleKindIndy *kind; // 0xa0
    u8 pada4[0x118 - 0xa4];
    u32 flags118; // 0x118
    u8 pad11c[0x170 - 0x11c];
    i32 flags170; // 0x170
};

struct GunBlowupTypeIndy {
    u8 pad00[0x38];
    u64 flags; // 0x38
};

struct GunBlowupPartsIndy {
    i32 FUN_008062d0();
};

struct GunBlowupIndy {
    u8 pad00[0xc];
    u8 *next; // 0x0c
    u8 pad10[0x18 - 0x10];
    void *unk18; // 0x18
    u8 pad1c[0x4e - 0x1c];
    u16 active : 1;  // 0x4e:0
    u16 visible : 1; // 0x4e:1
    u16 unk4e : 14;
    u8 pad50[0x88 - 0x50];
    GunBlowupTypeIndy *type;   // 0x88
    GunBlowupPartsIndy *parts; // 0x8c
    nuvec_s position;          // 0x90
    u8 pad9c[0xd4 - 0x9c];
    u8 flagsd4; // 0xd4
};

struct GunItemIndy {
    u8 pad00[0xc];
    u8 *next; // 0x0c
    u8 pad10[0x4e - 0x10];
    u16 active : 1;  // 0x4e:0
    u16 visible : 1; // 0x4e:1
    u16 unk4e : 14;
    u8 pad50[0x94 - 0x50];
    nuvec_s position; // 0x94
    u8 pada0[0xa8 - 0xa0];
    ItemTypeIndy *type; // 0xa8
    u8 padac[0xda - 0xac];
    u8 flagsda; // 0xda
    u8 paddb;
    u8 flagsdc; // 0xdc
};

struct GunBoltIndy {
    u8 pad00[0x5c];
    u32 flags; // 0x5c
};

#define GIZMO(type, p) ((p) != NULL ? (type *)((p) - 0xc) : NULL)

extern i32 g_unk00ec6e5c;
extern i32 g_unk00ec6eb8;
extern i32 g_unk00ec6e60;
extern ScreensIndy g_unk00f144d0;
extern u8 g_unk0105d198; // set to leave the characters out once
extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;
extern i32 obstacle_gizmotype_id;
extern i32 blowup_gizmotype_id;
extern i32 g_unk00ec6520; // the gizmo type of the items
extern u8 g_unk00f08094;
extern i32 (*g_unk01058620)(GameObject_s *object, void *blowup);
extern i32 g_unk010585f0;
extern i32 (*g_unk0105d188)(i32 unk);
extern i32 (*g_unk0106017c)(GameObject_s *object, i32 unk);
extern i32 g_unk00ec7a2c;
extern i32 g_unk00ec7a30;
i32 FUN_00462570(GameObject_s *object);
void *FUN_007ddc00(void *gizmos, i32 type);
void NuVecSub(nuvec_s *out, nuvec_s *a, nuvec_s *b);
extern "C" i32 NewRayCastScaleYMask(nuvec_s *from, nuvec_s *delta, f32 radius, f32 scale, i32 unk, i32 unk2, i32 mask);
i32 FUN_0099e7b0(void);
i32 FUN_007d5c20(void *obstacle, nuvec_s *from, nuvec_s *delta, nuvec_s *aim, i32 surface);
i32 FUN_007f8580(void *blowup, nuvec_s *from, nuvec_s *delta, nuvec_s *aim, i32 surface);

static f32 FUN_0085c670(f32 value) {
    return value >= 0.0f ? value : -value;
}

static __forceinline void GunScreenPoint(i32 screen, nuvec_s *position, nuvec_s *out) {
    if (g_unk00f144d0.FUN_005bef40()) {
        g_unk00f144d0.FUN_005bf890(screen, position, out);
    } else {
        global_camera.FUN_00671ab0(out, position, 0, 1);
    }
}

// Finds what is nearest to the cursor on the screen: first the characters,
// then obstacles, things to blow up and items. A target must be within 0.1 of
// the screen's width and 0.2 of its height.
void *FUN_0085cc00(WORLDINFO_s *world, GameObject_s *object_, GunBoltIndy *bolt, GunTargetIndy *out) {
    ItemObjIndy *object = OBJ(object_);
    GunObstacleIndy *obstacle = NULL;
    GunBlowupIndy *blowup = NULL;
    GunItemIndy *item = NULL;
    ItemObjIndy *enemy = NULL;
    i32 look = 1;
    i32 screen = FUN_00462570(object_);
    out->target = NULL;
    out->kind = 0;
    out->part = -1;
    if (bolt == NULL) {
        return 0;
    }
    f32 best = 10000.0f;
    f32 dx;
    f32 dy;
    f32 distance;
    nuvec_s point;
    nuvec_s position;
    nuvec_s found = v000;
    out->target = NULL;
    if (g_unk0105d198) {
        g_unk0105d198 = 0;
    } else {
        ItemObjIndy *other = OBJ(Obj);
        for (i32 i = 0; i < HIGHGAMEOBJECT; i++, other = (ItemObjIndy *)((u8 *)other + 0x22d0)) {
            if ((other->flags4c & 1) == 0 || (other->flags4c & 0x2000) == 0 || other->dead != 0 || other == object ||
                ((u8 *)other)[0x218b] == 0) {
                continue;
            }
            if ((CInfo[other->context].flags & 0x8000) != 0 || (*(u32 *)((u8 *)other + 0x1d04) & 0x400) != 0) {
                continue;
            }
            CharConfigIndy *config = other->character_data->config;
            if ((*(u32 *)((u8 *)config + 0x220) & 0x800) == 0) {
                if (other->player == 0xff || (object->flags48 & 0x10004) != 0 || ((other->flags48 ^ object->flags48) & 0x10001) == 0) {
                    continue;
                }
            }
            if (other->context != -1 &&
                (other->context == g_unk00ec6e5c || other->context == g_unk00ec6eb8 || other->context == g_unk00ec6e60)) {
                continue;
            }
            i32 joint = ((i8 *)config)[0x321];
            if ((joint == 0 || ((((u8 *)other)[0x1a40] & 0x80) != 0 && (u8)FUN_007adb60(other->model, joint))) && joint != -1) {
                position = *(nuvec_s *)&other->joints[joint].m30;
            } else {
                position = other->centre;
            }
            GunScreenPoint(screen, &position, &point);
            dx = point.x - object->cursor.x;
            if (FUN_0085c670(dx) < 0.1f) {
                dy = point.y - object->cursor.y;
                if (FUN_0085c670(dy) < 0.2f) {
                    distance = dx * dx + dy * dy;
                    if (distance < best) {
                        best = distance;
                        enemy = other;
                        found = position;
                    }
                }
            }
        }
        if (enemy != NULL) {
            out->target = enemy;
            out->position = found;
            out->kind = 4;
            out->part = -1;
        }
    }

    GunManagerIndy *manager = (GunManagerIndy *)FUN_007ddc00(((ShootWorldIndy *)world)->gizmos, obstacle_gizmotype_id);
    if (manager != NULL) {
        for (GunObstacleIndy *gizmo = GIZMO(GunObstacleIndy, manager->first); gizmo != NULL; gizmo = GIZMO(GunObstacleIndy, gizmo->next)) {
            if (gizmo->active && gizmo->visible && (gizmo->flags170 & 1) == 0 && (gizmo->flags118 & 0x1800) != 0 &&
                (gizmo->kind == NULL || gizmo->kind->state != 2)) {
                GunScreenPoint(screen, &gizmo->position, &point);
                if (point.z > 0.0f) {
                    dx = point.x - object->cursor.x;
                    if (FUN_0085c670(dx) < 0.1f) {
                        dy = point.y - object->cursor.y;
                        if (FUN_0085c670(dy) < 0.2f) {
                            distance = dx * dx + dy * dy;
                            if (distance < best) {
                                best = distance;
                                obstacle = gizmo;
                            }
                        }
                    }
                }
            }
        }
        if (obstacle != NULL) {
            out->target = obstacle;
            out->position = obstacle->position;
            out->kind = 3;
            out->part = ((u32)obstacle->flags170 >> 10) | ~1;
        }
    }

    manager = (GunManagerIndy *)FUN_007ddc00(((ShootWorldIndy *)world)->gizmos, blowup_gizmotype_id);
    if (manager != NULL) {
        for (GunBlowupIndy *gizmo = GIZMO(GunBlowupIndy, manager->first); gizmo != NULL; gizmo = GIZMO(GunBlowupIndy, gizmo->next)) {
            if ((gizmo->flagsd4 & 2) != 0 || !gizmo->active || !gizmo->visible) {
                continue;
            }
            if (gizmo->unk18 == NULL && g_unk00f08094 == 0) {
                continue;
            }
            if (g_unk01058620 != NULL && g_unk01058620(object_, gizmo)) {
                continue;
            }
            u64 flags = gizmo->type->flags;
            if ((flags & 0x10100) != 0) {
                u64 has = g_unk010585f0 != 0 ? FUN_0079a270(object_) : PlayerItems_GetAllCarriedItemFlags(object_);
                if ((has & 0x400000000) == 0) {
                    continue;
                }
                if (g_unk0105d188 != NULL && g_unk0105d188(g_unk00ec7a2c) == 0) {
                    continue;
                }
            } else if ((flags & 0x100000) != 0) {
                if ((bolt->flags & 2) == 0) {
                    continue;
                }
            } else if ((flags & 0x840) == 0) {
                continue;
            }
            GunScreenPoint(screen, &gizmo->position, &point);
            if (point.z > 0.0f) {
                dx = point.x - object->cursor.x;
                if (FUN_0085c670(dx) < 0.1f) {
                    dy = point.y - object->cursor.y;
                    if (FUN_0085c670(dy) < 0.2f) {
                        distance = dx * dx + dy * dy;
                        if (distance < best) {
                            best = distance;
                            blowup = gizmo;
                        }
                    }
                }
            }
        }
        if (blowup != NULL) {
            out->target = blowup;
            out->position = blowup->position;
            out->kind = 1;
            if ((blowup->type->flags & 0x40000) != 0) {
                look = 0;
            } else {
                look = 1;
                out->part = blowup->parts != NULL ? blowup->parts->FUN_008062d0() : -1;
            }
        }
    }

    if (g_unk0106017c != NULL && g_unk0106017c(object_, g_unk00ec7a30) && g_unk00f08094 != 0) {
        manager = (GunManagerIndy *)FUN_007ddc00(((ShootWorldIndy *)world)->gizmos, g_unk00ec6520);
        if (manager != NULL) {
            for (GunItemIndy *gizmo = GIZMO(GunItemIndy, manager->first); gizmo != NULL; gizmo = GIZMO(GunItemIndy, gizmo->next)) {
                if (gizmo->visible && gizmo->active && (gizmo->flagsdc & 1) == 0 && (gizmo->flagsda & 0x20) == 0 &&
                    (gizmo->type->flags & 0x10c000000) == 0) {
                    GunScreenPoint(screen, &gizmo->position, &point);
                    if (point.z > 0.0f) {
                        dx = point.x - object->cursor.x;
                        if (FUN_0085c670(dx) < 0.1f) {
                            dy = point.y - object->cursor.y;
                            if (FUN_0085c670(dy) < 0.2f) {
                                distance = dx * dx + dy * dy;
                                if (distance < best) {
                                    best = distance;
                                    item = gizmo;
                                }
                            }
                        }
                    }
                }
            }
            if (item != NULL) {
                out->target = item;
                out->position = item->position;
                out->kind = 5;
                out->part = -1;
                look = 1;
            }
        }
    }

    // Is there a wall in the way?
    if (out->target != NULL) {
        out->blocked = 0;
        if (look) {
            nuvec_s from;
            nuvec_s to;
            nuvec_s delta;
            from.x = object->centre.x;
            from.y = (*(f32 *)((u8 *)object + 0x20e8) + object->centre.y) * 0.5;
            from.z = object->centre.z;
            NuVecSub(&to, &out->position, &from);
            delta = to;
            if (NewRayCastScaleYMask(&from, &delta, 0.0f, 1.0f, 0, 0x1f, 0xffff)) {
                if (!(out->kind == 3 && FUN_007d5c20(out->target, &from, &delta, &to, FUN_0099e7b0())) &&
                    !(out->kind == 1 && FUN_007f8580(out->target, &from, &delta, &to, FUN_0099e7b0()))) {
                    out->blocked = 2;
                }
            }
        }
    }
    return out->target;
}
