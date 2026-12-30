#pragma once

#include "Library/Cfl/CflResourceKind.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/HiddenEntry.hpp"
#include "Library/Cfl/MiiDataCore.hpp"
#include "Library/Cfl/MiiDataOfficial.hpp"
#include "Library/Cfl/ResourcePart.hpp"
#include "Types.hpp"

struct S_0010F3A0_C824;
namespace cfl { class Database; }
namespace cfl { class FileAccessor; }
namespace cfl { class HiddenMiiData; }
namespace cfl { class ResourceInfo; }
namespace cfl { class StoreData; }

// 0x4 bytes, as far as is known
struct S_0010F3A0_C824
{
    u8 unk0[0x4];
};

// The console's Miis: those of the Mii Maker, those met elsewhere (hidden) and those shown most recently.
// 0xe560 bytes, as far as is known
class cfl::Database
{
public:
    u32 mMagic; // 0
    u32 mFlags; // 4
    cfl::MiiDataOfficial mOfficialData[100]; // 8
    u32 mHiddenMagic; // 23F8
    u16 mHiddenHead; // 23FC
    u16 mHiddenTail; // 23FE
    cfl::HiddenEntry mHiddenEntries[3000]; // 2400
    u8 unkC810[0xe];
    u16 mCrc; // C81E
    u32 mRecentMagic; // C820
    s32 mRecentNum; // C824
    u8 mRecentOrder[100]; // C828
    cfl::MiiDataCore mRecentData[100]; // C88C
    bool mIsRecentChanged; // E4AC
    u8 unkE4AD[0x11];
    u16 mRecentCrc; // E4BE
    bool mIsSaved; // E4C0
    bool mIsHiddenChanged; // E4C1
    u8 unkE4C2[0x2];
    s32 mSaveCallback; // E4C4
    s32 mLoadCallback; // E4C8
    s32 mRecreateCallback; // E4CC
    s32 mDirectoryCallback; // E4D0
    s32 mLoadEndCallback; // E4D4
    s32 mSaveEndCallback; // E4D8
    s32 mRecreateEndCallback; // E4DC
    s32 mSaveKind; // E4E0
    u8 unkE4E4[0x60];
    u8* mCrcData; // E544
    s32 mCrcSize; // E548
    s32 mCrcOffset; // E54C
    u16 mCurrentCrc; // E550
    u8 unkE552[0x6];
    s32 mCrcCallback; // E558
    cfl::FileAccessor* mCrcFile; // E55C
};

// 0xbc bytes, as far as is known
class cfl::ResourceInfo
{
public:
    cfl::ResourcePart mParts[20]; // 0
    s32 mSize; // A0
    s32 mData; // A4
    bool mIsOnMemory; // A8
    u8 unkA9[0x3];
    u16 mVersion; // AC
    u8 unkAE[0x2];
    void* mHeaderBuffer; // B0
    void* mPartBuffer; // B4
    u8 mPartIndex; // B8
    u8 unkB9[0x3];
};

namespace cfl { bool isStoreDataValid(cfl::StoreData* data); } // 0010F3A0
namespace cfl { CflResult restoreOldDatabase(); } // 0010F41C
namespace cfl { CflResult getHiddenMii(cfl::HiddenMiiData* data, s32 index); } // 0010F530
namespace cfl { s32 readResourcePart(void* buffer, CflResourceKind kind, s32 index, cfl::ResourceInfo* resource); } // 0010F640
