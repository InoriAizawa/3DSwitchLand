#include "Library/Nw/TextureObject.hpp"

#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nw/CharStrmReaderInitialize.hpp"
#include "Library/Nw/GlTexture.hpp"
#include "Library/Nw/TextWriterVertex.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::font::loadTexture(u16 width, u16 height, s32 format, void* image, bool isLinearSmall, bool isLinearLarge)
{
    s32 glFormat = 0x6756;
    s32 glType = 0x1401;
    switch (format) {
    case 0:
        glFormat = 0x6752;
        break;
    case 1:
        glFormat = 0x6754;
        break;
    case 2:
        glFormat = 0x6752;
        glType = 0x8034;
        break;
    case 3:
        glFormat = 0x6754;
        glType = 0x8363;
        break;
    case 4:
        glFormat = 0x6752;
        glType = 0x8033;
        break;
    case 5:
        glFormat = 0x6758;
        break;
    case 9:
        glFormat = 0x6758;
        glType = glFormat + 8;
        break;
    case 11:
        glType = 0x6761;
        break;
    case 6: case 7: case 8: case 10: default:
        break;
    }
    glTexImage2D(0x2010DE1, 0, glFormat, width, height, 0, glFormat, glType, image);
    glTexParameteri(0xDE1, 0x2802, 0x812F);
    glTexParameteri(0xDE1, 0x2803, 0x812F);
    glTexParameteri(0xDE1, 0x2801, isLinearSmall ? 0x2601 : 0x2600);
    glTexParameteri(0xDE1, 0x2800, isLinearLarge ? 0x2601 : 0x2600);
    glTexParameterf(0xDE1, 0x8501, 0.0f);
    glTexParameteri(0xDE1, 0x813A, -0x3E8);
}

void nw::font::TextureObject::set(u32 texture, nw::font::Font* font, void* image, s32 format, u16 width, u16 height)
{
    void* physicalAddr = image;
    mTexture = texture;
    mFont = font;
    if (physicalAddr) physicalAddr = (void*)((u32)nngxGetPhysicalAddr(physicalAddr) >> 3);
    mPhysicalAddress = (s32)physicalAddr;
    mFormat = format;
    mWidth = width;
    mHeight = height;
}

nw::font::TextWriterVertex::TextWriterVertex()
{
    field<s32>(this, 0x8) = -1;
}
