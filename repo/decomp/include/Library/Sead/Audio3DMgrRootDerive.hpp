#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class Audio3DMgrRootDerive; }

// sead::RuntimeTypeInfo::Derive<sead::Audio3DMgrRoot>: the type of a class whose parent is sead::Audio3DMgrRoot (a name of ours).
// 0x4 bytes, as far as is known
class sead::Audio3DMgrRootDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039DC54, v00

};
