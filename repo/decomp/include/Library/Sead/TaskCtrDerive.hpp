#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class TaskCtrDerive; }

// sead::RuntimeTypeInfo::Derive<sead::TaskCtr>: the type of a class whose parent is sead::TaskCtr.
// 0x4 bytes, as far as is known
class sead::TaskCtrDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039DBE0, v00

};
