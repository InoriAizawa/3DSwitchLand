#pragma once

#include "Library/Sead/CriticalSection.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0012295C_0;
struct S_0012295C__0;
struct S_001230BC_48;
struct S_001230BC_48_0;
struct S_001233E0_20;
struct S_001233E0_38;
struct S_001233E0_38_0;
struct S_0012357C;
struct S_00123EE4;
struct S_00184E24_8;
class StageSceneNrvGameOver;
class StageSceneNrvGameOverEnd;
class StageSceneNrvOpeningDemo;
namespace al { class ArchiveEntryList; }
namespace al { class ByamlIter; }
namespace al { class FileLoader; }
namespace al { class FileLoaderThread; }
namespace al { class LiveActorKit; }
namespace al { class SeadAudioPlayer; }
namespace al { class SoundItemEntryList; }
namespace sead { class ArchiveRes; }
namespace sead { class FileDevice; }

// 0x4 bytes, as far as is known
struct S_001230BC_48
{
    S_001230BC_48_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001230BC_48_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_001233E0_20
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001233E0_38
{
    S_001233E0_38_0* unk0; // 0
};

// 0x64 bytes, as far as is known
struct S_001233E0_38_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x64 bytes, as far as is known
struct S_00123EE4
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x4 bytes, as far as is known
struct S_00184E24_8
{
    sead::SafeString* unk0; // 0
};

// 0x34 bytes, as far as is known
struct S_0012357C
{
    u8 unk0[0x4];
    sead::Matrix34f unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0012295C__0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0012295C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// Loads files, on a thread of its own when they were requested in advance.
// 0x30 bytes, as far as is known
class al::FileLoader
{
public:
    FileLoader(s32 threadPriority); // 00101BCC
    u8* loadFile(const sead::SafeString& path, s32 alignment, sead::FileDevice* device); // 00101B64
    bool isExistFile(const sead::SafeString& path, sead::FileDevice* device); // 001061BC
    void clearEntries(); // 001BB8FC
    void requestPreLoadFiles(const al::ByamlIter& list, sead::Heap* heap, al::SeadAudioPlayer* player); // 001BB980
    bool requestLoadArchive(const sead::SafeString& path, sead::Heap* heap, sead::FileDevice* device); // 001BBB40
    bool requestLoadSoundItem(s32 itemId, al::SeadAudioPlayer* player); // 001BBBBC
    void waitLoadDoneAll(); // 001C4EFC
    bool loadSoundItem(s32 itemId, s32 loadFlag, al::SeadAudioPlayer* player); // 00251440
    sead::ArchiveRes* loadArchive(const sead::SafeString& path, sead::FileDevice* device); // 00109264

    al::FileLoaderThread* mThread; // 0
    al::ArchiveEntryList* mArchiveEntries; // 4
    al::SoundItemEntryList* mSoundItemEntries; // 8
    bool mIsRequested; // C
    u8 unkD[0x3];
    sead::FileDevice* mFileDevice; // 10
    sead::CriticalSection mCriticalSection; // 14
};

namespace rp { bool tryDeleteSceneObj22(); } // 0013A42C
namespace rp { bool isMissedInCourse(); } // 0016ABDC
namespace rp { bool isShortStageTimer(); } // 00185074
namespace rp { void setHurryUpBgmDisabled(bool isDisabled); } // 001D5B10
namespace al { void waitFileLoadDoneAll(); } // 001DD520
namespace rp { bool isMysteryBoxLongStage(); } // 0025B4D8
namespace al { void drawKitList(al::LiveActorKit* kit, const char* tableName, const char* listName); } // 002770B0
namespace rp { void showGuideView3D(); } // 002CF48C
s32 func_002D1960(); // 002D1960

extern StageSceneNrvOpeningDemo sStageSceneNrvOpeningDemo;
extern StageSceneNrvGameOver sStageSceneNrvGameOver;
extern StageSceneNrvGameOverEnd sStageSceneNrvGameOverEnd;
