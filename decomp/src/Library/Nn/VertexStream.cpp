#include "Library/Nn/VertexStream.hpp"

#include "Types.hpp"

void nn::gr::VertexStream::reset()
{
    u8* format = &mFormats[0];
    s32* size = &mSizes[0];
    mAddress = 0;
    s32* registerIndex = &mRegisters[0];
    s32 i = 0xC;
    do {
        *format = 0;
        format = &format[1];
        *size = 0;
        size = &size[1];
        i--;
        *registerIndex = -1;
        registerIndex = &registerIndex[1];
    } while (i != 0);
}
