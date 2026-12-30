#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class TextureCtrDerive; }

// sead::RuntimeTypeInfo::Derive<sead::TextureCtr>: the type of a class whose parent is sead::TextureCtr.
// 0x4 bytes, as far as is known
class sead::TextureCtrDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039D8B4, v00

};
