#include "MapObj/GroundRiserAttachment.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/GroundRiserAttachmentNrvAppear.hpp"
#include "Library/Nerve/GroundRiserAttachmentNrvFall.hpp"
#include "Library/Nerve/GroundRiserAttachmentNrvRise.hpp"
#include "Library/Nerve/GroundRiserAttachmentNrvRiseEnd.hpp"
#include "Library/Nerve/GroundRiserAttachmentNrvTop.hpp"
#include "Library/Nerve/GroundRiserAttachmentNrvWait.hpp"
#include "Library/Nerve/GroundRiserAttachmentNrvWaitBlock.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg7Bool.hpp"
#include "Library/Placement/PlacementArg7ByIter.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Sound/SeStop.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BlockBrick.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool GroundRiserAttachment::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool v2;
    if (!al::isNerve(this, &sGroundRiserAttachmentNrvWaitBlock)) {
        v2 = al::isMsgPlayerTailAttack(msg);
        if (!v2) return v2;
        if (mHitFrame < 0) {
            rp::startHitReactionAttackerByMsg(msg, self, other);
            mHitFrame = 0;
            mRotateSpeed = 30.0f;
            if (al::isNerve(this, &sGroundRiserAttachmentNrvTop)) {
                al::setNerve(this, &sGroundRiserAttachmentNrvTop);
                return false;
            }
            f32 riseSpeed = mRiseSpeed + 13.0f;
            if (13.0f > riseSpeed) riseSpeed = 13.0f;
            mRiseSpeed = riseSpeed;
            if (!al::isNerve(this, &sGroundRiserAttachmentNrvWait)) {
                al::startHitReaction(this, "\202\265\202\301\202\333\201\151\213\363\222\206\201\152" /* しっぽ（空中） */);
            } else {
                al::startHitReaction(this, "\202\265\202\301\202\333\201\151\222\156\226\312\201\152" /* しっぽ（地面） */);
            }
            al::setNerve(this, &sGroundRiserAttachmentNrvRise);
            return true;
        }
    }
    v2 = false;
    return v2;
}

void GroundRiserAttachment::init(const al::ActorInitInfo& info)
{
    s32 actorFactory[6];
    al::initActor(this, info);
    copyMatrix(&mCollisionMtx, getBaseMtx());
    al::setCollisionSyncMtx(this, &mCollisionMtx);
    const char* objectName = al::getLinksActorObjectName(info, 0);
    new (actorFactory) al::ActorFactory();
    al::LiveActor* liveActor = (al::LiveActor*)((s32 (*)(s32))((al::ActorFactory*)actorFactory)->findCreator(objectName))((s32)objectName);
    mGround = liveActor;
    al::initLinksActor(liveActor, info, 0);
    bool isFirst = al::isEqualString(objectName, "FirstTailLiftUpA");
    if (isFirst) isFirst = true;
    mIsFirstLift = isFirst;
    bool isDotCoin = al::isEqualString(objectName, "DotCoinTailLiftUpA");
    mIsDotCoin = isDotCoin;
    if (isDotCoin) al::startMclAnim(mGround, "MarioColor");
    field<u8>(actorFactory, 0x8) = 0;
    al::tryGetArg7((bool*)((s32)actorFactory + 8), info);
    if (field<u8>(actorFactory, 0x8) == 0) {
        BlockBrick* block = new BlockBrick("\222\156\214\140\217\343\217\270\221\225\222\165\203\165\203\215\203\142\203\116" /* 地形上昇装置ブロック */);
        mBlock = block;
        vcall<void>(block, 0x4, (s32)&info);
    }
    al::tryGetArg0(&mRiseHeight, info);
    sead::Vector3f* vector3f = &al::getTrans(this);
    ((sead::Vector3f*)((s32)actorFactory + 0xC))->setSub(*vector3f, al::getTrans(mGround));
    copy<3>(&mOffset, (void*)((s32)actorFactory + 0xC));
    sead::Vector3f* vector3f2 = &al::getTrans(mGround);
    mInitPosY = vector3f2->y;
    al::invalidateClipping(this);
    if (!mBlock) {
        al::tryStartAction(this, "Wait");
        al::initNerve(this, &sGroundRiserAttachmentNrvWait, 0);
    } else {
        al::initNerve(this, &sGroundRiserAttachmentNrvWaitBlock, 0);
    }
    makeActorAppeared();
}

