#include "Boss/SphereHitInfo.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Boss/Punpun.hpp"
#include "Boss/PunpunBoomerang.hpp"
#include "Boss/PunpunBoomerangKill.hpp"
#include "Boss/PunpunStateAttack.hpp"
#include "Boss/PunpunStateBattle.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Boss/PunpunStateBattleParam.hpp"
#include "Boss/PunpunStateShellAttack.hpp"
#include "Boss/PunpunStateShellAttackParts.hpp"
#include "Boss/PunpunStateShellAttackRecoverShell.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/Collider.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStateScale.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/Matrix44AndVector.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PunpunStateAttackNrvCatch.hpp"
#include "Library/Nerve/PunpunStateAttackNrvThrowEnd.hpp"
#include "Library/Nerve/PunpunStateAttackNrvThrowWait.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvBrake.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvChangeShell.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvJump.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvJumpStart.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvRecoverShell.hpp"
#include "Library/Nerve/PunpunStateShellAttackNrvRecoverShellStart.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sound/SeHoldWithParam.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Scene/PatapataWingWarperIsStart.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

void PunpunStateBattle::returnToDefaultCamera()
{
    mPunpun->endShellAttackCamera();
    mPunpun->startDefaultCamera();
}

bool Punpun::startDefaultCamera()
{
    s32 defaultCamera = (s32)mDefaultCamera;
    if (defaultCamera != 0) {
        al::startCamera((al::CameraTicket*)defaultCamera);
        defaultCamera = 1;
    }
    return defaultCamera;
}

bool Punpun::endShellAttackCamera()
{
    s32 shellAttackCamera = (s32)mShellAttackCamera;
    if (shellAttackCamera != 0) {
        al::endCamera((al::CameraTicket*)shellAttackCamera);
        shellAttackCamera = 1;
    }
    return shellAttackCamera;
}

bool PunpunStateBattle::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    return false;
}

void PunpunStateBattle::updateHead()
{
    sead::Vector3f playerPos;
    sead::Matrix34f headMtx;
    sead::Vector3f up;
    sead::Vector3f front;
    f32 z;
    if (!isLookAtPlayer()) {
        mHeadDegree *= *mParam->mHeadDampRate;
        return;
    }
    playerPos = *&sead::Vector3f::zero;
    rp::getPlayerLookAtPos(&playerPos);
    nn::math::MTX34Copy(&headMtx, &sIdentityMatrix34);
    front = *&sead::Vector3f::zero;
    al::calcFrontDir(&front, mPunpun);
    sead::Vector3f* vector3f = &al::getTrans(mPunpun);
    sead::Vector3f* vector3f2 = &al::getGravity(mPunpun);
    f32 x17 = -vector3f2->z;
    f32 x18 = -vector3f2->y;
    up.x = -vector3f2->x;
    up.y = x18;
    up.z = x17;
    al::makeMtxFrontUpPos(&headMtx, front, up, *vector3f);
    invertMatrix(&headMtx, &headMtx);
    transformVector(&playerPos, &headMtx, &playerPos);
    f32 degree = 0.0f;
    z = playerPos.z;
    if (z > degree) {
        f32 x32 = playerPos.x;
        f32 x33 = acosF(x32 / __builtin_sqrtf(x32 * x32 + degree * degree + z * z));
        f32 headDegreeMax = *mParam->mHeadDegreeMax;
        degree = 90.0f - x33 * 57.295776f;
        if (degree < -headDegreeMax) {
            degree = -headDegreeMax;
        } else if (degree > headDegreeMax) {
            degree = headDegreeMax;
        }
    }
    f32 headDampRate = *mParam->mHeadDampRate;
    mHeadDegree = mHeadDegree * headDampRate + degree * (1.0f - headDampRate);
}

void PunpunStateBattle::attackSensor(al::HitSensor* self, al::HitSensor* other)
{

}

void PunpunStateBattle::control()
{
    if (rp::isPlayerOnGround()) {
        sead::Vector3f* vector3f = &rp::getPlayerTrans();
        f32 x5 = vector3f->x;
        f32 y = vector3f->y;
        mPlayerGroundPos.z = vector3f->z;
        mPlayerGroundPos.x = x5;
        mPlayerGroundPos.y = y;
    }
    updateHead();
    updateEye();
    Punpun* punpun = mPunpun;
    rp::updateItemScaleState(punpun, (al::NerveStateBase*)punpun->mScaleState);
    if (!rp::isPatapataWingWarpStart()) return;
    rp::setPatapataWingWarpBgm("AfterBattle");
}

