#pragma once

#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/SoundHeap.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace nw { namespace ut { class FrameHeap; } }
namespace nw { namespace ut { class FrameHeapState; } }
namespace sead { class AudioDataMgr; }
namespace sead { class SoundHeap; }

// Gives out memory from both ends towards the middle. Single blocks cannot be given back, only everything since a saved state.
// 0x34 bytes, as far as is known
class nw::ut::FrameHeap
{
public:
    void* destroy(); // 002287E0
    void fillAllocated(void* start, s32 size); // 002322D0
    void fillFreed(void* start, s32 size); // 00232308
    void initializeBase(s32 magic, void* start, void* end, s32 options); // 00298240
    void free(s32 mode); // 002982AC
    void finalizeBase(); // 0029833C
    bool restoreState(s32 tag); // 002984CC
    bool saveState(s32 tag); // 00298570
    void* alloc(s32 size, s32 alignment); // 002985FC
    static nw::ut::FrameHeap* findContaining(nw::ut::internal::LinkListImpl* heaps, void* address); // 00232408
    static nw::ut::FrameHeap* create(void* start, u32 size, s32 options); // 002986B8

    u8 unk0[0x4];
    nw::ut::internal::LinkListNode mLink; // 4
    void* mStart; // C
    void* mEnd; // 10
    s32 mMagic; // 14
    nw::ut::internal::LinkListImpl mChildren; // 18
    s32 mOptions; // 24
    void* mHead; // 28
    void* mTail; // 2C
    nw::ut::FrameHeapState* mStates; // 30
};

// 0x2c bytes
class sead::SoundHeap : public nw::snd::SoundHeap
{
public:
    SoundHeap(s32 size, sead::Heap* heap); // 002DF468
    ~SoundHeap(); // 002DF500
    void setDataMgr(sead::AudioDataMgr* dataMgr, s32 soundArchive); // 002DF45C

    void* mBuffer; // 20
    sead::AudioDataMgr* mDataMgr; // 24
    s32 mSoundArchive; // 28
};

extern nw::ut::internal::LinkListImpl sHeaps;
