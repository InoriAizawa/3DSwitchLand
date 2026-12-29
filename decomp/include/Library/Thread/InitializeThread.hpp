#pragma once

#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001CF588_0_0;
struct S_001CF5F8;
struct S_001CF5F8_0;
struct S_001CF6C8_8;
class SeRepeater;
namespace al { class FunctorBase; }
namespace al { class IUseAudioKeeper; }
namespace al { class InitializeThread; }
namespace sead { class DelegateThread; }
namespace sead { class Thread; }

// 0xc bytes, as far as is known
struct S_001CF588_0_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001CF5F8
{
    S_001CF5F8_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001CF5F8_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001CF6C8_8
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
class al::InitializeThread
{
public:
    InitializeThread(const sead::SafeString& name, const al::FunctorBase& functor, sead::Heap* heap, s32 priority, s32 stackSize); // 001CF5F8
    bool tryWaitDone(); // 001CF588
    void threadFunc(sead::Thread* thread, s32 message); // 001CF51C
    void start(); // 001CF5D4

    sead::DelegateThread* mThread; // 0
    sead::Heap* mHeap; // 4
    al::FunctorBase* mFunctor; // 8
    bool mIsDone; // C
    u8 unkD[0x3];
};

// Plays a sound again and again, at mFirstStep for the first time.
// 0xc bytes, as far as is known
class SeRepeater
{
public:
    SeRepeater(s32 firstStep, s32 interval); // 001CF724
    void update(al::IUseAudioKeeper* user, const char* seName); // 001CF6C8

    s32 mFirstStep; // 0
    s32 mInterval; // 4
    s32 mStep; // 8
};
