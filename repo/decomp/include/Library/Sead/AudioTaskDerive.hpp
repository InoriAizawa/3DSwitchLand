#pragma once

#include "System/RuntimeTypeInfo.hpp"

namespace sead { class AudioTaskDerive; }

// sead::RuntimeTypeInfo::Derive<sead::AudioTask>: the type of a class whose parent is sead::AudioTask.
// 0x4 bytes, as far as is known
class sead::AudioTaskDerive
{
public:
    virtual bool isDerived(sead::RuntimeTypeInfo::Interface* typeInfo); // 0039E068, v00

};
