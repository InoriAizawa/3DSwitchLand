#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class HitSensor; }

// A part whose hits its parent answers.
// 0x68 bytes
class ChildHitActor : public al::LiveActor
{
public:
    ChildHitActor(const char* name, al::LiveActor* parentActor); // 001D1170
    virtual void attackSensor(al::HitSensor* self, al::HitSensor* other); // 001D1150 v30
    virtual bool receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self); // 001D112C v34

    al::LiveActor* mParentActor; // 60
    bool mIsValidAttack; // 64
    bool mIsValidReceive; // 65
    u8 unk66[0x2];
};
