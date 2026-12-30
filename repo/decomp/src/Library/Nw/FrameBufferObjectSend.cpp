#include "Library/Nw/FrameBufferObjectSend.hpp"

#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_003A99F4[];
extern u8 data_003A9A08[];
extern u8 data_003A9A1C[];
extern u8 data_003A9A2C[];
extern u8 data_003A9A3C[];
extern u8 data_003A9A4C[];
extern u8 data_003A9A5C[];

// Tells the graphics chip where the color and depth buffers are, their size and format.
void nw::gfx::sendFrameBufferObject(nw::gfx::FrameBufferObject* frameBufferObject)
{
    u32 b64[16];
    u32** p;
    u32* p2;
    s32 v = 0;
    s32 v2 = v;
    s32 v3 = frameBufferObject->mDepthFormat - 0x81A5;
    if (v3 != 0) {
        if (v3 == 1) {
            v = 2;
        } else if (v3 - 0x700 == 0x4B) {
            v = 3;
        }
    }
    s32 colorFormat = frameBufferObject->mColorFormat;
    if (colorFormat == 0x8057) {
        v2 = 0x20000;
    } else {
        if (colorFormat > 0x8057) {
            if (colorFormat - 0x8057 != 1) {
                if (colorFormat - 0x8D57 != 0xB) goto L25;
                v2 = 0x30000;
                goto L25;
            }
        } else if (colorFormat - 0x6000 != 0x50) {
            if (colorFormat - 0x8050 != 6) goto L25;
            v2 = 0x40000;
            goto L25;
        }
        v2 = 2;
    }
L25:;
    s32 v4 = 0xF0111 | 0xF0111 >> 0x11;
    if (frameBufferObject->mDepthBuffer) {
        copy<4>(b64, (void*)data_003A9A2C);
        copy<4>(&b64[4], (void*)data_003A9A3C);
        copy<4>(&b64[8], (void*)data_003A9A4C);
        copy<4>(&b64[12], (void*)data_003A9A5C);
        b64[1] = 0xF0111;
        b64[3] = 0xF0110;
        void* depthBuffer = frameBufferObject->mDepthBuffer;
        if (depthBuffer) depthBuffer = (void*)((u32)nngxGetPhysicalAddr(depthBuffer) >> 3);
        b64[4] = (s32)depthBuffer;
        b64[5] = (s32)(s32)0x802F011C;
        void* colorBuffer = frameBufferObject->mColorBuffer;
        if (colorBuffer) colorBuffer = (void*)((u32)nngxGetPhysicalAddr(colorBuffer) >> 3);
        b64[6] = (s32)colorBuffer;
        b64[7] = frameBufferObject->mWidth | ((frameBufferObject->mHeight << 0xC) - 0x1000 | 0x1000000);
        s32 height = frameBufferObject->mHeight;
        s32 width = frameBufferObject->mWidth;
        b64[9] = v4 - 0xA9;
        b64[10] = v;
        b64[8] = width | ((height << 0xC) - 0x1000 | 0x1000000);
        b64[12] = v2;
        b64[13] = v4;
        b64[11] = 0xF0116;
        bool isBlock32 = frameBufferObject->mIsBlock32;
        p = &sCommandPointer;
        if (isBlock32) isBlock32 = true;
        b64[14] = isBlock32;
        b64[15] = 0xF011B;
        p2 = nw::gfx::copyCommands16(*p, (u32*)b64);
    } else {
        copy<5>(&b64[2], (void*)data_003A99F4);
        copy<5>(&b64[7], (void*)data_003A9A08);
        copy<4>(&b64[12], (void*)data_003A9A1C);
        b64[6] = v2;
        b64[7] = v4;
        b64[3] = 0xF0111;
        b64[5] = 0xF0110;
        void* colorBuffer2 = frameBufferObject->mColorBuffer;
        if (colorBuffer2) colorBuffer2 = (void*)((u32)nngxGetPhysicalAddr(colorBuffer2) >> 3);
        b64[8] = (s32)colorBuffer2;
        b64[9] = 0xF011D;
        b64[10] = frameBufferObject->mWidth | ((frameBufferObject->mHeight << 0xC) - 0x1000 | 0x1000000);
        b64[11] = 0xF011E;
        s32 height2 = frameBufferObject->mHeight;
        s32 width2 = frameBufferObject->mWidth;
        b64[13] = v4 - 0xA9;
        b64[12] = width2 | ((height2 << 0xC) - 0x1000 | 0x1000000);
        bool isBlock322 = frameBufferObject->mIsBlock32;
        p = &sCommandPointer;
        if (isBlock322) isBlock322 = true;
        b64[14] = isBlock322;
        b64[15] = 0xF011B;
        p2 = nw::gfx::copyCommands14(*p, &b64[2]);
    }
    *p = p2;
}
