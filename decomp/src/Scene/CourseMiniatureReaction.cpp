#include "Scene/CourseMiniatureReaction.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RumbleCalculatorCosMultLinear.hpp"
#include "Library/Nerve/CourseMiniatureNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/EntranceCameraObj.hpp"
#include "Scene/CourseMiniature.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void CourseMiniature::exeReaction()
{
    if (al::isFirstStep(this)) mScaleSpring->start(0);
    al::LiveActor* lockModel = mLockModel;
    al::LiveActor* model = mModel;
    if (lockModel && al::isAlive(lockModel) != 0) {
        model = mLockModel;
    } else {
        al::LiveActor* emptyModel = mEmptyModel;
        if (emptyModel && al::isAlive(emptyModel) != 0) model = mEmptyModel;
    }
    al::addRotateY(model, mRotateSpeed);
    al::LiveActor* flagModel = mFlagModel;
    if (flagModel && al::isAlive(flagModel) != 0) al::addRotateY(mFlagModel, mRotateSpeed);
    mScaleSpring->calc();
    f32 scale = mScaleSpring->mRumble.y + 1.0f;
    al::setScaleAll(mModel, scale);
    al::LiveActor* flagModel2 = mFlagModel;
    if (flagModel2 && al::isAlive(flagModel2) != 0) al::setScaleAll(mFlagModel, scale);
    al::RumbleCalculatorCosMultLinear* scaleSpring = mScaleSpring;
    if (scaleSpring->mStep < scaleSpring->mMaxStep) return;
    al::setNerve(this, &sCourseMiniatureNrvWait);
}
