#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Library/Sead/Color4u8.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Stage/CourseType.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class C_003D72CC;
class CourseEntry;
class CourseList;
class GameDataHolder;
class GameSystem;
class HeadphoneBiquadFilterCallback;
class HomeNixSign;
class LmsBinary;
class LmsBlock;
class LmsBlockData;
class LmsColor;
class PhotoWriter;
class PlaySession;
class PlayerCharacter;
class PlayerSoundReplacer;
struct S_001107E4_C;
struct S_001107E4_C_0;
struct S_0012977C;
struct S_001390E8_0_0;
struct S_001390E8_4;
struct S_0015C5A0_0;
struct S_0015C5A0_28;
struct S_0015C5A0_4;
struct S_00178370;
struct S_001A35DC_8;
struct S_001C0E70;
struct S_001C0EC4_8;
struct S_001C0EC4_8_0;
struct S_001C7124_;
struct S_001C7124__104;
struct S_001D106C_14;
struct S_001D106C_C;
struct S_001D4DC0;
struct S_001D53CC;
struct S_001D65AC_0;
struct S_001D65AC_10;
struct S_001D65AC_18;
struct S_001D65AC_1C;
struct S_001D65AC_24;
struct S_001ECB58_8;
struct S_001ECB58_8_0;
struct S_001F58E8;
struct S_001F58E8_;
struct S_001F5A24;
struct S_0024D6F4_C;
struct S_0025FBBC_1C;
struct S_0026AFCC;
struct S_0026AFCC_0;
struct S_0026AFCC_0_0;
struct S_0026AFE8;
struct S_002B84B8;
struct S_002B84B8_0;
struct S_002CA4A4;
struct S_00325B3C_0;
struct S_0032957C_0;
struct S_0032957C_0_0;
struct S_0032957C_0_0_0;
struct S_GameSystem_8;
struct S_GameSystem_8_0;
class SoundSystem;
class VolumeFader;
class WorldEntry;
class WorldTable;
namespace al { class BufferedWideString; }
namespace al { class ByamlIter; }
namespace al { class FontHolder; }
namespace al { class LayoutAllocator; }
namespace al { class LayoutKit; }
namespace al { class LayoutShaderPathConverter; }
namespace al { class LayoutSystem; }
namespace al { class MessageSystem; }
namespace al { class MiiShader; }
namespace al { class Resource; }
namespace al { class Sequence; }
namespace al { class SoundActionInfo; }
namespace al { class SoundBankList; }
namespace al { class SoundBankListTable; }
namespace al { class SoundPlayInfo; }
namespace al { class SoundProperty; }
namespace al { class SoundSource; }
namespace al { class SoundUserInfo; }
namespace nn { class Handle; }
namespace nn { namespace fnd { class IAllocator; } }
namespace nw { namespace lyt { class GraphicsResource; } }

// 0x2c bytes, as far as is known
struct S_0012977C
{
    sead::Vector3f unk0; // 0
    f32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
};

// 0x10 bytes, as far as is known
class LmsBlock
{
public:
    LmsBlockData* mData; // 0
    char mMagic[4]; // 4
    s32 mSize; // 8
    u8 unkC[0x4];
};

// 0x4 bytes, as far as is known
class LmsBlockData
{
public:
    s32 mNum; // 0
};

// 0x10 bytes, as far as is known
struct S_001107E4_C
{
    S_001107E4_C_0* unk0; // 0
    u8 unk4[0xc];
};

// 0x24 bytes, as far as is known
struct S_GameSystem_8_0
{
    u8 unk0[0x20];
    s32 unk20; // 20
};

// 0x8 bytes, as far as is known
struct S_0015C5A0_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x24 bytes, as far as is known
struct S_0015C5A0_4
{
    u8 unk0[0x14];
    S_00178370* unk14; // 14
    u8 unk18[0x8];
    s32 unk20; // 20
};

