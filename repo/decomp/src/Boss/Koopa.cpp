#include "Boss/KoopaCameras.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaBeam.hpp"
#include "Boss/KoopaKillFires.hpp"
#include "Boss/KoopaMovePointInit.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/KoopaParts2.hpp"
#include "Boss/KoopaSequence.hpp"
#include "Boss/KoopaSequenceLast.hpp"
#include "Boss/KoopaSequenceLv1.hpp"
#include "Boss/KoopaSequenceLv2.hpp"
#include "Boss/KoopaSequenceLv3.hpp"
#include "Boss/KoopaStateDemoBlowDamage.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Utsubo.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockPatapataWing.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Collision/CollisionObj.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Joint/JointLookAtAppend.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/ActorInitArchiveSuffix.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/LiveActor/JointLookAtAppend.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/LerpValue.hpp"
#include "Library/Math/ParabolicPath.hpp"
#include "Library/Nerve/KoopaSwitchNrvEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Shadow/ShadowMaskConeCube.hpp"
#include "Library/Stage/StageSwitchAccesser.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchKind.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/KoopaDoor.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/PoleGoal.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Scene/PatapataWingWarperIsStart.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

extern sead::SafeString* data_003F2E98;
extern s32 data_003F2E9C[];
extern s8 data_003F2EAC[];

void KoopaSwitch::forcePress()
{
    al::tryStartAction(this, "PressHipDrop");
    al::setSklAnimFrame(this, 0, al::getSklAnimFrameMax(this, 0));
    al::CollisionObj* offCollision = mOffCollision;
    offCollision->makeActorDead();
    al::validateCollisionParts(this);
    al::setNerve(this, &sKoopaSwitchNrvEnd);
    for (s32 i = 0; mBreakPillarGroup->mActorNum > i; i++) {
        al::HitSensor* hitSensor = al::getHitSensor(this, "Collision");
        al::sendMsg53(al::getHitSensor(mBreakPillarGroup->mActors[i], "Collision"), hitSensor);
    }
    al::tryOnStageSwitchA(&((al::IUseStageSwitch&)*this));
    al::tryOnStageSwitchB(&((al::IUseStageSwitch&)*this));
    al::tryOnSwitchDeadOn(&((al::IUseStageSwitch&)*this));
}

const char* rp::getKoopaArchiveName(const char* koopaName)
{
    for (s32 i = 0; i < 7; i++) {
        if (al::isEqualString(koopaName, (const char*)((s32*)&data_003F2E98)[i * 6])) return (const char*)data_003F2E9C[i * 6];
    }
    return NULL;
}

void Koopa::endSwitchPress()
{
    mParts->mSwitch->endPress();
}

const char* rp::getKoopaName(const al::ActorInitInfo& info)
{
    const char* objectName;
    s32 j;
    objectName = NULL;
    al::tryGetObjectName(&objectName, info);
    if (al::isEqualString(objectName, "Koopa")) {
        s32 i = 0;
        if (al::calcLinkChildNum(info) > 0) {
            for (;;) {
                for (j = 0; j < 7; j++) {
                    if (al::isEqualString(al::getLinksActorObjectName(info, i), (const char*)((s32*)&data_003F2E98)[j * 6])) return (const char*)((s32*)&data_003F2E98)[j * 6];
                }
                i++;
                if (i >= al::calcLinkChildNum(info)) return objectName;
            }
            return (const char*)((s32*)&data_003F2E98)[j * 6];
        }
    }
    return objectName;
}

void Koopa::resetFireRate()
{
    KoopaParts* parts = mParts;
    KoopaFires* fires = parts->mFires;
    KoopaFires* longFires = parts->mLongFires;
    fires->mScaleRate = 1.0f;
    fires->mSpeedRate = 1.0f;
    longFires->mScaleRate = 1.5f;
    longFires->mSpeedRate = 1.0f;
}

void Koopa::startBlowDamage(f32 speedH, f32 speedUp)
{
    sead::Vector3f vector3;
    sead::Vector3f vector;
    al::faceToTarget(this, rp::getPlayerPos());
    vector3 = *&sead::Vector3f::ez;
    al::calcFrontDir(&vector3, this);
    f32 x9 = -vector3.y;
    f32 x10 = -vector3.z;
    vector.x = -vector3.x;
    vector.y = x9;
    vector.z = x10;
    al::calcVelocityBlowDir(al::getVelocityPtr(this), this, vector, speedH, speedUp);
    al::tryStartAction(this, "BlowDamage");
}

