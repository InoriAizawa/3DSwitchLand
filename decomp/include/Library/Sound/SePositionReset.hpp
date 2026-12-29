#pragma once

#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001C21AC;
struct S_001D9D74_8;
struct S_001D9D74_8_0;
struct S_001D9D74_8_0_0_0;
namespace al { class JointMtxFinder; }
namespace al { class SeEmitterHolder; }
namespace al { class SeEmitterSourceFactory; }
namespace al { class SoundEmitter; }

// 0xc bytes, as far as is known
class al::SeEmitterHolder
{
public:
    SeEmitterHolder(const sead::SafeString& name, sead::PtrArrayImpl* emitterInfos, al::JointMtxFinder* jointMtxFinder, S_001C21AC* source, al::SeEmitterSourceFactory* sourceFactory); // 001D9DF0
    void update(); // 001D9DB8
    void resetPosition(); // 001D9D74

    sead::PtrArrayImpl mEmitters; // 0
};

// 0x4 bytes, as far as is known
struct S_001D9D74_8
{
    S_001D9D74_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D9D74_8_0
{
    al::SoundEmitter* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_001D9D74_8_0_0_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};
