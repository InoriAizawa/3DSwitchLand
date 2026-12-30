#pragma once

#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class BalloonMiiIcon;
class CollectCoinBoard;
class CourseId;
class CourseMiniature;
namespace al { class ActorInitInfo; }
namespace al { class LayoutInitInfo; }
namespace al { class LiveActor; }

// A course on the course select: its miniature, the point it stands at and the layouts that open above it when the player comes near.
// 0x20 bytes
class CourseSelectCourse : public al::NerveExecutor
{
public:
    CourseSelectCourse(s32 serialIndex, const sead::Vector3f& trans, const char* miniatureName, s32 collectCoinNum, const al::ActorInitInfo& info, const al::LayoutInitInfo& layoutInfo); // 00188598
    void initPoint(const sead::Vector3f& trans, const al::ActorInitInfo& info, const CourseId& courseId); // 00187DC0
    void initMiniature(const sead::Vector3f& trans, const char* miniatureName, const al::ActorInitInfo& info, const CourseId& courseId); // 00188058
    void setFadeRate(f32 rate); // 00187F20
    void updatePoint(); // 00187F74
    void startOpen(); // 00187F04
    bool isWait(); // 0032BBB4
    void update(); // 0021300C
    void startEmpty(); // 0019C01C

    s32 mSerialIndex; // 8
    CourseMiniature* mMiniature; // C
    al::LiveActor* mPoint; // 10
    CollectCoinBoard* mCollectCoinBoard; // 14
    BalloonMiiIcon* mMysteryBoxMii; // 18
    BalloonMiiIcon* mPresentMii; // 1C
};
