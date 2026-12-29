#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class AudioPlayerBaseDerive; }

// sead::RuntimeTypeInfo::Derive<sead::AudioPlayerBase>: the type of a class whose parent is sead::AudioPlayerBase.
// 0x4 bytes, as far as is known
class sead::AudioPlayerBaseDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039D928, v00

};
