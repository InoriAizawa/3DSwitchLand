#include "Library/Nw/BlendOperationVector2.hpp"

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::BlendOperationVector2::vf00()
{

}

void nw::gfx::BlendOperationVector2::copyResultToTarget(sead::Vector2f* target, nw::gfx::AnimResultVector2* result)
{
    nw::gfx::copyResultToVector(this, &target->x, result, 2);
}

bool nw::gfx::BlendOperationVector2::blend(nw::gfx::AnimResultVector2* result, void* work, nw::gfx::AnimResultVector2* source, f32* weight)
{
    nw::gfx::blendVector(this, result, source, 2, *weight);
    return true;
}

bool nw::gfx::blendVector(void* operation, void* result, void* source, s32 componentNum, f32 weight)
{
    s32 index = componentNum;
    s32 num = 0;
    s32 flag = 1;
    s32 i = 0;
    if (index > num) {
        do {
            s32 isSourceSet = (flag & ~field<s32>(source, 0x4)) != 0 ? 0 : 1;
            if (isSourceSet != 0) {
                f32 weightedValue = field<f32>(source, i * 4 + 0x8) * weight;
                s32 isResultSet = (flag & ~field<s32>(result, 0x4)) != 0 ? 0 : 1;
                s32 resultValue = (s32)((u8*)result + i * 4 + 0x8);
                if (isResultSet != 0) {
                    field<f32>(resultValue, 0x0) += weightedValue;
                } else {
                    field<f32>(resultValue, 0x0) = weightedValue;
                    field<s32>(result, 0x4) |= flag;
                }
            }
            i++;
            index = i;
            num = componentNum;
            flag <<= 1;
        } while (index < num);
    }
    return true;
}

void nw::gfx::BlendOperationVector2::copyTargetToResult(nw::gfx::AnimResultVector2* result, sead::Vector2f* target)
{
    nw::gfx::copyVectorToResult(this, result, &target->x, 2);
}

void nw::gfx::copyVectorToResult(void* operation, void* result, f32* target, s32 componentNum)
{
    s32 flag = 1;
    field<s32>(result, 0x4) &= ~0xF;
    s32 i = 0;
    if (componentNum > 0) {
        do {
            field<s32>(result, 0x4) |= flag;
            s32 resultValue = (s32)((u8*)result + i * 4 + 0x8);
            f32 value = target[i];
            i++;
            flag <<= 1;
            field<f32>(resultValue, 0x0) = value;
        } while (i < componentNum);
    }
}

void nw::gfx::copyResultToVector(void* operation, f32* target, void* result, s32 componentNum)
{
    f32* p;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v3;
L0_0:;
    s32 v = (s32)((u8*)result + 0x8);
    s32 v2 = 1;
    if (componentNum <= 0) goto L21;
L5:;
    v -= 4;
    p = &target[-1];
    if ((componentNum & 1) == 0) goto L10;
L9:;
    v3 = v2 & ~field<s32>(result, 0x4);
    v2 = 2;
    if (v3 == 0) goto LC_1;
    goto LE;
LC_1:;
    p[1] = field<f32>(v, 0x4);
LE:;
    v += 4;
    p = &p[1];
L10:;
    v4 = componentNum >> 1;
    v5 = v4;
    if (v5 == 0) goto L21;
L12:;
    v6 = (s32)((u8*)result + 0x4);
    v7 = ((componentNum & 1) != 0);
    v8 = v2 & ~field<s32>(result, 0x4);
    v9 = v2 << 1;
    if (v8 == 0) goto L16_1;
L18:;
    v10 = v9 << 1;
    if ((v9 & ~field<s32>(v6, 0x0)) == 0) goto L1B_1;
    goto L1D;
L1B_1:;
    p[2] = field<f32>(v, 0x8);
L1D:;
    v4--;
    v11 = v4 + 1;
    v += 8;
    p = &p[2];
    if (v11 != 1) goto L12_1D0;
    goto L21;
L12_1D0:;
    v6 = (s32)((u8*)result + 0x4);
    v7 = ((u32)v11 >= 1);
    v8 = v10 & ~field<s32>(result, 0x4);
    v9 = v10 << 1;
    if (v8 == 0) goto L16_1;
    goto L18;
L16_1:;
    p[1] = field<f32>(v, 0x4);
    goto L18;
L21:;
}
