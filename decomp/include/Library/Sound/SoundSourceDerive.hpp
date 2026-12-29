#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace al { class SoundSourceDerive; }

// sead::RuntimeTypeInfo::Derive<al::SoundSource>: the type of a class whose parent is al::SoundSource.
// 0x4 bytes, as far as is known
class al::SoundSourceDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039D758, v00

};
