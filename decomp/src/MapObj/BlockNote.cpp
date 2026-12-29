#include "MapObj/BlockNote.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/BlockNoteNrvNote.hpp"
#include "Library/Nerve/BlockStateNoteNrvDepress.hpp"
#include "Library/Nerve/BlockStateNoteNrvReaction.hpp"
#include "Library/Nerve/BlockStateNoteNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BlockStateNote.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

bool BlockNote::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    return mStateNote->receiveMsg(msg, other, self);
}

bool BlockStateNote::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    s32 b48[10];
    s32 y;
    if (!rp::isMsgBindCancel(msg)) {
        if (!rp::isMsgBindStart(msg) || mBindTimer <= 0 || !(mPlayerVelocity.y <= 0.0f)) {
            if (!rp::isMsgBindInit(msg)) {
                if (!al::isMsgPlayerFloorTouch(msg)) {
                    if (!al::isMsgUpperPunch(msg)) {
                        if (!al::isMsgPlayerTailAttack(msg)) {
                            if (al::isMsg21(msg) || al::isMsg34(msg) || al::isMsgPlayerRollingAttack(msg)) {
                                if (al::isNerve((al::LiveActor*)this, &sBlockStateNoteNrvReaction)) return true;
                                ((sead::Vector3f*)((s32)b48 + 16))->setSub(self->mPosition, other->mPosition);
                                copy<3>((void*)((s32)b48 + 4), (void*)((s32)b48 + 16));
                                al::normalize((sead::Vector3f*)((s32)b48 + 4));
                                mHitDir.x = field<f32>(b48, 0x4);
                                mHitDir.y = field<f32>(b48, 0x8);
                                mHitDir.z = field<f32>(b48, 0xC);
                                al::setNerve((al::LiveActor*)this, &sBlockStateNoteNrvReaction);
                                return true;
                            }
                        } else {
                            s32 x17 = bits(other->mPosition.x);
                            y = bits(other->mPosition.y);
                            field<s32>(b48, 0x18) = bits(other->mPosition.z);
                            field<s32>(b48, 0x10) = x17;
                            field<s32>(b48, 0x14) = y;
                            ((sead::Vector3f*)((s32)b48 + 16))->setSub(*(sead::Vector3f*)((s32)b48 + 16), al::getTrans(mActor));
                            f32 height = mUpDir.x * field<f32>(b48, 0x10) + mUpDir.y * field<f32>(b48, 0x14) + mUpDir.z * field<f32>(b48, 0x18);
                            if (!(height > 0.0f)) height = -height;
                            if (height < 80.0f && !al::isNerve((al::LiveActor*)this, &sBlockStateNoteNrvReaction)) {
                                ((sead::Vector3f*)((s32)b48 + 0x1C))->setSub(self->mPosition, other->mPosition);
                                copy<3>((void*)((s32)b48 + 4), (void*)((s32)b48 + 0x1C));
                                al::normalize((sead::Vector3f*)((s32)b48 + 4));
                                mHitDir.x = field<f32>(b48, 0x4);
                                mHitDir.y = field<f32>(b48, 0x8);
                                mHitDir.z = field<f32>(b48, 0xC);
                                al::setNerve((al::LiveActor*)this, &sBlockStateNoteNrvReaction);
                                return true;
                            }
                        }
                    } else {
                        s32 x39 = bits(other->mPosition.x);
                        s32 y2 = bits(other->mPosition.y);
                        field<s32>(b48, 0xC) = bits(other->mPosition.z);
                        field<s32>(b48, 0x4) = x39;
                        field<s32>(b48, 0x8) = y2;
                        ((sead::Vector3f*)((s32)b48 + 4))->setSub(*(sead::Vector3f*)((s32)b48 + 4), al::getTrans(mActor));
                        f32 x44 = field<f32>(b48, 0x4);
                        f32 x45 = field<f32>(b48, 0x8);
                        f32 x46 = field<f32>(b48, 0xC);
                        f32 side = mSideDir.x * x44 + mSideDir.y * x45 + mSideDir.z * x46;
                        f32 halfWidth = mHalfWidth;
                        if (!(side > 0.0f)) side = -side;
                        if (side < halfWidth) {
                            f32 front = mFrontDir.x * x44 + mFrontDir.y * x45 + mFrontDir.z * x46;
                            if (!(front > 0.0f)) front = -front;
                            if (front < halfWidth && mUpDir.x * x44 + mUpDir.y * x45 + mUpDir.z * x46 < 80.0f) {
                                mHitDir.x = sead::Vector3f::ey.x;
                                mHitDir.y = flt((s32)data_004305D8);
                                mHitDir.z = data_004305DC;
                                al::setNerve((al::LiveActor*)this, &sBlockStateNoteNrvReaction);
                                return true;
                            }
                        }
                    }
                } else {
                    s32 x53 = bits(other->mPosition.x);
                    s32 y3 = bits(other->mPosition.y);
                    field<s32>(b48, 0x10) = bits(other->mPosition.z);
                    field<s32>(b48, 0x8) = x53;
                    field<s32>(b48, 0xC) = y3;
                    ((sead::Vector3f*)((s32)b48 + 8))->setSub(*(sead::Vector3f*)((s32)b48 + 8), al::getTrans(mActor));
                    f32 x58 = field<f32>(b48, 0x8);
                    f32 x59 = field<f32>(b48, 0xC);
                    f32 x60 = field<f32>(b48, 0x10);
                    f32 touchSide = mSideDir.x * x58 + mSideDir.y * x59 + mSideDir.z * x60;
                    f32 halfWidth2 = mHalfWidth;
                    if (!(touchSide > 0.0f)) touchSide = -touchSide;
                    if (!(touchSide > halfWidth2)) {
                        f32 touchFront = mFrontDir.x * x58 + mFrontDir.y * x59 + mFrontDir.z * x60;
                        if (!(touchFront > 0.0f)) touchFront = -touchFront;
                        if (!(touchFront > halfWidth2) && !(0.0f > mUpDir.x * x58 + mUpDir.y * x59 + mUpDir.z * x60) && (al::isNerve((al::LiveActor*)this, &sBlockStateNoteNrvWait) || al::isNerve((al::LiveActor*)this, &sBlockStateNoteNrvReaction))) {
                            if (rp::isPlayerHipDrop(other)) mJumpInputTimer = 0x10000;
                            sead::Vector3f* vector3f = &rp::getPlayerPos();
                            ((sead::Vector3f*)((s32)b48 + 0x14))->setSub(*vector3f, al::getTrans(mActor));
                            f32 x79 = field<f32>(b48, 0x14);
                            mPuppetOffset.z = field<f32>(b48, 0x1C);
                            mPuppetOffset.x = x79;
                            mPuppetOffset.y = 100.0f;
                            mBindTimer = 3;
                            sead::Vector3f* vector3f2 = &al::getActorVelocity(other);
                            mPlayerVelocity.x = vector3f2->x;
                            mPlayerVelocity.y = vector3f2->y;
                            mPlayerVelocity.z = vector3f2->z;
                            al::setNerve((al::LiveActor*)this, &sBlockStateNoteNrvDepress);
                            return true;
                        }
                    }
                }
                return false;
            }
            mPuppet = rp::startPlayerPuppet(self, other);
            rp::startPuppetAction(mPuppet, sead::SafeString("Land"));
            rp::movePuppetInAirNoGround(mPuppet);
        }
    } else {
        al::setNerve((al::LiveActor*)this, &sBlockStateNoteNrvWait);
        al::setTrans(mActor, mStartTrans);
    }
    return true;
}

