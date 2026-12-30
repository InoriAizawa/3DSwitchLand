#include "Library/LiveActor/PartsModelParts.hpp"

#include "Enemy/HitSensor.hpp"
#include "Library/Camera/CameraVerticalAbsorberLoad.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern const char* data_003F1340;

bool al::PartsModel::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (mIsHiddenWithParent) return false;
    al::LiveActor* parentActor = mParentActor;
    return parentActor->receiveMsg(msg, other, self);
}

void al::PartsModel::control()
{
    if (mParentActor->mFlags.mIsDead || mParentActor->mFlags.mIsClipped) {
        if (!mIsHiddenWithParent) {
            alActorSystemFunction::removeFromExecutorDraw(this);
            if (al::isExistShadow(this)) al::hideShadowKeeper(this);
            if (al::isExistSilhouetteModel(this)) al::hideSilhouetteModel(this);
            mIsHiddenWithParent = true;
        }
        return;
    }
    if (mIsHiddenWithParent) {
        alActorSystemFunction::addToExecutorDraw(this);
        if (al::isExistShadow(this)) al::validateShadow(this);
        if (al::isExistSilhouetteModel(this)) al::showSilhouetteModel(this);
        mIsHiddenWithParent = false;
    }
    updatePose();
}

void al::PartsModel::updatePose()
{
    sead::Vector3f zero2;
    sead::Vector3f rotate;
    sead::Vector3f zero3;
    sead::Matrix34f rotateMtx;
    sead::Matrix34f transMtx;
    sead::Matrix34f localMtx;
    sead::Matrix34f matrix;
    if (!mIsUseLocalPose) {
        al::updatePoseMtx(this, mParentMtx);
        return;
    }
    f32 x5 = mLocalRotate.z * 0.017453292f;
    f32 x6 = mLocalRotate.y * 0.017453292f;
    rotate.x = mLocalRotate.x * 0.017453292f;
    zero3.x = 0.0f;
    zero3.y = 0.0f;
    zero3.z = 0.0f;
    rotate.y = x6;
    rotate.z = x5;
    al::makeMtxRT(&rotateMtx, rotate, zero3);
    zero2.x = 0.0f;
    zero2.y = 0.0f;
    zero2.z = 0.0f;
    al::makeMtxRT(&transMtx, zero2, mLocalTrans);
    al::multMtx(&localMtx, rotateMtx, transMtx);
    al::multMtx(&matrix, *mParentMtx, localMtx);
    al::updatePoseMtx(this, &matrix);
}

void al::PartsModel::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (mIsHiddenWithParent) return;
    al::LiveActor* parentActor = mParentActor;
    parentActor->attackSensor(self, other);
}

void al::PartsModel::initPartsModelBySuffix(al::LiveActor* parent, const al::ActorInitInfo& info, const char* archiveName, const char* initFileSuffix, sead::Matrix34f* parentMtx)
{
    mParentMtx = parentMtx;
    mParentActor = parent;
    al::initChildActorWithArchiveNameNoPlacementInfo(this, info, archiveName, initFileSuffix);
    sead::FormatFixedSafeString<128> string("[PartsModel] %s", mActorName);
    string.assureTermination();
    al::invalidateClipping(this);
    makeActorAppeared();
}

void al::PartsModel::initPartsModelByFixFile(al::LiveActor* parent, const al::ActorInitInfo& info, const char* archiveName, const char* initFileSuffix, const char* fixFileSuffix)
{
    const char* jointName;
    mParentActor = parent;
    mParentMtx = parent->getBaseMtx();
    al::initChildActorWithArchiveNameNoPlacementInfo(this, info, archiveName, initFileSuffix);
    al::invalidateClipping(this);
    sead::FormatFixedSafeString<128> fixFileName;
    al::createFileNameBySuffix(&fixFileName, data_003F1340, fixFileSuffix);
    if (al::isExistModelResourceYaml(mParentActor, fixFileName.cstr(), NULL)) {
        al::ByamlIter byamlIter(al::getModelResourceYaml(mParentActor, fixFileName.cstr(), NULL));
        jointName = NULL;
        byamlIter.tryGetStringByKey(&jointName, "JointName");
        const char* jointName2 = jointName;
        if (jointName2) mParentMtx = al::getJointMtxPtr(mParentActor, jointName2);
        al::tryGetByamlV3f(&mLocalTrans, byamlIter, "LocalTrans");
        al::tryGetByamlV3f(&mLocalRotate, byamlIter, "LocalRotate");
        if (!al::isNearZero(mLocalTrans, 0.001f) || !al::isNearZero(mLocalRotate, 0.001f)) mIsUseLocalPose = true;
    }
    makeActorAppeared();
}

void al::PartsModel::makeActorAppeared()
{
    updatePose();
    al::LiveActor::makeActorAppeared();
}

bool al::isExistSilhouetteModel(al::LiveActor* actor)
{
    s32 silhouetteModel = (s32)actor->mModelKeeper->mSilhouetteModel;
    if (silhouetteModel != 0) silhouetteModel = 1;
    return silhouetteModel;
}

al::PartsModel::PartsModel(const char* name)
    : al::LiveActor(name)
{
    mParentActor = NULL;
    mParentMtx = NULL;
    mIsUseLocalPose = false;
    mLocalTrans.x = 0.0f;
    mLocalTrans.y = 0.0f;
    mLocalTrans.z = 0.0f;
    mLocalRotate.x = 0.0f;
    mLocalRotate.y = 0.0f;
    mLocalRotate.z = 0.0f;
    mIsHiddenWithParent = false;
}

void al::hideSilhouetteModel(al::LiveActor* actor)
{
    al::LiveActor* silhouetteModel = actor->mModelKeeper->mSilhouetteModel;
    if (!silhouetteModel->mFlags.mIsHideModel) {
        if (!silhouetteModel->mFlags.mIsDead && !silhouetteModel->mFlags.mIsClipped) {
            al::ModelKeeper* modelKeeper = silhouetteModel->mModelKeeper;
            if (modelKeeper) modelKeeper->hide();
            if (silhouetteModel->mShadowKeeper) al::hideShadowKeeper(silhouetteModel);
            alActorSystemFunction::removeFromExecutorDraw(silhouetteModel);
        }
        silhouetteModel->mFlags.mIsHideModel = true;
    }
}
