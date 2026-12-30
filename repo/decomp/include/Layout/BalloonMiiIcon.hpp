#pragma once

#include "Library/Layout/LayoutActor.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class LayoutInitInfo; }
namespace cfl { class StoreData; }

// The face of who sent the mystery box or the present, in a balloon above the course.
// 0x54 bytes
class BalloonMiiIcon : public al::LayoutActor
{
public:
    BalloonMiiIcon(const al::LayoutInitInfo& info, cfl::StoreData* miiData, s32 starNum, bool isEmitEffect, const sead::Vector3f& targetTrans); // 00315AF4
    void setFadeRate(f32 rate); // 0025698C
    void emitStarEffect(s32 starNum); // 002CF8FC
    void setOffset(const sead::Vector3f& offset); // 00315A70

    cfl::StoreData* mMiiData; // 30
    s32 mStarNum; // 34
    bool mIsEmitEffect; // 38
    u8 unk39[0x3];
    sead::Vector3f mTargetTrans; // 3C
    sead::Vector3f mOffset; // 48
};
