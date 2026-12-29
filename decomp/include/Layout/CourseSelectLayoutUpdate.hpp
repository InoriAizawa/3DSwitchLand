#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class CourseSelectCourse;
struct S_00149BF8_0;
struct S_00149BF8_0_0;
struct S_00149BF8_10;
struct S_00149BF8_14;
struct S_00149BF8_20;
struct S_00149BF8_24_C;
struct S_00149BF8_24_C_0;
struct S_00149BF8_7C;
struct S_00149BF8_8;
struct S_00149BF8_88;
namespace al { class ActorInitInfo; }
namespace al { class ByamlIter; }
namespace al { class LiveActor; }
namespace al { class MapLight; }
namespace al { class ShadowKeeper; }
namespace al { class ShadowMask; }

// 0x4 bytes, as far as is known
struct S_00149BF8_20
{
    al::MapLight* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_00149BF8_24_C_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_00149BF8_8
{
    S_00149BF8_24_C* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00149BF8_0
{
    S_00149BF8_0_0* unk0; // 0
};

// 0xa0 bytes, as far as is known
struct S_00149BF8_0_0
{
    u8 unk0[0x64];
    s32 unk64; // 64
    sead::Vector3f* unk68; // 68
    u8 unk6C[0x10];
    s32 unk7C; // 7C
    s32 unk80; // 80
    s32 unk84; // 84
    u8 unk88[0x18];
};

// 0x60 bytes, as far as is known
struct S_00149BF8_14
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    f32 unk4C; // 4C
    s32 unk50; // 50
    s32 unk54; // 54
    s32 unk58; // 58
    u8 unk5C; // 5C
    u8 unk5D[0x3];
};

// 0x4 bytes, as far as is known
struct S_00149BF8_7C
{
    CourseSelectCourse* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00149BF8_88
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00149BF8_24_C
{
    S_00149BF8_24_C_0* unk0; // 0
};

// 0x128 bytes, as far as is known
struct S_00149BF8_10
{
    u8 unk0[0x4];
    s32 unk4; // 4
    S_00149BF8_14 unk8; // 8
    S_00149BF8_14 unk68; // 68
    S_00149BF8_14 unkC8; // C8
};

// 0x14 bytes, as far as is known
class al::ShadowKeeper
{
public:
    ShadowKeeper(); // 001C217C
    bool isExistShadow(); // 001C0F90
    void update(); // 001C0FAC
    void init(al::LiveActor* actor, const al::ActorInitInfo& info, const al::ByamlIter& iter); // 001C105C
    void show(); // 001C1FD8
    void allocBuffer(s32 maxShadowNum); // 001C1020
    void add(al::ShadowMask* shadow); // 001C213C
    al::ShadowMask* findShadow(const char* shadowName); // 0024CC94

    al::ShadowMask** mShadows; // 0
    s32 mMaxShadowNum; // 4
    s32 mFirstIndex; // 8
    s32 mShadowNum; // C
    bool mIsHidden; // 10
    u8 unk11[0x3];
};
