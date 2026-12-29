#pragma once

#include "Library/Cfl/AuthorID.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Types.hpp"

namespace cfl { class MiiDataCore; }

// A Mii the way it is saved, its parts packed into bits.
// 0x48 bytes, as far as is known
class cfl::MiiDataCore
{
public:
    u32 mInfo; // 0
    cfl::AuthorID mAuthorID; // 4
    cfl::CreateID mCreateID; // C
    u8 unk16[0x2];
    u16 mPersonal; // 18
    u16 mName[10]; // 1A
    u8 mHeight; // 2E
    u8 mBuild; // 2F
    u16 mFace; // 30
    u16 mHair; // 32
    u16 mEye; // 34
    u16 mEyePosition; // 36
    u16 mEyebrow; // 38
    u16 mEyebrowPosition; // 3A
    u16 mNose; // 3C
    u16 mMouth; // 3E
    u16 mMouthMustache; // 40
    u16 mBeard; // 42
    u16 mGlass; // 44
    u16 mMole; // 46
};
