#include "Library/Nw/TexCoordAry.hpp"

#include "Library/Nw/GraphicsResource.hpp"
#include "Library/Nw/Window.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::lyt::TexCoordAry::copy(void* texCoords, s32 num)
{
    s32 copyNum = mNum;
    if ((u32)copyNum < (u32)num) copyNum = num;
    mNum = copyNum;
    if (num == 0) return;
    s32 i = 0;
    do {
        nw::lyt::TexCoordQuad* texCoords2 = mTexCoords;
        f32 x = field<f32>(texCoords, 0x4);
        num--;
        texCoords2[i].mLeftTop.x = field<f32>(texCoords, 0x0);
        texCoords2[i].mLeftTop.y = x;
        nw::lyt::TexCoordQuad* texCoords3 = mTexCoords;
        s32 v = field<s32>(texCoords, 0xC);
        s32 v2 = (i << 5) + 8;
        field<s32>(texCoords3, v2) = field<s32>(texCoords, 0x8);
        s32 v3 = (i << 5) + 16;
        field<s32>(texCoords3, v2 + 0x4) = v;
        nw::lyt::TexCoordQuad* texCoords4 = mTexCoords;
        s32 v4 = field<s32>(texCoords, 0x14);
        field<s32>(texCoords4, v3) = field<s32>(texCoords, 0x10);
        s32 v5 = (i << 5) + 0x18;
        field<s32>(texCoords4, v3 + 0x4) = v4;
        nw::lyt::TexCoordQuad* texCoords5 = mTexCoords;
        i++;
        s32 v6 = field<s32>(texCoords, 0x1C);
        field<s32>(texCoords5, v5) = field<s32>(texCoords, 0x18);
        texCoords = (u8*)texCoords + 0x20;
        field<s32>(texCoords5, v5 + 0x4) = v6;
    } while (num != 0);
}

void nw::lyt::TexCoordAry::reserve(s32 capacity)
{
    void* i = (void*)mCapacity;
    if ((u32)(s32)i < (u32)capacity) {
        nw::lyt::TexCoordQuad* texCoords = mTexCoords;
        void* newTexCoords = NULL;
        if (texCoords) {
            nw::lyt::freeMemory(texCoords);
            mTexCoords = (nw::lyt::TexCoordQuad*)newTexCoords;
            mCapacity = (s32)newTexCoords;
            mNum = (s32)newTexCoords;
        }
        i = nw::lyt::allocMemory(capacity * 32, 4);
        if (i) {
            newTexCoords = i;
            i = NULL;
            if (capacity << 2 != 0) {
                do {
                    i = (u8*)i + 0x1;
                } while ((u32)(s32)i < (u32)(capacity << 2));
            }
        }
        mTexCoords = (nw::lyt::TexCoordQuad*)newTexCoords;
        if (newTexCoords) mCapacity = capacity;
    }
}

nw::lyt::TexCoordAry::TexCoordAry()
{
    mCapacity = 0;
    mNum = 0;
    mTexCoords = NULL;
}
