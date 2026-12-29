#pragma once

#include "Library/Stage/StageSwitchKind.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_001DCD24;
namespace al { class AreaObj; }
namespace al { class AreaShape; }
namespace al { class ByamlIter; }
namespace al { class FunctorBase; }
namespace al { class IUseStageSwitch; }
namespace al { class StageSwitchAccesser; }
namespace al { class StageSwitchKeeper; }

// 0x8 bytes, as far as is known
struct S_001DCD24
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
class al::StageSwitchKeeper
{
public:
    StageSwitchKeeper(); // 001D791C
    al::StageSwitchAccesser* getStageSwitchAccesser(StageSwitchKind kind); // 00250EC4
    bool initForRead(StageSwitchKind kind, const al::ByamlIter& placementInfo); // 00243924
    void initForWrite(StageSwitchKind kind, const al::ByamlIter& placementInfo); // 00242F54

    al::StageSwitchAccesser* mAccessers; // 0
    s32 mAccesserNum; // 4
};

// A piece of space in the stage that does something to what is in it.
// 0x4c bytes
class al::AreaObj
{
public:
    AreaObj(const char* name); // 0027E014
    virtual al::StageSwitchKeeper* getStageSwitchKeeper(); // 0033704C v00
    virtual void initStageSwitchKeeper(); // 001EA4A0 v04
    virtual void init(const al::ByamlIter& placementInfo); // 0027E09C v08
    virtual bool isInVolume(const sead::Vector3f& position); // 00337028 v0C
    void invalidate(); // 001EA494
    void validate(); // 001EA4C0

    const char* mName; // 4
    al::AreaShape* mAreaShape; // 8
    al::StageSwitchKeeper* mStageSwitchKeeper; // C
    sead::Matrix34f mBaseMtx; // 10
    al::ByamlIter* mPlacementInfo; // 40
    s32 mPriority; // 44
    bool mIsValid; // 48
    u8 unk49[0x3];
};

namespace al { const char* getStageSwitchName(StageSwitchKind kind); } // 00186704
namespace al { void initStageSwitchB(al::IUseStageSwitch* user, const al::ByamlIter& placementInfo); } // 001DEC0C
namespace al { void initStageSwitchAppear(al::IUseStageSwitch* user, const al::ByamlIter& placementInfo); } // 001E3F78
namespace al { void initStageSwitchA(al::IUseStageSwitch* user, const al::ByamlIter& placementInfo); } // 00242F00
namespace al { void initStageSwitchKill(al::IUseStageSwitch* user, const al::ByamlIter& placementInfo); } // 002438D0
namespace al { bool listenStageSwitchOnOffAppear(al::IUseStageSwitch* user, const al::FunctorBase& onSwitchOn, const al::FunctorBase& onSwitchOff); } // 0028046C

extern u8 data_003D5E9C[];
