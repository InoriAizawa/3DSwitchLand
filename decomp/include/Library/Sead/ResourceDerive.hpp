#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class ResourceDerive; }

// sead::RuntimeTypeInfo::Derive<sead::Resource>: the type of a class whose parent is sead::Resource.
// 0x4 bytes, as far as is known
class sead::ResourceDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039DF80, v00

};
