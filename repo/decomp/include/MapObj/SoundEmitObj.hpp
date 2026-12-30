#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }

// 0x94 bytes
class SoundEmitObj : public al::MapObjActor
{
public:
    SoundEmitObj(const sead::SafeString& name); // 0013E514
    virtual void init(const al::ActorInitInfo& info); // 0013E3E8 v04
    void appearByStageSwitch(); // 0013E350

    sead::Matrix34f mBaseMtx; // 60
    bool mIsPlayOnce; // 90
    u8 unk91; // 91
    u8 unk92[0x2];
};
