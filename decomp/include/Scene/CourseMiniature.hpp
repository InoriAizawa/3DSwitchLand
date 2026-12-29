#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }
namespace al { class RumbleCalculatorCosMultLinear; }

// The miniature of a course with what can stand in its place: a box if the course is still closed, a flag, an opened present.
// 0x78 bytes
class CourseMiniature : public al::MapObjActor
{
public:
    CourseMiniature(const sead::SafeString& name); // 0019C058
    virtual void kill(); // 0019BFB0 v14
    void initFlag(const al::ActorInitInfo& info, const char* miniatureName, bool isCleared); // 0019BB80
    void initLock(const al::ActorInitInfo& info, bool isClosed); // 0019BC74
    void initEmpty(const al::ActorInitInfo& info, const char* miniatureName, bool isEmpty); // 0019BD60
    void startReaction(); // 0019BE30
    void initModel(const al::ActorInitInfo& info, const char* miniatureName, const sead::Vector3f& trans, bool isRotate, bool isClosed, const char* suffix); // 0019BE60
    void exeReaction(); // 0019BA6C
    void startOpen(); // 0019BE3C
    bool isWait(); // 0032DB7C
    void startEmpty(); // 0019C024

    f32 mRotateSpeed; // 60
    al::LiveActor* mModel; // 64
    al::LiveActor* mLockModel; // 68
    al::LiveActor* mEmptyModel; // 6C
    al::LiveActor* mFlagModel; // 70
    al::RumbleCalculatorCosMultLinear* mScaleSpring; // 74
};
