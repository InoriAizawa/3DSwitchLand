#include "MapObj/Rope.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/KoopaMovePointSearch.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/CourseSelectLayoutUpdate.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/Camera/SceneCameraUp.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/PartsModel.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/MomentRollBall.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Math/Vector2IsNearZero.hpp"
#include "Library/Memory/CourseSelectResourceHeap.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/KeyMoveAndFallPartsNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/RopeNrvFall.hpp"
#include "Library/Nerve/RopeNrvJump.hpp"
#include "Library/Nerve/RopeNrvStandBy.hpp"
#include "Library/Nerve/RopeNrvStart.hpp"
#include "Library/Nerve/RopeNrvWait.hpp"
#include "Library/Nerve/RopeNrvWalk.hpp"
#include "Library/Nerve/RotateMapPartsNrvStandBy.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResFogUpdater.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Rail/BezierRailPartCalc.hpp"
#include "Library/Rail/Rail.hpp"
#include "Library/Rail/RailSectionCalc.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/FireBar.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/RopeWait.hpp"
#include "MapObj/RotateMapParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerBindEndParam.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PlayerVelocityGet.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"
#include "Util/PadHoldUtil.hpp"

void RotateMapParts::startRotateByStageSwitch()
{
    if (!al::isNerve(this, &sRotateMapPartsNrvStandBy)) return;
    al::startNerveAction(this, "Rotate");
}

void al::setShadowBaseMtxPtr(al::LiveActor* actor, sead::Matrix34f* mtx, s32 index)
{
    al::ShadowKeeper* shadowKeeper = actor->mShadowKeeper;
    al::ShadowMask** shadows = shadowKeeper->mShadows;
    if ((u32)shadowKeeper->mShadowNum > (u32)index) {
        s32 maxShadowNum = shadowKeeper->mMaxShadowNum;
        s32 v = shadowKeeper->mFirstIndex + index;
        if (maxShadowNum <= v) v -= maxShadowNum;
        shadows = &shadows[v];
    }
    sead::Matrix34f** p = &(*shadows)->mBaseMtx;
    *p = mtx;
    p[1] = NULL;
}

bool Rope::movePuppet()
{
    sead::Vector3f inputDirH;
    sead::Vector3f ropeDirH;
    sead::Vector3f puppetPos;
    f32 speedMax;
    sead::Vector3f* inputDir = &rp::getPuppetInputDir(mPuppet);
    al::verticalizeVec(&inputDirH, al::getSceneCameraUp(), *inputDir);
    al::normalizeOrZero(&inputDirH);
    al::verticalizeVec(&ropeDirH, al::getSceneCameraUp(), mRopeDir);
    al::normalize(&ropeDirH);
    f32 x21 = inputDirH.x * ropeDirH.x + inputDirH.y * ropeDirH.y + inputDirH.z * ropeDirH.z;
    s32 isInput = al::isNearZero(x21, 0.1f) ^ 1;
    f32 frontRate = calcFrontRate();
    f32 x28 = 1.0f;
    if (frontRate < 0.6f) {
        frontRate = 0.6f;
    } else if (frontRate > x28) {
        frontRate = x28;
    }
    f32 speedRate = frontRate * x21;
    f32 frontRate2 = calcFrontRate();
    if (frontRate2 < 0.6f) {
        frontRate2 = 0.6f;
    } else if (frontRate2 > x28) {
        frontRate2 = x28;
    }
    f32 x34 = x28;
    f32 x35 = 0.0f;
    f32 x36 = frontRate2 * x21;
    bool v8 = al::isNerve(this, &sRopeNrvWait);
    if (!v8) {
        bool v10 = al::isNerve(this, &sRopeNrvStart);
        if (v10) {
            speedMax = 4.0f;
        } else {
            bool v12 = rp::isPadHoldDash(0);
            if (v12) {
                f32 x50 = speedRate;
                x35 = speedRate * 12.0f;
                if (!(speedRate > 0.0f)) x50 = -x50;
                x34 = x50 * 2.0f;
                goto L5E;
            }
            x34 = !(speedRate > 0.0f) ? -speedRate : speedRate;
            speedMax = 10.0f;
        }
        x35 = speedRate * speedMax;
    }
L5E:;
    rp::setPuppetAnimRate(mPuppet, x34);
    f32 x56 = al::calcRailCoordToEdge(this);
    f32 x57 = al::getRailTotalLength(this);
    if ((!(mStartMargin > x57 - x56) || !(x35 < 0.0f)) && (!(mEndMargin > x56) || !(x35 > 0.0f))) al::moveRail(this, x35);
    updatePuppetQuat(x36);
    if (mSwayFrame < 0x14) {
        f32 slideSpeed = mSlideSpeed;
        if (!mIsFaceEnd) x28 = -1.0f;
        f32 slideMove = slideSpeed * x28;
        f32 coordToEnd2 = al::calcRailCoordToEdge(this);
        f32 railLength2 = al::getRailTotalLength(this);
        if ((!(mStartMargin > railLength2 - coordToEnd2) || !(slideMove < 0.0f)) && (!(mEndMargin > coordToEnd2) || !(slideMove > 0.0f))) al::moveRail(this, slideMove);
        mSlideSpeed *= 0.85f;
    }
    al::getGravity(this);
    puppetPos.setAdd(al::getRailPos(this), mSwayOffset);
    mPuppetTrans = puppetPos;
    rp::setPuppetTrans(mPuppet, mPuppetTrans);
    return isInput;
}

