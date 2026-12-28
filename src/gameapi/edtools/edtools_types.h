#pragma once

#include "../../nu2api/nucore/common.h"
#include <string.h>

struct VuMtx;
struct VuVec;
union variptr_u;
typedef union variptr_u VARIPTR;

struct MemoryBuffer { // size 0x10

    MemoryBuffer() {
        position = NULL;
        end = NULL;
    }

    MemoryBuffer(VARIPTR *begin, VARIPTR *finish) {
        position = begin;
        end = finish;
        used = 0;
        remaining = finish->addr - begin->addr;
    }

    void Set(VARIPTR *begin, VARIPTR *finish) {
        position = begin;
        end = finish;
        used = 0;
        remaining = end->addr - position->addr;
    }

    VARIPTR *position; // 0x0
    VARIPTR *end;      // 0x4
    u32 used;          // 0x8
    u32 remaining;     // 0xc

    VARIPTR *GetPosition();
    VARIPTR *GetEnd();
    u32 GetRemaining();

    void *Allocate(u32 size) {
        void *allocation = NULL;
        if (size < end->addr - position->addr) {
            position->addr = (position->addr + 15) & ~15;
            allocation = position->void_ptr;
            position->addr += size;
            memset(allocation, 0, size);
            used += size;
            remaining -= size;
        }
        return allocation;
    }

    void *Allocate(u32 size, u32 alignment, i32 clear) {
        void *allocation = NULL;
        if (size < end->addr - position->addr) {
            position->addr = (position->addr + alignment - 1) & ~(alignment - 1);
            allocation = position->void_ptr;
            position->addr += size;
            if (clear) {
                memset(allocation, 0, size);
            }
            used += size;
            remaining -= size;
        }
        return allocation;
    }
};

class EdStream { // size 0x24
  public:
    EdStream();
    EdStream(MemoryBuffer *buffer);
    EdStream(MemoryBuffer *buffer, MemoryBuffer *secondary);

    virtual ~EdStream() {
    }

    virtual i32 Eat(i32, i32) = 0;
    virtual i32 SerialiseBuffer(void *data, i32 size, i32 count) = 0;
    /* MSVC lays overloaded virtuals out in reverse declaration order, so
     * SerialiseString(char *, i32) lands in slot 5 (+0x14). */
    virtual i32 SerialiseString(char *text, i32 count) = 0;
    virtual i32 SerialiseString(char **text) = 0;
    virtual i32 SerialiseString(char **text, i32 count) = 0;
    virtual char const *BeginBlock(char const *name) = 0;
    virtual void EndBlock() = 0;
    i32 SerialiseU8(u8 &value);
    i32 SerialiseI32(i32 &value);

    i32 GetMode();
    void SetLayer(i32 value);
    i32 SerialiseInt32(i32 &value);
    i32 SerialiseByte(u8 &value);

    i32 version;                    // 0x04
    i32 mode;                       // 0x08
    i32 swap_endianness;            // 0x0c
    i32 led_file;                   // 0x10
    i32 layer;                      // 0x14
    MemoryBuffer *memory_buffer;    // 0x18
    MemoryBuffer *secondary_buffer; // 0x1c
    i32 flags;                      // 0x20
};

struct EdString { // size 0x4
    char *data;   // 0x0

    EdString() : data(NULL) {
    }

    void Set(const char *value);
    ~EdString();
    i32 RoundedCapacity(i32 size);
    char *GetText();
};

extern char Placeable_CurrentLedFile;

class Placeable { // size 0x18
  public:
    i16 scene_id;    // 0x04
    u8 led_file;     // 0x06
    i32 attributes;  // 0x08
    EdString name;   // 0x0c
    EdString params; // 0x10
    u32 reserved_14; // 0x14

    Placeable() : scene_id(0), led_file((u8)Placeable_CurrentLedFile), attributes(0), reserved_14(0) {
    }

    // The order of Indy 2's table (0x00d1f34c); the unk_ ones have no name yet.
    virtual void GetInitialTransform(struct VuMtx *out) const;
    virtual void SetInitialTransform(const struct VuMtx *matrix);
    virtual void SetCurrentTransform(const struct VuMtx *matrix);
    virtual void unk_vf0c(i32 value);
    virtual i32 unk_vf10() const;
    virtual const char *GetName() const;
    virtual i32 unk_vf18();
    virtual void unk_vf1c(i32 value);
    virtual i32 unk_vf20();
    virtual void unk_vf24(i32 value);
    virtual void unk_vf28(i8 value);
    virtual i32 unk_vf2c();
    virtual ~Placeable();
    virtual void unk_vf34(i8 value);
    virtual i8 unk_vf38();
    virtual i32 unk_vf3c(i32, i32);
    virtual void unk_vf40();
    virtual void unk_vf44();
    virtual void SetName(const char *value);
    virtual f32 GetRadius() const;
    virtual void GetInitialPosition(struct VuVec *out) const;
    virtual void SetInitialPosition(const struct VuVec *position);
    virtual void Render(const struct VuMtx *matrix) const;
    // lb1's, not found in the table
    virtual Placeable *Clone(i32) const;
    virtual void Reset();
    virtual void GetCurrentTransform(struct VuMtx *out) const;
    virtual void GetCurrentPosition(struct VuVec *out) const;
    virtual void SetCurrentPosition(const struct VuVec *position);

    i32 GetSceneId();
    i32 GetAttributes();
    void SetAttributes(i32 value);
    char *GetParams();
    void SetParams(const char *value);
};
