#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class SeagullNrvWait;
namespace al { class ActorInitInfo; }

// A seagull that flies along a rail.
// 0x74 bytes
class Seagull : public al::MapObjActor
{
public:
    Seagull(const sead::SafeString& name); // 0031357C
    virtual void init(const al::ActorInitInfo& info); // 003134EC v04

    sead::Vector3f mRailOffset; // 60
    f32 mMoveSpeed; // 6C
    f32 mTurnDegree; // 70
};

extern SeagullNrvWait sSeagullNrvWait;
