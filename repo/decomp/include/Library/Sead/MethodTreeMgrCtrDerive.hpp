#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class MethodTreeMgrCtrDerive; }

// sead::RuntimeTypeInfo::Derive<sead::MethodTreeMgrCtr>: the type of a class whose parent is sead::MethodTreeMgrCtr.
// 0x4 bytes, as far as is known
class sead::MethodTreeMgrCtrDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039DE24, v00

};
