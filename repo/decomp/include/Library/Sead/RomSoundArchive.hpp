#pragma once

#include "Library/Nw/RomSoundArchive.hpp"
#include "Library/Sead/SoundArchiveBase.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class RomSoundArchive; }

// The game's sound archive, as sead opens it from the ROM: with buffers for its info and string blocks.
// 0x184 bytes, as far as is known
class sead::RomSoundArchive : public sead::SoundArchive, public nw::snd::RomSoundArchive
{
public:
    SEAD_RTTI_OVERRIDE(sead::RomSoundArchive, sead::SoundArchive);
    ~RomSoundArchive(); // 0039AA38
    virtual s32 vf10() { return 0; } // never called: not in the game, v10

    sead::Heap* mHeap; // 174
    void* mInfoBlockBuffer; // 178
    void* mStringBlockBuffer; // 17C
    bool mIsStringBlockNeeded; // 180
    u8 unk181[0x3];
};
