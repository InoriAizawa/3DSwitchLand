#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class HitSensor; }

// 0x94 bytes
class NeedleBarParts : public al::MapObjActor
{
public:
    NeedleBarParts(const sead::SafeString& name); // 00267308
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 0031FFA8 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 0031FEC4 v34
    void updateMtx(const sead::Matrix34f& baseMtx); // 0031FF64
    void setLocalMtx(const sead::Matrix34f& localMtx); // 0031FFA0
    void initParts(const al::ActorInitInfo& info, const char* archiveName); // 0031FFD8

    sead::Matrix34f mLocalMtx; // 60
    bool mIsBroken; // 90
    u8 unk91[0x3];
};