void Koopa::shootBeam()
{
    sead::Vector3f vector;
    al::calcLocalOffsetTrans(&vector, this, sKoopaBeamOffset);
    mParts->mBeam->shoot(vector);
}

KoopaSequence* rp::createKoopaSequence(const char* koopaName, Koopa* koopa, const al::ActorInitInfo& info)
{
    void* p;
    if (!al::isEqualString(koopaName, "KoopaLv1")) {
        if (!al::isEqualString(koopaName, "KoopaLv2")) {
            if (!al::isEqualString(koopaName, "KoopaLv3")) {
                if (al::isEqualString(koopaName, "KoopaLast")) {
                    p = operator new(0x18);
                    if (!p) return (KoopaSequence*)p;
                    new (p) KoopaSequenceLast(koopa, info);
                    return (KoopaSequence*)p;
                }
                if (al::isEqualString(koopaName, "KoopaBoneLv1")) {
                    p = operator new(0x14);
                    if (!p) return (KoopaSequence*)p;
                    goto L3F;
                }
                if (al::isEqualString(koopaName, "KoopaBoneLv2")) {
                    p = operator new(0x14);
                    if (!p) return (KoopaSequence*)p;
                    goto L4E;
                }
                p = (void*)al::isEqualString(koopaName, "KoopaBoneLv3");
                if (!p) return (KoopaSequence*)p;
                p = operator new(0x14);
                if (!p) return (KoopaSequence*)p;
            } else {
                p = operator new(0x14);
                if (!p) return (KoopaSequence*)p;
            }
            new (p) KoopaSequenceLv3(koopa);
            return (KoopaSequence*)p;
        }
        p = operator new(0x14);
        if (!p) return (KoopaSequence*)p;
    L4E:;
        new (p) KoopaSequenceLv2(koopa);
        return (KoopaSequence*)p;
    }
    p = operator new(0x14);
    if (!p) return (KoopaSequence*)p;
L3F:;
    new (p) KoopaSequenceLv1(koopa);
    return (KoopaSequence*)p;
}

KoopaParts* rp::createKoopaParts(const char* koopaName, al::MapObjActor* koopa, const al::ActorInitInfo& info)
{
    s32 b20[2];
    s32 i = 0;
    for (;;) {
        bool isFound = al::isEqualString(koopaName, (const char*)((s32*)&data_003F2E98)[i * 6]);
        if (isFound) break;
        i++;
        if (i >= 7) return NULL;
    }
    void* p = operator new(0x28);
    if (p) {
        s32 param = i * 0x18 + (s32)&data_003F2E98;
        s8 isLookAtEyes = field<s8>(param, 0x15);
        const char* fireName = (const char*)field<s32>(param, 0xC);
        const char* secondFireName = (const char*)field<s32>(param, 0x10);
        field<s32>(b20, 0x0) = isLookAtEyes;
        field<s32>(b20, 0x4) = (s32)(isLookAtEyes != 0 ? (void*)&data_0042FFF8 : (void*)&data_00430004);
        new (p) KoopaParts(koopa, info, (const char*)field<s32>(param, 0x8), fireName, secondFireName, field<s32>(b20, 0x0), (sead::Vector3f*)field<s32>(b20, 0x4));
    }
    return (KoopaParts*)p;
}

KoopaCameras* rp::createKoopaCameras(const char* koopaName, al::MapObjActor* koopa, const al::ActorInitInfo& info)
{
    void* p;
    s32 i = 0;
    while (!al::isEqualString(koopaName, (const char*)((s32*)&data_003F2E98)[i * 6])) {
        i++;
        if (i < 7) continue;
        p = NULL;
        return (KoopaCameras*)p;
    }
    return (KoopaCameras*)new KoopaCameras(koopa, info, data_003F2EAC[i * 24]);
}

void Koopa::endBattle()
{
    KoopaSwitch** p = &mParts->mSwitch;
    KoopaSwitch* p2 = *p;
    KoopaSwitch* p3 = p[1];
    if (p2) p2->forcePress();
    if (p3) p3->forcePress();
    kill();
}

