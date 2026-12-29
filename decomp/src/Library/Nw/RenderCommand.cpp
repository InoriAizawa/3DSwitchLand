#include "Library/Nw/RenderCommand.hpp"

#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

extern s32 sGlPrimitiveModes[3];
extern u32 sGeometryShaderCommands[78];

// Copies the fixed commands that switch the geometry shader on or off.
s32 nw::gfx::setGeometryShaderCommand(bool isUse)
{
    sGeometryShaderCommands[44] = isUse ? 2 : 0;
    sCommandPointer = nw::gfx::copyCommands78(sCommandPointer, &sGeometryShaderCommands[0]);
    return 0x138;
}

// Writes the commands that draw one index stream, into the buffer or, without one, into the current command list.
s32 nw::gfx::writeIndexStreamCommands(nw::gfx::CommandBuffer* commandBuffer, nw::gfx::ResIndexStream* stream, bool isGeometryPrimitive)
{
    s32 isEnough;
    s32 streamAddress;
    u32* current = commandBuffer->mCurrent;
    s32 primitiveMode = !isGeometryPrimitive ? sGlPrimitiveModes[stream->mPrimitiveMode] : 0x6010;
    if (!current) current = sCommandPointer;
    s32 vramPhysicalAddress = nngxGetPhysicalAddr((void*)nn::gxlow::getVramStartAddress(0x20000));
    s32 address = stream->mAddress;
    s32 baseAddress = vramPhysicalAddress;
    if (address != 0) {
        streamAddress = address;
    } else {
        s32 streamOffset = stream->mStreamOffset;
        streamAddress = (s32)(streamOffset == 0 ? NULL : (u8*)stream + streamOffset + 0xC);
    }
    s32 bufferOffset = nngxGetPhysicalAddr((void*)streamAddress) - baseAddress;
    *current = bufferOffset;
    current[1] = 0xF0227;
    s32 streamSize = stream->mStreamSize;
    current[2] = streamSize;
    current[3] = 0xF0228;
    if (stream->mFormat - 0x1400 == 3) {
        current[2] = (u32)streamSize >> 1;
        *current = bufferOffset | (s32)0x80000000;
    }
    if (primitiveMode == 4) {
        current[5] = 0x20229;
        current[4] = 0x100;
        current[6] = 0x100;
    } else {
        current[5] = 0x20229;
        current[4] = 0;
        current[6] = 0;
    }
    current[7] = 0x20253;
    if (primitiveMode != 4) {
        if (primitiveMode == 5) {
            current[8] = 0x100;
            goto L48;
        }
        if (primitiveMode == 6) {
            current[8] = 0x200;
            goto L48;
        }
        if (primitiveMode - 0x6000 != 16) goto L48;
    }
    current[8] = 0x300;
L48:;
    current[9] = 0x2025E;
    current[10] = 1;
    current[11] = 0xF025F;
    current[12] = 0;
    current[15] = 0xF022F;
    current[13] = 0x10245;
    current[14] = 1;
    current[17] = 0x10245;
    current[16] = 1;
    current[19] = 0xF0231;
    current[20] = 0;
    current[18] = 1;
    current[21] = 0x8025E;
    current[22] = 0;
    current[23] = 0x8025E;
    current[24] = 1;
    current[25] = 0xF0111;
    current[26] = 1;
    current[27] = 0xF0110;
    u32* current2 = commandBuffer->mCurrent;
    if (current2) {
        if (&current2[28] <= commandBuffer->mEnd) goto L71;
    } else if (&sCommandPointer[28] <= sCommandBufferEnd) {
        goto L71;
    }
    isEnough = 0;
    goto L74;
L71:;
    isEnough = 1;
L74:;
    if (isEnough != 0) {
        u32* bufferPos = current2;
        if (!bufferPos) current2 = sCommandPointer;
        u32* nextPos = &current2[28];
        if (!bufferPos) {
            sCommandPointer = nextPos;
        } else {
            commandBuffer->mCurrent = nextPos;
        }
    }
    return 0x70;
}
