#include "Library/Model/AnimPlayerMatIsEnd.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Model/AnimPlayerMat.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::isMatAnimEnd(al::LiveActor* actor, s32 index)
{
    al::AnimPlayerMat* matAnim = actor->mModelKeeper->mModelCtr->mMatAnim;
    void* p = (u32)matAnim->mAnims.mPtrNum > (u32)index ? matAnim->mAnims.mPtrs[index] : NULL;
    return field<f32>(p, 0x48) <= field<f32>(p, 0x38) ? 1 : 0;
}

f32 al::AnimPlayerMat::getAnimFrame(s32 index)
{
    return field<f32>((u32)mAnims.mPtrNum > (u32)index ? mAnims.mPtrs[index] : NULL, 0x38);
}
