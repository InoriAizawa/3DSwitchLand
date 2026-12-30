#include "MapObj/BlockNoteSuper.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirectorPatapataWing.hpp"
#include "Item/ItemStockPatapataWing.hpp"
#include "Layout/WipeClose.hpp"
#include "Library/Audio/BgmSituationStart.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/SphereMoveCheck.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/WipeSimpleOpen.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/QuatAxes.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/BlockNoteSuperNrvBindWait.hpp"
#include "Library/Nerve/BlockNoteSuperNrvJump.hpp"
#include "Library/Nerve/BlockNoteSuperNrvLand.hpp"
#include "Library/Nerve/BlockNoteSuperNrvNote.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/BlockStateNote.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

bool BlockNoteSuper::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    al::CameraTicket* landCameraTicket;
    bool v2;
    if (al::isNerve(this, &sBlockNoteSuperNrvNote)) return mStateNote->receiveMsg(msg, other, self);
    if (!rp::isMsgBindStart(msg)) {
        if (!rp::isMsgBindInit(msg)) {
            if (!rp::isMsgBindCancel(msg)) {
                v2 = al::isMsg59(msg);
                if (!v2) return v2;
                rp::sendPuppetMsg59(mPuppet);
                al::CameraTicket* jumpCameraTicket = mJumpCameraTicket;
                if (jumpCameraTicket) al::endCamera(jumpCameraTicket);
                landCameraTicket = mLandCameraTicket;
                if (!landCameraTicket) goto L3F;
            } else {
                al::CameraTicket* jumpCameraTicket2 = mJumpCameraTicket;
                if (jumpCameraTicket2) al::endCamera(jumpCameraTicket2);
                landCameraTicket = mLandCameraTicket;
                if (!landCameraTicket) goto L3F;
            }
            al::endCamera(landCameraTicket);
        L3F:;
            al::validateClipping(this);
            rp::openWipe(-1.0f);
            rp::endPuppetAndNull(&mPuppet, NULL);
            al::setNerve(this, &sBlockNoteSuperNrvNote);
        } else {
            startBind(other, self);
        }
    }
    v2 = true;
    return v2;
}

void BlockNoteSuperNrvJump::execute(al::NerveKeeper* a1)
{
    sead::Vector3f up;
    sead::Quatf landQuat;
    BlockNoteSuper* host = (BlockNoteSuper*)a1->mHost;
    if (al::isStep(host, 5)) rp::closeWipe(-1.0f);
    BlockStateNote* stateNote = host->mStateNote;
    stateNote->update();
    rp::movePuppetInAir(host->mPuppet);
    if (al::isGreaterStep(host, 5) && rp::isWipeClosed()) {
        al::startSituationBgm("BlockNoteSuper", 0xF);
        rp::openWipe(-1.0f);
        al::CameraTicket* jumpCameraTicket = host->mJumpCameraTicket;
        if (jumpCameraTicket) al::endCamera(jumpCameraTicket);
        al::CameraTicket* landCameraTicket = host->mLandCameraTicket;
        if (landCameraTicket) al::startCamera(landCameraTicket);
        sead::Vector3f* vector3f = &al::getGravity(host);
        f32 x45 = -vector3f->y;
        f32 x46 = -vector3f->z;
        up.x = -vector3f->x;
        up.y = x45;
        up.z = x46;
        al::turnQuatUpToDir(&landQuat, host->mLandQuat, up, 1.0f);
        rp::setPuppetTrans(host->mPuppet, host->mLandTrans);
        rp::setPuppetQuat(host->mPuppet, landQuat);
        rp::startPuppetAction(host->mPuppet, sead::SafeString("Fall"));
        al::setNerve(host, &sBlockNoteSuperNrvLand);
    }
}

void BlockNoteSuper::startBind(al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f velocity;
    sead::Vector3f up;
    sead::Vector3f vector;
    PlayerBindPuppet* playerBindPuppet = rp::startPlayerPuppet(self, other);
    al::CameraTicket* jumpCameraTicket = mJumpCameraTicket;
    mPuppet = playerBindPuppet;
    if (jumpCameraTicket) al::startCamera(jumpCameraTicket);
    sead::Vector3f* vector3f = &al::getGravity(this);
    f32 x13 = -vector3f->y;
    f32 x14 = -vector3f->z;
    up.x = -vector3f->x;
    up.y = x13;
    up.z = x14;
    vector.setMul(up, 80.0f);
    velocity = vector;
    rp::setPuppetVelocity(mPuppet, velocity);
    rp::startPuppetAction(mPuppet, sead::SafeString("JumpHigh"));
    rp::startPuppetSe(mPuppet, "SePvJumpBlockNoteSuper");
    al::invalidateClipping(this);
    al::setNerve(this, &sBlockNoteSuperNrvJump);
}

