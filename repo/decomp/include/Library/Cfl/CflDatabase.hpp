#pragma once

#include "Library/Cfl/AuthorID.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Types.hpp"

struct S_0010E4E8_0;
namespace cfl { class AdditionalInfo; }
namespace cfl { class CharInfo; }
namespace cfl { class FileAccessor; }
namespace cfl { class MiiDataOfficial; }

// 0x28 bytes, as far as is known
struct S_0010E4E8_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
    s32 unk24; // 24
};

// A Mii with each of its parts in a field of its own.
// 0x120 bytes, as far as is known
class cfl::CharInfo
{
public:
    s32 mVersion; // 0
    s32 mFaceType; // 4
    s32 mSkinColor; // 8
    s32 mFaceWrinkle; // C
    s32 mFaceMakeup; // 10
    s32 mHairType; // 14
    s32 mHairColor; // 18
    s32 mHairFlip; // 1C
    s32 mEyeType; // 20
    s32 mEyeColor; // 24
    s32 mEyeScale; // 28
    s32 mEyeAspect; // 2C
    s32 mEyeRotate; // 30
    s32 mEyeSpacing; // 34
    s32 mEyeY; // 38
    s32 mEyebrowType; // 3C
    s32 mEyebrowColor; // 40
    s32 mEyebrowScale; // 44
    s32 mEyebrowAspect; // 48
    s32 mEyebrowRotate; // 4C
    s32 mEyebrowSpacing; // 50
    s32 mEyebrowY; // 54
    s32 mNoseType; // 58
    s32 mNoseScale; // 5C
    s32 mNoseY; // 60
    s32 mMouthType; // 64
    s32 mMouthColor; // 68
    s32 mMouthScale; // 6C
    s32 mMouthAspect; // 70
    s32 mMouthY; // 74
    s32 mMustacheType; // 78
    s32 mBeardType; // 7C
    s32 mBeardColor; // 80
    s32 mMustacheScale; // 84
    s32 mMustacheY; // 88
    s32 mGlassType; // 8C
    s32 mGlassColor; // 90
    s32 mGlassScale; // 94
    s32 mGlassY; // 98
    s32 mMoleType; // 9C
    s32 mMoleScale; // A0
    s32 mMoleX; // A4
    s32 mMoleY; // A8
    s32 mHeight; // AC
    s32 mBuild; // B0
    u16 mName[11]; // B4
    u16 mCreatorName[11]; // CA
    s32 mGender; // E0
    s32 mBirthMonth; // E4
    s32 mBirthDay; // E8
    s32 mFavoriteColor; // EC
    u8 mIsFavorite; // F0
    u8 mIsCopyable; // F1
    u8 mHasNgWord; // F2
    u8 mIsLocalOnly; // F3
    s32 mRegionMove; // F4
    s32 mFontRegion; // F8
    s32 mRoomIndex; // FC
    s32 mPositionInRoom; // 100
    s32 mBirthPlatform; // 104
    cfl::CreateID mCreateID; // 108
    u8 unk112[0x2];
    s32 mAuthorType; // 114
    cfl::AuthorID mAuthorID; // 118
};

// What a game wants to know about a Mii besides its picture: name, birthday, favorite color and so on.
// 0x44 bytes, as far as is known
class cfl::AdditionalInfo
{
public:
    u16 mName[11]; // 0
    u16 mCreatorName[11]; // 16
    cfl::CreateID mCreateID; // 2C
    u16 mRoomAndPosition; // 36
    u32 mPersonal; // 38
    u32 mHeadType; // 3C
    s32 mSkinColor; // 40
};

namespace cfl { CflResult loadDatabaseAsync(s32 callback); } // 0010E200
namespace cfl { void clearCreatorName(cfl::MiiDataOfficial* data); } // 0010E294
namespace cfl { void setSpecialMiiPassword(s32 password); } // 0010E2B4
namespace cfl { void finishAsync(CflResult result, s32 detailResult); } // 0010E2D8
namespace cfl { void closeDatabase(bool isWithoutSave); } // 0010E320
namespace cfl { void deleteFileAccessor(cfl::FileAccessor* file); } // 0010E4E8
namespace cfl { void closeResource(); } // 0010E4F4
namespace cfl { CflResult closeFile(cfl::FileAccessor* file); } // 0010E514
namespace cfl { void makeAdditionalInfo(cfl::AdditionalInfo* info, cfl::CharInfo* charInfo, bool isCheckFontRegion); } // 0010E54C

extern bool sIsCflDatabaseMounted;
extern cfl::FileAccessor* sCflResourceFile;
