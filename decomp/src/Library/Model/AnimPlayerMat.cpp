#include "Library/Model/AnimPlayerMat.hpp"
#include "Library/Nw/AnimBinding.hpp"
#include "Library/Nw/Model.hpp"
#include "Library/Nw/PlayPolicyOnetime.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::AnimPlayerMat::updatePlaying()
{
    s32 wasPlaying;
    void* p4;
    if (!mIsPlaying) {
        wasPlaying = 0;
    } else {
        for (s32 i = 0; mAnims.mPtrNum > i; i++) {
            nw::gfx::Model* gfxModel = mGfxModel;
            s32 materialAnimGroupIndex = gfxModel->mMaterialAnimGroupIndex;
            nw::gfx::AnimBinding* animBinding = gfxModel->mAnimBinding;
            s32 maxAnimObjectNumPerGroup = animBinding->mMaxAnimObjectNumPerGroup;
            void** p = &animBinding->mAnimObjectsBegin[materialAnimGroupIndex * maxAnimObjectNumPerGroup + i];
            if (*p) {
                s32 ptrNum = mAnims.mPtrNum;
                void* p2 = (u32)ptrNum > (u32)i ? mAnims.mPtrs[i] : NULL;
                if (field<s32>(p2, 0x4C) == (s32)&nw::gfx::playPolicyOnetime) {
                    void* p3 = (u32)ptrNum > (u32)i ? mAnims.mPtrs[i] : NULL;
                    if (field<f32>(p3, 0x48) <= field<f32>(p3, 0x38)) goto L31;
                }
                p4 = (u32)ptrNum > (u32)i ? mAnims.mPtrs[i] : NULL;
                if (!(field<f32>(p4, 0x40) <= 0.0f)) break;
            L31:;
                if (materialAnimGroupIndex >= 0 && materialAnimGroupIndex < (s32)((u8*)animBinding->mAnimGroupsEnd + -(s32)animBinding->mAnimGroupsBegin) >> 2 && i >= 0 && maxAnimObjectNumPerGroup > i) *p = NULL;
                mIsPlaying = false;
            }
        }
        wasPlaying = 1;
    }
    return wasPlaying;
}
