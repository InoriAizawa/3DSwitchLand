#include "Library/Sead/FrameBufferBind.hpp"

#include "Library/Sead/FrameBufferCtr.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"

void sead::bindFrameBuffer(sead::FrameBufferCtr* frameBuffer)
{
    frameBuffer->bindImpl_();
    sBoundFrameBuffer = frameBuffer;
}
