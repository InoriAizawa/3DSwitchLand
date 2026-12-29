#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class Audio3DMgrBaseDerive; }

// sead::RuntimeTypeInfo::Derive<sead::Audio3DMgrBase>: the type of a class whose parent is sead::Audio3DMgrBase (a name of ours).
// 0x4 bytes, as far as is known
class sead::Audio3DMgrBaseDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039D840, v00

};
