#include "Layout/PaneMovementSound.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeStop.hpp"
#include "MapObj/BlockStateNote.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void BlockStateNote::startPuppetJump(const sead::Vector3f& up)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f keptVelocity;
    sead::Vector3f upVelocity;
    sead::Vector3f inputDir;
    sead::Vector3f velocity;
    f32 jumpSpeed;
    const char* p;
    if (mJumpInputTimer <= 0 && !rp::isPadTriggerJump(0)) {
        al::startHitReaction(mActor, "\222\265\202\313" /* 跳ね */);
        if (mIsSuper) {
            al::IUseAudioKeeper* actor = (al::IUseAudioKeeper*)(void*)mActor;
            if (actor) actor = (al::IUseAudioKeeper*)((u8*)actor + 0x8);
            al::stopSeByName(actor, "SeSyNoteBlockSuperJumpNormal", 0);
            al::IUseAudioKeeper* actor2 = (al::IUseAudioKeeper*)(void*)mActor;
            if (actor2) actor2 = (al::IUseAudioKeeper*)((u8*)actor2 + 0x8);
            al::startSeByName(actor2, "SeSyNoteBlockSuperJumpNormal");
        }
    } else {
        if (!mIsSuper) {
            al::IUseAudioKeeper* actor3 = (al::IUseAudioKeeper*)(void*)mActor;
            if (actor3) actor3 = (al::IUseAudioKeeper*)((u8*)actor3 + 0x8);
            al::Se* se2 = al::startSeByName(actor3, "SeSyNoteBlockJumpHighNote");
            al::setSeParam(se2, 0, (s16)al::getPlayingBgmKeyNumber());
            al::IUseAudioKeeper* actor4 = (al::IUseAudioKeeper*)(void*)mActor;
            if (actor4) actor4 = (al::IUseAudioKeeper*)((u8*)actor4 + 0x8);
            al::stopSeByName(actor4, "SeSyNoteBlockJumpNormalNote", 0);
        } else {
            al::IUseAudioKeeper* actor5 = (al::IUseAudioKeeper*)(void*)mActor;
            if (actor5) actor5 = (al::IUseAudioKeeper*)((u8*)actor5 + 0x8);
            al::stopSeByName(actor5, "SeSyNoteBlockSuperJumpNormal", 0);
            al::IUseAudioKeeper* actor6 = (al::IUseAudioKeeper*)(void*)mActor;
            if (actor6) actor6 = (al::IUseAudioKeeper*)((u8*)actor6 + 0x8);
            al::stopSeByName(actor6, "SeSyNoteBlockJumpNormalNote", 0);
            al::IUseAudioKeeper* actor7 = (al::IUseAudioKeeper*)(void*)mActor;
            if (actor7) actor7 = (al::IUseAudioKeeper*)((u8*)actor7 + 0x8);
            al::startSeByName(actor7, "SeSyNoteBlockSuperJumpHigh");
        }
        al::startHitReaction(mActor, "\221\345\222\265\202\313" /* 大跳ね */);
        mIsHighJump = true;
    }
    sead::Vector3f* vector3f = &rp::getPuppetInputDir(mPuppet);
    f32 x45 = vector3f->x;
    f32 y = vector3f->y;
    inputDir.z = vector3f->z;
    inputDir.x = x45;
    inputDir.y = y;
    if (!al::normalizeOrZero(&inputDir)) rp::setPuppetFront(mPuppet, inputDir);
    keptVelocity = *&sead::Vector3f::zero;
    if (mIsKeepVelocity) {
        al::verticalizeVec(&keptVelocity, up, rp::getPuppetVelocity(mPuppet));
        keptVelocity.setMul(keptVelocity, 0.5f);
    }
    if (mJumpInputTimer <= 0 && !rp::isPadTriggerJump(0)) {
        jumpSpeed = 30.0f;
    } else {
        jumpSpeed = 60.0f;
    }
    vector.setMul(up, jumpSpeed);
    upVelocity = vector;
    vector2.setAdd(keptVelocity, upVelocity);
    velocity = vector2;
    rp::setPuppetVelocity(mPuppet, velocity);
    if (mJumpInputTimer <= 0 && !rp::isPadTriggerJump(0)) {
        if (al::isInWater(rp::getPlayerPos())) {
            p = "SwimTrampoline";
        } else {
            p = "JumpNote";
        }
    } else {
        p = "JumpTrampolineHigh";
    }
    rp::startPuppetAction(mPuppet, sead::SafeString(p));
    if (mIsHighJump) rp::endPuppetAndNull(&mPuppet, NULL);
}
