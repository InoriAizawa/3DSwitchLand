#pragma once

#include "Library/Nw/LinkListNode.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_002BB924_;
struct S_002DA920_1C;
namespace nw { namespace snd { class Sound3DListener; } }
namespace nw { namespace snd { class Sound3DManager; } }
namespace sead { class Audio3DListenerParam; }
namespace sead { class Audio3DMgr; }
namespace sead { class AudioDataMgr; }
namespace sead { class AudioMgr; }

// 0xb8 bytes, as far as is known
struct S_002DA920_1C
{
    s32* unk0; // 0
    u8 unk4[0xb0];
    sead::AudioDataMgr* unkB4; // B4
};

// From where the sounds of a Sound3DManager are heard.
// 0x6c bytes, as far as is known
class nw::snd::Sound3DListener
{
public:
    Sound3DListener(); // 002BBA24
    void setMatrix(const sead::Matrix34f& matrix); // 002BB924
    void resetMatrix(); // 002BB868

    sead::Matrix34f mMatrix; // 0
    sead::Vector3f mPosition; // 30
    sead::Vector3f mVelocity; // 3C
    f32 mInteriorSize; // 48
    f32 mMaxVolumeDistance; // 4C
    f32 mUnitDistance; // 50
    s32 unk54; // 54
    f32 mUnitBiquadFilterValue; // 58
    f32 mMaxBiquadFilterValue; // 5C
    bool mIsVelocitySkipped; // 60
    u8 unk61[0x3];
    nw::ut::internal::LinkListNode mLink; // 64
};

// 0x30 bytes, as far as is known
struct S_002BB924_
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
};

// The manager of sounds with a place: nw's 3D manager and listener.
// 0x18 bytes
class sead::Audio3DMgr
{
public:
    Audio3DMgr(); // 002DAA94
    virtual sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfo(); // v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void initialize(sead::AudioMgr* audioMgr, sead::Heap* heap); // 002DA920 v0C
    virtual void finalize(); // 002DAA68 v10
    virtual void calc(); // 002DDC24 v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual s32 vf24(); // 0036E4BC v24
    void setListenerParam(const sead::Audio3DListenerParam& param); // 002BB8C4
    void setSonicVelocity(f32 velocity); // 002DAA1C

    s32 unk4; // 4
    s32 unk8; // 8
    nw::snd::Sound3DManager* mManager; // C
    nw::snd::Sound3DListener* mListener; // 10
    void* mBuffer; // 14
};

namespace al { void setSoundListenerMatrix(sead::Matrix34f* matrix); } // 002DAA28
namespace al { void resetSoundListenerMatrix(); } // 002DAA4C
