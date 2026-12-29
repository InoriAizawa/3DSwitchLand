#pragma once

#include "System/RuntimeTypeInfo.hpp"

// sead::RuntimeTypeInfo::Derive<PlayerAction>: the type of a class whose parent is PlayerAction.
// 0x4 bytes, as far as is known
class PlayerActionDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039D2D0, v00

};
