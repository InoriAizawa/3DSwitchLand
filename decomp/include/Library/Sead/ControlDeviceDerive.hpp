#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class ControlDeviceDerive; }

// sead::RuntimeTypeInfo::Derive<sead::ControlDevice>: the type of a class whose parent is sead::ControlDevice.
// 0x4 bytes, as far as is known
class sead::ControlDeviceDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039DA10, v00

};