void BlockNoteSuper::init(const al::ActorInitInfo& info)
{
    al::initActor(this, info);
    mJumpCameraTicket = al::initObjectCamera(this, info, "\203\127\203\203\203\223\203\166" /* ジャンプ */);
    mLandCameraTicket = al::initObjectCamera(this, info, "\222\205\222\156" /* 着地 */);
    al::getLinksTransAndQuat(&mLandTrans, &mLandQuat, info, 0);
    sead::Vector3f* vector3f = &al::getTrans(this);
    mBindPos.x = vector3f->x;
    mBindPos.y = vector3f->y;
    mBindPos.z = vector3f->z;
    al::setHitSensorPosPtr(this, "Bind", &mBindPos);
    al::tryGetArg0(&mIsKeepVelocity, info);
    mStateNote = new BlockStateNote(this, mIsKeepVelocity, true);
    if (al::isObjectName(info, "BlockNoteSuperWide")) mStateNote->mHalfWidth = 120.0f;
    rp::initShadowByArg4AndArg5(this, info, &mClippingTrans);
    al::initNerve(this, &sBlockNoteSuperNrvNote, 1);
    al::initNerveState(this, mStateNote, &sBlockNoteSuperNrvNote, "\211\271\225\204\213\223\223\256" /* 音符挙動 */);
    makeActorAppeared();
}

void BlockNoteSuperNrvLand::execute(al::NerveKeeper* a1)
{
    sead::Vector3f velocity;
    sead::Vector3f vector;
    sead::Vector3f up;
    BlockNoteSuper* host = (BlockNoteSuper*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::calcUpDirByQuat(&up, host->mLandQuat);
        vector.setMul(up, 100.0f);
        velocity = vector;
        rp::setPuppetVelocity(host->mPuppet, velocity);
    }
    if (al::isStep(host, 2)) rp::endPuppetAndNull(&host->mPuppet, &sBlockNoteSuperBindEndParam);
    PlayerBindPuppet* puppet = host->mPuppet;
    if (puppet) rp::movePuppetInAir(puppet);
    if (al::isLessStep(host, 2) || (!rp::isPlayerOnGround() && (!rp::isPlayerBindAction() || !rp::isWipeClosed()) && !al::isGreaterEqualStep(host, 0x78))) return;
    al::CameraTicket* jumpCameraTicket = host->mJumpCameraTicket;
    if (jumpCameraTicket) al::endCamera(jumpCameraTicket);
    al::CameraTicket* landCameraTicket = host->mLandCameraTicket;
    if (landCameraTicket) al::endCamera(landCameraTicket);
    rp::validateItemStockPatapataWing();
    al::validateClipping(host);
    al::setNerve(host, &sBlockNoteSuperNrvNote);
    host->kill();
}

BlockNoteSuper::BlockNoteSuper(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mPuppet = NULL;
    mJumpCameraTicket = NULL;
    mLandCameraTicket = NULL;
    mStateNote = NULL;
    mClippingTrans.x = 0.0f;
    mClippingTrans.y = 0.0f;
    mClippingTrans.z = 0.0f;
    mIsKeepVelocity = false;
}

void BlockNoteSuperNrvNote::execute(al::NerveKeeper* a1)
{
    BlockNoteSuper* host = (BlockNoteSuper*)a1->mHost;
    al::updateNerveState(host);
    if (!host->mStateNote->mIsHighJump) return;
    rp::invalidateItemStockPatapataWing();
    al::setNerve(host, &sBlockNoteSuperNrvBindWait);
}

void BlockNoteSuperNrvBindWait::execute(al::NerveKeeper* a1)
{
    BlockNoteSuper* host = (BlockNoteSuper*)a1->mHost;
    BlockStateNote* stateNote = host->mStateNote;
    stateNote->update();
    sead::Vector3f* vector3f = &rp::getPlayerPos();
    host->mBindPos.x = vector3f->x;
    host->mBindPos.y = vector3f->y;
    host->mBindPos.z = vector3f->z;
}
