#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ChildHitActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Movement/SwingMovement.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/SwingNeedleRoller.hpp"
#include "Types.hpp"

void SwingNeedleRoller::exeSwing()
{
    const char* p;
    mSwingMovement->updateNerve();
    bool isOnGround = mIsOnGround;
    updatePose();
    bool isOnGround2 = mIsOnGround;
    if (isOnGround2 != isOnGround) {
        ChildHitActor* roller = mRoller;
        if (!isOnGround2) {
            p = "Wait";
        } else {
            al::startHitReaction(roller, "\220\332\222\156" /* 接地 */);
            p = "Ground";
            roller = mRoller;
        }
        al::tryStartAction(roller, p);
    }
    if (mIsOnGround) {
        al::IUseAudioKeeper* roller2 = (al::IUseAudioKeeper*)(void*)mRoller;
        if (roller2) roller2 = (al::IUseAudioKeeper*)((u8*)roller2 + 0x8);
        if (al::isValidAudioKeeper(roller2)) {
            f32 rollerRotateSpeed = mRollerRotateSpeed;
            f32 x21 = rollerRotateSpeed;
            if (!(rollerRotateSpeed > 0.0f)) {
                rollerRotateSpeed = -rollerRotateSpeed;
                x21 = -x21;
            }
            f32 x22 = x21 * 0.06666667f;
            f32 x23 = 0.2f + rollerRotateSpeed * 0.05882353f;
            if (x22 > 0.3f) {
                al::IUseAudioKeeper* roller3 = (al::IUseAudioKeeper*)(void*)mRoller;
                if (roller3) roller3 = (al::IUseAudioKeeper*)((u8*)roller3 + 0x8);
                al::Se* se = al::holdSeByName(roller3, "SeOjLvNeedleRollerMove", 2);
                al::setSeVolume((al::SoundVolumeControl*)se, x22);
                se->mTempoRatio = x23;
            }
        }
    }
}