// 0x18 bytes, as far as is known
struct S_0015C5A0_28
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_001390E8_0_0
{
    WorldEntry* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00325B3C_0
{
    CourseEntry* unk0; // 0
};

// One spot of a world's map: a course, a Toad house, a mystery box or a warp pipe.
// 0x14 bytes, as far as is known
class CourseEntry
{
public:
    CourseType mType; // 0
    const char* mStageName; // 4
    s32 mScenario; // 8
    const char* mMiniatureName; // C
    s32 mCollectCoinNum; // 10
};

// 0x4 bytes, as far as is known
struct S_001390E8_4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001A35DC_8
{
    VolumeFader* unk0; // 0
};

// 0x28 bytes, as far as is known
struct S_001C0EC4_8_0
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x8c bytes, as far as is known
class al::LayoutShaderPathConverter
{
public:
    char16 mBuffer[64]; // 0
    nw::lyt::GraphicsResource* mGraphicsResource; // 80
    al::Resource* mResource; // 84
    s32 unk88; // 88
};

// 0xc bytes, as far as is known
class al::BufferedWideString
{
public:
    void copyBaseName(const sead::SafeString& path); // 001D2608

    s32 unk0; // 0
    const char16* mStringTop; // 4
    s32 mBufferSize; // 8
};

// 0x4 bytes, as far as is known
struct S_001D53CC
{
    s32 unk0; // 0
};

// The shader, with its light, that pictures of Miis are drawn with.
// 0x80c bytes, as far as is known
class al::MiiShader
{
public:
    MiiShader(); // 001D55D8
    void createProgram(); // 001D4C00
    void use(); // 001D4DC0
    void setCombiners(); // 001D53CC

    s32 mProgram; // 0
    s32 mVertexShader; // 4
    s32 mSpecularTexture; // 8
    f32 mSpecularTable[512]; // C
};

// 0xc bytes, as far as is known
struct S_001D65AC_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_001D65AC_18
{
    al::SoundProperty* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D65AC_10
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_001ECB58_8_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_001F58E8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001F58E8_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001F5A24
{
    s32 unk0; // 0
};

// 0x80 bytes, as far as is known
struct S_001C7124__104
{
    u8 unk0[0x7f];
    u8 unk7F; // 7F
};

// 0x4 bytes, as far as is known
struct S_0024D6F4_C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0025FBBC_1C
{
    al::SoundActionInfo* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D65AC_24
{
    al::SoundUserInfo* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001D65AC_1C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0026AFCC_0
{
    S_0026AFCC_0_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0026AFCC_0_0
{
    u8 unk0[0x4];
    S_0026AFCC* unk4; // 4
};

// 0xc bytes, as far as is known
struct S_002B84B8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_002CA4A4
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_001D106C_C
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_002F25C8 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0032957C_0_0
{
    S_0032957C_0_0_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001107E4_C_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_GameSystem_8
{
    S_GameSystem_8_0* unk0; // 0
};

// 0x8 bytes, as far as is known
class WorldTable
{
public:
    WorldEntry** mWorlds; // 0
    s32 mWorldNum; // 4
};

// 0xc bytes, as far as is known
class WorldEntry
{
public:
    WorldEntry(const al::ByamlIter& iter); // 00325B3C

    CourseEntry** mCourses; // 0
    s32 mCourseNum; // 4
    bool mIsSpecial; // 8
    u8 unk9[0x3];
};

// 0x28 bytes, as far as is known
struct S_00178370
{
    u8 unk0[0x24];
    s32 unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_001C0EC4_8
{
    S_001C0EC4_8_0* unk0; // 0
};

// A sound that an action plays, and when.
// 0x1c bytes, as far as is known
class al::SoundPlayInfo
{
public:
    SoundPlayInfo(); // 001D233C
    void clear(); // 001D2300

    s32 unk0; // 0
    s32 mSoundId; // 4
    f32 mStartFrame; // 8
    f32 mEndFrame; // C
    bool mIsLevel; // 10
    bool mIsOneTime; // 11
    u8 unk12[0x2];
    const char* mEmitterName; // 14
    al::SoundProperty* mProperty; // 18
};

// 0x4 bytes, as far as is known
struct S_001ECB58_8
{
    S_001ECB58_8_0* unk0; // 0
};

// 0x8 bytes, as far as is known
class al::SoundBankListTable
{
public:
    SoundBankListTable(s32 num); // 001D22B4
    al::SoundBankList* find(const sead::SafeString& name); // 00334170

    al::SoundBankList* mLists; // 0
    s32 mNum; // 4
};

// 0x4 bytes, as far as is known
struct S_0026AFCC
{
    S_0026AFCC_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_0026AFE8
{
    u8 unk0[0x4];
    S_0026AFE8* unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002B84B8
{
    S_002B84B8_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_001D106C_14
{
    u8 unk0[0x8];
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
struct S_0032957C_0
{
    S_0032957C_0_0* unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0032957C_0_0_0
{
    u8 unk0[0x4];
    S_0032957C_0_0_0* unk4; // 4
};

// 0x234 bytes, as far as is known
struct S_001C7124_
{
    u8 unk0[0x100];
    sead::BufferedSafeString unk100; // 100
    S_001C7124__104 unk10C; // 10C
    u8 unk18C[0x8];
    s32 unk194; // 194
    u8 unk198[0x8];
    sead::SafeString unk1A0; // 1A0
    sead::FormatFixedSafeString<128> unk1A8; // 1A8
};

// 0xc bytes, as far as is known
struct S_001C0E70
{
    u8 unk0[0x8];
    sead::Heap* unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_001D4DC0
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
    sead::Heap unkC; // C
    u8 unkD[0x3];
};

// Owns what outlives the sequences: layouts, messages, save data, the list of courses.
// 0x38 bytes
class GameSystem : public al::NerveExecutor
{
public:
    GameSystem(); // 0011AC30
    virtual void init(); // 0011A8E4 v0C
    virtual void update(); // 0027B1A0 v10
    virtual void drawMain(); // 0011ABF8 v14
    virtual void drawSub(); // 0011AC14 v18
    virtual void drawBottom(); // 0011ABA8 v1C
    bool tryCreateSequence(const sead::SafeString& name); // 0011A5F4
    void createProductSequence(); // 0011A734
    void destroySdCardAccess(); // 0011A710
    void createSdCardAccess(bool isInit); // 0011A8B0

    al::Sequence* mSequence; // 8
    al::LayoutAllocator* mLayoutAllocator; // C
    al::FontHolder* mFontHolder; // 10
    al::LayoutKit* mLayoutKit; // 14
    al::LayoutSystem* mLayoutSystem; // 18
    al::MessageSystem* mMessageSystem; // 1C
    GameDataHolder* mGameDataHolder; // 20
    PlaySession* mPlaySession; // 24
    CourseList* mCourseList; // 28
    PlayerCharacter* mPlayerCharacter; // 2C
    PhotoWriter* mPhotoWriter; // 30
    HomeNixSign* mHomeNixSign; // 34
};

// 0x4 bytes, as far as is known
class LmsColor
{
public:
    u8 mR; // 0
    u8 mG; // 1
    u8 mB; // 2
    u8 mA; // 3
};

const char16* wcsncpy(const char16* dst, const char16* src, s32 num); // 0010C740
s32 LMS_GetAttrInfoNum(LmsBinary* project); // 00110690
s32 LMS_GetAttrOffset(LmsBinary* project, s32 index); // 001106AC
s32 LMS_GetAttrType(LmsBinary* project, s32 index); // 001106E8
s32 LMS_GetStyleBaseColorIndex(LmsBinary* project, s32 index); // 00110724
s32 LMS_GetColor(LmsBinary* project, s32 index, LmsColor* color); // 00110770
s32 LMS_GetColorNum(LmsBinary* project); // 001107C8
const char* LMS_GetContentPath(LmsBinary* project, s32 index); // 001107E4
s32 LMS_GetContentNum(LmsBinary* project); // 00110820
s32 LMS_GetStyleFontIndex(LmsBinary* project, s32 index); // 0011083C
s32 LMS_GetStyleLineNum(LmsBinary* project, s32 index); // 00110888
s32 LMS_GetStyleRegionWidth(LmsBinary* project, s32 index); // 001108C4
s32 LMS_GetStyleNum(LmsBinary* project); // 00110900
LmsBinary* LMS_InitProject(void* data); // 00110BC8
void createEffectSystem(); // 001297C4
void setDefaultClearColor(); // 0018920C
void func_001B9964(C_003D72CC* a0); // 001B9964
namespace al { void clearFileLoaderEntries(); } // 001BB8E8
namespace al { void setFileLoaderThreadPriority(s32 priority); } // 001BB920
namespace al { void requestPreLoadFiles(const al::ByamlIter& list, sead::Heap* heap); } // 001BB950
namespace al { void requestLoadSoundItem(s32 itemId); } // 001BBB94
namespace al { s32 getSequenceHeap(); } // 001CD690
namespace al { void setMiiShaderCombiners(); } // 001D53B8
namespace al { al::SoundSource* createSoundSource(const al::ByamlIter& iter); } // 001D6D08
namespace al { void createSequenceHeap(); } // 001DB124
namespace al { void recreateSequenceHeap(); } // 001DCF40
namespace nn { namespace cec { s32 initialize(nn::fnd::IAllocator* allocator); } } // 001EFE6C
namespace nn { namespace cec { s32 makeCecTitleId(s32 uniqueId, s32 variation); } } // 001EFEF4
namespace nn { namespace cfg { bool isDebugMode(); } } // 001F29D8
namespace nn { namespace mic { s32 Initialize(); } } // 001F57A8
namespace nn { namespace mic { s32 StartSampling(s32 type, s32 rate, s32 offset, s32 size, bool isLoop); } } // 001F5834
namespace nn { namespace mic { bool GetBottomNoiseRange(s32* max, s32* min, s32 type, u8 gain); } } // 001F58E8
namespace nn { namespace mic { s32 GetSamplingBufferSize(s32* size); } } // 001F5A24
namespace nn { namespace mic { s32 InitializeImpl(nn::Handle* session, const char* serviceName); } } // 001F5A4C
namespace nn { namespace mic { s32 ipcMapSharedMemory(s32 handle, s32 size); } } // 001F5C68
namespace nn { namespace mic { s32 GetAmpGain(u8* gain); } } // 001F5CF0
namespace nn { namespace mic { s32 SetClamp(bool isClamp); } } // 001F5D74
namespace nn { namespace mic { s32 SetBuffer(void* buffer, s32 size); } } // 001F5E34
namespace nn { namespace ndm { s32 ipcResumeDaemons(u32 daemons); } } // 001F5ECC
namespace nn { namespace srv { s32 ipcUnsubscribe(u32 notificationId); } } // 001FB504
namespace nn { namespace mic { s32 GetLastSamplingAddress(s32* address); } } // 0024AC10
namespace al { s32 getSoundItemId(const sead::SafeString& name); } // 002513DC
namespace al { void pushSoundHeapLevel(const sead::SafeString& name); } // 002602D4
SoundSystem* func_00268E58(); // 00268E58
namespace nn { namespace gxlow { s32 ipcSetInternalPriorities(s32 priority0, s32 priority1); } } // 00296228
namespace al { void setLayoutAllocator(al::LayoutAllocator* allocator, al::LayoutAllocator* sameAllocator); } // 002B84B8
void nngxSetInternalDriverPrioMode(s32 mode); // 00391004

extern s32 cInvalidSoundId;
extern u8 data_003D9C60[];
extern PlayerSoundReplacer sPlayerSoundReplacer;
extern HeadphoneBiquadFilterCallback sHeadphoneBiquadFilterCallback;
extern bool sIsMicInitialized;
extern bool sIsMicBufferSet;
extern sead::Heap* sMessageProjectHeap;
extern sead::Heap* sMessageSetHeap;
