#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class ControllerWrapperDerive; }

// sead::RuntimeTypeInfo::Derive<sead::ControllerWrapper>: the type of a class whose parent is sead::ControllerWrapper.
// 0x4 bytes, as far as is known
class sead::ControllerWrapperDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039DD3C, v00

};
