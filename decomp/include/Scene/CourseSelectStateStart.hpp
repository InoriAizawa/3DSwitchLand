#pragma once

#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class CourseSelectScene;
class CourseSelectStateStart;
class CourseSelectStateStartNrvInterval;
class CourseSelectStateStartNrvMessage;
class CourseSelectStateStartNrvSave;
class MysteryBoxStreetPass;
class ProductStageStartParam;
struct S_0015529C_0;
struct S_001D5A48;
struct S_0036EFE4;
struct S_C_003D11EC_18;
class WindowInterval;
namespace al { class ActorInitInfo; }
namespace al { class BgmLineDirector; }
namespace al { class LayoutInitInfo; }
namespace al { class WipeSimple; }
namespace sead { class DateTime; }

// 0x8 bytes, as far as is known
struct S_0036EFE4
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0015529C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x14 bytes, as far as is known
struct S_001D5A48
{
    u8 unk0[0x8];
    al::BgmLineDirector* unk8; // 8
    u8 unkC[0x1];
    u8 unkD; // D
    u8 unkE[0x2];
    s32 unk10; // 10
};

// 0x2d bytes, as far as is known
struct S_C_003D11EC_18
{
    u8 unk0[0x2c];
    u8 unk2C; // 2C
};

// The start of the course selection: saves the game, tells about new things and proposes a break.
// 0x34 bytes
class CourseSelectStateStart : public al::NerveStateBase
{
public:
    CourseSelectStateStart(CourseSelectScene* scene, ProductStageStartParam* startParam, MysteryBoxStreetPass* mysteryBoxStreetPass, const al::ActorInitInfo& info, const al::LayoutInitInfo& layoutInfo); // 001B9794
    virtual void init(); // 001B96FC v0C
    virtual void appear(); // 001B970C v10
    virtual void kill(); // 00276E60 v14
    void startDokanAppear(); // 001B95E8
    void startStageClear(); // 001B95FC
    void startChangePlayer(); // 001B9610
    void startKoopaRunaway(); // 001B9624
    void startMysteryBoxMiss(); // 001B9638
    void startKinopioHouse(); // 001B964C
    void startMysteryBoxClear(); // 001B9698
    void startDokanOut(); // 001B96AC
    void startOpening(); // 001B96C0
    void startWorldChange(); // 001B96D4
    void startSpecialDokanMessage(); // 001B96E8
    void setNerveStretchPathOrSave(); // 0021221C
    bool updateDemoStageEnd(bool isReactMiniature, bool isShowCinemaFrame); // 002122B8

    CourseSelectScene* mScene; // C
    ProductStageStartParam* mStartParam; // 10
    al::WipeSimple* mCinemaFrame; // 14
    WindowInterval* mWindowInterval; // 18
    sead::Matrix34f* mStartStageMtx; // 1C
    sead::Matrix34f* mKoopaRunawayMtx; // 20
    sead::Matrix34f* mDokanWorldMapMtx; // 24
    u8 unk28; // 28
    u8 unk29; // 29
    u8 unk2A[0x2];
    const char* mMessageLabel; // 2C
    MysteryBoxStreetPass* mMysteryBoxStreetPass; // 30
};

sead::DateTime& getGameDataDate(); // 0016B5CC
namespace rp { void changeBgmVolume(s32 volumeKind, s32 frames); } // 00276E74
namespace sead { void calcDateSpanToNow(s64* span, const sead::DateTime& date); } // 0036EFE4

extern CourseSelectStateStartNrvSave sCourseSelectStateStartNrvSave;
extern CourseSelectStateStartNrvInterval sCourseSelectStateStartNrvInterval;
extern CourseSelectStateStartNrvMessage sCourseSelectStateStartNrvMessage;
