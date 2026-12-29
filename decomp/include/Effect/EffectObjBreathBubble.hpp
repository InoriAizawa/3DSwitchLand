#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class EffectObjBreathBubbleNrvBubble;
namespace al { class ActorInitInfo; }
namespace al { class AreaObj; }

// A bubble of the player's breath: rises to the surface and leaves a ripple there.
// 0x7c bytes
class EffectObjBreathBubble : public al::MapObjActor
{
public:
    EffectObjBreathBubble(const sead::SafeString& name); // 0019C4B4
    virtual void init(const al::ActorInitInfo& info); // 0019C11C v04
    virtual void makeActorAppeared(); // 0019C0FC v10
    void exeBubble(); // 0019C1B4
    void exeRipple(); // 0019C38C

    u8 unk60[0xc];
    sead::Vector3f mEffectPos; // 6C
    al::AreaObj* mWaterArea; // 78
};

extern EffectObjBreathBubbleNrvBubble sEffectObjBreathBubbleNrvBubble;
