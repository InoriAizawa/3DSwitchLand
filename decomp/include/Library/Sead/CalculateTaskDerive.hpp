#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class CalculateTaskDerive; }

// sead::RuntimeTypeInfo::Derive<sead::CalculateTask>: the type of a class whose parent is sead::CalculateTask.
// 0x4 bytes, as far as is known
class sead::CalculateTaskDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039D99C, v00

};
