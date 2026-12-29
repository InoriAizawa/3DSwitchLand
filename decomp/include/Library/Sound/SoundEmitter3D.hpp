#pragma once

#include "Library/Sound/SoundEmitter.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00244DEC_0;
struct S_C_003D6394_C_0;
namespace al { class SoundEmitter3D; }
namespace al { class SoundPosition3D; }
namespace sead { class Audio3DActor; }
namespace sead { class SoundHandle; }

// 0x40 bytes, as far as is known
struct S_C_003D6394_C_0
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
};

// 0x14 bytes, as far as is known
struct S_00244DEC_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// A sound that is heard from the point of its shape (point, line, ring, sphere, rectangle) that is nearest to the listener.
// 0x18 bytes, as far as is known
class al::SoundEmitter3D : public al::SoundEmitter
{
public:
    SoundEmitter3D(const sead::SafeString& name, al::SoundPosition3D* position); // 00244DEC
    virtual void init(); // 001C7CD0 v00
    virtual void update(); // 001C7BFC v04
    virtual bool startSound(sead::SoundHandle* handle, u32 soundId, void* startInfo); // 001C7BE4 v08
    virtual s32 getPriority(); // 0033161C v10
    virtual void resetPosition(); // 001C7CC0 v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual void initShape() = 0; // v20
    virtual void updateShape() = 0; // v24
    virtual sead::Vector3f* calcEmitPosition(const sead::Vector3f& listenerPosition) = 0; // v28
    void updateEmitPosition(); // 001C7C00
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C

    sead::Audio3DActor* mActor; // C
    al::SoundPosition3D* mPosition; // 10
    s32 mPriority; // 14
};

s32 func_001B8820(); // 001B8820
namespace al { sead::Vector3f* getSoundListenerPosition(); } // 001E0E90

extern f32 sMaxEmitDistanceSq;
extern f32 sEmitPriorityRate;
