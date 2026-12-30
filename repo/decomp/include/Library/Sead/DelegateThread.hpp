#pragma once

#include "Library/Sead/Thread.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class DelegateThread; }
namespace sead { class ThreadDelegate; }

// 0x88 bytes
class sead::DelegateThread : public sead::Thread
{
public:
    DelegateThread(const sead::SafeString& name, sead::ThreadDelegate* delegate, sead::Heap* heap, s32 priority, s32 blockType, s32 quitMessage, s32 stackSize, s32 messageQueueSize); // 0028E30C
    ~DelegateThread(); // 00223D38
    virtual void calc_(s32 message); // 002DD26C v3C

    sead::ThreadDelegate* mDelegate; // 84
};
