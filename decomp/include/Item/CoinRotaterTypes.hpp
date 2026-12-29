#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// Turns all coins of a stage together.
// 0xcc bytes
class CoinRotater : public al::LiveActor, public al::ISceneObj
{
public:
    CoinRotater(); // 0012B7E0
    virtual void movement(); // 0012B72C v1C
    virtual void initAfterPlacementSceneObj(const al::ActorInitInfo& info); // v60

    f32 mAngleFast; // 64
    sead::Matrix34f mMtxFast; // 68
    f32 mAngleSlow; // 98
    sead::Matrix34f mMtxSlow; // 9C
};
