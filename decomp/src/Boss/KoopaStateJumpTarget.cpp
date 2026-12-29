#include "Boss/KoopaStateJumpTarget.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaJumpKind.hpp"
#include "Boss/KoopaStateJump.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Types.hpp"

// In the player's area Bowser jumps close to them and shows an opening every few jumps; in another area he follows or jumps around.
void KoopaStateJump::decideTarget()
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f playerTrans;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 v5;
    sead::Vector3f* vector3f5;
    Koopa* koopa2;
    sead::Vector3f* vector3f4;
    s32 v4;
    Koopa* koopa;
    s32 playerAreaId_ = mKoopa->getPlayerAreaId();
    s32 v2 = mKoopa->getMovePointAreaId();
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    f32 x = vector3f->x;
    f32 y = vector3f->y;
    playerTrans.z = vector3f->z;
    playerTrans.x = x;
    playerTrans.y = y;
    rp::calcDirToKoopaSwitch(&vector3, mKoopa);
    sead::Vector3f* vector3f3 = &rp::getPlayerPos();
    f32 x6 = vector3f3->x;
    f32 y2 = vector3f3->y;
    mPlayerTrans.z = vector3f3->z;
    mPlayerTrans.x = x6;
    mPlayerTrans.y = y2;
    if (playerAreaId_ == -1) {
        mJumpKind = cKoopaJumpKind_Far;
        mJumpStep = *mParam->mFarJumpStep;
        vector3f4 = &rp::getPlayerPos();
        v4 = playerAreaId_;
        koopa = mKoopa;
    } else {
        if (playerAreaId_ != v2) {
            if (v2 == -1) {
                mJumpKind = cKoopaJumpKind_Near;
                v5 = playerAreaId_;
                vector3f5 = &playerTrans;
                mJumpStep = *mParam->mNearJumpStep;
                koopa2 = mKoopa;
            } else {
                mJumpKind = cKoopaJumpKind_Around;
                KoopaStateJumpParam* param = mParam;
                mJumpStep = *param->mAroundJumpStep;
                vector.setMul(vector3, *param->mAroundJumpOffset);
                vector4 = vector;
                vector.setAdd(playerTrans, vector4);
                vector2 = vector;
                v5 = playerAreaId_;
                koopa2 = mKoopa;
                vector3f5 = &vector2;
            }
            koopa2->selectMovePointNormal(*vector3f5, v5);
            goto L77;
        }
        KoopaStateJumpParam* param2 = mParam;
        s32 jumpCount = mJumpCount;
        s32 openingJumpNum = *(playerAreaId_ == 0 ? param2->mOpeningJumpNumFirstArea : param2->mOpeningJumpNumOtherArea);
        mJumpCount = jumpCount + 1;
        s32 isShowOpening = jumpCount + 1 >= openingJumpNum ? 1 : 0;
        vector2.setMul(vector3, *mParam->mNearJumpOffset);
        vector5 = vector2;
        vector2.setAdd(playerTrans, vector5);
        vector = vector2;
        mJumpStep = *mParam->mNearJumpStep;
        if (isShowOpening != 0) {
            mJumpCount = 0;
            mJumpKind = cKoopaJumpKind_ShowOpening;
            mKoopa->selectMovePointOpening(vector, playerAreaId_);
            goto L77;
        }
        mJumpKind = cKoopaJumpKind_Near;
        koopa = mKoopa;
        v4 = playerAreaId_;
        vector3f4 = &vector;
    }
    koopa->selectMovePointOther(*vector3f4, v4);
L77:;
    sead::Vector3f* vector3f6 = &mKoopa->getMoveEndTrans();
    sead::Vector3f* vector3f7 = &al::getTrans(mKoopa);
    f32 moveX = vector3f6->x - vector3f7->x;
    f32 moveY = vector3f6->y - vector3f7->y;
    f32 moveZ = vector3f6->z - vector3f7->z;
    if (__builtin_sqrtf(moveX * moveX + moveY * moveY + moveZ * moveZ) > 2000.0f) {
        mIsHighJump = true;
    } else {
        mIsHighJump = false;
    }
    mTurnDegree = 0.0f;
}

// Reckons how far Bowser has to turn in each frame left of the jump.
void KoopaStateJump::updateTurnDegree()
{
    sead::Vector3f front;
    sead::Vector3f dirToPlayer;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 playerAreaId_ = mKoopa->getPlayerAreaId();
    rp::calcDirToKoopaSwitch(&vector, mKoopa);
    sead::Vector3f* vector3f2 = &rp::getPlayerPos();
    f32 x5 = vector3f2->x;
    f32 y = vector3f2->y;
    mPlayerTrans.z = vector3f2->z;
    mPlayerTrans.x = x5;
    mPlayerTrans.y = y;
    if (playerAreaId_ == -1) {
        mTurnDegree = *mParam->mTurnDegree;
        return;
    }
    vector3.setSub(mPlayerTrans, mKoopa->getMoveEndTrans());
    vector2 = vector3;
    al::tryNormalize(&dirToPlayer, vector2);
    al::calcFrontDir(&front, mKoopa);
    f32 cosAngle = dirToPlayer.x * front.x + dirToPlayer.y * front.y + dirToPlayer.z * front.z;
    if (-1.0f > cosAngle) {
        cosAngle = -1.0f;
    } else if (cosAngle > 1.0f) {
        cosAngle = 1.0f;
    }
    f32 degree = acosF(cosAngle) * 57.295776f;
    s32 step = al::getNerveStep((al::IUseNerve*)this);
    mTurnDegree = degree / (f32)(mJumpStep - step);
}
