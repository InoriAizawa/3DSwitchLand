#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class ControllerAddonDerive; }

// sead::RuntimeTypeInfo::Derive<sead::ControllerAddon>: the type of a class whose parent is sead::ControllerAddon.
// 0x4 bytes, as far as is known
class sead::ControllerAddonDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039DCC8, v00

};
