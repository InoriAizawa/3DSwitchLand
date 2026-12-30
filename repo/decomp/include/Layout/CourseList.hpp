#pragma once

#include "Raw.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Stage/CourseType.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CourseList;
class CourseSelectCursor;
class CourseSelectLayout;
class CourseSelectMapNrvAppear;
class CourseSelectMapNrvWait;
class CourseSelectPlayer;
class ProductStageStartParam;
struct S_0026560C_4;
struct S_00327C9C_8_8;
struct S_00329710_0;
struct S_00329710_0_0;
struct S_00329710_0_0_0;
struct S_00329710_0_0_0_0;
struct S_00329710_0_0_0_0_0;
class WorldTable;
namespace al { class LayoutActor; }
namespace al { class Resource; }
namespace cfl { class StoreData; }

// The worlds and their courses, from "CourseList" in GameSystemDataTable.
// 0x8 bytes, as far as is known
class CourseList
{
public:
    CourseList(); // 0016A2AC
    void init(al::Resource* resource); // 0016A114
    s32 getCourseNum(s32 worldIndex); // 0026AFCC
    s32 getWorldNum(); // 0026AFE8
    s32 getTotalCourseNum(); // 0032957C
    const char* getStageName(s32 worldIndex, s32 courseIndex); // 0026AF98
    s32 calcSerialIndex(s32 worldIndex, s32 courseIndex); // 0026AF2C
    CourseType getCourseType(s32 serialIndex); // 0026B0BC
    bool findWorldAndCourse(s32* worldIndex, s32* courseIndex, s32 serialIndex); // 0026AE10
    s32 getCollectCoinNum(s32 serialIndex); // 0026AD7C
    bool isSpecialWorld(s32 worldIndex); // 0026AD50
    bool isStage(s32 serialIndex); // 003295E8
    s32 getScenario(s32 worldIndex, s32 courseIndex); // 002527F0
    CourseType getCourseType(s32 worldIndex, s32 courseIndex); // 00216EF8
    s32 calcSerialIndexFromStageIndex(s32 stageIndex); // 00329798
    s32 calcStageIndex(s32 serialIndex); // 00329710
    s32 getWorldNumber(s32 worldIndex); // 00216F2C

    WorldTable* mWorldTable; // 0
    s32 mStageCourseNum; // 4
};

// 0x4 bytes, as far as is known
struct S_00327C9C_8_8
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

// 0x4 bytes, as far as is known
struct S_00329710_0_0
{
    S_00329710_0_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00329710_0_0_0_0
{
    S_00329710_0_0_0_0_0* unk0; // 0
};

// Which course of the course select is chosen; moved by the buttons and by touch.
// 0x14 bytes, as far as is known
class CourseSelectCursor
{
public:
    CourseSelectCursor(ProductStageStartParam* startParam); // 0017BFA4
    void setTouchedCourse(s32 courseIndex); // 0017BF98
    bool updateCourse(CourseSelectPlayer* player); // 0017BBC4
    bool updateWorld(CourseSelectPlayer* player, CourseSelectLayout* layout); // 0017BE38
    bool isDecided(CourseSelectPlayer* player); // 0017BA98
    s32 calcSerialIndex(); // 0026560C
    bool isDecidedChangePlayer(CourseSelectPlayer* player, CourseSelectLayout* layout); // 0032B2EC

    ProductStageStartParam* mStartParam; // 0
    CourseId mCourseId; // 4
    s32 mTargetCourseIndex; // C
    s32 mTouchedCourseIndex; // 10
};

// 0x8 bytes, as far as is known
struct S_00329710_0
{
    S_00329710_0_0* unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_00329710_0_0_0
{
    S_00329710_0_0_0_0* unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_00329710_0_0_0_0_0
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0026560C_4
{
    u8 unk0[0xc];
};

bool isCourseReachable(s32 courseIndex); // 0026551C
namespace rp { bool isGetAnyStar(); } // 00265634
namespace rp { bool tryGetOtherBestTime(s32 courseIndex, u16* bestTime, cfl::StoreData* mii); } // 0026566C
namespace al { void showPane(al::LayoutActor* actor, const char* paneName); } // 0026578C
namespace al { F3 getPaneLocalTrans(al::LayoutActor* actor, const sead::SafeString& paneName); } // 00278C14
namespace rp { bool isGetAllCollectCoin(s32 courseIndex); } // 003270E8

extern CourseSelectMapNrvAppear sCourseSelectMapNrvAppear;
extern CourseSelectMapNrvWait sCourseSelectMapNrvWait;
