#include "Library/LiveActor/ActorMatAnimExist.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Types.hpp"

bool al::isExistMatAnim(al::LiveActor* actor)
{
    s32 matAnim = (s32)actor->mModelKeeper->mModelCtr->mMatAnim;
    if (matAnim != 0) matAnim = 1;
    return matAnim;
}

bool al::isExistMtsAnim(al::LiveActor* actor)
{
    s32 mtsAnim = (s32)actor->mModelKeeper->mModelCtr->mMtsAnim;
    if (mtsAnim != 0) mtsAnim = 1;
    return mtsAnim;
}
