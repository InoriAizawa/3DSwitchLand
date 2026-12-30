#include "Library/Sead/FrameBuffer.hpp"

#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Types.hpp"

sead::FrameBuffer::~FrameBuffer()
{
    if ((s32)this == (s32)sBoundFrameBuffer) sBoundFrameBuffer = NULL;
}
