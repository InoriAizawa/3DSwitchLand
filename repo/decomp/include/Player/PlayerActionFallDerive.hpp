#pragma once

#include "System/RuntimeTypeInfo.hpp"

// sead::RuntimeTypeInfo::Derive<PlayerActionFall>: the type of a class whose parent is PlayerActionFall.
// 0x4 bytes, as far as is known
class PlayerActionFallDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039D344, v00

};