void BlockNote::init(const al::ActorInitInfo& info)
{
    const char* b20;
    b20 = NULL;
    if (al::tryGetObjectName(&b20, info)) {
        if (!al::isObjectName(info, "BlockNote1x1")) {
            if (!al::isObjectName(info, "BlockNoteWide")) goto L5C;
            al::initActorWithArchiveName(this, info, "BlockNoteWide", NULL);
        } else {
            al::initActorWithArchiveName(this, info, "BlockNote", NULL);
        }
        al::tryGetArg0(&mIsKeepVelocity, info);
        rp::initShadowByArg4AndArg5(this, info, &mClippingTrans);
        mStateNote = new BlockStateNote(this, mIsKeepVelocity, false);
        if (al::isObjectName(info, "BlockNoteWide")) mStateNote->mHalfWidth = 120.0f;
        al::initNerve(this, &sBlockNoteNrvNote, 1);
        al::initNerveState(this, mStateNote, &sBlockNoteNrvNote, "\211\271\225\204\213\223\223\256" /* 音符挙動 */);
        copyMatrix(&mCollisionMtx, getBaseMtx());
        al::setCollisionSyncMtx(this, &mCollisionMtx);
        makeActorAppeared();
        return;
    }
L5C:;
    kill();
}

BlockNote::BlockNote(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    nn::math::MTX34Copy(&mCollisionMtx, &sIdentityMatrix34);
    mStateNote = NULL;
    mClippingTrans.x = 0.0f;
    mClippingTrans.y = 0.0f;
    mClippingTrans.z = 0.0f;
    mIsKeepVelocity = false;
}

void BlockNoteNrvNote::execute(al::NerveKeeper* a1)
{
    al::updateNerveState((BlockNote*)a1->mHost);
}
