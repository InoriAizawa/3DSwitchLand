#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Nw/AnimInterpolator.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/TransformAnimEvaluator.hpp"
#include "Library/Rail/Rail.hpp"
#include "Library/Rail/RailSectionCalc.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

bool al::AnimPlayerSkl::isExistAnimObj(s32 index)
{
    s32 isExist;
    nw::gfx::TransformAnimEvaluator* animObj = mAnimObj;
    if (!animObj) {
        nw::gfx::AnimInterpolator* blender = mBlender;
        if (!blender) goto L19;
        animObj = (nw::gfx::TransformAnimEvaluator*)blender->mAnimObjectsBegin[index];
        if (!animObj) goto L19;
        nw::ut::internal::RuntimeTypeInfo* parent = animObj->getRuntimeTypeInfo();
        while (parent != &sTransformAnimEvaluatorTypeInfo) {
            parent = parent->mParent;
            if (!parent) goto L19;
        }
    }
    if (animObj) {
        isExist = 1;
        return isExist;
    }
L19:;
    isExist = 0;
    return isExist;
}

s32 al::AnimPlayerSkl::getAnimObjNum()
{
    nw::gfx::AnimInterpolator* blender = mBlender;
    return (s32)((u8*)blender->mAnimObjectsEnd + -(s32)blender->mAnimObjectsBegin) >> 2;
}

f32 al::Rail::getIncludedSectionLength(f32* partDistance, f32* restDistance, f32 coord)
{
    al::RailSection* section;
    section = NULL;
    getIncludedSection(&section, partDistance, coord);
    f32 length_ = section->getLength();
    if (partDistance && restDistance) *restDistance = length_ - *partDistance;
    return length_;
}
