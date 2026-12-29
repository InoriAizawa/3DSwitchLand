#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }
namespace al { class LiveActorGroup; }

// A row of ladybugs on a rail that all turn when one of them reaches its end.
// 0x84 bytes
class TentenGenerator : public al::MapObjActor
{
public:
    TentenGenerator(const sead::SafeString& name); // 00167434
    virtual void init(const al::ActorInitInfo& info); // 00166F40 v04
    virtual void startClipped(); // 0027954C v28
    virtual void endClipped(); // 00279780 v2C
    s32 getTentenNum(); // 00166F34
    al::LiveActor* getTenten(s32 index); // 00167424

    al::LiveActorGroup* mTentenGroup; // 60
    s32 mTentenNum; // 64
    f32 mDistance; // 68
    f32 mSpeed; // 6C
    sead::Vector3f mClippingCenter; // 70
    s32 mColorOffset; // 7C
    s32 mOneUpType; // 80
};
