#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }

// A step that appears and disappears with its switch.
// 0x60 bytes
class AppearStep : public al::MapObjActor
{
public:
    AppearStep(const sead::SafeString& a1); // 00117710
    virtual void init(const al::ActorInitInfo& info); // 0011765C v04
    void startAppear(); // 001175A4
    void startDisappear(); // 00117608

};
