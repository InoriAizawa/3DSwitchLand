#include "Library/Nw/BlendOperationRgbaColor.hpp"

#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::BlendOperationRgbaColor::vf00()
{

}

void nw::gfx::BlendOperationRgbaColor::copyTargetToResult(nw::gfx::AnimResultRgbaColor* result, sead::Color4f* target)
{
    s32 flags = result->mFlags & ~0xF | 1;
    result->mFlags = flags;
    result->mValue.r = target->r;
    result->mFlags = flags | 2;
    result->mValue.g = target->g;
    result->mFlags = flags | 6;
    result->mValue.b = target->b;
    result->mFlags = flags | 0xE;
    result->mValue.a = target->a;
}

void nw::gfx::BlendOperationRgbaColor::copyResultToTarget(sead::Color4f* target, nw::gfx::AnimResultRgbaColor* result)
{
    s32 isSetR = (s32)(1 & ~result->mFlags) != 0 ? 0 : 1;
    if (isSetR != 0) target->r = result->mValue.r;
    s32 isSetG = (s32)(2 & ~result->mFlags) != 0 ? 0 : 1;
    if (isSetG != 0) target->g = result->mValue.g;
    s32 isSetB = (s32)(4 & ~result->mFlags) != 0 ? 0 : 1;
    if (isSetB != 0) target->b = result->mValue.b;
    s32 isSetA = (s32)(8 & ~result->mFlags) != 0 ? 0 : 1;
    if (isSetA != 0) target->a = result->mValue.a;
}

bool nw::gfx::BlendOperationRgbaColor::blend(nw::gfx::AnimResultRgbaColor* result, void* work, nw::gfx::AnimResultRgbaColor* source, f32* weight)
{
    s32 index;
    s32 num;
    s32 flag = 1;
    s32 i = 0;
    do {
        s32 isSourceSet = (s32)(flag & ~source->mFlags) != 0 ? 0 : 1;
        if (isSourceSet != 0) {
            f32 weightedValue = *weight * field<f32>(source, i * 4 + 0x8);
            s32 isResultSet = (s32)(flag & ~result->mFlags) != 0 ? 0 : 1;
            s32 resultValue = (s32)((u8*)result + i * 4 + 0x8);
            if (isResultSet != 0) {
                field<f32>(resultValue, 0x0) += weightedValue;
            } else {
                field<f32>(resultValue, 0x0) = weightedValue;
                result->mFlags |= flag;
            }
        }
        i++;
        index = i;
        num = 4;
        flag <<= 1;
    } while (index < num);
    return true;
}
