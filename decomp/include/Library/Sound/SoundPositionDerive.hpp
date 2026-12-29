#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace al { class SoundPositionDerive; }

// sead::RuntimeTypeInfo::Derive<al::SoundPosition>: the type of a class whose parent is al::SoundPosition.
// 0x4 bytes, as far as is known
class al::SoundPositionDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039D5FC, v00

};
