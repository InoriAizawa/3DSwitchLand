#pragma once

#include "Item/KinokoOneUp.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }

// 0x7c bytes
class KinokoOneUpFast : public KinokoOneUp
{
public:
    KinokoOneUpFast(const sead::SafeString& name); // 0015EA58
    virtual void init(const al::ActorInitInfo& info); // 0025F238 v04

};
