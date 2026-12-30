#pragma once

#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001EA5C0;
namespace al { class BgmDirectorNrvPlay; }
namespace al { class BgmKindIndex; }
namespace al { class BgmLineInfo; }
namespace al { class ByamlIter; }
namespace al { class NerveKeeper; }
namespace al { class StageBgmInfo; }

// 0x8 bytes, as far as is known
class al::BgmKindIndex
{
public:
    const char* mKind; // 0
    s32 mIndex; // 4
};

// 0x30 bytes, as far as is known
struct S_001EA5C0
{
    u8 unk0[0x4];
    sead::Vector3f unk4; // 4
    sead::Vector3f unk10; // 10
    f32 unk1C; // 1C
    u8 unk20[0xc];
    u8 unk2C; // 2C
    u8 unk2D[0x3];
};

// 0x28 bytes, as far as is known
class al::StageBgmInfo
{
public:
    StageBgmInfo(); // 001C5930
    void init(const char* stageName, s32 scenario); // 001C55B0
    void initLineInfos(const char* stageName, s32 scenario, const al::ByamlIter& stageBgmList, const char* stageBgmLabel); // 001C520C
    al::BgmLineInfo* createLineInfo(const al::ByamlIter& lineList, const char* lineName, const char* stageBgmLabel); // 0024DEE8
    const char* findKind(s32 index); // 00331250

    al::BgmLineInfo* mStageLine; // 0
    al::BgmLineInfo* mMiniGameLine; // 4
    al::BgmLineInfo* mStarLine; // 8
    al::BgmLineInfo* mFanfareLine; // C
    al::BgmLineInfo* mNoteObjLine; // 10
    al::BgmKindIndex* mKindIndices; // 14
    s32 mKindIndexNum; // 18
    bool mIsAlwaysHurryUp; // 1C
    bool mIsNoPlayStageAuto; // 1D
    u8 unk1E[0xa];
};

// 0x4 bytes, as far as is known
class al::BgmDirectorNrvPlay : public al::Nerve
{
public:
    virtual void execute(al::NerveKeeper* a1); // 0036AF08 v00

};
