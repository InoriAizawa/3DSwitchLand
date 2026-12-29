#include "Demo/DemoPoleGoal.hpp"

#include "Demo/DemoSceneObj.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Nerve/DemoPoleGoalNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementStringArg.hpp"
#include "Library/Resource/FileLoaderIsExist.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/PoleGoal.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetFunction.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

void DemoPoleGoal::init(const al::ActorInitInfo& info)
{
    const char* modelName;
    const char* suffixName;
    modelName = NULL;
    if (al::tryGetStringArg(&modelName, info, "ModelName")) {
        if (al::isEqualString(modelName, "PoleGoal")) {
            mIsSuper = false;
        } else {
            if (!al::isEqualString(modelName, "PoleGoalSuper") && !al::isEqualString(modelName, "PoleGoalLast")) goto L30;
            mIsSuper = true;
        }
        sead::FormatFixedSafeString<64> archivePath("ObjectData/%s.szs", modelName);
        if ((al::isExistFile(archivePath.cstr()) ^ 1) == 0) {
            suffixName = NULL;
            al::tryGetStringArg(&suffixName, info, "SuffixName");
            al::initActorWithArchiveName(this, info, modelName, suffixName);
            al::updatePoseMtx(this, &this->DemoSceneObj::mBaseMtx);
            al::invalidateClipping(this);
            al::initNerve(this, &sDemoPoleGoalNrvWait, 0);
            makeActorDead();
            return;
        }
    }
L30:;
    al::initActorPoseTRSV(this);
    makeActorDead();
}

void DemoPoleGoal::setBaseMtx(sead::Matrix34f* mtx)
{
    sead::Matrix34f matrix;
    sead::Vector3f vector;
    f32 offsetMax;
    s32 heightRate;
    bool isSuper;
    f32 x36;
    f32 offsetMin;
    al::multMtx(&matrix, *mtx, DemoSceneObj::mBaseMtx);
    al::updatePoseMtx(this, &matrix);
    al::LiveActor* flagModel = al::getSubActor(this, "\212\370\203\202\203\146\203\213" /* 旗モデル */);
    if (flagModel) al::updatePoseMtx(flagModel, &matrix);
    const char* animName = rp::getLastCourseGoalFlagAnimName();
    if (!animName) {
        al::startMtpAnim(this, "KoopaFlag");
        if (!flagModel) goto L3E;
        al::startMtpAnim(flagModel, "Disappear");
    } else {
        al::startMtpAnim(this, "Disappear");
        if (!flagModel) goto L3E;
        flagModel->makeActorAppeared();
        al::startMtpAnim(flagModel, animName);
        al::tryStartAction(flagModel, "Wait");
    }
    heightRate = rp::getLastCourseGoalHeightRate();
    isSuper = mIsSuper;
    x36 = (f32)heightRate;
    if (isSuper) offsetMax = 620.0f;
    if (!isSuper) {
        offsetMax = 690.0f;
        offsetMin = 150.0f;
    } else {
        offsetMin = 230.0f;
    }
    al::calcTransLocalOffsetY(&vector, this, al::lerpValue(x36 * 0.01f, offsetMin, offsetMax));
    al::setTrans(flagModel, vector);
L3E:;
    makeActorAppeared();
}

DemoPoleGoal::DemoPoleGoal(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mIsSuper = false;
}

const char* rp::getLastCourseGoalFlagAnimName()
{
    return rp::getGoalFlagAnimNameByCourse(getGameDataHolder()->getCurrentFile()->getLastCourseIndex());
}

s32 rp::getLastCourseGoalHeightRate()
{
    s32 v = getGameDataHolder()->getCurrentFile()->getLastCourseIndex();
    return getGameDataHolder()->getCurrentFile()->getGoalHeightRate(v);
}

void DemoPoleGoalNrvWait::execute(al::NerveKeeper* a1)
{

}
