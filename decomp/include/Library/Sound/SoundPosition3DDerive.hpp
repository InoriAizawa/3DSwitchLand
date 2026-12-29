#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace al { class SoundPosition3DDerive; }

// sead::RuntimeTypeInfo::Derive<al::SoundPosition3D>: the type of a class whose parent is al::SoundPosition3D.
// 0x4 bytes, as far as is known
class al::SoundPosition3DDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039D670, v00

};