void PunpunStateBattle::updateEye()
{
    sead::Vector3f vector3;
    sead::Matrix34f matrix;
    sead::Vector3f playerPos;
    sead::Vector3f vector2;
    sead::Vector3f eyeOffset;
    sead::Vector3f vector;
    playerPos = *&sead::Vector3f::zero;
    rp::getPlayerLookAtPos(&playerPos);
    nn::math::MTX34Copy(&matrix, &sIdentityMatrix34);
    al::makeMtxSRT(&matrix, mPunpun);
    invertMatrix(&matrix, &matrix);
    transformVector(&playerPos, &matrix, &playerPos);
    eyeOffset = *&sead::Vector3f::zero;
    f32 z = playerPos.z;
    if (z > 0.0f) {
        f32 x17 = playerPos.x;
        f32 y = playerPos.y;
        f32 distance = __builtin_sqrtf(x17 * x17 + y * y + z * z);
        eyeOffset.y = y / distance * *mParam->mEyeMoveMax;
        f32 x19 = -x17 / distance * *mParam->mEyeMoveMax;
        eyeOffset.z = x19;
        f32 eyePopOutRate = *mParam->mEyePopOutRate;
        if (!(x19 > 0.0f)) x19 = -x19;
        eyeOffset.x = x19 * -eyePopOutRate;
    }
    vector.setMul(eyeOffset, 1.0f - *mParam->mEyeDampRate);
    vector3 = vector;
    vector.setMul(mEyeOffset, *mParam->mEyeDampRate);
    vector2 = vector;
    vector.setAdd(vector3, vector2);
    mEyeOffset = vector;
}

PunpunStateBattle::PunpunStateBattle(const char* name, Punpun* punpun)
{
    mPunpun = punpun;
    mStateAttack = NULL;
    mStateShellAttack = NULL;
    mStateMove = NULL;
    mFireBallHitCount = 0;
    mParam = NULL;
    mHeadDegree = 0.0f;
    mEyeOffset = *&sead::Vector3f::zero;
    f32 z = sead::Vector3f::zero.z;
    copy<2>(&mPlayerGroundPos, (void*)&sead::Vector3f::zero);
    mPlayerGroundPos.z = z;
    void* p = operator new(0x14);
    if (p) {
        Punpun* punpun2 = mPunpun;
        void* p2 = p;
        field<s32>(p2, 0x0) = (s32)al::getActorParamF32(punpun2, "\223\252[\215\305\221\345\211\361\223\135\212\160\223\170]" /* 頭[最大回転角度] */);
        field<s32>(p2, 0x4) = (s32)al::getActorParamF32(punpun2, "\223\252[\211\361\223\135\221\254\223\170\214\270\221\254\227\246]" /* 頭[回転速度減速率] */);
        field<s32>(p2, 0x8) = (s32)al::getActorParamF32(punpun2, "\226\332\213\312[\215\305\221\345\210\332\223\256\227\312]" /* 目玉[最大移動量] */);
        field<s32>(p2, 0xC) = (s32)al::getActorParamF32(punpun2, "\226\332\213\312[\214\270\221\254\227\246]" /* 目玉[減速率] */);
        p = p2;
        field<s32>(p2, 0x10) = (s32)al::getActorParamF32(punpun2, "\226\332\213\312[\224\362\217\157\202\265\227\175\202\246\227\246]" /* 目玉[飛出し抑え率] */);
    }
    mParam = (PunpunStateBattleParam*)p;
    al::initJointLocalXRotator(mPunpun, &mHeadDegree, "Head");
    al::initJointLocalTransController(mPunpun, &mEyeOffset, "EyeL");
    al::initJointLocalTransController(mPunpun, &mEyeOffset, "EyeR");
    al::startMclAnim(mPunpun, "Normal");
}

void PunpunStateBattle::kill()
{
    rp::killBoomerangs(mPunpun->mBoomerangs);
    mHeadDegree = 0.0f;
    mEyeOffset.x = 0.0f;
    mEyeOffset.y = 0.0f;
    mEyeOffset.z = 0.0f;
    mIsDead = true;
}

bool al::isNewNerve(al::IUseNerve* user)
{
    al::NerveKeeper* nerveKeeper = user->getNerveKeeper();
    return nerveKeeper->mStep < 0 ? 1 : 0;
}

void PunpunStateShellAttack::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    sead::Vector3f dirToSelf;
    sead::Vector3f otherMoveDir;
    sead::Vector3f selfMoveDir;
    sead::Vector3f vector;
    if (!al::isNerve((al::LiveActor*)this, &sPunpunStateShellAttackNrvChangeShell) && !al::isNerve((al::LiveActor*)this, &sPunpunStateShellAttackNrvRecoverShellStart) && !al::isNerve((al::LiveActor*)this, &sPunpunStateShellAttackNrvRecoverShell)) {
        if (!al::isNerve((al::LiveActor*)this, &sPunpunStateShellAttackNrvJump)) {
            if (al::isSensorName(other, "Foot")) goto L72;
        } else {
            al::LiveActor* liveActor = self->mParentActor;
            al::LiveActor* liveActor2 = other->mParentActor;
            vector.setSub(self->mPosition, other->mPosition);
            dirToSelf = vector;
            sead::Vector3f* vector3f = &al::getGravity(liveActor2);
            f32 x25 = -vector3f->x;
            f32 x26 = -vector3f->y;
            f32 x27 = -vector3f->z;
            if (al::normalizeOrZero(&dirToSelf) || dirToSelf.x * x25 + dirToSelf.y * x26 + dirToSelf.z * x27 < 0.34202015f) goto L72;
            al::tryNormalize(&selfMoveDir, al::getVelocity(liveActor));
            al::tryNormalize(&otherMoveDir, al::getVelocity(liveActor2));
            if ((0.0f <= selfMoveDir.x * x25 + selfMoveDir.y * x26 + selfMoveDir.z * x27 && 0.0f >= otherMoveDir.x * x25 + otherMoveDir.y * x26 + otherMoveDir.z * x27) || mTrampleInvalidTimer > 0 || al::isSensorName(other, "Foot")) goto L72;
        }
        al::sendMsgEnemyAttack(other, self);
    }
