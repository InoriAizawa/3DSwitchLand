#include "Npc/PeachParts.hpp"

#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/JointLookAtAppend.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PeachNrvCaptivityJump.hpp"
#include "Library/Nerve/PeachNrvCaptivityReaction.hpp"
#include "Library/Nerve/PeachNrvCaptivityWait.hpp"
#include "Library/Nerve/PeachNrvCaptivityWalk.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Shadow/ShadowMaskConeCube.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/PeachRopeTypes.hpp"
#include "Math/Vector.hpp"
#include "Npc/Peach.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool Peach::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool result;
    if (!al::isNerve(this, &sPeachNrvCaptivityJump) && !al::isNerve(this, &sPeachNrvCaptivityWalk) && (!al::isNerve(this, &sPeachNrvCaptivityReaction) || !al::isLessStep(this, 7))) {
        if (!al::isMsgPlayerTailAttack(msg) && !al::isMsgPlayerFireBallAttack(msg)) {
            result = al::isMsgPlayerBoomerangReflect(msg);
            if (!result) return result;
        }
        rp::startHitReactionAttackerByMsg(msg, self, other);
        al::setNerve(this, &sPeachNrvCaptivityReaction);
        return true;
    }
    result = false;
    return result;
}

void Peach::attackSensor(al::HitSensor* self, al::HitSensor* other)
{
    if (al::isNerve(this, &sPeachNrvCaptivityJump) || al::isNerve(this, &sPeachNrvCaptivityWalk) || !al::isSensorPlayer(other) || !mIsRescueEnabled) return;
    PeachRope* rope = mRope;
    rope->kill();
    al::setNerve(this, &sPeachNrvCaptivityJump);
}

void Peach::startGoalPoseWait()
{
    al::tryStartAction(this, "GoalPoseWait");
}

void Peach::init(const al::ActorInitInfo& info)
{
    sead::Vector3f down;
    sead::Vector2f vector2;
    sead::Vector2f vector;
    al::initActorWithArchiveName(this, info, "Peach", NULL);
    al::initNerve(this, &sPeachNrvCaptivityWait, 0);
    PeachRope* rope = new PeachRope("PeachRope");
    mRope = rope;
    vcall<void>(rope, 0x4, (s32)&info);
    mJointLookAtController = al::initJointLookAtController(this, 1);
    f32 x21 = -flt((s32)data_004305D8);
    f32 x22 = -data_004305DC;
    down.x = -sead::Vector3f::ey.x;
    down.y = x21;
    down.z = x22;
    vector.x = -45.0f;
    vector.y = 45.0f;
    vector2.x = -65.0f;
    vector2.y = 65.0f;
    al::appendJointLookAt(mJointLookAtController, this, "Head", &vector2, 0.1f, &vector, &sead::Vector3f::ex, &down, "Spine2", &sead::Vector3f::ey, &sead::Vector3f::ex);
    makeActorAppeared();
}

Peach::Peach(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mRope = NULL;
    mJointLookAtController = NULL;
    mIsRescueEnabled = false;
}

void PeachNrvCaptivityJump::execute(al::NerveKeeper* a1)
{
    sead::Vector3f side;
    Peach* host = (Peach*)a1->mHost;
    if (al::isFirstStep(host)) {
        f32 frameMax = al::getSklAnimFrameMax(host, "CaptivityJump");
        al::calcSideDir(&side, host);
        al::setVelocity(host, side);
        al::scaleVelocity(host, 450.0f / frameMax);
        al::tryStartAction(host, "CaptivityJump");
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPeachNrvCaptivityWalk);
}

void PeachNrvCaptivityWalk::execute(al::NerveKeeper* a1)
{
    sead::Vector3f side;
    Peach* host = (Peach*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::calcSideDir(&side, host);
        al::setVelocity(host, side);
        al::scaleVelocity(host, 4.0f);
        al::tryStartAction(host, "CaptivityWalk");
    }
    if (!al::isGreaterEqualStep(host, 0x14)) return;
    al::setVelocityZero(host);
}

void PeachNrvCaptivityReaction::execute(al::NerveKeeper* a1)
{
    Peach* host = (Peach*)a1->mHost;
    if (al::isFirstStep(host)) al::tryStartAction(host, "CaptivityReaction");
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sPeachNrvCaptivityWait);
}
