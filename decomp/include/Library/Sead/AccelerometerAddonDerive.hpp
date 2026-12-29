#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class AccelerometerAddonDerive; }

// sead::RuntimeTypeInfo::Derive<sead::AccelerometerAddon>: the type of a class whose parent is sead::AccelerometerAddon.
// 0x4 bytes, as far as is known
class sead::AccelerometerAddonDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039DDB0, v00

};
