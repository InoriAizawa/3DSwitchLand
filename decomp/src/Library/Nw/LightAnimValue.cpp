#include "Library/Nw/LightAnimValue.hpp"

#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/LinkList.hpp"
#include "Library/Nw/ResAnimGroupMember.hpp"
#include "MapObj/TreeAExeReaction.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::setVertexLightAnimValue(nw::anim::ResAnimGroupMemberPtr* member, void* target, void* value)
{
    s32 b4010[3];
    s32 b3010[3];
    s32 b2010[3];
    s32 b1010[3];
    s32 b10[3];
    f32 x5;
    f32 x2;
    f32 x3;
    f32 x4;
    s32 v;
    s32 v2;
    s32 v3;
    f32 x = field<f32>(value, 0x0);
    s32 memberType = member->mMember->mMemberType;
    switch (memberType) {
    case 0:
        memberType = (s32)((u8*)target + 0xBC);
        copy<4>((void*)memberType, value);
        break;
    case 1:
        copy<4>((u8*)target + 0xCC, value);
        return;
    case 2:
        copy<3>(b10, value);
        x2 = field<f32>(b10, 0x0);
        x3 = field<f32>(b10, 0x4);
        x4 = field<f32>(b10, 0x8);
        x5 = 1.0f / __builtin_sqrtf(x2 * x2 + x3 * x3 + x4 * x4);
        field<f32>(b1010, 0x0) = x2 * x5;
        field<f32>(b1010, 0x4) = x3 * x5;
        field<f32>(b1010, 0x8) = x4 * x5;
        copy<3>((u8*)target + 0xDC, b1010);
        return;
    case 3:
        copy<3>(b2010, (u8*)target + 0xE8);
        field<f32>(b2010, 0x0) = x;
        copy<3>((u8*)target + 0xE8, b2010);
        return;
    case 4:
        copy<3>(b3010, (u8*)target + 0xE8);
        field<f32>(b3010, 0x4) = x;
        copy<3>((u8*)target + 0xE8, b3010);
        return;
    case 5:
        copy<3>(b4010, (u8*)target + 0xE8);
        field<f32>(b4010, 0x8) = x;
        copy<3>((u8*)target + 0xE8, b4010);
        return;
    case 6:
        v = field<s32>(target, 0xFC);
        v2 = field<s32>(target, 0xF8);
        v2 = bits(x);
        field<s32>(target, 0xF8) = v2;
        field<s32>(target, 0xFC) = v;
        return;
    case 7:
        v3 = field<s32>(target, 0xFC);
        v3 = bits(x);
        field<s32>(target, 0xF8) = field<s32>(target, 0xF8);
        field<s32>(target, 0xFC) = v3;
        return;
    default:
        break;
    }
}

