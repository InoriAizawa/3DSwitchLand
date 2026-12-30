#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class TaskBaseDerive; }

// sead::RuntimeTypeInfo::Derive<sead::TaskBase>: the type of a class whose parent is sead::TaskBase.
// 0x4 bytes, as far as is known
class sead::TaskBaseDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039DFF4, v00

};
