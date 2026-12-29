#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }
namespace al { class LiveActorGroup; }

// 0x70 bytes
class FugumannenGenerator : public al::MapObjActor
{
public:
    FugumannenGenerator(const sead::SafeString& name); // 0018D354
    virtual void init(const al::ActorInitInfo& info); // 0018D0AC v04
    void stopBySwitch(); // 0018D07C
    void startBySwitch(); // 0018D320
    void appearPopCoin(al::LiveActor* fugumannen); // 0018D00C
    void appearCountUpCoin(al::LiveActor* fugumannen); // 0018D044

    al::LiveActorGroup* mFugumannenGroup; // 60
    s32 mGenerateInterval; // 64
    f32 mMoveSpeed; // 68
    s32 mCoinAppearNum; // 6C
};