void nw::gfx::setFragmentLightAnimValue(nw::anim::ResAnimGroupMemberPtr* member, void* target, void* value)
{
    s32 b14[3];
    s32 v10;
    s32 v11;
    s32 v12;
    f32 x23;
    f32 x24;
    f32 x25;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v16;
    f32 x20;
    f32 x17;
    f32 x18;
    f32 x19;
    f32 x21;
    f32 x22;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    u32 v = 0x3C23D70A;
    switch (member->mMember->mMemberType) {
    case 0:
        copy<4>((u8*)target + 0xBC, value);
        v = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)target + 0xBC));
        field<s32>(target, 0xFC) = v;
        return;
    case 1:
        copy<4>((u8*)target + 0xCC, value);
        field<s32>(target, 0x100) = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)target + 0xCC));
        return;
    case 2:
        copy<4>((u8*)target + 0xDC, value);
        field<s32>(target, 0x104) = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)target + 0xDC));
        return;
    case 3:
        copy<4>((u8*)target + 0xEC, value);
        field<s32>(target, 0x108) = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)target + 0xEC));
        return;
    case 4:
        copy<3>(b14, value);
        x17 = field<f32>(b14, 0x0);
        x18 = field<f32>(b14, 0x4);
        x19 = field<f32>(b14, 0x8);
        x20 = 1.0f / __builtin_sqrtf(x17 * x17 + x18 * x18 + x19 * x19);
        field<f32>(b14, 0x0) = x17 * x20;
        field<f32>(b14, 0x4) = x18 * x20;
        field<f32>(b14, 0x8) = x19 * x20;
        copy<3>((u8*)target + 0x10C, b14);
        return;
    case 5:
        x21 = field<f32>(value, 0x0);
        field<f32>(target, 0x120) = x21;
        x22 = field<f32>(target, 0x124) - x21;
        if (bits(__builtin_fabsf(x22)) < (s32)v) x22 = 0.01f;
        v6 = bits(1.0f / x22);
        v7 = v6 & (s32)0x80000000;
        if (v7 != 0) v7 = 0x80000;
        v8 = v6 & 0x7FFFFFFF;
        if (v8 != 0) v8 = (s32)((u32)(v6 << 1) >> 0x18) - 64;
        if (v8 >= 0) v7 = v8 <= 0x7F ? (s32)(v7 | (u32)(v6 & 0x7FFFFF) >> 0xB | (v8 & 0x7F) << 0xC) : 0x7F000;
        field<s32>(target, 0x128) = v7;
        v9 = bits(-x21 / x22);
        v10 = v9 & (s32)0x80000000;
        if (v10 != 0) v10 = 0x80000;
        v11 = v9 & 0x7FFFFFFF;
        if (v11 != 0) v11 = (s32)((u32)(v9 << 1) >> 0x18) - 64;
        v12 = (u32)(v9 & 0x7FFFFF) >> 0xB;
        if (v11 < 0) goto LA5;
        if (v11 > 0x7F) goto L73;
        break;
    case 6:
        x23 = field<f32>(value, 0x0);
        field<f32>(target, 0x124) = x23;
        x24 = field<f32>(target, 0x120);
        x25 = x23 - x24;
        if (bits(__builtin_fabsf(x25)) < (s32)v) x25 = 0.01f;
        v13 = bits(1.0f / x25);
        v14 = v13 & (s32)0x80000000;
        if (v14 != 0) v14 = 0x80000;
        v15 = v13 & 0x7FFFFFFF;
        if (v15 != 0) v15 = (s32)((u32)(v13 << 1) >> 0x18) - 64;
        if (v15 >= 0) v14 = v15 <= 0x7F ? (s32)(v14 | (u32)(v13 & 0x7FFFFF) >> 0xB | (v15 & 0x7F) << 0xC) : 0x7F000;
        field<s32>(target, 0x128) = v14;
        v16 = bits(-x24 / x25);
        v10 = v16 & (s32)0x80000000;
        if (v10 != 0) v10 = 0x80000;
        v11 = v16 & 0x7FFFFFFF;
        if (v11 != 0) v11 = (s32)((u32)(v16 << 1) >> 0x18) - 64;
        v12 = (u32)(v16 & 0x7FFFFF) >> 0xB;
        if (v11 < 0) goto LA5;
        if (v11 > 0x7F) goto L73;
        break;
    default:
        return;
    }
    v10 = v10 | v12 | (v11 & 0x7F) << 0xC;
    goto LA5;
L73:;
    v10 = 0x7F000;
LA5:;
    field<s32>(target, 0x12C) = v10;
    return;
}

void nw::gfx::setMaterialColorAnimValue(nw::anim::ResAnimGroupMemberPtr* member, void* target, void* value)
{
    f32 x5;
    f32 x6;
    switch (member->mMember->mMemberType) {
    case 0:
        copy<4>(target, value);
        field<s32>(target, 0xB0) = nw::ut::convertColorToRGBA8(*(sead::Color4f*)target);
        return;
    case 1:
        x5 = field<f32>(value, 0x4);
        x6 = field<f32>(value, 0x8);
        field<f32>(target, 0x10) = field<f32>(value, 0x0);
        field<f32>(target, 0x14) = x5;
        field<f32>(target, 0x18) = x6;
        field<s32>(target, 0xB4) = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)target + 0x10));
        return;
    case 2:
        copy<4>((u8*)target + 0x20, value);
        field<s32>(target, 0xB8) = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)target + 0x20));
        return;
    case 3:
        copy<4>((u8*)target + 0x30, value);
        field<s32>(target, 0xBC) = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)target + 0x30));
        return;
    case 4:
        copy<4>((u8*)target + 0x40, value);
        field<s32>(target, 0xC0) = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)target + 0x40));
        return;
    case 5:
        copy<4>((u8*)target + 0x50, value);
        field<s32>(target, 0xC4) = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)target + 0x50));
        return;
    case 6:
        copy<4>((u8*)target + 0x60, value);
        field<s32>(target, 0xC8) = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)target + 0x60));
        return;
    case 7:
        copy<4>((u8*)target + 0x70, value);
        field<s32>(target, 0xCC) = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)target + 0x70));
        return;
    case 8:
        copy<4>((u8*)target + 0x80, value);
        field<s32>(target, 0xD0) = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)target + 0x80));
        return;
    case 9:
        copy<4>((u8*)target + 0x90, value);
        field<s32>(target, 0xD4) = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)target + 0x90));
        return;
    case 10:
        copy<4>((u8*)target + 0xA0, value);
        field<s32>(target, 0xD8) = nw::ut::convertColorToRGBA8(*(sead::Color4f*)((u8*)target + 0xA0));
        return;
    default:
        return;
    }
}

