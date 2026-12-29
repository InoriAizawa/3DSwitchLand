#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class GroupFileExtraInfoBlock; } } }
namespace nw { namespace snd { namespace internal { class GroupFileInfoBlock; } } }
namespace nw { namespace snd { namespace internal { class GroupFileReader; } } }
namespace nw { namespace snd { namespace internal { class GroupItemExtraInfo; } } }
namespace nw { namespace snd { namespace internal { class GroupItemLocationInfo; } } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// 0xc bytes, as far as is known
class nw::snd::internal::GroupFileReader
{
public:
    GroupFileReader(nw::ut::BinaryFileHeader* groupFile); // 002BFF24
    u32 getGroupItemExtraInfoNum(); // 0033EC30
    bool readGroupItemExtraInfo(nw::snd::internal::GroupItemExtraInfo* outInfo, u32 index); // 0033EC40
    bool readGroupItemLocationInfo(nw::snd::internal::GroupItemLocationInfo* outInfo, u32 index); // 0033EC84

    nw::snd::internal::GroupFileInfoBlock* mInfoBlockBody; // 0
    s32 mFileBlockBody; // 4
    nw::snd::internal::GroupFileExtraInfoBlock* mExtraInfoBlockBody; // 8
};

// 0x4 bytes, as far as is known
class nw::snd::internal::GroupFileInfoBlock
{
public:
    u32 mItemNum; // 0
};

// 0x14 bytes, as far as is known
class nw::ut::BinaryFileHeader
{
public:
    u32 mSignature; // 0
    u16 mByteOrder; // 4
    u16 mHeaderSize; // 6
    u32 mVersion; // 8
    u32 mFileSize; // C
    u16 mBlockNum; // 10
    u8 unk12[0x2];
};
