#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_001D1630_4;
struct S_001D1728_0;
struct S_001D1790_;
struct S_001D1838_;
struct S_001D18C8_18;
struct S_001D18C8_68;
namespace al { class AsyncFunctorThread; }
namespace al { class SaveDataDirector; }
namespace al { class SaveDataSequenceBase; }
namespace al { class SaveDataSequenceFormat; }
namespace al { class SaveDataSequenceRead; }
namespace al { class SaveDataSequenceWrite; }

// Reads, writes and formats the save data on a thread of its own, one at a time.
// 0x70 bytes, as far as is known
class al::SaveDataDirector
{
public:
    SaveDataDirector(u32 workBufferSize, s32 threadPriority); // 001027D0
    u8* getBuffer(); // 001D18C8
    void threadFunc(); // 001D1728
    bool requestRead(const char* fileName, u32 size, u32 version); // 001D1790
    bool requestWrite(const char* fileName, u32 size, u32 version); // 001D1838
    bool isDone(); // 001D193C
    s32 getLastResult(); // 00240F88

    al::SaveDataSequenceBase* mSequence; // 0
    al::SaveDataSequenceFormat* mFormatSequence; // 4
    al::SaveDataSequenceRead* mReadSequence; // 8
    al::SaveDataSequenceWrite* mWriteSequence; // C
    bool mIsInvalid; // 10
    u8 unk11[0x3];
    u32 mWorkBufferSize; // 14
    u8* mWorkBuffer; // 18
    sead::FixedSafeString<64> mFileName; // 1C
    al::AsyncFunctorThread* mThread; // 68
    s32 mResult; // 6C
};

// 0x4 bytes, as far as is known
struct S_001D1630_4
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_001D1790_
{
    u8 unk0[0xc];
};

// 0xc bytes, as far as is known
struct S_001D1838_
{
    u8 unk0[0xc];
};

// 0xc bytes, as far as is known
struct S_001D18C8_18
{
    u8 unk0[0xc];
};

// 0xd bytes, as far as is known
struct S_001D18C8_68
{
    u8 unk0[0xc];
    s8 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_001D1728_0
{
    s32* unk0; // 0
};

namespace al { void requestReadSaveData(const char* fileName, u32 size, u32 version); } // 001D1764
namespace al { void requestWriteSaveData(const char* fileName, u32 size, u32 version); } // 001D180C
namespace al { u8* getSaveDataBuffer(); } // 001D18B4
