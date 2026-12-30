#pragma once

#include "Item/KinokoPoison.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }

// 0x6c bytes
class KinokoPoisonFast : public KinokoPoison
{
public:
    KinokoPoisonFast(const sead::SafeString& name); // 0016CF50
    virtual void init(const al::ActorInitInfo& info); // 0016CF38 v04

};
