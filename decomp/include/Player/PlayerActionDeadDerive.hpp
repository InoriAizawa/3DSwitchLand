#pragma once

#include "System/RuntimeTypeInfo.hpp"

// sead::RuntimeTypeInfo::Derive<PlayerActionDead>: the type of a class whose parent is PlayerActionDead.
// 0x4 bytes, as far as is known
class PlayerActionDeadDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039D514, v00

};
