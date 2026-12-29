#pragma once

#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class GameDataFile;
struct S_001268F4_0;
struct S_00262680;
class TitleSceneNrvLoadSaveData;
class TitleSceneNrvStreetPassCheck;
class TitleSecondLoader;
namespace al { class AsyncFunctorThread; }
namespace al { class CommandListCache; }
namespace al { class CommandListPatcher; }
namespace al { class FileLoader; }
namespace al { class MemorySystem; }
namespace al { class MiiShader; }
namespace al { class MiiSystem; }
namespace al { class PadDataPlayer; }
namespace al { class ResourceSystem; }
namespace al { class SaveDataDirector; }
namespace al { class SceneHeapSetter; }
namespace al { class StreetPassSystem; }
namespace al { class SystemKit; }

// 0xc bytes, as far as is known
struct S_001268F4_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
class al::SceneHeapSetter
{
public:
    SceneHeapSetter(); // 002626C0

    sead::Heap* mPrevHeap; // 0
    sead::Heap* mHeap; // 4
};

// 0x2c bytes, as far as is known
class al::SystemKit
{
public:
    SystemKit(); // 00101148
    void createFileLoader(s32 threadPriority); // 00100D50
    void createSaveDataSystem(u32 workBufferSize, s32 threadPriority); // 001010F0
    void createMemorySystem(sead::Heap* heap); // 00100D78
    void createResourceSystem(); // 00100E48
    void createCommandListPatcher(); // 00101124
    void createCommandListCaches(); // 00100DD8
    void createMiiShader(); // 001EC488
    void createStreetPassSystem(s32 uniqueId, const char* configPath); // 001EC4BC
    void createMiiSystem(); // 001EC3E4
    void destroyMiiSystem(); // 001EC404
    void initMiiSystem(); // 001EC44C
    bool isInitializedMiiSystem(); // 00262680
    bool isInitializingMiiSystem(); // 001EC4AC

    al::MemorySystem* mMemorySystem; // 0
    al::FileLoader* mFileLoader; // 4
    al::ResourceSystem* mResourceSystem; // 8
    al::SaveDataDirector* mSaveDataDirector; // C
    al::StreetPassSystem* mStreetPassSystem; // 10
    al::MiiSystem* mMiiSystem; // 14
    al::MiiShader* mMiiShader; // 18
    s32 unk1C; // 1C
    al::CommandListCache* mCommandListCaches[2]; // 20
    al::CommandListPatcher* mCommandListPatcher; // 28
};

// Loads what the title screen itself doesn't need while it is already shown: the Mii library, the archives that always stay loaded, then the pictures of Miis.
// 0x8 bytes, as far as is known
class TitleSecondLoader
{
public:
    TitleSecondLoader(); // 00154F60
    ~TitleSecondLoader(); // 0015502C
    void threadFunction(); // 00154DB0
    void update(); // 00154F04
    bool isEnd(); // 00154F4C

    al::AsyncFunctorThread* mThread; // 0
    u8 mStep; // 4
    bool mIsRunning; // 5
    u8 unk6[0x2];
};

// 0x2 bytes, as far as is known
struct S_00262680
{
    u8 unk0[0x1];
    s8 unk1; // 1
};

namespace rp { GameDataFile* getLastSavedFile(); } // 0016BF88
namespace rp { void startLoadSaveData(); } // 001A5B94
namespace al { void loadResourceCategory(const sead::SafeString& category); } // 001CAFC0
namespace al { void pausePadReplay(s32 port); } // 001D1478
namespace al { void startPadReplay(s32 port); } // 001D1494
namespace al { void setPadReplay(al::PadDataPlayer* player, s32 port); } // 001D2D24
namespace al { void createPadReplayWrapper(s32 port); } // 001E2810
namespace al { void createMiiParts(); } // 001EC428

extern TitleSceneNrvLoadSaveData sTitleSceneNrvLoadSaveData;
extern TitleSceneNrvStreetPassCheck sTitleSceneNrvStreetPassCheck;
