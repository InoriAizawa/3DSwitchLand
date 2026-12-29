void sead::Viewport::apply()
{
    const sead::FrameBufferCtr& frameBuffer = *sBoundFrameBuffer;
    sead::Vector2f position;
    sead::Vector2f size;
    getOnFrameBufferPos(&position, frameBuffer);
    getOnFrameBufferSize(&size, frameBuffer);
    sGraphics->setViewportImpl_(position.x, position.y, size.x, size.y);
    sGraphics->setScissorImpl_(position.x, position.y, size.x, size.y);
}