void GroundRiserAttachmentNrvTop::execute(al::NerveKeeper* a1)
{
    GroundRiserAttachment* host = (GroundRiserAttachment*)a1->mHost;
    if (al::isFirstStep(host)) {
        if (host->mIsDotCoin && !al::isMclAnimPlaying(host->mGround, "LuigiColor")) al::startMclAnim(host->mGround, "LuigiColor");
        if ((al::isPlayingSeByName(&((al::IUseAudioKeeper&)*host), "SeOjGroundRiserAttachmentRise") ^ 1) != 0) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeOjGroundRiserAttachmentRotateTop");
        al::stopSeByName(&((al::IUseAudioKeeper&)*host), "SeOjGroundRiserAttachmentRise", 0);
    }
    if (!al::isStep(host, 0x28)) return;
    host->mRiseSpeed = 0.0f;
    host->mRotateSpeed = 0.0f;
    al::setNerve(host, &sGroundRiserAttachmentNrvFall);
}

void GroundRiserAttachment::control()
{
    f32 x13;
    f32 x14;
    s32 hitFrame = mHitFrame;
    if (hitFrame >= 0) mHitFrame = hitFrame < 0xA ? hitFrame + 1 : -1;
    bool isWaitBlock = al::isNerve(this, &sGroundRiserAttachmentNrvWaitBlock);
    if (!isWaitBlock && !al::isNerve(this, &sGroundRiserAttachmentNrvAppear)) {
        bool isTop = al::isNerve(this, &sGroundRiserAttachmentNrvTop);
        if (!isTop) {
            bool isFall = al::isNerve(this, &sGroundRiserAttachmentNrvFall);
            f32 rotateSpeed = mRotateSpeed;
            if (!isFall) {
                x13 = rotateSpeed - 0.8f;
                x14 = 0.0f;
                if (x14 > x13) goto L31;
            } else {
                x14 = rotateSpeed - 1.5f;
                x13 = -30.0f;
                if (!(x13 > x14)) goto L31;
            }
        } else {
            x13 = mRotateSpeed - 5.0f;
            x14 = 0.0f;
            if (x14 > x13) goto L31;
        }
        x14 = x13;
    L31:;
        mRotateSpeed = x14;
        f32* rotateY = &al::getRotatePtr(this)->y;
        *rotateY -= mRotateSpeed;
        al::LiveActor* ground = mGround;
        if (!mFlags.mIsHideModel) {
            if (ground->mFlags.mIsClipped) al::hideModel(this);
        } else if (!ground->mFlags.mIsClipped) {
            al::showModel(this);
        }
    }
}

void GroundRiserAttachment::calcAnim()
{
    sead::Vector3f attachPos;
    if (!mFlags.mIsHideModel) {
        al::LiveActor::calcAnim();
        sead::Vector3f* trans = al::getTransPtr(this);
        attachPos.setAdd(al::getTrans(mGround), mOffset);
        f32 attachY = attachPos.y;
        f32 attachZ = attachPos.z;
        trans->x = attachPos.x;
        trans->y = attachY;
        trans->z = attachZ;
        sead::Vector3f* colTrans = &al::getTrans(this);
        f32 colX = colTrans->x;
        f32 colY = colTrans->y;
        f32 colZ = colTrans->z;
        if (al::isNerve(this, &sGroundRiserAttachmentNrvAppear)) {
            sead::Matrix34f* jointMtx = al::getJointMtxPtr(this, "ColPos");
            colX = jointMtx->m[0][3];
            colY = jointMtx->m[1][3];
            colZ = jointMtx->m[2][3];
        }
        mCollisionMtx.m[0][3] = colX;
        mCollisionMtx.m[1][3] = colY;
        mCollisionMtx.m[2][3] = colZ;
    }
}

GroundRiserAttachment::GroundRiserAttachment(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    f32 offsetY = sead::Vector3f::zero.y;
    f32 offsetZ = sead::Vector3f::zero.z;
    mOffset.x = sead::Vector3f::zero.x;
    mOffset.y = offsetY;
    mOffset.z = offsetZ;
    mInitPosY = 0.0f;
    mRiseHeight = 2000.0f;
    mRiseSpeed = 0.0f;
    mRotateSpeed = 0.0f;
    unk7C = 0.0f;
    unk80 = 0.0f;
    unk84 = 0.0f;
    mHitFrame = -1;
    nn::math::MTX34Copy(&mCollisionMtx, &sIdentityMatrix34);
    mGround = NULL;
    mBlock = NULL;
    mIsDotCoin = false;
    mIsFirstLift = false;
}