void Rope::endBind(const sead::Vector3f& moveDir, const sead::Vector3f& jumpDir, bool isAtEdge)
{
    sead::Vector3f vector14;
    sead::Vector3f vector13;
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    sead::Vector3f edgeTrans;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f frontDir;
    sead::Vector3f upDir;
    sead::Vector3f puppetVelocity;
    sead::Vector3f vector3;
    sead::Vector3f downDir;
    sead::Vector3f backOffset;
    sead::Vector3f arrowStart;
    sead::Vector3f arrow;
    sead::Vector3f sideDir;
    sead::Vector3f hitPos;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    al::validateClipping(this);
    vector4.setMul(moveDir, 5.0f);
    vector6 = vector4;
    vector10.setMul(jumpDir, 48.0f);
    vector5 = vector10;
    vector11.setAdd(vector6, vector5);
    s32 isLargeSway = 0;
    puppetVelocity = vector11;
    f32 x11 = mSwayOffset.x;
    f32 y = mSwayOffset.y;
    f32 z = mSwayOffset.z;
    if (__builtin_sqrtf(x11 * x11 + y * y + z * z) > 8.0f) {
        vector3.setMul(jumpDir, 18.0f);
        vector12 = vector3;
        vector9.setAdd(puppetVelocity, vector12);
        isLargeSway = 1;
        puppetVelocity = vector9;
    }
    if (!mIsFaceEnd) {
        f32 x19 = -mRopeDir.x;
        f32 x20 = -mRopeDir.y;
        frontDir.z = -mRopeDir.z;
        frontDir.x = x19;
        frontDir.y = x20;
    } else {
        frontDir = mRopeDir;
    }
    sead::Vector3f* gravity = &al::getGravity(this);
    f32 x25 = -gravity->y;
    f32 x26 = -gravity->z;
    upDir.x = -gravity->x;
    upDir.y = x25;
    upDir.z = x26;
    al::makeQuatUpFront(&mPuppetQuat, upDir, frontDir);
    rp::setPuppetQuat(mPuppet, mPuppetQuat);
    rp::setPuppetVelocity(mPuppet, puppetVelocity);
    mPlayerSensor = NULL;
    if (al::isNearZero(jumpDir, 0.001f)) {
        al::Triangle triangle;
        f32 x47 = -upDir.z;
        f32 x48 = -upDir.y;
        downDir.x = -upDir.x;
        downDir.y = x48;
        downDir.z = x47;
        vector13.setMul(downDir, 180.0f);
        arrow = vector13;
        vector2.setMul(frontDir, -40.0f);
        backOffset = vector2;
        vector8.setAdd(mPuppetTrans, backOffset);
        f32 y2 = vector8.y;
        f32 z2 = vector8.z;
        arrowStart.x = vector8.x;
        arrowStart.y = y2;
        arrowStart.z = z2;
        if (al::getFirstPolyOnArrow(&hitPos, &triangle, arrowStart, arrow, NULL, NULL)) {
            al::calcSideDirByQuat(&sideDir, mPuppetQuat);
            vector.setMul(sideDir, -70.0f);
            vector14 = vector;
            vector7.setAdd(mPuppetTrans, vector14);
            edgeTrans = vector7;
            rp::setPuppetTrans(mPuppet, edgeTrans);
        }
    }
    if (isAtEdge) {
        if (unk13A == 0) {
            rp::endPuppetAndNull(&mPuppet, &sRopeBindEndParams[0]);
            return;
        }
        rp::endPuppetAndNull(&mPuppet, (PlayerBindEndParam*)&data_0042FDF0);
        return;
    }
    if (al::isNearZero(jumpDir, 0.001f)) {
        rp::startPuppetAction(mPuppet, sead::SafeString("Fall"));
        if (unk13A == 0) {
            rp::endPuppetAndNull(&mPuppet, (PlayerBindEndParam*)&data_0042FE7C);
            return;
        }
        rp::endPuppetAndNull(&mPuppet, (PlayerBindEndParam*)&data_0042FE98);
        return;
    }
    u8 v16 = unk13A;
    if (isLargeSway == 0) {
        if (v16 == 0) {
            rp::endPuppetAndNull(&mPuppet, (PlayerBindEndParam*)&data_0042FE0C);
            return;
        }
        rp::endPuppetAndNull(&mPuppet, (PlayerBindEndParam*)&data_0042FE28);
        return;
    }
    if (v16 == 0) {
        rp::endPuppetAndNull(&mPuppet, (PlayerBindEndParam*)&data_0042FE44);
        return;
    }
    rp::endPuppetAndNull(&mPuppet, (PlayerBindEndParam*)&data_0042FE60);
}

