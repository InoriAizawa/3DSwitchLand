#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00143E4C_0;
struct S_001BF0AC_0;
struct S_C_003CFECC_64;
class SoundEmitAreaHolder;
namespace al { class ActorInitInfo; }
namespace al { class AreaObjGroup; }
namespace al { class IUseAudioKeeper; }

// 0x10 bytes, as far as is known
struct S_00143E4C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0xc bytes, as far as is known
struct S_001BF0AC_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_C_003CFECC_64
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// Starts and stops the sounds of the areas as the player goes in and out.
// 0x68 bytes
class SoundEmitAreaHolder : public al::LiveActor, public al::ISceneObj
{
public:
    SoundEmitAreaHolder(); // 001A0548
    virtual void movement(); // 001A04B4 v1C
    virtual void initAfterPlacementSceneObj(const al::ActorInitInfo& info); // v60

    al::AreaObjGroup* mAreaGroup; // 64
};

namespace al { void stopSeByAction(al::IUseAudioKeeper* user, const sead::SafeString& actionName, s32 fadeFrames); } // 001BF0AC
