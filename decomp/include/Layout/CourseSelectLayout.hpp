#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Library/Sead/ControllerWrapper.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ButtonLuigi;
class CourseSelectBG;
class CourseSelectFrame;
class CourseSelectLayout;
class CourseSelectLayoutNrvWait;
class CourseSelectMap;
class CourseSelectMario;
class CourseSelectPlayer;
class CourseSelectWorldButton;
class ProductStageStartParam;
struct S_0017B6F4_0;
struct S_C_003CDFB8_184;
struct S_C_003CDFB8_184_0;
struct S_C_003CDFB8_188;
struct S_C_003CDFB8_188_0;
struct S_C_003CDFB8_18C;
struct S_C_003CDFB8_18C_0;
struct S_C_003CDFB8_194;
struct S_C_003CDFB8_194_0;
namespace al { class ActorInitInfo; }
namespace al { class LayoutActor; }

// 0x8 bytes, as far as is known
struct S_C_003CDFB8_184_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_003CDFB8_188_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_003CDFB8_18C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_003CDFB8_194_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x2c bytes, as far as is known
struct S_0017B6F4_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x38 bytes, as far as is known
struct S_C_003CDFB8_18C
{
    S_C_003CDFB8_18C_0* unk0; // 0
    u8 unk4[0x30];
    s32 unk34; // 34
};

// 0x30 bytes, as far as is known
struct S_C_003CDFB8_188
{
    S_C_003CDFB8_188_0* unk0; // 0
    u8 unk4[0x2c];
};

// 0x4 bytes, as far as is known
struct S_C_003CDFB8_184
{
    S_C_003CDFB8_184_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_003CDFB8_194
{
    S_C_003CDFB8_194_0* unk0; // 0
};

// 0x198 bytes
class CourseSelectLayout : public al::NerveExecutor
{
public:
    CourseSelectLayout(const char* a1, ProductStageStartParam* a2, al::ActorInitInfo* a3, s32 a4); // 00188994
    void drawFrame(sead::Matrix34f* projection); // 0018897C
    void update(CourseSelectPlayer* player); // 00149BF8
    void updateFrame(CourseSelectPlayer* player, s32 worldIndex); // 00188838
    bool isTouched(); // 00328850
    s32 getTouchedCourse(); // 0032886C
    s32 getTouchedWorld(); // 0032BBC0
    void updateCourseStates(); // 002580E4
    void resetFrame(); // 0017B658
    bool isChangePlayer(); // 0017BFF0
    bool isButtonLuigiDecided(); // 0017C094
    void startMarioRunIn(); // 0017C50C
    void showMario(bool isShow); // 0017C520
    void hideFrame(bool isKeepCollectCoin); // 00256818
    void setActive(bool isActive); // 0017C03C

    ProductStageStartParam* mStartParam; // 8
    CourseSelectFrame* mFrame; // C
    sead::ControllerWrapper unk10; // 10
    u8 unk17C[0x4];
    s32 mSerialIndex; // 180
    CourseSelectBG* mBG; // 184
    CourseSelectMap* mMap; // 188
    CourseSelectMario* mMarioCursor; // 18C
    CourseSelectWorldButton* mWorldButton; // 190
    ButtonLuigi* mLuigiButton; // 194
};

namespace al { void freezePaneGroupAnimEnd(al::LayoutActor* layout, const char* groupName, const char* animName, s32 animIndex); } // 002583C8

extern CourseSelectLayoutNrvWait sCourseSelectLayoutNrvWait;