void al::RailRider::moveToRailEnd()
{
    f32 totalLength3 = mRail->getTotalLength();
    mCoord = totalLength3;
    f32 x = mRail->normalizeLength(totalLength3);
    mCoord = x;
    mRail->calcPosDir(&mPosition, &mDirection, x);
}

void al::Rail::calcPosDir(sead::Vector3f* pos, sead::Vector3f* dir, f32 coord)
{
    al::RailSection* b20;
    s32 b1c[2];
    b20 = NULL;
    field<f32>(b1c, 0x0) = 0.0f;
    getIncludedSection(&b20, (f32*)b1c, coord);
    f32 x = b20->calcRate(field<f32>(b1c, 0x0));
    b20->calcPos(pos, x);
    b20->calcDir(dir, x);
}

f32 al::Rail::normalizeLength(f32 coord)
{
    f32 x2;
    s32 sectionNum = mSectionNum;
    f32 x = field<f32>(mSections, sectionNum * 12 - 0x4);
    if (!mIsClosed) {
        if (!(coord < 0.0f)) {
            if (coord > x) coord = x;
            return coord;
        }
        x2 = 0.0f;
    } else {
        x2 = al::modf(coord, x);
        if (x2 < 0.0f) {
            s32 sectionNum2 = mSectionNum;
            x2 = field<f32>(mSections, sectionNum2 * 12 - 0x4) + x2;
        }
    }
    return x2;
}

bool al::moveRail(al::LiveActor* actor, f32 speed)
{
    al::RailRider* railRider = actor->mRailKeeper->mRailRider;
    railRider->mSpeed = speed;
    railRider->move();
    return actor->mRailKeeper->mRailRider->isReachedEdge();
}

void Rope::movement()
{
    sead::Vector3f* vector3f = &al::getTrans(this);
    al::calcClosestSegmentPoint(&mSensorPos, rp::getPlayerPos(), *vector3f, mEndPos);
    updateSway();
    al::LiveActor::movement();
}

void al::setSyncRailToEnd(al::LiveActor* actor)
{
    actor->mRailKeeper->mRailRider->moveToRailEnd();
    al::setTrans(actor, actor->mRailKeeper->mRailRider->mPosition);
}

void rp::validatePuppetAttack(PlayerBindPuppet* puppet)
{
    puppet->validateAttack();
}

bool Rope::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    bool v3;
    if (al::isSensorBindable(self) && rp::isMsgBindStart(msg) && al::isNerve(this, &sRopeNrvStandBy)) {
        sead::Vector3f* vector3f = &al::getGravity(this);
        sead::Vector3f* vector3f2 = rp::getPlayerVelocity();
        if ((u32)(s32)(s32)0xBDCCCCCD > (u32)bits(vector3f->x * vector3f2->x + vector3f->y * vector3f2->y + vector3f->z * vector3f2->z)) return true;
    }
    if (!rp::isMsgBindInit(msg)) {
        if (al::isMsg59(msg)) {
            PlayerBindPuppet* puppet = mPuppet;
            if (!puppet) return true;
            rp::sendPuppetMsg59(puppet);
            return true;
        }
        v3 = rp::isMsgBindCancel(msg);
        if (v3) {
            if (!mPuppet) return true;
            vector.x = 0.0f;
            vector.y = 0.0f;
            vector.z = 0.0f;
            vector2.x = 0.0f;
            vector2.y = 0.0f;
            vector2.z = 0.0f;
            endBind(vector2, vector, false);
            al::setNerve(this, &sRopeNrvFall);
            return true;
        }
    } else {
        startBind(other, self);
        v3 = true;
    }
    return v3;
}

void RopeNrvWait::execute(al::NerveKeeper* a1)
{
    ((Rope*)a1->mHost)->exeWait();
}

