#pragma once

#include "Library/Sead/TaskParameter.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class ControllerMgrParameter; }

// 0x8 bytes, as far as is known
class sead::ControllerMgrParameter : public sead::TaskParameter
{
public:
    SEAD_RTTI_OVERRIDE(sead::ControllerMgrParameter, sead::TaskParameter);
    s32 mControllerNum; // 4
};
