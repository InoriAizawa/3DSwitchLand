#include "MapObj/LiftGeyserStepExeFall.hpp"

#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Sound/SeStartWithPitch.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/LiftGeyserStep.hpp"
#include "Types.hpp"

// Bounces a little if it lands fast; the sound's pitch and volume follow the speed.
void LiftGeyserStep::exeFall()
{
    if (al::isFirstStep(this)) {
        al::tryStartAction(mGeyserModel, "Wait");
        mVelocityY = 0.0f;
    }
    f32 currentHeight = mCurrentHeight;
    f32 newVelocityY = (mVelocityY - 2.0f) * 0.998f;
    mVelocityY = newVelocityY;
    mCurrentHeight = currentHeight + newVelocityY;
    if (currentHeight + newVelocityY < 0.0f) {
        mCurrentHeight = 0.0f;
        if (newVelocityY >= -5.0f) {
            mVelocityY = 0.0f;
            al::startNerveAction(this, "Wait");
            return;
        }
        mVelocityY = newVelocityY * -0.3f;
        al::startHitReactionOnGround(this);
        f32 velocityY = mVelocityY;
        f32 x18 = velocityY;
        if (!(velocityY > 0.0f)) {
            velocityY = -velocityY;
            x18 = -x18;
        }
        f32 volume = x18 * 0.1f;
        f32 pitch = 0.7f + velocityY * 0.025f;
        if (pitch < 0.7f) {
            pitch = 0.7f;
        } else if (pitch > 1.1f) {
            pitch = 1.1f;
        }
        if (getAudioKeeper()) al::startSeByNameWithPitchAndVolume(&((al::IUseAudioKeeper&)*this), "SeOjLiftGeyserFloorLand", pitch, volume);
    }
}
