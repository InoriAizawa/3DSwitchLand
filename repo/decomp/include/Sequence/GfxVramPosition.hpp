#pragma once

#include "Types.hpp"

class CourseSelectSceneNrvStart;
class CourseSelectStateStartNrvChangePlayer;
class CourseSelectStateStartNrvDokanAppear;
class CourseSelectStateStartNrvDokanOut;
class CourseSelectStateStartNrvKinopioHouse;
class CourseSelectStateStartNrvKinopioHousePresent;
class CourseSelectStateStartNrvKoopaRunaway;
class CourseSelectStateStartNrvMysteryBoxClear;
class CourseSelectStateStartNrvMysteryBoxMiss;
class CourseSelectStateStartNrvOpening;
class CourseSelectStateStartNrvSpecialDokan;
class CourseSelectStateStartNrvStageClear;
class CourseSelectStateStartNrvWorldChange;
class ProductStateCourseSelectNrvChangePlayer;
class ProductStateCourseSelectNrvLoad;
class ProductStateCourseSelectNrvLoadEnd;
struct S_0024F208_18;
struct S_0024F208_18_0;
struct S_0024F208_1C;
struct S_0024F208_1C_0;
class StageClearInfoNrvHide;
namespace al { class GfxVramPosition; }

// 0x10 bytes, as far as is known
struct S_0024F208_18_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_0024F208_1C_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0024F208_18
{
    S_0024F208_18_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0024F208_1C
{
    S_0024F208_1C_0* unk0; // 0
};

// Where the video memory's heap stood, to go back to.
// 0xc bytes, as far as is known
class al::GfxVramPosition
{
public:
    GfxVramPosition(); // 002911CC

    u32 mVramAAddress; // 0
    u32 mVramBAddress; // 4
    bool mIsSaved; // 8
    u8 unk9[0x3];
};

namespace rp { void openWorld(s32 worldIndex); } // 0016ABF4
namespace rp { bool isKinopioHousePresentTaken(s32 serialIndex); } // 0016AFF0
namespace rp { bool isPlayingBgm(); } // 001BD348
namespace rp { void setPlayerCharacterLuigi(bool isLuigi); } // 00251CB8
namespace al { void destroyCourseSelectResource(); } // 00251CD0

extern ProductStateCourseSelectNrvLoad sProductStateCourseSelectNrvLoad;
extern ProductStateCourseSelectNrvLoadEnd sProductStateCourseSelectNrvLoadEnd;
extern ProductStateCourseSelectNrvChangePlayer sProductStateCourseSelectNrvChangePlayer;
extern CourseSelectSceneNrvStart sCourseSelectSceneNrvStart;
extern StageClearInfoNrvHide sStageClearInfoNrvHide;
extern CourseSelectStateStartNrvOpening sCourseSelectStateStartNrvOpening;
extern CourseSelectStateStartNrvKoopaRunaway sCourseSelectStateStartNrvKoopaRunaway;
extern CourseSelectStateStartNrvDokanAppear sCourseSelectStateStartNrvDokanAppear;
extern CourseSelectStateStartNrvStageClear sCourseSelectStateStartNrvStageClear;
extern CourseSelectStateStartNrvMysteryBoxClear sCourseSelectStateStartNrvMysteryBoxClear;
extern CourseSelectStateStartNrvMysteryBoxMiss sCourseSelectStateStartNrvMysteryBoxMiss;
extern CourseSelectStateStartNrvKinopioHousePresent sCourseSelectStateStartNrvKinopioHousePresent;
extern CourseSelectStateStartNrvKinopioHouse sCourseSelectStateStartNrvKinopioHouse;
extern CourseSelectStateStartNrvWorldChange sCourseSelectStateStartNrvWorldChange;
extern CourseSelectStateStartNrvDokanOut sCourseSelectStateStartNrvDokanOut;
extern CourseSelectStateStartNrvChangePlayer sCourseSelectStateStartNrvChangePlayer;
extern CourseSelectStateStartNrvSpecialDokan sCourseSelectStateStartNrvSpecialDokan;
