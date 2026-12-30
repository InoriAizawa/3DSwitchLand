#pragma once

#include "Demo/DemoBase.hpp"
#include "Types.hpp"

class DemoEndRoll;
class DemoEndRollFlyController;
class DemoEndRollFlyControllerNrvReturn;
class DemoEndRollNrvDemoA;
class DemoEndRollNrvDemoB;
class DemoEndRollNrvDemoC;
class DemoEndRollNrvFin;
class DemoEndRollNrvPrepare;
class DemoEndRollNrvWaitFlyEnd;
class DualWipe;
class PeachForEndRoll;
class PhotoLayout;
struct S_C_003CBAFC_1C;
struct S_C_003CBAFC_1C_0;
struct S_C_003CBAFC_28;
struct S_C_003CBAFC_28_0;
class StaffRollLayoutHolder;
namespace al { class ActorInitInfo; }
namespace al { class AudioKeeper; }
namespace al { class BgmDirectorNrvStop; }
namespace al { class SimpleLayoutAppearWaitEnd; }

// 0x4 bytes, as far as is known
struct S_C_003CBAFC_28
{
    S_C_003CBAFC_28_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_C_003CBAFC_28_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_C_003CBAFC_1C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_C_003CBAFC_1C
{
    S_C_003CBAFC_1C_0* unk0; // 0
};

// The credits: Mario and Peach fly home while the names scroll by.
// 0x34 bytes
class DemoEndRoll : public DemoBase
{
public:
    DemoEndRoll(const char* stageName); // 0016A970
    virtual void init(const al::ActorInitInfo& info); // 0016A50C v0C
    virtual void start(); // 0016A7F8 v10
    virtual void control(); // 0016A830 v1C
    bool tryStartPhotoMovement(PhotoLayout* photo); // 0014A7CC

    PeachForEndRoll* mPeach; // 14
    DemoEndRollFlyController* mFlyController; // 18
    StaffRollLayoutHolder* mStaffRoll; // 1C
    DualWipe* mWhiteFade; // 20
    DualWipe* mBlackFade; // 24
    al::SimpleLayoutAppearWaitEnd* mGuideButton; // 28
    PhotoLayout* mCompletePhoto; // 2C
    al::AudioKeeper* mAudioKeeper; // 30
};

namespace rp { const char* getCompletePhotoName(); } // 00140EF4
namespace al { void prepareStageBgm(const char* kind); } // 001D59A8
namespace al { void pauseAllBgm(); } // 001D5A98
namespace al { void stopAllBgm(s32 fadeFrames); } // 001D5AB4
namespace al { bool isPreparedStageBgm(); } // 001D5AF4
namespace al { void startPreparedStageBgm(); } // 001D5BA4

extern al::BgmDirectorNrvStop sBgmDirectorNrvStop;
extern DemoEndRollNrvPrepare sDemoEndRollNrvPrepare;
extern DemoEndRollNrvDemoA sDemoEndRollNrvDemoA;
extern DemoEndRollNrvDemoB sDemoEndRollNrvDemoB;
extern DemoEndRollNrvWaitFlyEnd sDemoEndRollNrvWaitFlyEnd;
extern DemoEndRollNrvDemoC sDemoEndRollNrvDemoC;
extern DemoEndRollNrvFin sDemoEndRollNrvFin;
extern DemoEndRollFlyControllerNrvReturn sDemoEndRollFlyControllerNrvReturn;
