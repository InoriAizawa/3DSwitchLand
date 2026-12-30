#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class SoundArchiveDerive; }

// sead::RuntimeTypeInfo::Derive<sead::SoundArchive>: the type of a class whose parent is sead::SoundArchive.
// 0x4 bytes, as far as is known
class sead::SoundArchiveDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039DE98, v00

};
