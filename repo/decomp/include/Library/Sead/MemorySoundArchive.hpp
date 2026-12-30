#pragma once

#include "Library/Nw/MemorySoundArchive.hpp"
#include "Library/Sead/SoundArchiveBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace sead { class MemorySoundArchive; }

// 0x158 bytes, as far as is known
class sead::MemorySoundArchive : public sead::SoundArchive, public nw::snd::MemorySoundArchive
{
public:
    SEAD_RTTI_OVERRIDE(sead::MemorySoundArchive, sead::SoundArchive);
    ~MemorySoundArchive(); // 002E38AC
    virtual bool open(const char* path); // 002E3898 v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10

};