void RopeNrvStart::execute(al::NerveKeeper* a1)
{
    Rope* host = (Rope*)a1->mHost;
    if (al::isFirstStep(host)) {
        rp::startPuppetAction(host->mPuppet, sead::SafeString("RopeStart"));
        f32 y = host->mSwayVelocity.y;
        if (!(y > 0.0f)) y = -y;
        f32 x9 = y * 0.025f;
        if (!(x9 < 0.0f)) {
            if (x9 > 1.0f) {
                x9 = 1.0f;
            } else if (x9 <= 0.2f) {
                goto L2C;
            }
            al::setSeVolume((al::SoundVolumeControl*)rp::startPuppetSe(host->mPuppet, "SePmRopeLand"), x9);
        }
    L2C:;
        rp::validatePuppetAttack(host->mPuppet);
        rp::enablePuppetWearBox(host->mPuppet);
    }
    s32 v12 = host->movePuppet();
    host->tryJump();
    PlayerBindPuppet* puppet = host->mPuppet;
    if (puppet) {
        if (v12 != 0) {
            al::setNerve(host, &sRopeNrvWalk);
            return;
        }
        if (rp::isPuppetActionEnd(puppet)) al::setNerve(host, &sRopeNrvWait);
    }
}

void Rope::initRopeBase(const al::ActorInitInfo& info)
{
    s32 startType;
    s32 endType;
    sead::Vector3f backDir;
    sead::Vector3f upDir;
    sead::Vector3f sideDir;
    const char* startModelName;
    const char* endModelName;
    f32 startMargin;
    startType = 0;
    endType = 0;
    al::tryGetArg0(&startType, info);
    al::tryGetArg1(&endType, info);
    al::calcSideDir(&sideDir, this);
    void* endMtx = operator new(0x30);
    void* startMtx = operator new(0x30);
    al::makeMtxSRT((sead::Matrix34f*)startMtx, this);
    sead::Vector3f* gravity = &al::getGravity(this);
    f32 x21 = -gravity->y;
    f32 x22 = -gravity->z;
    upDir.x = -gravity->x;
    upDir.y = x21;
    upDir.z = x22;
    f32 x23 = -mRopeDir.y;
    f32 x24 = -mRopeDir.z;
    backDir.x = -mRopeDir.x;
    backDir.y = x23;
    backDir.z = x24;
    al::makeMtxFrontUpPos((sead::Matrix34f*)endMtx, backDir, upDir, mEndPos);
    s32 startType2 = startType;
    if (startType2 != 0) {
        if (startType2 == 1) {
            startModelName = "RopeBaseB";
            goto L3B;
        }
        if (startType2 == 2) {
            startModelName = "RopeBaseC";
            goto L3B;
        }
    }
    startModelName = "RopeBaseA";
L3B:;
    al::PartsModel* startModel = al::createPartsModel(this, info, "\203\215\201\133\203\166\216\156\223\137" /* ロープ始点 */, startModelName, (sead::Matrix34f*)startMtx);
    s32 endType2 = endType;
    if (endType2 != 0) {
        if (endType2 == 1) {
            endModelName = "RopeBaseB";
            goto L4B;
        }
        if (endType2 == 2) {
            endModelName = "RopeBaseC";
            goto L4B;
        }
    }
    endModelName = "RopeBaseA";
L4B:;
    al::PartsModel* endModel = al::createPartsModel(this, info, "\203\215\201\133\203\166\217\111\223\137" /* ロープ終点 */, endModelName, (sead::Matrix34f*)endMtx);
    s32 startType3 = startType;
    f32 endMargin = 50.0f;
    if (startType3 != 0) {
        if (startType3 == 1) {
            startMargin = 80.0f;
            goto L5E;
        }
        if (startType3 == 2) {
            startMargin = 60.0f;
            goto L5E;
        }
    }
    startMargin = endMargin;
L5E:;
    mStartMargin = startMargin;
    s32 endType3 = endType;
    if (endType3 != 0) {
        if (endType3 == 1) {
            endMargin = 80.0f;
        } else if (endType3 == 2) {
            endMargin = 60.0f;
        }
    }
    mEndMargin = endMargin;
    al::initSubActorKeeperNoFile(this, info, 2);
    al::registerSubActorSyncClipping(this, startModel);
    al::registerSubActorSyncClipping(this, endModel);
}

