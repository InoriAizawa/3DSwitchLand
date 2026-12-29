#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class TaskParameterDerive; }

// sead::RuntimeTypeInfo::Derive<sead::TaskParameter>: the type of a class whose parent is sead::TaskParameter.
// 0x4 bytes, as far as is known
class sead::TaskParameterDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039DAF8, v00

};
