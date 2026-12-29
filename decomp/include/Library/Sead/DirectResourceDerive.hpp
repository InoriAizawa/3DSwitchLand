#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class DirectResourceDerive; }

// sead::RuntimeTypeInfo::Derive<sead::DirectResource>: the type of a class whose parent is sead::DirectResource.
// 0x4 bytes, as far as is known
class sead::DirectResourceDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039DB6C, v00

};