void Rope::updateSway()
{
    s32 b90[30];
    f32 y;
    f32 z;
    ((sead::Vector3f*)((s32)b90 + 0xC))->setMul(mSwayVelocity, 3.0f);
    copy<3>((void*)((s32)b90 + 0x58), (void*)((s32)b90 + 0xC));
    ((sead::Vector3f*)((s32)b90 + 16))->setMul(*(sead::Vector3f*)((s32)b90 + 0x58), sinF((f32)mSwayFrame * 0.25f));
    copy<3>((void*)((s32)b90 + 0x4C), (void*)((s32)b90 + 16));
    ((sead::Vector3f*)((s32)b90 + 16))->setMul(*(sead::Vector3f*)((s32)b90 + 0x4C), expF((f32)mSwayFrame * -0.15f));
    copy<3>((void*)((s32)b90 + 64), (void*)((s32)b90 + 16));
    ((sead::Vector3f*)((s32)b90 + 0xC))->setMul(*(sead::Vector3f*)((s32)b90 + 64), mSwayRate);
    s32 v5 = field<s32>(b90, 0xC);
    s32 v6 = field<s32>(b90, 0x10);
    s32 v7 = field<s32>(b90, 0x14);
    field<s32>(b90, 0x0) = v5;
    field<s32>(b90, 0x4) = v6;
    field<s32>(b90, 0x8) = v7;
    s32 swayFrame = mSwayFrame;
    if (swayFrame >= 6) {
        mSwayOffset.x = flt(v5);
        mSwayOffset.y = field<f32>(b90, 0x4);
        mSwayOffset.z = field<f32>(b90, 0x8);
    } else {
        f32 blendRate = (f32)swayFrame * 0.16666667f;
        f32 restRate = 1.0f - blendRate;
        ((sead::Vector3f*)((s32)b90 + 0x68))->setMul(mSwayVelocity, restRate);
        copy<3>((void*)((s32)b90 + 0x28), (void*)((s32)b90 + 0x68));
        ((sead::Vector3f*)((s32)b90 + 0x68))->setAdd(mBindOffset, *(sead::Vector3f*)((s32)b90 + 0x28));
        s32 v8 = field<s32>(b90, 0x68);
        s32 v9 = field<s32>(b90, 0x6C);
        s32 v10 = field<s32>(b90, 0x70);
        field<s32>(b90, 0x1C) = v8;
        field<s32>(b90, 0x20) = v9;
        field<s32>(b90, 0x24) = v10;
        mBindOffset.x = flt(v8);
        mBindOffset.y = field<f32>(b90, 0x20);
        mBindOffset.z = field<f32>(b90, 0x24);
        ((sead::Vector3f*)((s32)b90 + 0xC))->setMul(mBindOffset, restRate);
        copy<3>((void*)((s32)b90 + 0x34), (void*)((s32)b90 + 0xC));
        ((sead::Vector3f*)((s32)b90 + 0x64))->setMul(*(sead::Vector3f*)b90, blendRate);
        copy<3>((void*)((s32)b90 + 0x1C), (void*)((s32)b90 + 0x64));
        ((sead::Vector3f*)((s32)b90 + 0x64))->setAdd(*(sead::Vector3f*)((s32)b90 + 0x34), *(sead::Vector3f*)((s32)b90 + 0x1C));
        s32 v11 = field<s32>(b90, 0x64);
        s32 v12 = field<s32>(b90, 0x68);
        s32 v13 = field<s32>(b90, 0x6C);
        field<s32>(b90, 0x28) = v11;
        field<s32>(b90, 0x2C) = v12;
        field<s32>(b90, 0x30) = v13;
        mSwayOffset.x = flt(v11);
        mSwayOffset.y = field<f32>(b90, 0x2C);
        mSwayOffset.z = field<f32>(b90, 0x30);
    }
    mSwayFrame++;
    f32 railLength = al::getRailTotalLength(this);
    f32 bindCoord = railLength - al::calcRailCoordToEdge(this) - 50.0f;
    sead::Vector3f* gravity = &al::getGravity(this);
    y = mSwayOffset.y;
    f32 y2 = gravity->y;
    f32 x45 = mSwayOffset.x * gravity->x;
    z = gravity->z;
    f32 z2 = mSwayOffset.z;
    mCenterJointTrans.x = bindCoord;
    f32 swayDown = x45 + y * y2 + z2 * z;
    mCenterJointTrans.y = -swayDown;
    mCenterJointTrans.z = -0.0f;
    mEndJointTrans.x = railLength - 100.0f - bindCoord;
    mEndJointTrans.y = swayDown;
    mEndJointTrans.z = -0.0f;
    f32 z3 = mCenterPos.z;
    f32 y3 = mCenterPos.y;
    f32 swayVelocityMax = mSwayVelocityMax;
    mShadowMtx.m[0][3] = mCenterPos.x;
    mShadowMtx.m[1][3] = y3 - swayVelocityMax * (swayDown * 0.016666668f);
    mShadowMtx.m[2][3] = z3;
}

