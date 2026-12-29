#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class ArchiveResDerive; }

// sead::RuntimeTypeInfo::Derive<sead::ArchiveRes>: the type of a class whose parent is sead::ArchiveRes.
// 0x4 bytes, as far as is known
class sead::ArchiveResDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039D7CC, v00

};
