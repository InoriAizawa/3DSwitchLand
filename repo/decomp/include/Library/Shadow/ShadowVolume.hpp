#pragma once

#include "Library/Shadow/ShadowMaskBase.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_C_003D6C48_64;
struct S_C_003D6C48_78;
struct S_C_003D6C48_78_0;
namespace al { class ActorInitInfo; }
namespace al { class ShadowMaskInfo; }
namespace al { class ShadowVolume; }

// 0x70 bytes, as far as is known
struct S_C_003D6C48_78_0
{
    u8 unk0[0x6c];
    s32 unk6C; // 6C
};

// 0x30 bytes, as far as is known
struct S_C_003D6C48_64
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_C_003D6C48_78
{
    S_C_003D6C48_78_0* unk0; // 0
};

// A shadow drawn as a volume: a model of the shape that is asked for darkens the ground inside it.
// 0xc4 bytes, as far as is known
class al::ShadowVolume : public al::ShadowMaskBase
{
public:
    ShadowVolume(const char* name) : al::ShadowMaskBase(name) {}
    virtual void control(); // 001D98EC v4C
    virtual void initShadowMask(const al::ActorInitInfo& info, const char* executorName); // 001D9788 v60
    virtual void updateShadowMask(); // 001D9794 v68
    virtual void calcShadowDirection(sead::Vector3f* direction, const sead::Vector3f& position); // 00334688 v6C
    void initShadowVolume(const al::ShadowMaskInfo& info, const al::ActorInitInfo& initInfo); // 001D97A0
    void initModel(const al::ActorInitInfo& info, const char* archivePath); // 001E7EC8

};
