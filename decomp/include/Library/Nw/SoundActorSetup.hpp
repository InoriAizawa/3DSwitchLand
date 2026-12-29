#pragma once

#include "Library/Nw/SoundActor.hpp"
#include "Library/Sead/AudioActor_58.hpp"
#include "System/Heap.hpp"

namespace sead { class AudioActor; }

// A sound actor that also stops its sounds when its heap is destroyed.
// 0x5c bytes, as far as is known
class sead::AudioActor : public nw::snd::SoundActor, public sead::AudioActor_58
{
public:
    static void destructByDisposer(sead::IDisposer* disposer); // 00376764

};