KoopaMovePointKeeper::KoopaMovePointKeeper(al::LiveActor* host, const al::ActorInitInfo& info)
{
    f32 z;
    KoopaMovePoint* koopaMovePoint;
    mHost = host;
    mPath = NULL;
    mPointIndex = -1;
    mPoints = NULL;
    sead::Vector3f* vector3f = &al::getTrans(host);
    f32 x = vector3f->x;
    f32 y = vector3f->y;
    mStartTrans.z = vector3f->z;
    mStartTrans.x = x;
    mStartTrans.y = y;
    sead::Quatf* quatf = &al::getQuat(host);
    f32 x6 = quatf->x;
    f32 y2 = quatf->y;
    z = quatf->z;
    mStartQuat.w = quatf->w;
    mStartQuat.x = x6;
    mStartQuat.y = y2;
    mStartQuat.z = z;
    sead::Vector3f* vector3f2 = &al::getTrans(host);
    f32 x7 = vector3f2->x;
    f32 y3 = vector3f2->y;
    mEndTrans.z = vector3f2->z;
    mEndTrans.x = x7;
    mEndTrans.y = y3;
    sead::Quatf* quatf2 = &al::getQuat(host);
    f32 x12 = quatf2->x;
    f32 y4 = quatf2->y;
    f32 z2 = quatf2->z;
    mEndQuat.w = quatf2->w;
    mEndQuat.x = x12;
    mEndQuat.y = y4;
    mEndQuat.z = z2;
    void* p = operator new(0x30);
    if (p) new (p) al::ParabolicPath();
    s32 i = 0;
    mPath = (al::ParabolicPath*)p;
    s32 linkIndex = i;
    if (al::calcLinkChildNum(info) > 0) {
        do {
            if (al::isEqualString(al::getLinksActorObjectName(info, linkIndex), "KoopaMovePoint")) i++;
            linkIndex++;
        } while (al::calcLinkChildNum(info) > linkIndex);
    }
    void* points = operator new(0x14);
    if (points) {
        field<s32>(points, 0x0) = 0;
        field<s32>(points, 0x4) = 0;
        field<s32>(points, 0x8) = 0;
        field<s32>(points, 0xC) = 0;
        field<s32>(points, 0x10) = 0;
    }
    mPoints = (sead::PtrArrayImpl*)points;
    if (i > 0) {
        void* pointBuffer = allocFromHeap(i * 0x1F << 2, NULL, 4);
        if (pointBuffer) {
            s32 v12 = i - 1;
            field<s32>(points, 0xC) = (s32)pointBuffer;
            if (v12 > 0) {
                s32 v13 = 0;
                s32 v14 = i - 1;
                do {
                    v14--;
                    field<s32>(pointBuffer, v13 * 4) = (s32)((u8*)pointBuffer + v13 * 4 + 0x78);
                    v13 += 0x1E;
                } while (v14 != 0);
            }
            field<s32>(pointBuffer, v12 * 120) = 0;
            field<s32>(points, 0x10) = (s32)pointBuffer;
            ((sead::PtrArrayImpl*)points)->setBuffer(i, (u8*)pointBuffer + i * 120);
        }
    }
    s32 j = 0;
    if (al::calcLinkChildNum(info) > 0) {
        do {
            if (al::isEqualString(al::getLinksActorObjectName(info, j), "KoopaMovePoint")) {
                sead::PtrArrayImpl* pointArray = mPoints;
                if (pointArray->mPtrNumMax <= pointArray->mPtrNum) {
                    koopaMovePoint = NULL;
                } else {
                    koopaMovePoint = (KoopaMovePoint*)field<s32>(pointArray, 0xC);
                    if (koopaMovePoint) {
                        field<s32>(pointArray, 0xC) = field<s32>(koopaMovePoint, 0x0);
                        new (koopaMovePoint) KoopaMovePoint();
                    }
                    s32 pointNum = pointArray->mPtrNum;
                    if (pointNum < pointArray->mPtrNumMax) {
                        pointArray->mPtrs[pointNum] = koopaMovePoint;
                        pointArray->mPtrNum++;
                    }
                }
                al::initLinksActor(koopaMovePoint, info, j);
            }
            j++;
        } while (al::calcLinkChildNum(info) > j);
    }
}

