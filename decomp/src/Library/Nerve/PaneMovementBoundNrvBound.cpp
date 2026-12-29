#include "Library/Nerve/PaneMovementBoundNrvBound.hpp"

#include "Item/ItemStockDirectorStock.hpp"
#include "Layout/PaneMovementBound.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Layout/PaneLocalTrans.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PaneMovementBoundNrvBound::execute(al::NerveKeeper* a1)
{
    sead::Vector3f paneTrans;
    PaneMovementBound* host = (PaneMovementBound*)a1->mHost;
    f32 height = host->mHeight;
    f32 maxHeight = host->mMaxHeight;
    f32 velocity = (host->mVelocity - host->mGravity) * host->mFriction;
    host->mVelocity = velocity;
    host->mHeight = height + velocity;
    if (height + velocity > maxHeight) {
        host->mHeight = maxHeight;
        host->mVelocity = 0.0f;
    }
    if (host->mHeight < 0.0f) {
        f32 landSpeed = host->mVelocity;
        host->mHeight = 0.0f;
        f32 landVelocity = landSpeed;
        if (landVelocity < 0.0f) {
            al::IUseAudioKeeper* audioUser = (al::IUseAudioKeeper*)(void*)host->mLayout;
            if (!(landVelocity > 0.0f)) landSpeed = -landSpeed;
            PaneMovementSound* soundLand = host->mSoundLand;
            if (audioUser) audioUser = (al::IUseAudioKeeper*)((u8*)audioUser + 0x4);
            rp::tryStartPaneMovementSound(audioUser, soundLand, landSpeed);
            host->mVelocity = -(host->mVelocity * host->mReboundRate);
        }
    }
    if (host->mPaneName) {
        f32 paneY = host->mPaneTrans.y;
        f32 paneZ = host->mPaneTrans.z;
        paneTrans.x = host->mPaneTrans.x;
        paneTrans.y = paneY;
        paneTrans.z = paneZ;
        paneTrans.y = paneY + host->mHeight;
        al::setPaneLocalTrans(host->mLayout, sead::SafeString(host->mPaneName), paneTrans);
    }
}
