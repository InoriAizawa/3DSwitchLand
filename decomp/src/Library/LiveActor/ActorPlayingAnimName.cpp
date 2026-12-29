#include "Library/LiveActor/ActorPlayingAnimName.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Model/AnimPlayerMat.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"

const char* al::getPlayingAnimName(al::LiveActor* actor)
{
    al::ModelCtr* modelCtr = actor->mModelKeeper->mModelCtr;
    al::AnimPlayerSkl* sklAnim = modelCtr->mSklAnim;
    if (sklAnim) return sklAnim->getPlayingAnimName(0);
    al::AnimPlayerSimple* mclAnim = modelCtr->mMclAnim;
    if (!mclAnim) {
        mclAnim = modelCtr->mMtpAnim;
        if (!mclAnim) {
            mclAnim = modelCtr->mMtsAnim;
            if (!mclAnim) {
                al::AnimPlayerMat* matAnim = modelCtr->mMatAnim;
                if (matAnim) return matAnim->getPlayingAnimName(0);
                mclAnim = modelCtr->mVisAnim;
                if (!mclAnim) return (const char*)mclAnim;
            }
        }
    }
    return mclAnim->getPlayingAnimName();
}
