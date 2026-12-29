#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class JointChain; }
namespace al { class JointChainDelegate; }

// 0x10 bytes, as far as is known
class al::JointChainDelegate
{
public:
    JointChainDelegate(al::JointChain* object, bool (al::JointChain::*function)(sead::Matrix34f*, s32)) : mObject(object) { *(bool (al::JointChain::**)(sead::Matrix34f*, s32))&mFunction = function; }
    virtual bool invoke(sead::Matrix34f* mtx, s32 jointIndex); // 00399444 v00

    al::JointChain* mObject; // 4
    s32 mFunction; // 8
    s32 mFunctionAdjustment; // C
};
