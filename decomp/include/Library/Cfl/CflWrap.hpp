#pragma once

#include "Library/Cfl/CflResult.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace cfl { class CharInfo; }
namespace cfl { class FileAccessor; }
namespace cfl { class RflMiiData; }
namespace cfl { class StoreData; }
namespace cfl { class UnwrapWork; }
namespace cfl { class WrappedPack; }

// A Mii of the Wii.
// 0x38 bytes, as far as is known
class cfl::RflMiiData
{
public:
    u16 mPersonal; // 0
    u16 mName[10]; // 2
    u8 mHeight; // 16
    u8 mBuild; // 17
    u8 mCreateID[8]; // 18
    u16 mFace; // 20
    u16 mHair; // 22
    u32 mEyebrow; // 24
    u32 mEye; // 28
    u16 mNose; // 2C
    u16 mMouth; // 2E
    u16 mGlass; // 30
    u16 mBeard; // 32
    u16 mMole; // 34
    u8 unk36[0x2];
};

namespace cfl { void startFileAccess(cfl::FileAccessor* file, void* buffer, s32 callback); } // 0010FC6C
namespace cfl { void setDrawEndCallback(s32 callback); } // 0010FCD8
namespace cfl { void setAsyncCallback(s32 callback); } // 0010FCF8
namespace cfl { CflResult unwrapAsync(cfl::UnwrapWork* work, cfl::WrappedPack* pack, s32 packIndex, bool isRegisterHidden); } // 0010FD0C
namespace cfl { void setBusy(bool isBusy); } // 001100B8
namespace cfl { void swapRflMiiEndian(cfl::RflMiiData* out, cfl::RflMiiData* in, s32 size); } // 001100CC
namespace cfl { void unmountResource(); } // 0011015C
namespace cfl { bool convertRflMii(cfl::CharInfo* charInfo, cfl::RflMiiData* data, u16* creatorName); } // 00110194
namespace cfl { void decryptStoreData(cfl::StoreData* data, void* wrapped); } // 00110658
namespace cfl { void encryptStoreData(void* wrapped, cfl::StoreData* data); } // 00110674
