#pragma once

#include "Library/LiveActor/PartsModel.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class SnowCoverNrvWait;
namespace al { class HitSensor; }

// 0x88 bytes
class SnowCover : public al::PartsModel
{
public:
    SnowCover(const sead::SafeString& name); // 0027EDA4
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001542E8 v34

};

extern SnowCoverNrvWait sSnowCoverNrvWait;
