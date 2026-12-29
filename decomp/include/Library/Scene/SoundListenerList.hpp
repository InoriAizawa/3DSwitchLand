#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

namespace al { class SoundListener; }
namespace al { class SoundListenerList; }
namespace al { class SoundListenerTarget; }

// 0xc bytes, as far as is known
class al::SoundListenerList
{
public:
    SoundListenerList(s32 maxNum); // 001DF4F0
    void add(al::SoundListener* listener); // 001DF4CC
    al::SoundListener* getListener(s32 index); // 00251624
    void update(al::SoundListenerTarget* target); // 001C5188

    sead::PtrArray<al::SoundListener> mListeners; // 0
};