KoopaParts::KoopaParts(al::MapObjActor* koopa, const al::ActorInitInfo& info, const char* trueFormArchiveName, const char* fireName, const char* secondFireName, bool isLookAtEyes, sead::Vector3f* a7)
{
    sead::Vector2f vector4;
    sead::Vector2f vector3;
    sead::Vector2f vector2;
    sead::Vector2f vector;
    void* linkActor;
    KoopaBeam* beam;
    mTrueFormModel = NULL;
    mTrueFormLeafModel = NULL;
    mDoor = NULL;
    mSwitch = NULL;
    mLastSwitch = NULL;
    mFires = NULL;
    mLongFires = NULL;
    field<s32>(this, 0x1C) = (s32)a7;
    mBeam = NULL;
    mEyeController = NULL;
    if (trueFormArchiveName) {
        mTrueFormModel = new al::LiveActor("\203\116\203\142\203\160\220\263\221\314" /* クッパ正体 */);
        al::initActorWithArchiveAndSuffix(mTrueFormModel, info, trueFormArchiveName, "Dummy");
        al::LiveActor* trueFormModel = mTrueFormModel;
        trueFormModel->makeActorDead();
        mTrueFormLeafModel = new al::LiveActor("\203\116\203\142\203\160\220\263\221\314\202\314\227\164\202\301\202\317" /* クッパ正体の葉っぱ */);
        al::initActorWithArchiveAndSuffix(mTrueFormLeafModel, info, "SuperLeaf", "DummyModel");
        al::LiveActor* trueFormLeafModel = mTrueFormLeafModel;
        trueFormLeafModel->makeActorDead();
    }
    s32 i = 0;
    if (al::calcLinkChildNum(info) > 0) {
        do {
            if (!al::isEqualString(al::getLinksActorObjectName(info, i), "KoopaSwitch")) {
                if (!al::isEqualString(al::getLinksActorObjectName(info, i), "KoopaSwitchLast")) {
                    if (!al::isEqualString(al::getLinksActorObjectName(info, i), "KoopaDoor")) goto L83;
                    linkActor = new KoopaDoor("\203\116\203\142\203\160\224\340" /* クッパ扉 */);
                    mDoor = (KoopaDoor*)linkActor;
                } else {
                    linkActor = new KoopaSwitch("\203\116\203\142\203\160\215\305\217\111\203\130\203\103\203\142\203\140" /* クッパ最終スイッチ */);
                    mLastSwitch = (KoopaSwitch*)linkActor;
                }
            } else {
                linkActor = new KoopaSwitch("\203\116\203\142\203\160\203\130\203\103\203\142\203\140" /* クッパスイッチ */);
                mSwitch = (KoopaSwitch*)linkActor;
            }
            al::initLinksActor((al::LiveActor*)linkActor, info, i);
        L83:;
            i++;
        } while (al::calcLinkChildNum(info) > i);
    }
    mFires = new KoopaFires(this, info, fireName, 0xA);
    if (secondFireName) {
        KoopaFires* longFires = new KoopaFires(this, info, secondFireName, 5);
        mLongFires = longFires;
        field<f32>(longFires, 0x10) = 1.5f;
    }
    beam = new KoopaBeam("\203\212\203\223\203\117\203\162\201\133\203\200" /* リングビーム */);
    al::initCreateActorNoPlacementInfo((al::LiveActor*)beam, info);
    mBeam = beam;
    if (!isLookAtEyes) {
        mEyeController = al::initJointLookAtController(koopa, 1);
    } else {
        mEyeController = al::initJointLookAtController(koopa, 3);
        vector2.x = 30.0f;
        vector2.y = 40.0f;
        vector4.x = -4.0f;
        vector4.y = 5.0f;
        al::appendJointLookAt(mEyeController, koopa, "EyeL", &vector2, 0.1f, &vector4, &sead::Vector3f::ex, &sead::Vector3f::ey, "Head", &sead::Vector3f::ex, &sead::Vector3f::ey);
        vector4.x = -40.0f;
        vector4.y = -30.0f;
        vector2.x = -4.0f;
        vector2.y = 5.0f;
        al::appendJointLookAt(mEyeController, koopa, "EyeR", &vector4, 0.1f, &vector2, &sead::Vector3f::ex, &sead::Vector3f::ey, "Head", &sead::Vector3f::ex, &sead::Vector3f::ey);
    }
    vector.x = -60.0f;
    vector.y = 30.0f;
    vector3.x = -45.0f;
    vector3.y = 45.0f;
    al::appendJointLookAt(mEyeController, koopa, "Head", &vector3, 0.1f, &vector, &sead::Vector3f::ex, &sead::Vector3f::ey, "Spine", &sead::Vector3f::ex, &sead::Vector3f::ey);
    mEyeController->mIsKeepQuatOutOfView = true;
}

