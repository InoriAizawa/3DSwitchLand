#pragma once

#include "System/RuntimeTypeInfo.hpp"

// sead::RuntimeTypeInfo::Derive<PlayerActionAir>: the type of a class whose parent is PlayerActionAir.
// 0x4 bytes, as far as is known
class PlayerActionAirDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039D42C, v00

};
