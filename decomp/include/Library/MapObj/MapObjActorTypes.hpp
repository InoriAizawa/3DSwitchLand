#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class MapObjActor; }

// 0x60 bytes
class al::MapObjActor : public al::LiveActor
{
public:
    MapObjActor(const sead::SafeString& a1); // 00280420
    s32 func_0018BC34(); // 0018BC34

};