void GroundRiserAttachmentNrvRise::execute(al::NerveKeeper* a1)
{
    GroundRiserAttachment* host = (GroundRiserAttachment*)a1->mHost;
    if (al::isFirstStep(host)) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeOjGroundRiserAttachmentRise");
    f32 riseSpeed = host->mRiseSpeed;
    if (riseSpeed < 1.0f) {
        al::setNerve(host, &sGroundRiserAttachmentNrvRiseEnd);
        return;
    }
    f32 x9 = riseSpeed - 1.0f;
    host->mRiseSpeed = x9;
    if (x9 >= 40.0f) x9 = 40.0f;
    host->mRiseSpeed = x9;
    host->updateGround();
    sead::Vector3f* vector3f = &al::getTrans(host->mGround);
    if (vector3f->y != host->mInitPosY + host->mRiseHeight) return;
    al::startHitReaction(host, "\202\265\202\301\202\333\201\151\222\270\217\343\201\152" /* しっぽ（頂上） */);
    al::setNerve(host, &sGroundRiserAttachmentNrvTop);
}

void GroundRiserAttachmentNrvFall::execute(al::NerveKeeper* a1)
{
    GroundRiserAttachment* host = (GroundRiserAttachment*)a1->mHost;
    f32 riseSpeed = host->mRiseSpeed - 1.0f;
    host->mRiseSpeed = riseSpeed;
    if (riseSpeed <= -15.0f) riseSpeed = -15.0f;
    host->mRiseSpeed = riseSpeed;
    if (host->updateGround()) {
        al::holdSeByName(&((al::IUseAudioKeeper&)*host), "SeOjLvGroundRiserAttachmentFall", 2);
        return;
    }
    if (host->mIsDotCoin && !al::isMclAnimPlaying(host->mGround, "MarioColor")) al::startMclAnim(host->mGround, "MarioColor");
    host->mRiseSpeed = 0.0f;
    al::startHitReaction(host, "\222\205\222\156" /* 着地 */);
    al::startHitReaction(host->mGround, "\222\205\222\156" /* 着地 */);
    al::setNerve(host, &sGroundRiserAttachmentNrvWait);
}

void GroundRiserAttachmentNrvWaitBlock::execute(al::NerveKeeper* a1)
{
    GroundRiserAttachment* host = (GroundRiserAttachment*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::hideModel(host);
        al::invalidateCollisionParts(host);
    }
    if (!host->mBlock->mFlags.mIsDead) return;
    host->mHitFrame = 0;
    al::showModel(host);
    al::validateCollisionParts(host);
    al::setNerve(host, &sGroundRiserAttachmentNrvAppear);
}

void GroundRiserAttachmentNrvRiseEnd::execute(al::NerveKeeper* a1)
{
    GroundRiserAttachment* host = (GroundRiserAttachment*)a1->mHost;
    if (!al::isStep(host, 0xA)) {
        host->updateGround();
        return;
    }
    al::setNerve(host, &sGroundRiserAttachmentNrvFall);
}

void GroundRiserAttachmentNrvAppear::executeOnEnd(al::NerveKeeper* a1)
{
    al::tryStartAction((GroundRiserAttachment*)a1->mHost, "Wait");
}

// The nerve in which the propeller comes out of its block. Its object is at 003F2818.
void GroundRiserAttachmentNrvAppear::execute(al::NerveKeeper* a1)
{
    GroundRiserAttachment* host = (GroundRiserAttachment*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "Appear");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGroundRiserAttachmentNrvWait);
}

void GroundRiserAttachmentNrvWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f attachPos;
    GroundRiserAttachment* host = (GroundRiserAttachment*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::getTransPtr(host->mGround)->y = host->mInitPosY;
        sead::Vector3f* trans = al::getTransPtr(host);
        attachPos.setAdd(al::getTrans(host->mGround), host->mOffset);
        f32 attachY = attachPos.y;
        f32 attachZ = attachPos.z;
        trans->x = attachPos.x;
        trans->y = attachY;
        trans->z = attachZ;
        host->mRiseSpeed = 0.0f;
        host->mRotateSpeed = 0.0f;
    }
}
