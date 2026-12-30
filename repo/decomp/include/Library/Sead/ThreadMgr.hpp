#pragma once

#include "Library/Sead/MessageQueue.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace sead { class Thread; }
namespace sead { class ThreadMgr; }

// 0x28 bytes
class sead::ThreadMgr
{
public:
    ThreadMgr(); // 00106160
    virtual ~ThreadMgr(); // 002F35D4 v00
    static sead::ThreadMgr* createInstance(sead::Heap* heap); // 001050AC
    void initialize(sead::Heap* heap); // 00106030
    void initMainThread_(sead::Heap* heap); // 00106034
    bool isMainThread(); // 0010AE8C

    u8 unk4[0x10];
    sead::ListImpl mList; // 14
    sead::Thread* mMainThread; // 20
    nn::os::ThreadLocalStorage mThreadPtrTLS; // 24
};
