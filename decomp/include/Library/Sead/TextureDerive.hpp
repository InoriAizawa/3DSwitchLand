#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class TextureDerive; }

// sead::RuntimeTypeInfo::Derive<sead::Texture>: the type of a class whose parent is sead::Texture.
// 0x4 bytes, as far as is known
class sead::TextureDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039DF0C, v00

};
