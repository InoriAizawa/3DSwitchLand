#pragma once

#include "System/Heap.hpp"

namespace sead { class AudioMgrDisposer; }

// 0x10 bytes, as far as is known
class sead::AudioMgrDisposer : public sead::IDisposer
{
public:
    ~AudioMgrDisposer(); // 002F21B4

};
