#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace al { class SoundPosition3DMtxDerive; }

// sead::RuntimeTypeInfo::Derive<al::SoundPosition3DMtx>: the type of a class whose parent is al::SoundPosition3DMtx.
// 0x4 bytes, as far as is known
class al::SoundPosition3DMtxDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039D6E4, v00

};
