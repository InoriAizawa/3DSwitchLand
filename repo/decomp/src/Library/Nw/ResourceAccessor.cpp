#include "Library/Nw/ResourceAccessorParts.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Nw/GraphicsResource.hpp"
#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/ResFont.hpp"
#include "Library/Nw/ResourceAccessor.hpp"
#include "Library/Nw/TextureLoader.hpp"
#include "Library/Nw/TextureObject.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void* memcpy(void* dst, void* src, u32 size)
{
    s32 r3;
    s32 restSize = (s32)size - 32;
    if ((u32)(restSize + 32) >= 32) {
        r3 = field<s32>(src, 0x0);
        s32 v2 = field<s32>(src, 0x4);
        s32 v3 = field<s32>(src, 0x8);
        s32 v4 = field<s32>(src, 0xC);
        s32 v6 = field<s32>(src, 0x10);
        s32 v7 = field<s32>(src, 0x14);
        s32 v8 = field<s32>(src, 0x18);
        s32 v5 = field<s32>(src, 0x1C);
        src = (u8*)src + 0x20;
        for (;;) {
            field<s32>(dst, 0x0) = r3;
            field<s32>(dst, 0x4) = v2;
            field<s32>(dst, 0x8) = v3;
            field<s32>(dst, 0xC) = v4;
            restSize -= 32;
            field<s32>(dst, 0x10) = v6;
            field<s32>(dst, 0x14) = v7;
            field<s32>(dst, 0x18) = v8;
            field<s32>(dst, 0x1C) = v5;
            dst = (u8*)dst + 0x20;
            if ((u32)(restSize + 32) < 32) break;
            r3 = field<s32>(src, 0x0);
            v2 = field<s32>(src, 0x4);
            v3 = field<s32>(src, 0x8);
            v4 = field<s32>(src, 0xC);
            v6 = field<s32>(src, 0x10);
            v7 = field<s32>(src, 0x14);
            v8 = field<s32>(src, 0x18);
            v5 = field<s32>(src, 0x1C);
            src = (u8*)src + 0x20;
        }
    }
    s32 v9 = (u32)restSize >> 4 & 1;
    s32 v10 = restSize << 0x1C;
    if (v9 != 0) {
        r3 = field<s32>(src, 0x0);
        s32 v13 = field<s32>(src, 0x4);
        s32 v11 = field<s32>(src, 0x8);
        s32 v12 = field<s32>(src, 0xC);
        src = (u8*)src + 0x10;
        field<s32>(dst, 0x0) = r3;
        field<s32>(dst, 0x4) = v13;
        field<s32>(dst, 0x8) = v11;
        field<s32>(dst, 0xC) = v12;
        dst = (u8*)dst + 0x10;
    }
    if (v10 < 0) {
        r3 = field<s32>(src, 0x0);
        s32 v14 = field<s32>(src, 0x4);
        src = (u8*)src + 0x8;
        field<s32>(dst, 0x0) = r3;
        field<s32>(dst, 0x4) = v14;
        dst = (u8*)dst + 0x8;
    }
    s32 v15 = (u32)restSize >> 2 & 1;
    s32 v16 = restSize << 0x1E;
    if (v15 != 0) {
        r3 = field<s32>(src, 0x0);
        src = (u8*)src + 0x4;
        field<s32>(dst, 0x0) = r3;
        dst = (u8*)dst + 0x4;
    }
    if (v16 == 0) return dst;
    s32 v18 = restSize << 0x1F;
    s32 v17 = (u32)restSize >> 1 & 1;
    s32 v19 = v18;
    if (v17 != 0) {
        r3 = field<u16>(src, 0x0);
        src = (u8*)src + 0x2;
    }
    if (v19 < 0) v18 = field<u8>(src, 0x0);
    if (v17 != 0) {
        field<u16>(dst, 0x0) = r3;
        dst = (u8*)dst + 0x2;
    }
    if (v19 < 0) {
        field<u8>(dst, 0x0) = v18;
        dst = (u8*)dst + 0x1;
    }
    return dst;
}

nw::lyt::TextureInfo nw::lyt::ResourceAccessor::loadTexture(const char* name)
{
    nw::lyt::TextureInfo result;
    u32 size = 0;
    void* resource = getResource(0x74696D67, name, &size); // "timg"
    if (resource && size != 0) {
        nw::lyt::TextureInfo textureInfo;
        nw::lyt::loadTexture(&textureInfo, resource, size, 0);
        if (textureInfo.mAddress) {
            result.mWidth = 0;
            result.mHeight = 0;
            result.mBufferWidth = 0;
            result.mBufferHeight = 0;
            memcpy(&result, &textureInfo, 0x11);
            return result;
        }
    }
    result.mTexture = 0;
    result.mAddress = NULL;
    result.mWidth = 0;
    result.mHeight = 0;
    result.mBufferWidth = 0;
    result.mBufferHeight = 0;
    return result;
}

nw::font::ResFont* nw::lyt::ResourceAccessor::loadFont(const char* name)
{
    u32 size;
    size = 0;
    void* resource_ = getResource(0x666F6E74, name, &size);
    if (resource_ && (s32)size != 0) {
        void* font = nw::lyt::allocMemory(0x18, 4);
        if (font) new (font) nw::font::ResFont();
        if (font) {
            if (((nw::font::ResFont*)font)->setResource((nw::ut::BinaryFileHeader*)resource_)) {
                ((nw::font::ResFont*)font)->setDrawBuffer(nw::lyt::allocMemory(nw::font::ResFont::getDrawBufferSize((nw::ut::BinaryFileHeader*)resource_), 4));
                return (nw::font::ResFont*)font;
            }
            vcall<void>(font, 0x0);
            nw::lyt::freeMemory(font);
        }
    }
    return NULL;
}

nw::lyt::ResourceAccessor::ResourceAccessor()
{

}
