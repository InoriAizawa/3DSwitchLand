#pragma once

#include "Library/Crt/Printf.hpp"
#include "Library/Sead/ThreadState.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001082E0;
struct S_0021F148;
struct S_002F08EC_0;
namespace nn { class Handle; }
namespace nn { namespace os { class Thread; } }
namespace sead { class Thread; }
namespace sead { class ThreadMgr; }

// 0x8 bytes, as far as is known
struct S_001082E0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x20 bytes, as far as is known
struct S_0021F148
{
    u8 unk0[0x20];
};

// 0x40 bytes, as far as is known
struct S_002F08EC_0
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
};

// 0x84 bytes, as far as is known
class sead::Thread : public sead::IDisposer
{
public:
    Thread(const sead::SafeString& name, sead::Heap* heap, s32 priority, s32 blockType, s32 quitMessage, s32 stackSize, s32 messageQueueSize); // 001082E0
    ~Thread(); // 00223D3C
    virtual void destroy(); // 002F0B24 v08
    virtual bool sendMessage(s32 message, s32 blockType); // 0024DCEC v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual bool start(); // 002F0A24 v14
    virtual void quit(bool isJam); // 002F0990 v18
    virtual void waitDone(); // 002F0B30 v1C
    virtual void quitAndDestroySingleThread(bool isJam); // 002F0958 v20
    virtual void quitAndWaitDoneSingleThread(bool isJam); // 002F0964 v24
    virtual void setPriority(s32 priority); // 002F085C v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual s32 getStackSize(); // 0036EB10 v34
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual void calc_(s32 message) = 0; // v3C
    void run_(); // 002F09E8
    static s32 threadFunc_(sead::Thread* thread, s32 a1, s32 a2, s32 a3); // 002F08EC

    sead::SafeString mName; // 10
    sead::MessageQueue mMessageQueue; // 18
    s32 mStackSize; // 50
    sead::ListNode mListNode; // 54
    sead::Thread* mListData; // 5C
    sead::ListImpl* mList; // 60
    sead::Heap* mCurrentHeap; // 64
    u8 mBlockType; // 68
    u8 unk69[0x3];
    s32 mQuitMessage; // 6C
    u32 mId; // 70
    ThreadState mState; // 74
    nn::os::Thread* mThreadInner; // 78
    void* mStackTop; // 7C
    s32 mPriority; // 80
};

namespace nn { namespace os { s32 convertLibraryToSvcPriority(s32 priority); } } // 0021F148

extern nn::Handle cCurrentThread_003A2120;
extern sead::ThreadMgr* sThreadMgr;