void Rope::updatePuppetQuat(f32 input)
{
    sead::Vector3f frontDir;
    sead::Vector3f upDir;
    sead::Quatf puppetQuat;
    f32 x;
    if (!mIsFaceEnd) {
        x = -mRopeDir.x;
        f32 x2 = -mRopeDir.y;
        frontDir.z = -mRopeDir.z;
        frontDir.x = x;
        frontDir.y = x2;
    } else {
        frontDir = mRopeDir;
    }
    sead::Vector3f* gravity = &al::getGravity(this);
    f32 x7 = -gravity->x;
    f32 x8 = -gravity->y;
    upDir.z = -gravity->z;
    upDir.x = x7;
    upDir.y = x8;
    f32 inputAbs = input;
    if (!(input > 0.0f)) inputAbs = -inputAbs;
    f32 turnRate = inputAbs * 0.3f;
    if (0.1f > turnRate) turnRate = 0.1f;
    bool isNoInput = al::isNearZero(input, 0.1f);
    if (isNoInput) {
        mIsStop = true;
    } else {
        mIsStop = false;
        mIsFaceEnd = input > 0.0f ? 1 : 0;
        al::makeQuatUpFront(&mPuppetQuat, upDir, frontDir);
    }
    rp::calcPuppetQuat(&puppetQuat, mPuppet);
    al::slerpQuat(&mPuppetQuat, puppetQuat, mPuppetQuat, turnRate);
    rp::setPuppetQuat(mPuppet, mPuppetQuat);
}

void Rope::init(const al::ActorInitInfo& info)
{
    s32 b68[17];
    al::initActor(this, info);
    al::setSyncRailToEnd(this);
    al::calcUpDir((sead::Vector3f*)((s32)b68 + 32), this);
    sead::Vector3f* endTrans = &al::getTrans(this);
    mEndPos.x = endTrans->x;
    mEndPos.y = endTrans->y;
    mEndPos.z = endTrans->z;
    al::setSyncRailToStart(this);
    ((sead::Vector3f*)((s32)b68 + 0x38))->setSub(mEndPos, al::getTrans(this));
    f32 x21 = field<f32>(b68, 0x3C);
    f32 x22 = field<f32>(b68, 0x40);
    mRopeDir.x = field<f32>(b68, 0x38);
    mRopeDir.y = x21;
    mRopeDir.z = x22;
    f32 x23 = mRopeDir.x;
    f32 ropeLength = __builtin_sqrtf(x23 * x23 + x21 * x21 + x22 * x22);
    al::normalize(&mRopeDir);
    al::makeQuatFrontUp((sead::Quatf*)((s32)b68 + 16), mRopeDir, *(sead::Vector3f*)((s32)b68 + 32));
    al::setQuat(this, *(sead::Quatf*)((s32)b68 + 16));
    al::calcJointPos((sead::Vector3f*)((s32)b68 + 0x2C), this, "End");
    f32 jointLength = ropeLength - 100.0f;
    mCenterJointTrans.x = jointLength * 0.5f;
    mCenterJointTrans.y = 0.0f;
    mCenterJointTrans.z = 0.0f;
    mEndJointTrans.x = jointLength;
    mEndJointTrans.y = 0.0f;
    mEndJointTrans.z = 0.0f;
    al::initJointLocalTransController(this, &mCenterJointTrans, "Center");
    al::initJointLocalTransController(this, &mEndJointTrans, "End");
    sead::Vector3f* startTrans = &al::getTrans(this);
    mSensorPos.x = startTrans->x;
    mSensorPos.y = startTrans->y;
    mSensorPos.z = startTrans->z;
    al::setHitSensorPosPtr(this, "Bind", &mSensorPos);
    al::setHitSensorPosPtr(this, "Ride", &mSensorPos);
    sead::Vector3f* trans = &al::getTrans(this);
    ((sead::Vector3f*)((s32)b68 + 0x38))->setMul(mRopeDir, ropeLength * 0.5f);
    copy<3>(b68, (void*)((s32)b68 + 0x38));
    ((sead::Vector3f*)((s32)b68 + 0x38))->setAdd(*trans, *(sead::Vector3f*)b68);
    copy<3>(&mCenterPos, (void*)((s32)b68 + 0x38));
    al::setClippingInfo(this, &mCenterPos, 100.0f + ropeLength * 0.5f);
    al::tryGetArg2(&mSwayVelocityMax, info);
    al::tryGetArg3((bool*)&unk13A, info);
    al::tryGetArg5(&mCanJumpOffAtEnd, info);
    initRopeBase(info);
    al::initNerve(this, &sRopeNrvStandBy, 0);
    makeActorAppeared();
    sead::Vector3f* shadowSize = al::getShadowSize(this, 0);
    f32 shadowWidth = shadowSize->x;
    f32 shadowHeight = shadowSize->y;
    copyMatrix(&mShadowMtx, getBaseMtx());
    mShadowMtx.m[0][3] = mCenterPos.x;
    mShadowMtx.m[1][3] = mCenterPos.y;
    mShadowMtx.m[2][3] = mCenterPos.z;
    al::setShadowBaseMtxPtr(this, &mShadowMtx, 0);
    field<f32>(b68, 0xC) = 0.0f;
    if (!al::tryGetArg4((f32*)((s32)b68 + 0xC), info)) {
        al::hideShadow(this);
        return;
    }
    if (al::isNearZero(field<f32>(b68, 0xC), 0.001f)) field<f32>(b68, 0xC) = shadowHeight;
    s32 v41 = field<s32>(b68, 0xC);
    field<f32>(b68, 0x38) = shadowWidth;
    field<s32>(b68, 0x3C) = v41;
    field<f32>(b68, 0x40) = ropeLength;
    al::setShadowSize(this, *(sead::Vector3f*)((s32)b68 + 0x38), 0);
}

