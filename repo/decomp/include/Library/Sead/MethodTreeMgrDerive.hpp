#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class MethodTreeMgrDerive; }

// sead::RuntimeTypeInfo::Derive<sead::MethodTreeMgr>: the type of a class whose parent is sead::MethodTreeMgr.
// 0x4 bytes, as far as is known
class sead::MethodTreeMgrDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039DA84, v00

};
