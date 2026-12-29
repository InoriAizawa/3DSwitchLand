#include "Library/Model/AnimPlayerSklFrame.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Nw/TransformAnimEvaluator.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Types.hpp"

f32 al::AnimPlayerSkl::getAnimFrame(s32 index)
{
    nw::gfx::TransformAnimEvaluator* animObj = getAnimObj(index);
    return animObj->mAnimFrameController.mFrame;
}

const char* al::getPlayingMclAnimName(al::LiveActor* actor)
{
    return actor->mModelKeeper->mModelCtr->mMclAnim->getPlayingAnimName();
}
