#include "MapObj/FireBarCore.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/FireBar.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern f32 data_003F2754;

void FireBarCore::endClipped()
{
    al::LiveActor::endClipped();
    for (s32 i = 0; mFireBarNum > i; i++) {
        FireBar* fireBars = mFireBars[i];
        fireBars->endClipped();
    }
}

void FireBarCore::startClipped()
{
    al::LiveActor::startClipped();
    for (s32 i = 0; mFireBarNum > i; i++) {
        FireBar* fireBars = mFireBars[i];
        fireBars->startClipped();
    }
}

void FireBarCore::init(const al::ActorInitInfo& info)
{
    sead::Matrix34f matrix;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    s32 lengthType;
    const char* objectName;
    sead::Vector3f vector;
    s32 fireBarNum;
    al::initActorWithArchiveName(this, info, "NeedleBarCore", NULL);
    lengthType = 0;
    al::tryGetObjectName(&objectName, info);
    if (!al::isEqualString(objectName, "FireBar4m")) {
        if (al::isEqualString(objectName, "FireBar8m")) {
            lengthType = 1;
            al::setClippingInfo(this, NULL, 1000.0f);
        }
    } else {
        lengthType = 0;
        al::setClippingInfo(this, NULL, 500.0f);
    }
    al::tryGetArg0(&mFireBarNum, info);
    al::tryGetArg1(&mRotateSpeed, info);
    mFireBars = (FireBar**)operator new[](mFireBarNum << 2);
    s32 i = 0;
    s32 v16 = i;
    if (mFireBarNum > 0) {
        do {
            f32 angleRadian = mAngle * 0.017453292f;
            f32 dirX = cosF(angleRadian);
            f32 dirZ = sinF(angleRadian);
            vector2.x = dirX;
            vector2.y = 0.0f;
            vector2.z = dirZ;
            vector.setMul(sead::Vector3f::ey, data_003F2754);
            vector3 = vector;
            al::makeMtxFrontUpPos(&matrix, vector2, sead::Vector3f::ey, vector3);
            void* fireBar_ = operator new(0xDC);
            if (!fireBar_) {
                mFireBars[i] = (FireBar*)fireBar_;
            } else {
                new (fireBar_) FireBar("\203\164\203\100\203\103\203\101\201\133\203\157\201\133" /* ファイアーバー */, (al::ActorInitInfo*)&info, &matrix, getBaseMtx(), &lengthType);
                mFireBars[i] = (FireBar*)fireBar_;
            }
            fireBarNum = mFireBarNum;
            v16++;
            i++;
            mAngle = 360.0f / (f32)fireBarNum + mAngle;
        } while (fireBarNum > v16);
    }
    makeActorAppeared();
}

void FireBarCore::control()
{
    sead::Matrix34f matrix;
    sead::Vector3f vector;
    sead::Quatf quatf;
    mAngle = al::modf(mAngle + mRotateSpeed + 360.0f, 360.0f);
    vector.x = 0.0f;
    vector.y = -1.0f;
    vector.z = 0.0f;
    makeQuat(&quatf, &vector, mAngle * 0.017453292f);
    makeRotation(&matrix, &quatf);
    al::multMtx(&matrix, *getBaseMtx(), matrix);
    for (s32 i = 0; mFireBarNum > i; i++) {
        mFireBars[i]->updatePose(matrix);
    }
}

FireBarCore::FireBarCore(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mFireBarNum = 1;
    mFireBars = NULL;
    mRotateSpeed = -1.0f;
    mAngle = 0.0f;
}

void FireBar::updatePose(const sead::Matrix34f& mtx)
{
    al::multMtx(&mMtx, mtx, mLocalMtx);
    al::updatePoseMtx(this, &mMtx);
}