L72:;
    al::sendMsg42(other, self);
}

void PunpunStateAttack::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    bool isEye = al::isSensorEye(self);
    if (isEye) {
        s32 i = 0;
        for (;;) {
            sead::PtrArrayImpl* boomerangs = mBoomerangs;
            void** ptrNum = (void**)boomerangs->mPtrNum;
            void** p = ptrNum;
            s32 v2 = i;
            if ((s32)p <= v2) return;
            if ((u32)(s32)p > (u32)v2) ptrNum = boomerangs->mPtrs;
            void* boomerang = (u32)(s32)p > (u32)v2 ? ptrNum[i] : NULL;
            if ((s32)other->mParentActor == (s32)boomerang) break;
            i++;
        }
        sead::PtrArrayImpl* boomerangs2 = mBoomerangs;
        void* p3 = (u32)boomerangs2->mPtrNum > (u32)i ? boomerangs2->mPtrs[i] : NULL;
        mCaughtBoomerang = (PunpunBoomerang*)p3;
        s32 isCatchable = vcall<s32>(p3, 0x6C);
        if (isCatchable != 0) {
            bool v5 = al::isNerve((al::LiveActor*)this, &sPunpunStateAttackNrvThrowWait);
            if (v5 || al::isNerve((al::LiveActor*)this, &sPunpunStateAttackNrvThrowEnd) || al::isNerve((al::LiveActor*)this, &sPunpunStateAttackNrvThrowWait)) {
                PunpunBoomerang* caughtBoomerang3 = mCaughtBoomerang;
                caughtBoomerang3->startCatch();
                al::setNerve((al::LiveActor*)this, &sPunpunStateAttackNrvCatch);
                return;
            }
            PunpunBoomerang* caughtBoomerang = mCaughtBoomerang;
            caughtBoomerang->startCatch();
            PunpunBoomerang* caughtBoomerang2 = mCaughtBoomerang;
            caughtBoomerang2->kill();
            mCaughtBoomerang = NULL;
        }
    }
}

void PunpunStateBattle::reactFireBall(u32 msg)
{
    al::startMclAnim(mPunpun, "ReactionFireBall");
    al::startHitReaction(mPunpun, "\217\254\203\137\203\201\201\133\203\127" /* 小ダメージ */);
    if (!al::isMsgPlayerFireBallAttack(msg) && mPunpun->mScaleState->isReaction(0x14)) return;
    mPunpun->mScaleState->startReaction();
}

bool rp::isMsgFireBallOrBoomerangReflect(u32 msg)
{
    bool v;
    if (!al::isMsgPlayerFireBallAttack(msg)) {
        v = al::isMsgPlayerBoomerangReflect(msg);
        if (!v) return v;
    }
    v = true;
    return v;
}

bool rp::isMsgBlowDownNoBoomerang(u32 msg)
{
    bool v;
    if (al::isMsgPlayerBoomerangAttack(msg)) {
        v = false;
    } else {
        if (!rp::isMsgBlowDown(msg)) {
            v = al::isMsgPlayerBoomerangReflect(msg);
            if (!v) return v;
        }
        v = true;
    }
    return v;
}

bool al::isCollidedGroundOrWallEdge(al::LiveActor* actor)
{
    if (!al::isCollidedGround(actor) && !al::isCollidedGroundEdge(actor)) {
        al::Collider* collider = actor->mCollider;
        if (!(collider->mWallDepth >= 0.0f) || (!collider->mWallHitInfo.isCollisionAtEdge() && !collider->mWallHitInfo.isCollisionAtCorner())) return false;
    }
    return true;
}

void PunpunStateBattle::reactTrample()
{
    al::startHitReaction(mPunpun, "\223\245\202\335" /* 踏み */);
}

bool PunpunStateBattle::isLookAtPlayer()
{
    return true;
}

bool PunpunStateBattle::isDownByDeathArea()
{
    return false;
}

bool al::SphereHitInfo::isCollisionAtEdge()
{
    u8 hitLocation = mHitLocation;
    return hitLocation != 2 && hitLocation != 3 && hitLocation != 4 ? 0 : 1;
}

bool al::SphereHitInfo::isCollisionAtCorner()
{
    u8 hitLocation = mHitLocation;
    return hitLocation != 5 && hitLocation != 6 && hitLocation != 7 ? 0 : 1;
}
