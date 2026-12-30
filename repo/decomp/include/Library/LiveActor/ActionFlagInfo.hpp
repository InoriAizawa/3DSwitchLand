#pragma once

#include "Library/Action/ActionFlagState.hpp"

namespace al { class ActionFlagInfo; }
namespace al { class ActionFlagSensorInfo; }

// What an action turns on and off: the states are those of SwitchA, SwitchB, ShowModel, CollisionParts, Collider, ClippingOff and FaceCtrl.
// 0xc bytes, as far as is known
class al::ActionFlagInfo
{
public:
    const char* mActionName; // 0
    ActionFlagState* mStates; // 4
    al::ActionFlagSensorInfo* mSensorInfos; // 8
};
