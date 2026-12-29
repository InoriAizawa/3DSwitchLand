#pragma once

#include "Item/KinokoSuper.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }

// 0x6c bytes
class KinokoSuperFast : public KinokoSuper
{
public:
    KinokoSuperFast(const sead::SafeString& name); // 0015EAC4
    virtual void init(const al::ActorInitInfo& info); // 0015EAAC v04

};
