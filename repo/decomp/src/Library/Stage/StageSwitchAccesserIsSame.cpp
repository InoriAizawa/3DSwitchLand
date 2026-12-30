#include "Library/Stage/StageSwitchAccesser.hpp"

bool al::StageSwitchAccesser::isSameSwitch(al::StageSwitchAccesser* other)
{
    return other && mSwitchId == other->mSwitchId ? 1 : 0;
}
