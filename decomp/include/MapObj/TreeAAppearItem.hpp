#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_002CFAF4;
class TreeAPlayerBinderNrvHandStandStart;
namespace al { class LiveActor; }
namespace al { class NerveKeeper; }

// 0x58 bytes, as far as is known
struct S_002CFAF4
{
    u8 unk0[0x10];
    sead::Vector3f unk10; // 10
    sead::Vector3f unk1C; // 1C
    sead::Matrix34f unk28; // 28
};

// 0x4 bytes, as far as is known
class TreeAPlayerBinderNrvHandStandStart : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 00364C70 v00

};

namespace rp { void appearItemPoisonPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 002CFAF4
namespace rp { void appearItemPatapataWingPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 002CFB34
namespace rp { void appearItemKinokoSuperOrFireFlowerPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 002D1768
namespace rp { void appearItemKinokoSuperOrBoomerangFlowerPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 002D1BE8