void nw::gfx::setHemiSphereLightAnimValue(nw::anim::ResAnimGroupMemberPtr* member, void* target, void* value)
{
    s32 b100c[3];
    s32 bc[3];
    s32 memberType = member->mMember->mMemberType;
    if (memberType == 0) {
        memberType = (s32)((u8*)target + 0xB8);
        copy<4>((void*)memberType, value);
    } else if (memberType == 1) {
        memberType = (s32)((u8*)target + 0xC8);
        copy<4>((void*)memberType, value);
    } else {
        if (memberType == 2) {
            copy<3>(bc, value);
            f32 x = field<f32>(bc, 0x0);
            f32 x2 = field<f32>(bc, 0x4);
            f32 x3 = field<f32>(bc, 0x8);
            f32 x4 = 1.0f / __builtin_sqrtf(x * x + x2 * x2 + x3 * x3);
            field<f32>(b100c, 0x0) = x * x4;
            field<f32>(b100c, 0x4) = x2 * x4;
            field<f32>(b100c, 0x8) = x3 * x4;
            copy<3>((u8*)target + 0xD8, b100c);
            return;
        }
        if (memberType == 3) field<f32>(target, 0xE4) = field<f32>(value, 0x0);
    }
}

void nw::gfx::setCameraProjectionAnimValue(nw::anim::ResAnimGroupMemberPtr* member, void* target, void* value)
{
    s32 b2018[4];
    s32 b1020[4];
    s32 b20[4];
    s32 b10[2];
    f32 x;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v = field<s32>(target, 0x0);
    if (v == 0x20000000) {
        x = field<f32>(value, 0x0);
        member = (nw::anim::ResAnimGroupMemberPtr*)member->mMember->mMemberType;
        if (member) {
            if ((u32)(s32)member == (u32)1) goto L26;
            if ((u32)(s32)member == (u32)2) {
                field<f32>(target, 0x10) = x;
                return;
            }
            if ((u32)(s32)member != (u32)3) return;
            field<f32>(target, 0xC) = x;
            return;
        }
    } else {
        if (v != 0x40000000) return;
        x = field<f32>(value, 0x0);
        member = (nw::anim::ResAnimGroupMemberPtr*)member->mMember->mMemberType;
        switch ((s32)member) {
        case 0:
            break;
        case 1:
            goto L26;
        case 3:
            copy<4>(b20, (u8*)target + 0xC);
            v2 = field<s32>(b20, 0x8);
            v3 = field<s32>(b20, 0xC);
            field<f32>(b20, 0x0) = x;
            field<s32>(b20, 0x8) = v2;
            field<s32>(b20, 0xC) = v3;
            copy<4>((u8*)target + 0xC, b20);
            return;
        case 4:
            copy<4>(b1020, (u8*)target + 0xC);
            v4 = field<s32>(b1020, 0x8);
            v5 = field<s32>(b1020, 0xC);
            field<f32>(b1020, 0x4) = x;
            field<s32>(b1020, 0x8) = v4;
            field<s32>(b1020, 0xC) = v5;
            copy<4>((u8*)target + 0xC, b1020);
            return;
        case 5:
            copy<4>(b2018, (u8*)target + 0xC);
            copy<2>(b10, value);
            v6 = field<s32>(b2018, 0x4);
            v7 = field<s32>(b10, 0x0);
            v8 = field<s32>(b10, 0x4);
            field<s32>(target, 0xC) = field<s32>(b2018, 0x0);
            field<s32>(target, 0x10) = v6;
            field<s32>(target, 0x14) = v7;
            field<s32>(target, 0x18) = v8;
            return;
        case 2: default:
            return;
        }
    }
    field<f32>(target, 0x4) = x;
    return;
L26:;
    field<f32>(target, 0x8) = x;
    return;
}

void nw::gfx::setTextureCoordinatorAnimValue(nw::anim::ResAnimGroupMemberPtr* member, void* target, void* value)
{
    s32 memberType = member->mMember->mMemberType;
    if (memberType == 0) {
        f32 x = field<f32>(value, 0x0);
        memberType = (s32)((u8*)target + 0x10);
        if (field<f32>(target, 0x10) != x || field<f32>(memberType, 0x4) != field<f32>(value, 0x4)) {
            f32 x2 = field<f32>(value, 0x4);
            field<f32>(target, 0x10) = x;
            field<f32>(target, 0x14) = x2;
            field<u8>(target, 0x24) = 1;
        }
    } else if (memberType == 1) {
        f32 x3 = field<f32>(value, 0x0);
        if (field<f32>(target, 0x18) != x3) {
            field<f32>(target, 0x18) = x3;
            field<u8>(target, 0x24) = 1;
        }
    } else if (memberType == 2) {
        f32 x4 = field<f32>(value, 0x0);
        memberType = (s32)((u8*)target + 0x1C);
        if (field<f32>(target, 0x1C) != x4 || field<f32>(memberType, 0x4) != field<f32>(value, 0x4)) {
            f32 x5 = field<f32>(value, 0x4);
            field<f32>(target, 0x1C) = x4;
            field<f32>(target, 0x20) = x5;
            field<u8>(target, 0x24) = 1;
        }
    }
    field<u8>(target, 0x24) = 1;
}
