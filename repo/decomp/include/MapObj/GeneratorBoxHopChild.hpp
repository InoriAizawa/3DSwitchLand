#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }

// 0x6c bytes
class GeneratorBoxHopChild : public al::MapObjActor
{
public:
    GeneratorBoxHopChild(const sead::SafeString& name); // 00195928
    virtual void init(const al::ActorInitInfo& info); // 00195878 v04
    void startTimeUp(); // 00195810
    void startDisappear(); // 00195820
    void startAppear(const sead::Vector3f& startTrans); // 0019582C

    sead::Vector3f mInitTrans; // 60
};
