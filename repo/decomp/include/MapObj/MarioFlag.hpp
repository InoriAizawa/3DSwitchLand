#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// The player's flag at the goal, which goes up as far as the player's height on the pole.
// 0x88 bytes
class MarioFlag : public al::MapObjActor
{
public:
    MarioFlag(const sead::SafeString& name); // 0031FE5C
    virtual void init(const al::ActorInitInfo& info); // 0031FB0C v04
    void disappear(); // 0031FD84
    void startUp(); // 0031FC2C
    void stop(bool isGolden); // 0031FA44
    void appearCleared(const sead::Vector3f& poleTrans); // 0031F964
    void appearAtGoal(const sead::Vector3f& poleTrans, f32 grabHeight, f32 speedY); // 0031FC38

    sead::Vector3f mPoleTrans; // 60
    f32 mVelocityY; // 6C
    bool mIsSuper; // 70
    u8 unk71[0x3];
    f32 mMinHeight; // 74
    f32 mMaxHeight; // 78
    sead::Vector3f mEffectTrans; // 7C
};
