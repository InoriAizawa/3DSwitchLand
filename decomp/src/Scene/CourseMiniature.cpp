#include "Scene/CourseMiniatureParts.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "Scene/CourseMiniature.hpp"
#include "Scene/CourseSelectCourse.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void CourseMiniature::kill()
{
    al::LiveActor::kill();
    al::LiveActor* model = mModel;
    model->kill();
    al::LiveActor* lockModel = mLockModel;
    if (lockModel) lockModel->kill();
    al::LiveActor* emptyModel = mEmptyModel;
    if (emptyModel) emptyModel->kill();
    al::LiveActor* flagModel = mFlagModel;
    if (!flagModel) return;
    flagModel->kill();
}

void CourseSelectCourse::startEmpty()
{
    mMiniature->startEmpty();
}

// The mystery box or present is used up: its model disappears and the empty place takes over.
void CourseMiniature::startEmpty()
{
    al::startHitReactionDisappear(mModel);
    al::LiveActor* model = mModel;
    model->kill();
    al::LiveActor* emptyModel = mEmptyModel;
    emptyModel->appear();
}

CourseMiniature::CourseMiniature(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mRotateSpeed = 0.0f;
    mModel = NULL;
    mLockModel = NULL;
    mEmptyModel = NULL;
    mFlagModel = NULL;
    mScaleSpring = NULL;
}
