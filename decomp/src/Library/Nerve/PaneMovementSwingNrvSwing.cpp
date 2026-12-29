#include "Library/Nerve/PaneMovementSwingNrvSwing.hpp"

#include "Layout/PaneMovementSound.hpp"
#include "Layout/PaneMovementSwing.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

void PaneMovementSwingNrvSwing::execute(al::NerveKeeper* a1)
{
    sead::Vector3f paneRotate;
    PaneMovementSwing* host = (PaneMovementSwing*)a1->mHost;
    f32 prevRotate = host->mRotateOffset;
    f32 maxRotate = host->mMaxRotate;
    f32 velocity = (host->mVelocity - prevRotate * host->mReboundRate) * host->mFriction;
    host->mVelocity = velocity;
    f32 x2 = prevRotate + velocity;
    host->mRotateOffset = x2;
    if (x2 > maxRotate) x2 = maxRotate;
    host->mRotateOffset = x2;
    if (!(x2 > -maxRotate)) x2 = -maxRotate;
    host->mRotateOffset = x2;
    if ((x2 >= 0.0f && prevRotate < 0.0f) || (x2 < 0.0f && prevRotate >= 0.0f)) {
        al::IUseAudioKeeper* audioUser = (al::IUseAudioKeeper*)(void*)host->mLayout;
        PaneMovementSound* soundSwing = host->mSoundSwing;
        if (audioUser) audioUser = (al::IUseAudioKeeper*)((u8*)audioUser + 0x4);
        rp::tryStartPaneMovementSound(audioUser, soundSwing, velocity);
    }
    f32 paneY = host->mPaneRotate.y;
    f32 paneZ = host->mPaneRotate.z;
    paneRotate.x = host->mPaneRotate.x;
    paneRotate.y = paneY;
    paneRotate.z = paneZ;
    paneRotate.z = paneZ + host->mRotateOffset;
    al::setPaneRotate(host->mLayout, host->mPaneName, paneRotate);
}
