#pragma once

#include "Raw.hpp"
#include "Types.hpp"

struct S_002C16A0;
struct S_002C16AC;
struct S_0033F514_38;
namespace nw { namespace snd { class SoundArchiveFileInfo; } }
namespace nw { namespace snd { class SoundArchiveGroupInfo; } }
namespace nw { namespace snd { namespace internal { class SoundArchiveFileReader; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveInfoBlock; } } }

// 0x8 bytes, as far as is known
struct S_002C16A0
{
    u8 unk0[0x8];
};

// 0x8 bytes, as far as is known
struct S_002C16AC
{
    u8 unk0[0x8];
};

// 0x40 bytes, as far as is known
class nw::snd::internal::SoundArchiveFileReader
{
public:
    SoundArchiveFileReader(); // 002C16B8
    s32 getItemId(const char* name); // 0033F514
    const char* getItemLabel(u32 itemId); // 0033FF0C
    void finalize(); // 0022AD98
    u32 getStringBlockSize(); // 0022ADAC
    u32 getInfoBlockSize(); // 0022ADE4
    s32 getInfoBlockOffset(); // 0033EF80
    s32 getStringBlockOffset(); // 0033EFC0
    s32 getFileBlockOffset(); // 0033EF40
    void initialize(void* file); // 002C1644
    void setInfoBlock(void* infoBlock); // 002C16A0
    void setStringBlock(void* stringBlock); // 002C16AC
    bool readFileInfo(u32 fileId, nw::snd::SoundArchiveFileInfo* outInfo); // 0033FFAC
    bool readGroupInfo(u32 groupId, nw::snd::SoundArchiveGroupInfo* outInfo); // 00340038

    u8 unk0[0x38];
    S_0033F514_38* mStringBlock; // 38
    nw::snd::internal::SoundArchiveInfoBlock* mInfoBlock; // 3C
};