void Rope::startBind(al::HitSensor* playerSensor, al::HitSensor* self)
{
    sead::Vector3f bindOffset;
    sead::Vector3f railDirH;
    sead::Vector3f frontDir;
    sead::Vector3f upDir;
    sead::Vector3f slideVelocity;
    f32 y;
    f32 z;
    mPlayerSensor = playerSensor;
    mPuppet = rp::startPlayerPuppet(self, playerSensor);
    sead::Vector3f* playerVelocity = rp::getPlayerVelocity();
    mSwayVelocity.x = playerVelocity->x;
    mSwayVelocity.y = playerVelocity->y;
    mSwayVelocity.z = playerVelocity->z;
    al::setRailPosToNearestPos(this, rp::getPuppetTrans(mPuppet));
    f32 x13 = mSwayVelocity.x;
    y = mSwayVelocity.y;
    z = mSwayVelocity.z;
    f32 swaySpeed = __builtin_sqrtf(x13 * x13 + y * y + z * z);
    f32 swayVelocityMax = mSwayVelocityMax;
    if (swaySpeed > swayVelocityMax && swaySpeed > 0.0f) {
        f32 x15 = swayVelocityMax / swaySpeed;
        mSwayVelocity.x = x13 * x15;
        mSwayVelocity.y = y * x15;
        mSwayVelocity.z = z * x15;
    }
    f32 railCoord = al::getRailCoord(this);
    f32 railRate = railCoord / al::getRailTotalLength(this);
    if (railRate < 0.33f) {
        mSwayRate = railRate * 3.030303f;
    } else if (railRate <= 0.66999996f) {
        mSwayRate = 1.0f;
    } else {
        mSwayRate = (1.0f - railRate) * 3.030303f;
    }
    al::verticalizeVec(&railDirH, al::getGravity(this), mRopeDir);
    al::normalize(&railDirH);
    al::parallelizeVec(&slideVelocity, railDirH, mSwayVelocity);
    f32 x34 = slideVelocity.x;
    f32 y2 = slideVelocity.y;
    f32 z2 = slideVelocity.z;
    mSlideSpeed = __builtin_sqrtf(x34 * x34 + y2 * y2 + z2 * z2);
    al::verticalizeVec(&mSwayVelocity, railDirH, mSwayVelocity);
    al::invalidateClipping(this);
    al::setNerve(this, &sRopeNrvStart);
    mIsStop = false;
    mSwayFrame = 0;
    sead::Vector3f* puppetTrans = &rp::getPuppetTrans(mPuppet);
    bindOffset.setSub(*puppetTrans, al::getRailPos(this));
    mBindOffset = bindOffset;
    sead::Vector3f* puppetFront = &rp::getPuppetFront(mPuppet);
    mIsFaceEnd = puppetFront->x * mRopeDir.x + puppetFront->y * mRopeDir.y + puppetFront->z * mRopeDir.z > 0.0f ? 1 : 0;
    sead::Vector3f* gravity = &al::getGravity(this);
    f32 x63 = -gravity->y;
    f32 x64 = -gravity->z;
    upDir.x = -gravity->x;
    upDir.y = x63;
    upDir.z = x64;
    if (!mIsFaceEnd) {
        f32 x65 = -mRopeDir.y;
        f32 x66 = -mRopeDir.z;
        frontDir.x = -mRopeDir.x;
        frontDir.y = x65;
        frontDir.z = x66;
    } else {
        frontDir = mRopeDir;
    }
    al::makeQuatFrontUp(&mPuppetQuat, frontDir, upDir);
    updateSway();
    movePuppet();
}

