#pragma once

#include "System/RuntimeTypeInfo.hpp"

// sead::RuntimeTypeInfo::Derive<PlayerActionJump>: the type of a class whose parent is PlayerActionJump.
// 0x4 bytes, as far as is known
class PlayerActionJumpDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039D3B8, v00

};
