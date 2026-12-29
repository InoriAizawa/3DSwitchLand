#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ItemStateScale;
class ItemStateScaleParam;

// 0x24 bytes, as far as is known
class ItemStateScaleParam
{
public:
    ItemStateScaleParam(); // 0025C0CC

    f32 mSpring; // 0
    f32 mDamping; // 4
    f32 mScaleMin; // 8
    f32 mScaleMax; // C
    f32 mReactionVelocity; // 10
    f32 mReactionSpring; // 14
    f32 mReactionDamping; // 18
    s32 mAppearSteps; // 1C
    f32 mAppearScaleStart; // 20
};

// 0x1c bytes
class ItemStateScale : public al::NerveExecutor
{
public:
    ItemStateScale(ItemStateScaleParam* param); // 0025C03C
    bool isReaction(s32 step); // 003350F0
    void startReaction(); // 0025C12C
    void updateSpring(f32 spring, f32 damping); // 001DBB7C
    bool tryEndSpring(); // 001DBC08
    void update(); // 0025C038

    ItemStateScaleParam* mParam; // 8
    sead::Vector3f mScale; // C
    f32 mVelocityY; // 18
};