Rope::Rope(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mRopeDir.x = 1.0f;
    mRopeDir.y = 0.0f;
    mRopeDir.z = 0.0f;
    mEndPos.x = 0.0f;
    mEndPos.y = 0.0f;
    mEndPos.z = 0.0f;
    mEndJointTrans.x = 0.0f;
    mEndJointTrans.y = 0.0f;
    mEndJointTrans.z = 0.0f;
    mCenterJointTrans.x = 0.0f;
    mCenterJointTrans.y = 0.0f;
    mCenterJointTrans.z = 0.0f;
    mSensorPos.x = 0.0f;
    mSensorPos.y = 0.0f;
    mSensorPos.z = 0.0f;
    mCenterPos.x = 0.0f;
    mCenterPos.y = 0.0f;
    mCenterPos.z = 0.0f;
    mStartMargin = 0.0f;
    mEndMargin = 0.0f;
    nn::math::MTX34Copy(&mShadowMtx, &sIdentityMatrix34);
    mBindOffset.x = 0.0f;
    mBindOffset.y = 0.0f;
    mBindOffset.z = 0.0f;
    mSwayFrame = 0;
    mSwayVelocity.x = 0.0f;
    mSwayVelocity.y = 0.0f;
    mSwayVelocity.z = 0.0f;
    mSwayOffset.x = 0.0f;
    mSwayOffset.y = 0.0f;
    mSwayOffset.z = 0.0f;
    mSwayRate = 0.0f;
    mSwayVelocityMax = 60.0f;
    mPlayerSensor = NULL;
    mPuppet = NULL;
    f32 x9 = flt((s32)data_00430504);
    f32 x10 = data_00430508;
    f32 x11 = flt((s32)data_0043050C);
    mPuppetQuat.x = sead::Quatf::unit.x;
    mPuppetQuat.y = x9;
    mPuppetQuat.z = x10;
    mPuppetQuat.w = x11;
    mPuppetTrans.x = 0.0f;
    mPuppetTrans.y = 0.0f;
    mPuppetTrans.z = 0.0f;
    mSlideSpeed = 0.0f;
    mIsFaceEnd = true;
    mIsStop = false;
    unk13A = 0;
    mCanJumpOffAtEnd = false;
}

void al::RailSection::calcDir(sead::Vector3f* dir, f32 rate)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    al::BezierRailPart* bezierPart = mBezierPart;
    if (!bezierPart) {
        mLinearPart->getStartToEnd(dir);
    } else {
        bezierPart->calcVelocity(dir, rate);
    }
    if (al::isNearZero(*dir, 0.001f)) {
        al::BezierRailPart* bezierPart2 = mBezierPart;
        if (!bezierPart2) {
            mLinearPart->getStart(&vector2);
        } else {
            bezierPart2->getStart(&vector2);
        }
        al::BezierRailPart* bezierPart3 = mBezierPart;
        if (!bezierPart3) {
            mLinearPart->calcEnd(&vector);
        } else {
            bezierPart3->calcEnd(&vector);
        }
        dir->setSub(vector, vector2);
        if (al::isNearZero(*dir, 0.001f)) {
            dir->x = 0.0f;
            dir->y = 0.0f;
            dir->z = 1.0f;
            return;
        }
    }
    al::normalize(dir);
}

void RopeNrvFall::execute(al::NerveKeeper* a1)
{
    Rope* host = (Rope*)a1->mHost;
    if (!al::isStep(host, 0xA)) return;
    al::setNerve(host, &sRopeNrvStandBy);
}

void RopeNrvJump::execute(al::NerveKeeper* a1)
{
    Rope* host = (Rope*)a1->mHost;
    if (!al::isStep(host, 1)) return;
    al::setNerve(host, &sRopeNrvStandBy);
}

void RopeNrvStandBy::execute(al::NerveKeeper* a1)
{

}

void RopeNrvWalk::execute(al::NerveKeeper* a1)
{
    Rope* host = (Rope*)a1->mHost;
    if (al::isFirstStep(host)) rp::startPuppetAction(host->mPuppet, sead::SafeString("RopeWalk"));
    if (host->mIsStop) {
        al::setNerve(host, &sRopeNrvWait);
        return;
    }
    host->movePuppet();
    host->tryJump();
}

f32 Rope::calcFrontRate()
{
    sead::Vector3f puppetFrontDir;
    f32 ropeDirX;
    f32 y;
    f32 ropeDirZ;
    if (!mIsFaceEnd) {
        ropeDirX = -mRopeDir.x;
        y = -mRopeDir.y;
        ropeDirZ = -mRopeDir.z;
    } else {
        ropeDirX = mRopeDir.x;
        y = mRopeDir.y;
        ropeDirZ = mRopeDir.z;
    }
    al::calcFrontDirByQuat(&puppetFrontDir, mPuppetQuat);
    f32 frontRate = (puppetFrontDir.x * ropeDirX + puppetFrontDir.y * y + puppetFrontDir.z * ropeDirZ + 1.0f) * 0.5f;
    if (frontRate < 0.0f) {
        frontRate = 0.0f;
    } else if (frontRate > 1.0f) {
        frontRate = 1.0f;
    }
    return frontRate;
}
