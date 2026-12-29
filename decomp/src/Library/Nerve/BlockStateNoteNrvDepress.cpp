#include "Library/Nerve/BlockStateNoteNrvDepress.hpp"

#include "Boss/KoopaStateJumpSuper.hpp"
#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/QuatDir.hpp"
#include "Library/Nerve/BlockStateNoteNrvJump.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/Se.hpp"
#include "MapObj/BlockStateNote.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Types.hpp"

void BlockStateNoteNrvDepress::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f targetTrans;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f puppetTrans;
    sead::Vector3f up;
    sead::Vector3f vector;
    s32 waitStep;
    f32 depth;
    s32 stepNum;
    BlockStateNote* state = (BlockStateNote*)a1->mHost;
    if (rp::isPadTriggerJump(0)) state->mJumpInputTimer = 5;
    if (al::isFirstStep((al::IUseNerve*)state)) {
        al::tryStartAction(state->mActor, "Depress");
        al::IUseAudioKeeper* actor = (al::IUseAudioKeeper*)(void*)state->mActor;
        if (actor) actor = (al::IUseAudioKeeper*)((u8*)actor + 0x8);
        al::Se* se = al::startSeByName(actor, "SeSyNoteBlockJumpNormalNote");
        al::setSeParam(se, 0, (s16)al::getPlayingBgmKeyNumber());
    }
    if (state->mJumpInputTimer <= 0 && !rp::isPadTriggerJump(0)) {
        depth = -35.0f;
    } else {
        depth = -60.0f;
    }
    if (state->mJumpInputTimer <= 0 && !rp::isPadTriggerJump(0)) {
        stepNum = 0;
    } else {
        stepNum = -2;
    }
    f32 offset = al::calcNerveValue((al::IUseNerve*)state, stepNum, 0.0f, depth);
    al::calcUpDirByQuat(&up, state->mActor);
    al::getTransPtr(state->mActor)->setMulAdd(offset, up, state->mStartTrans);
    if (state->mPuppet) {
        vector.setAdd(al::getTrans(state->mActor), state->mPuppetOffset);
        targetTrans = vector;
        vector4.setMul(targetTrans, 0.2f);
        vector2 = vector4;
        vector5.setMul(rp::getPuppetTrans(state->mPuppet), 0.8f);
        vector3 = vector5;
        vector6.setAdd(vector2, vector3);
        puppetTrans = vector6;
        rp::setPuppetTrans(state->mPuppet, puppetTrans);
    }
    if (state->mJumpInputTimer <= 0 && !rp::isPadTriggerJump(0)) {
        waitStep = 0;
    } else {
        waitStep = 1;
    }
    if (al::isGreaterStep((al::IUseNerve*)state, waitStep)) al::setNerve((al::LiveActor*)state, &sBlockStateNoteNrvJump);
}
