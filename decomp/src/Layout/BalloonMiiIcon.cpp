#include "Layout/BalloonMiiIconParts.hpp"

#include "Layout/BalloonMiiIcon.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/WipeRing.hpp"
#include "Library/Cfl/MiiTexture.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/BalloonMiiIconNrvAppear.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Math/Vector.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void al::startFreezeLayoutAnim(al::LayoutActor* actor, const sead::SafeString& animName, f32 frame)
{
    al::LayoutAnimator* layoutAnimator = al::getMainAnimator(actor);
    layoutAnimator->startAnim(animName.mStringTop, frame);
    layoutAnimator->mIsPaused = true;
}

BalloonMiiIcon::BalloonMiiIcon(const al::LayoutInitInfo& info, cfl::StoreData* miiData, s32 starNum, bool isEmitEffect, const sead::Vector3f& targetTrans)
    : al::LayoutActor("\220\201\202\253\217\157\202\265Mii\203\101\203\103\203\122\203\223" /* 吹き出しMiiアイコン */)
{
    mMiiData = miiData;
    mStarNum = starNum;
    mIsEmitEffect = isEmitEffect;
    mTargetTrans = targetTrans;
    f32 x = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    mOffset.z = sead::Vector3f::zero.z;
    mOffset.x = x;
    mOffset.y = y;
    al::initLayoutActor(this, info, "GuideMii", NULL);
    MiiTextureHolder* textureHolder = NULL;
    if (getMiiSystem()) {
        al::MiiSystem* miiSystem = getMiiSystem();
        if (miiSystem->mTextureHolder) {
            if (getMiiSystem()) {
                al::MiiSystem* miiSystem2 = getMiiSystem();
                textureHolder = miiSystem2->mTextureHolder;
            }
            textureHolder->add(miiData, 64, 64, 2, (s32)(s32)0xFF00FF00);
        }
    }
    initNerve(&sBalloonMiiIconNrvAppear, 0);
    al::startLayoutAnim(this, "Fade");
    al::startFreezeLayoutAnim(this, "Fade", 0.0f);
    al::LayoutActor::appear();
}
