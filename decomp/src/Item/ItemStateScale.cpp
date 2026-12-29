#include "Item/ItemStateScale.hpp"

#include "Library/Nerve/ItemStateScaleNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"

ItemStateScale::ItemStateScale(ItemStateScaleParam* param)
{
    mParam = param;
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
    mVelocityY = 0.0f;
    if (!mParam) mParam = &sItemStateScaleParam;
    initNerve(&sItemStateScaleNrvWait, 0);
}
