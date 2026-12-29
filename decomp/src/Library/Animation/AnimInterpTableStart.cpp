#include "Library/Animation/AnimInterpTableStart.hpp"

#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/Skeleton.hpp"
#include "Library/Nw/TransformPose.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Keeps the pose the joints have now, to go from it to the one of the new animation.
void al::AnimInterpTable::startInterp(nw::gfx::Skeleton* skeleton, const char* animName, const char* previousAnimName)
{
    void** i;
    void* interpFrame;
    if (previousAnimName) {
        i = mInterpFrames->find_0024492C(previousAnimName);
        if (i) goto L17;
    }
    i = mInterpFrames->find_0024492C(animName);
    if (!i) goto L1A;
L17:;
    interpFrame = *i;
    if ((s32)interpFrame != -1) goto L1B;
L1A:;
    interpFrame = (void*)mDefaultInterpFrame;
L1B:;
    if ((s32)interpFrame <= 0) {
        mInterpFrameMax = 0;
        mRestInterpFrame = 0;
    } else {
        nw::gfx::TransformPose* transforms = skeleton->getLocalTransformPose();
        s32 jointNum = (s32)((u8*)transforms->mEnd + -(s32)transforms->mBegin) >> 6;
        i = NULL;
        if (jointNum > 0) {
            do {
                s32 v4 = field<s32>(this, 0x0);
                s32 savedTransform = (u32)field<s32>(v4, 0x0) > (u32)(s32)i ? field<s32>(v4, 0x4) + ((s32)i << 6) : 0;
                void** jointIndex = i;
                i = (void**)((u8*)i + 0x1);
                nw::gfx::CalculatedTransform* currentTransform = &transforms->mBegin[(s32)jointIndex];
                f32 m = currentTransform->mMtx.m[0][1];
                f32 m2 = currentTransform->mMtx.m[0][2];
                f32 m3 = currentTransform->mMtx.m[0][3];
                f32 m4 = currentTransform->mMtx.m[1][0];
                f32 m5 = currentTransform->mMtx.m[1][1];
                f32 m6 = currentTransform->mMtx.m[1][2];
                f32 m7 = currentTransform->mMtx.m[1][3];
                field<f32>(savedTransform, 0x0) = currentTransform->mMtx.m[0][0];
                field<f32>(savedTransform, 0x4) = m;
                field<f32>(savedTransform, 0x8) = m2;
                field<f32>(savedTransform, 0xC) = m3;
                field<f32>(savedTransform, 0x10) = m4;
                field<f32>(savedTransform, 0x14) = m5;
                field<f32>(savedTransform, 0x18) = m6;
                field<f32>(savedTransform, 0x1C) = m7;
                f32 m8 = currentTransform->mMtx.m[2][1];
                f32 m9 = currentTransform->mMtx.m[2][2];
                f32 m10 = currentTransform->mMtx.m[2][3];
                f32 x9 = currentTransform->mScale.x;
                f32 y = currentTransform->mScale.y;
                f32 z = currentTransform->mScale.z;
                f32 flags = flt(currentTransform->mFlags);
                field<f32>(savedTransform, 0x20) = currentTransform->mMtx.m[2][0];
                field<f32>(savedTransform, 0x24) = m8;
                field<f32>(savedTransform, 0x28) = m9;
                field<f32>(savedTransform, 0x2C) = m10;
                field<f32>(savedTransform, 0x30) = x9;
                field<f32>(savedTransform, 0x34) = y;
                field<f32>(savedTransform, 0x38) = z;
                field<f32>(savedTransform, 0x3C) = flags;
            } while ((s32)i < jointNum);
        }
        mInterpFrameMax = (s32)interpFrame;
        mRestInterpFrame = (s32)interpFrame;
    }
}
