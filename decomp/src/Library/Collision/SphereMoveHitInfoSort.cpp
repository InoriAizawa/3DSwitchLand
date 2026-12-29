#include "Library/Collision/SphereMoveHitInfoSort.hpp"

#include "Library/Collision/SphereMoveHitInfo.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Types.hpp"

al::MapLightObject::MapLightObject()
{
    mObjectName = NULL;
    mLightName = NULL;
}

al::AreaLightId::AreaLightId()
{
    mLightId = 0;
    mLightName = NULL;
}

void al::insertionSortSphereMoveHitInfo(al::SphereMoveHitInfo* begin, al::SphereMoveHitInfo* end, void* isLess)
{
    s32 valueAndBegin[29];
    s32 value[27];
    s32 v8;
    s32 v11;
    s32 v12;
    s32 following;
    if (begin != end) {
        s32 next = (s32)((u8*)begin + 0x6C);
        if ((u32)(s32)((u8*)begin + 0x6C) != (u32)(s32)end) {
            do {
                field<s32>(valueAndBegin, 0x6C) = (s32)begin;
                void* hole = (void*)next;
                memcpy(valueAndBegin, hole, 0x6C);
                if (((s32 (*)(s32, s32))isLess)((s32)valueAndBegin, field<s32>(valueAndBegin, 0x6C)) == 0) {
                    memcpy(value, valueAndBegin, 0x6C);
                    s32 prev = (s32)((u8*)hole + -0x6C);
                    if (((s32 (*)(s32, s32))isLess)((s32)value, (s32)((u8*)hole + -0x6C)) != 0) {
                        do {
                            field<s32>(hole, 0x0) = field<s32>(prev, 0x0);
                            field<s32>(hole, 0x4) = field<s32>(prev, 0x4);
                            field<s32>(hole, 0x8) = field<s32>(prev, 0x8);
                            field<s32>(hole, 0xC) = field<s32>(prev, 0xC);
                            s32 v7 = prev + 0x1C;
                            v8 = (s32)((u8*)hole + 0x1C);
                            field<s32>(hole, 0x10) = field<s32>(prev, 0x10);
                            s32 v9 = prev + 0x28;
                            s32 v10 = (s32)((u8*)hole + 0x28);
                            field<s32>(hole, 0x14) = field<s32>(prev, 0x14);
                            field<s32>(hole, 0x18) = field<s32>(prev, 0x18);
                            field<s32>(hole, 0x1C) = field<s32>(prev, 0x1C);
                            field<s32>(hole, 0x20) = field<s32>(prev, 0x20);
                            field<s32>(hole, 0x24) = field<s32>(prev, 0x24);
                            field<s32>(hole, 0x28) = field<s32>(prev, 0x28);
                            field<s32>(hole, 0x2C) = field<s32>(prev, 0x2C);
                            field<s32>(hole, 0x30) = field<s32>(prev, 0x30);
                            field<s32>(hole, 0x34) = field<s32>(prev, 0x34);
                            v11 = field<s32>(prev, 0x38);
                            field<s32>(hole, 0x38) = v11;
                            field<s32>(hole, 0x3C) = field<s32>(prev, 0x3C);
                            field<s32>(hole, 0x40) = field<s32>(prev, 0x40);
                            field<s32>(hole, 0x44) = field<s32>(prev, 0x44);
                            field<s32>(hole, 0x48) = field<s32>(prev, 0x48);
                            field<s32>(hole, 0x4C) = field<s32>(prev, 0x4C);
                            v12 = prev - 0x6C;
                            field<s32>(hole, 0x50) = field<s32>(prev, 0x50);
                            hole = (void*)prev;
                            prev = v12;
                            field<s32>(v8, 0x38) = field<s32>(v7, 0x38);
                            field<s32>(v8, 0x3C) = field<s32>(v7, 0x3C);
                            field<s32>(v8, 0x40) = field<s32>(v7, 0x40);
                            field<s32>(v10, 0x38) = field<s32>(v9, 0x38);
                            field<s32>(v10, 0x3C) = field<s32>(v9, 0x3C);
                            field<s32>(v10, 0x40) = field<s32>(v9, 0x40);
                        } while (((s32 (*)(s32, s32, s32, s32))isLess)((s32)value, v12, v11, v8) != 0);
                    }
                    field<s32>(hole, 0x0) = field<s32>(value, 0x0);
                    field<s32>(hole, 0x4) = field<s32>(value, 0x4);
                    field<s32>(hole, 0x8) = field<s32>(value, 0x8);
                    field<s32>(hole, 0xC) = field<s32>(value, 0xC);
                    ((al::Triangle*)((u8*)hole + 0x10))->copy(*(al::Triangle*)((s32)value + 16));
                } else {
                    s32 offset = (s32)((u8*)hole + -field<s32>(valueAndBegin, 0x6C));
                    s32 i = 1;
                    s32 v16 = (s32)(((s64)0x4BDA12F7 * offset) >> 32);
                    s32 dest = (s32)((u8*)hole + 0x6C);
                    if ((v16 >> 5) - (v16 >> 0x1F) + 1 > 1) {
                        s32 v18 = (s32)(((s64)0x4BDA12F7 * offset) >> 32);
                        do {
                            hole = (u8*)hole + -0x6C;
                            dest -= 0x6C;
                            field<s32>(dest, 0x0) = field<s32>(hole, 0x0);
                            field<s32>(dest, 0x4) = field<s32>(hole, 0x4);
                            field<s32>(dest, 0x8) = field<s32>(hole, 0x8);
                            i++;
                            field<s32>(dest, 0xC) = field<s32>(hole, 0xC);
                            field<s32>(dest, 0x10) = field<s32>(hole, 0x10);
                            field<s32>(dest, 0x14) = field<s32>(hole, 0x14);
                            field<s32>(dest, 0x18) = field<s32>(hole, 0x18);
                            field<s32>(dest, 0x1C) = field<s32>(hole, 0x1C);
                            field<s32>(dest, 0x20) = field<s32>(hole, 0x20);
                            field<f32>(dest, 0x24) = field<f32>(hole, 0x24);
                            field<f32>(dest, 0x28) = field<f32>(hole, 0x28);
                            field<f32>(dest, 0x2C) = field<f32>(hole, 0x2C);
                            field<f32>(dest, 0x30) = field<f32>(hole, 0x30);
                            field<f32>(dest, 0x34) = field<f32>(hole, 0x34);
                            field<s32>(dest, 0x38) = field<s32>(hole, 0x38);
                            field<s32>(dest, 0x3C) = field<s32>(hole, 0x3C);
                            field<s32>(dest, 0x40) = field<s32>(hole, 0x40);
                            field<s32>(dest, 0x44) = field<s32>(hole, 0x44);
                            field<s32>(dest, 0x48) = field<s32>(hole, 0x48);
                            field<s32>(dest, 0x4C) = field<s32>(hole, 0x4C);
                            field<s32>(dest, 0x50) = field<s32>(hole, 0x50);
                            field<s32>(dest, 0x54) = field<s32>(hole, 0x54);
                            field<s32>(dest, 0x58) = field<s32>(hole, 0x58);
                            field<s32>(dest, 0x5C) = field<s32>(hole, 0x5C);
                            field<s32>(dest, 0x60) = field<s32>(hole, 0x60);
                            field<s32>(dest, 0x64) = field<s32>(hole, 0x64);
                            field<s32>(dest, 0x68) = field<s32>(hole, 0x68);
                        } while ((v18 >> 5) - (v18 >> 0x1F) + 1 > i);
                    }
                    s32 first = field<s32>(valueAndBegin, 0x6C);
                    field<s32>(first, 0x0) = field<s32>(valueAndBegin, 0x0);
                    field<s32>(first, 0x4) = field<s32>(valueAndBegin, 0x4);
                    field<s32>(first, 0x8) = field<s32>(valueAndBegin, 0x8);
                    field<s32>(first, 0xC) = field<s32>(valueAndBegin, 0xC);
                    field<s32>(first, 0x10) = field<s32>(valueAndBegin, 0x10);
                    field<s32>(first, 0x14) = field<s32>(valueAndBegin, 0x14);
                    field<s32>(first, 0x18) = field<s32>(valueAndBegin, 0x18);
                    field<s32>(first, 0x1C) = field<s32>(valueAndBegin, 0x1C);
                    field<s32>(first, 0x20) = field<s32>(valueAndBegin, 0x20);
                    field<s32>(first, 0x24) = field<s32>(valueAndBegin, 0x24);
                    field<s32>(first, 0x28) = field<s32>(valueAndBegin, 0x28);
                    field<s32>(first, 0x2C) = field<s32>(valueAndBegin, 0x2C);
                    field<s32>(first, 0x30) = field<s32>(valueAndBegin, 0x30);
                    field<s32>(first, 0x34) = field<s32>(valueAndBegin, 0x34);
                    field<s32>(first, 0x38) = field<s32>(valueAndBegin, 0x38);
                    field<s32>(first, 0x3C) = field<s32>(valueAndBegin, 0x3C);
                    field<s32>(first, 0x40) = field<s32>(valueAndBegin, 0x40);
                    field<s32>(first, 0x44) = field<s32>(valueAndBegin, 0x44);
                    field<s32>(first, 0x48) = field<s32>(valueAndBegin, 0x48);
                    field<s32>(first, 0x4C) = field<s32>(valueAndBegin, 0x4C);
                    field<s32>(first, 0x50) = field<s32>(valueAndBegin, 0x50);
                    field<s32>(first, 0x54) = field<s32>(valueAndBegin, 0x54);
                    field<s32>(first, 0x58) = field<s32>(valueAndBegin, 0x58);
                    field<s32>(first, 0x5C) = field<s32>(valueAndBegin, 0x5C);
                    field<s32>(first, 0x60) = field<s32>(valueAndBegin, 0x60);
                    field<s32>(first, 0x64) = field<s32>(valueAndBegin, 0x64);
                    field<s32>(first, 0x68) = field<s32>(valueAndBegin, 0x68);
                }
                following = next + 0x6C;
                next = following;
            } while ((u32)following != (u32)(s32)end);
        }
    }
}
