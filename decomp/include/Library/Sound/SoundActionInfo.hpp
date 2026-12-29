#pragma once

#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

namespace al { class SoundActionInfo; }
namespace al { class SoundPlayInfo; }

// 0x18 bytes
class al::SoundActionInfo
{
public:
    virtual void vf00() {}
    SoundActionInfo(); // 001D6588
    void clear(); // 001D6578
    void allocPlayInfos(s32 num, sead::Heap* heap); // 0026AC4C
    al::SoundPlayInfo* getPlayInfo(s32 index); // 002501D0
    bool isInGroup(const char* groupName); // 00334388
    al::SoundPlayInfo* tryFindPlayInfo(s32 soundId); // 00334348

    const char* mActionName; // 4
    const char* mActionGroupName; // 8
    sead::PtrArray<al::SoundPlayInfo> mPlayInfos; // C
};
