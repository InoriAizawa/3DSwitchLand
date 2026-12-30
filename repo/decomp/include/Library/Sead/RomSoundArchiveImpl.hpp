#pragma once

#include "Library/Nw/RomSoundArchive.hpp"
#include "Library/Sead/SoundArchiveBase.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class RomSoundArchiveImpl; }

// The archive that sead::AudioDataMgr really makes; its twin, sead::RomSoundArchive, has an empty open.
// 0x184 bytes, as far as is known
class sead::RomSoundArchiveImpl : public sead::SoundArchive, public nw::snd::RomSoundArchive
{
public:
    SEAD_RTTI_OVERRIDE(sead::RomSoundArchiveImpl, sead::SoundArchive);
    ~RomSoundArchiveImpl(); // 002E2718
    virtual bool open(const char* path); // 002E266C v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10

    sead::Heap* mHeap; // 174
    void* mInfoBlockBuffer; // 178
    void* mStringBlockBuffer; // 17C
    bool mIsStringBlockNeeded; // 180
    u8 unk181[0x3];
};
