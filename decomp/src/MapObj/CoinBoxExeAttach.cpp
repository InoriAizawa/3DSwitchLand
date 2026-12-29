#include "MapObj/CoinBoxExeAttach.hpp"

#include "Enemy/HitSensor.hpp"
#include "Enemy/KabeheiMove.hpp"
#include "Enemy/SamboBodyParts.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorTurnVec.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModelParts.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "MapObj/CoinBox.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerSensorMini.hpp"
#include "Player/PlayerSensorModel.hpp"
#include "Player/PlayerSensorState.hpp"
#include "Player/PlayerWearBoxEnable.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void CoinBox::exeAttach()
{
    s32 b50[14];
    f32 y;
    if (al::isFirstStep(this)) {
        mIsMiniAction = false;
        if (!rp::isPlayerMini(mPlayerSensor)) {
            al::tryStartAction(this, "Attach");
        } else {
            al::tryStartAction(this, "AttachMini");
        }
        al::validateShadow(this, "Body");
        al::invalidateShadow(this, "Wait");
        field<f32>(b50, 0x4) = 1.0f;
        field<f32>(b50, 0x8) = 1.0f;
        field<f32>(b50, 0xC) = 1.0f;
        al::setShadowSizeRate(this, "Wait", *(sead::Vector3f*)((s32)b50 + 4));
        mMoveDistance = 0.0f;
        sead::Vector3f* trans = &al::getTrans(this);
        f32 transX = trans->x;
        y = trans->y;
        mLastTrans.z = trans->z;
        mLastTrans.x = transX;
        mLastTrans.y = y;
    }
    if (al::isActionEnd(this)) {
        if (!rp::isPlayerMini(mPlayerSensor)) {
            al::tryStartAction(this, "Wait");
        } else {
            al::tryStartAction(this, "WaitMini");
            mIsMiniAction = true;
        }
    }
    if (mIsMiniAction && !rp::isPlayerMini(mPlayerSensor)) {
        al::tryStartAction(this, "Wait");
        mIsMiniAction = false;
    }
    if (!rp::isPlayerHideModel(mPlayerSensor)) {
        al::showModelIfHide(this);
    } else {
        al::hideModelIfShow(this);
    }
    if (!rp::isPlayerHideSilhouette(mPlayerSensor)) {
        al::showSilhouetteModel(this);
    } else {
        al::hideSilhouetteModel(this);
    }
    bool isDamaged = rp::isPlayerDamaged(mPlayerSensor);
    al::HitSensor* playerSensor = mPlayerSensor;
    if (isDamaged) {
        rp::removeCoinBox(playerSensor, false, false);
        return;
    }
    if (!rp::isPlayerSensorOnGround(playerSensor)) {
        al::setShadowSizeRate(this, "Body", sCoinBoxShadowRateInAir);
    } else {
        al::setShadowSizeRate(this, "Body", sCoinBoxShadowRateOnGround);
    }
    al::updatePoseMtx(this, al::getJointMtxPtr(rp::getPlayerCurrentModel(mPlayerSensor), "JointRoot"));
    ((sead::Vector3f*)b50)->setSub(al::getTrans(this), mLastTrans);
    f32 moveX = field<f32>(b50, 0x0);
    f32 moveY = field<f32>(b50, 0x4);
    f32 moveZ = field<f32>(b50, 0x8);
    f32 distance = __builtin_sqrtf(moveX * moveX + moveY * moveY + moveZ * moveZ);
    if (rp::isPlayerEnableWearBox(mPlayerSensor) && distance > 3.0f) {
        f32 moveDistance = mMoveDistance + distance;
        mMoveDistance = moveDistance;
        if (moveDistance >= 500.0f) {
            al::calcUpDir((sead::Vector3f*)((s32)b50 + 0x28), this);
            if (!rp::isPlayerMini(mPlayerSensor)) {
                al::tryStartAction(this, "Coin");
            } else {
                al::tryStartAction(this, "CoinMini");
            }
            sead::Vector3f* coinTrans = &al::getTrans(this);
            ((sead::Vector3f*)((s32)b50 + 0x1C))->setMul(*(sead::Vector3f*)((s32)b50 + 0x28), 100.0f);
            copy<3>((void*)((s32)b50 + 4), (void*)((s32)b50 + 0x1C));
            ((sead::Vector3f*)((s32)b50 + 0x1C))->setAdd(*coinTrans, *(sead::Vector3f*)((s32)b50 + 4));
            copy<3>((void*)((s32)b50 + 16), (void*)((s32)b50 + 0x1C));
            rp::appearCountUpCoin(this, *(sead::Vector3f*)((s32)b50 + 16));
            s32 coinNum = mCoinNum;
            if (coinNum > 0) {
                mCoinNum = coinNum - 1;
                if (coinNum - 1 <= 0) {
                    rp::removeCoinBox(mPlayerSensor, false, false);
                    return;
                }
            }
            mMoveDistance = 0.0f;
        }
    }
    sead::Vector3f* curTrans = &al::getTrans(this);
    mLastTrans.x = curTrans->x;
    mLastTrans.y = curTrans->y;
    mLastTrans.z = curTrans->z;
}
