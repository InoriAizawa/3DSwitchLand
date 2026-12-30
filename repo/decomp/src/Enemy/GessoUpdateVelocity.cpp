#include "Enemy/GessoUpdateVelocity.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Enemy/Gesso.hpp"
#include "Enemy/GessoParts.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorMultVecPose.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/GessoNrvAttack.hpp"
#include "Library/Nerve/GessoNrvAttackEnd.hpp"
#include "Library/Nerve/GessoNrvAttackSign.hpp"
#include "Library/Nerve/GessoNrvChase.hpp"
#include "Library/Nerve/GessoNrvReaction.hpp"
#include "Library/Nerve/GessoNrvRecover.hpp"
#include "Library/Nerve/GessoNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "MapObj/Grass.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

// Swims in strokes: the scale is highest around peakStep of each period.
f32 Gesso::calcVelocityScale(s32 step, s32 period, s32 peakStep, f32 minScale, f32 maxScale, s32 width)
{
    s32 cycleStep = step % period;
    s32 wrappedDistance = 0x1D - cycleStep + peakStep;
    f32 difference = (f32)(cycleStep - peakStep);
    if (!(difference > 0.0f)) difference = -difference;
    s32 distance = toInt(difference);
    if (distance >= wrappedDistance) distance = wrappedDistance;
    f32 rate = (f32)distance / (f32)width;
    if (rate > 1.0f) rate = 1.0f;
    return minScale + (1.0f - rate) * (maxScale - minScale);
}

bool Gesso::isPlayerInAttackRange()
{
    bool isInRange;
    if (!rp::isPlayerInvincible()) {
        if (mAreaObjGroup) {
            sead::Vector3f* playerTransForArea = &rp::getPlayerPos();
            isInRange = al::isInAreaObj(mAreaObjGroup, *playerTransForArea);
            if (!isInRange) return isInRange;
        }
        if (al::isNear(this, rp::getPlayerPos(), 600.0f)) {
            sead::Vector3f* playerTrans = &rp::getPlayerPos();
            f32 y = playerTrans->y;
            sead::Vector3f* trans = &al::getTrans(this);
            if (y > trans->y + -100.0f) {
                sead::Vector3f* playerTransForHeight = &rp::getPlayerPos();
                if (playerTransForHeight->y > mInitTrans.y + -50.0f) {
                    isInRange = true;
                    return isInRange;
                }
            }
        }
    }
    isInRange = false;
    return isInRange;
}

// Falls faster out of water; in water each action has its own drag.
void Gesso::updateVelocity()
{
    sead::Vector3f centerPos;
    sead::Vector3f gravityVelocity;
    sead::Vector3f scaledGravity;
    f32 velocityScale;
    f32 gravityScale;
    s32 isInWater;
    sead::Vector3f* trans = &al::getTrans(this);
    f32 x = trans->x;
    f32 y = trans->y;
    centerPos.z = trans->z;
    centerPos.x = x;
    centerPos.y = y;
    centerPos.y = y + 50.0f;
    if (!al::isInWater(centerPos) && !mIsInAir) {
        gravityScale = 4.5f;
        isInWater = 0;
    } else {
        isInWater = 1;
        gravityScale = 0.6f;
        if (!al::isNerve(this, &sGessoNrvChase)) {
            if (al::isNerve(this, &sGessoNrvAttack)) {
                gravityScale = 0.01f;
            } else if (al::isNerve(this, &sGessoNrvAttackEnd)) {
                gravityScale = 0.55f;
            } else if (al::isNerve(this, &sGessoNrvReaction)) {
                gravityScale = 0.4f;
            }
        }
    }
    scaledGravity.setMul(al::getGravity(this), gravityScale);
    gravityVelocity = scaledGravity;
    al::addVelocity(this, gravityVelocity);
    if (isInWater == 0) {
        velocityScale = 0.99998f;
    } else if (al::isNerve(this, &sGessoNrvAttackSign)) {
        velocityScale = 0.5f;
    } else if (al::isNerve(this, &sGessoNrvAttack)) {
        velocityScale = 0.95f;
    } else if (!al::isNerve(this, &sGessoNrvWait)) {
        if (!al::isNerve(this, &sGessoNrvChase)) {
            if (!al::isNerve(this, &sGessoNrvRecover)) {
                velocityScale = 0.8f;
            } else {
                velocityScale = calcVelocityScale(al::getNerveStep(this), 0xE, 0xD, 0.85f, 0.998f, 5);
            }
        } else {
            velocityScale = calcVelocityScale(al::getNerveStep(this), 0xF, 6, 0.75f, 0.85f, 5);
        }
    } else {
        velocityScale = calcVelocityScale(al::getNerveStep(this), 0x1D, 8, 0.75f, 0.95f, 0xB);
    }
    al::scaleVelocity(this, velocityScale);
    sead::Quatf* quat = al::getQuatPtr(this);
    al::turnQuatFrontToDir(quat, al::getQuat(this), mFront, 0.08726646f);
}

void al::calcTransOffsetFront(sead::Vector3f* out, al::LiveActor* actor, f32 distance)
{
    sead::Vector3f offset;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = distance;
    al::multVecPose(out, actor, offset);
}

void rp::validatePuppetItemGet(PlayerBindPuppet* puppet)
{
    puppet->validateItemGet();
}

bool al::isMsgPlayerWallTouch(u32 msg)
{
    return (s32)msg == 0x1D ? 1 : 0;
}

bool al::SeadAudioPlayer::loadSound(s32 itemId, s32 loadFlag)
{
    sead::AudioPlayer* audioPlayer = mAudioPlayer;
    return vcall<bool>(audioPlayer, 0x38, itemId, loadFlag);
}

// The first player of the sound archive, which plays the voices of Mario and Luigi.
bool rp::isPlayerVoiceId(s32 playerId)
{
    return playerId == 0x4000000 ? 1 : 0;
}