KoopaCameras::KoopaCameras(al::MapObjActor* koopa, const al::ActorInitInfo& info, bool isLast)
{
    mBattleCamera = NULL;
    mDashCamera = NULL;
    mBattleEndCamera = NULL;
    mLastDemoCamera = NULL;
    mRoarCamera = NULL;
    mBattleCamera = al::initObjectCamera(koopa, info, "\203\116\203\142\203\160\220\355\223\254\222\206" /* クッパ戦闘中 */);
    mBattleEndCamera = al::initObjectCamera(koopa, info, "\203\116\203\142\203\160\220\355\223\254\217\111\227\271\203\146\203\202" /* クッパ戦闘終了デモ */);
    if (!isLast) {
        mRoarCamera = al::initAnimCamera(koopa, "DemoRoar", 0x14, 300.0f, 0.4f);
    } else {
        mLastDemoCamera = al::initObjectCamera(koopa, info, "\203\116\203\142\203\160\215\305\217\111\203\146\203\202" /* クッパ最終デモ */);
        mDashCamera = al::initObjectCamera(koopa, info, "\203\116\203\142\203\160\203\137\203\142\203\126\203\205\203\112\203\201\203\211" /* クッパダッシュカメラ */);
    }
}

void KoopaSwitch::endPress()
{
    al::tryOnSwitchDeadOn(&((al::IUseStageSwitch&)*this));
    rp::endBindAndPuppetNull(&mPuppet);
    rp::validateItemStockPatapataWing();
}

bool rp::endBindAndPuppetNull(PlayerBindPuppet** puppet)
{
    PlayerBindPuppet* puppet2 = *puppet;
    puppet2->requestBindEndNormal();
    PlayerBindPuppet* puppet3 = *puppet;
    puppet3->endBind();
    *puppet = NULL;
    return false;
}

void al::tryOnStageSwitchB(al::IUseStageSwitch* user)
{
    al::StageSwitchAccesser* stageSwitchAccesser;
    al::StageSwitchKeeper* stageSwitchKeeper = user->getStageSwitchKeeper();
    if (!stageSwitchKeeper) {
        stageSwitchAccesser = NULL;
    } else {
        al::StageSwitchAccesser* stageSwitchAccesser2 = stageSwitchKeeper->getStageSwitchAccesser(cStageSwitchKind_B);
        stageSwitchAccesser = stageSwitchAccesser2;
        if (!stageSwitchAccesser) return;
        stageSwitchAccesser2->isTypeKillDeadOn();
    }
    if (stageSwitchAccesser && stageSwitchAccesser->FUN_0024e734() && !stageSwitchAccesser->isOnSwitch()) al::onStageSwitch(stageSwitchAccesser);
}

bool Koopa::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    s32 v;
    if (!al::isMsgPlayerFireBallAttack(msg) && !al::isMsgPlayerBoomerangAttack(msg)) {
        if (!al::isMsgPlayerBoomerangBreak(msg)) {
            KoopaSequence* sequence = mSequence;
            return sequence->receiveMsg(msg, other, self);
        }
        v = 1;
    } else {
        rp::startHitReactionAttackerByMsg(msg, self, other);
        v = 1;
    }
    return v;
}

void Koopa::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isSensorMapObj(other) || al::isSensorCollisionParts(other)) {
        al::sendMsg53(other, self);
        return;
    }
    KoopaSequence* sequence = mSequence;
    sequence->attackSensor(self, other);
}

void Koopa::init(const al::ActorInitInfo& info)
{
    const char* p = rp::getKoopaName(info);
    al::initActorWithArchiveName(this, info, rp::getKoopaArchiveName(p), NULL);
    mParts = rp::createKoopaParts(p, this, info);
    mMovePointKeeper = new KoopaMovePointKeeper(this, info);
    mCameras = rp::createKoopaCameras(p, this, info);
    mSequence = rp::createKoopaSequence(p, this, info);
    mAreaGroup = al::createLinkAreaGroup(this, info, NULL, "\216\161\213\237\203\107\203\212\203\101\203\117\203\213\201\133\203\166" /* 子供エリアグループ */, "\216\161\213\237\203\107\203\212\203\101" /* 子供エリア */);
    KoopaSequence* sequence = mSequence;
    sequence->appear();
    al::trySyncStageSwitchAppearOnly(this);
}

void Koopa::kill()
{
    al::tryOnSwitchDeadOn(&((al::IUseStageSwitch&)*this));
    al::LiveActor::kill();
}

void Koopa::appear()
{
    if (mSequence->mIsDead) return;
    al::LiveActor::appear();
}

void Koopa::control()
{
    if (rp::isPatapataWingWarpStart()) {
        endBattle();
        rp::setPatapataWingWarpBgm("AfterBattle");
        return;
    }
    KoopaSequence* sequence = mSequence;
    if (!sequence->update() || !mSequence->mIsDead) return;
    kill();
}

Koopa::Koopa(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mAreaGroup = NULL;
    mCameras = NULL;
    mParts = NULL;
    mMovePointKeeper = NULL;
    mSequence = NULL;
}
