bool ScreenColorFade::draw(sead::Viewport* viewport)
{
    sead::PrimitiveQuadArg primitiveQuadArg;
    s32 projection[43];
    s32 camera[22];
    sead::Color4f color;
    s32 isDrawn;
    s32 frame = mFrame;
    if (frame < 0) {
        isDrawn = 0;
    } else {
        s32 fadeFrameNum = mFadeFrameNum;
        s32 fadeFrame = frame - mDelayFrameNum;
        if (fadeFrame < 0) fadeFrame = 0;
        sead::GraphicsCtr* sGraphics2 = sGraphics;
        f32 alpha = (f32)fadeFrame / (f32)fadeFrameNum;
        f32 alphaMax = mAlphaMax;
        if (1.0f < alpha) alpha = 1.0f;
        sGraphics2->setDepthTestEnableImpl_(false);
        sGraphics2->setDepthWriteEnableImpl_(false);
        sGraphics2->setBlendEnableImpl_(true);
        sGraphics2->setBlendFactorImpl_(6, 7, 6, 7);
        sGraphics2->setBlendEquationImpl_(0, 0);
        sGraphics2->setCullingModeImpl_(-0x10);
        new (projection) sead::OrthoProjection(0.0f, 10000.0f, *viewport);
        new (camera) sead::OrthoCamera((sead::OrthoProjection*)projection);
        primitiveQuadArg.mCenter = *&sead::Vector3f::zero;
        f32 x33 = sead::Vector3f::ones.x;
        f32 y = sead::Vector3f::ones.y;
        if (!(alpha < alphaMax)) alpha = alphaMax;
        primitiveQuadArg.mSize.x = x33;
        primitiveQuadArg.mSize.y = y;
        primitiveQuadArg.mStartColor = *&sColorWhite;
        f32 r = sColorWhite.r;
        f32 g = sColorWhite.g;
        f32 b = sColorWhite.b;
        primitiveQuadArg.mEndColor.a = sColorWhite.a;
        primitiveQuadArg.mEndColor.r = r;
        primitiveQuadArg.mEndColor.g = g;
        primitiveQuadArg.mEndColor.b = b;
        primitiveQuadArg.mIsHorizontal = false;
        primitiveQuadArg.mSize.x = 500.0f;
        primitiveQuadArg.mSize.y = 500.0f;
        primitiveQuadArg.mCenter.x = 0.0f;
        primitiveQuadArg.mCenter.y = 0.0f;
        primitiveQuadArg.mCenter.z = 0.0f;
        copy<3>(&color, &mColor);
        color.a = alpha;
        color.clamp();
        primitiveQuadArg.setColorVertical(color, color);
        sead::PrimitiveRenderer* sPrimitiveRenderer2 = sPrimitiveRenderer;
        sPrimitiveRenderer2->setCamera(*(sead::Camera*)camera);
        sPrimitiveRenderer2->setProjection(*(sead::Projection*)projection);
        sPrimitiveRenderer2->setModelMatrix(sIdentityMatrix34);
        sPrimitiveRenderer2->begin();
        sPrimitiveRenderer2->drawQuad(primitiveQuadArg);
        sPrimitiveRenderer2->end();
        sPrimitiveRenderer2->setModelMatrix(sIdentityMatrix34);
        sGraphics2->setDepthTestEnableImpl_(true);
        sGraphics2->setDepthWriteEnableImpl_(true);
        sGraphics2->setCullingModeImpl_(1);
        isDrawn = 1;
    }
    return isDrawn;
}
