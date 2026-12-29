#include "Library/Shadow/ShadowVolumeDraw.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/CharStrmReaderInitialize.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/SoundPlayer.hpp"
#include "Library/Nw/WideTextWriter.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/OrthoCameraTypes.hpp"
#include "Library/Sead/OrthoProjectionTypes.hpp"
#include "Library/Sead/PrimitiveRenderer.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Sead/PrimitiveRendererTexturedQuad.hpp"
#include "Library/Sead/Projection.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Library/Shadow/ShadowShapeType.hpp"
#include "Library/Shadow/ShadowVolume.hpp"
#include "MapObj/FireBar.hpp"
#include "MapObj/ShadowObj.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersCounterMii.hpp"
#include "Types.hpp"

extern u8 data_003D6C48[];
extern u8 data_003D6CC0[];
extern u8 data_003D6CCC[];
extern u8 data_003D6CE0[];

nw::snd::SoundPlayer* nw::snd::SoundArchivePlayer::getSoundPlayer(u32 itemId)
{
    return &mSoundPlayers[(itemId & 0xFFFFFF)];
}

void rp::fillPlayerShadowVolume()
{
    rp::drawShadowVolumeFill(false);
    rp::drawShadowVolumeColor();
}

// Draws a quad beside the screen with depth test, which leaves the settings behind.
void rp::drawShadowVolumeColor()
{
    sead::PrimitiveQuadArg primitiveQuadArg;
    s32 work[43];
    s32 ba8[22];
    sead::Color4f color;
    f32 b;
    f32 r;
    f32 g;
    sead::Viewport viewport(0.0f, 0.0f, 400.0f, 240.0f);
    sead::PrimitiveRenderer* renderer = sPrimitiveRenderer;
    renderer->setViewport(viewport);
    new (work) sead::OrthoProjection(0.0f, 1.0f, viewport);
    renderer->setProjection(*(sead::Projection*)work);
    new (ba8) sead::OrthoCamera((sead::OrthoProjection*)work);
    renderer->setCamera(*(sead::Camera*)ba8);
    renderer->setModelMatrix(sIdentityMatrix34);
    sead::GraphicsCtr* sGraphics2 = sGraphics;
    sGraphics2->setCullingModeImpl_(1);
    sead::GraphicsCtr* sGraphics3 = sGraphics;
    sGraphics3->setDepthTestEnableImpl_(true);
    sGraphics3->setDepthWriteEnableImpl_(true);
    sead::GraphicsCtr* sGraphics4 = sGraphics;
    sGraphics4->setDepthFuncImpl_(0);
    sead::GraphicsCtr* sGraphics5 = sGraphics;
    sGraphics5->setBlendEnableImpl_(true);
    sead::GraphicsCtr* sGraphics6 = sGraphics;
    sGraphics6->setBlendFactorImpl_(0, 0xB, 0, 1);
    sead::GraphicsCtr* sGraphics7 = sGraphics;
    sGraphics7->setBlendEquationImpl_(0, 0);
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::ShadowVolumeColor* shadowVolumeColor = liveActorKit->mShadowVolumeColor;
    sead::GraphicsCtr* sGraphics8 = sGraphics;
    f32 red = shadowVolumeColor->mColor.x;
    f32 green = shadowVolumeColor->mColor.y;
    color.b = shadowVolumeColor->mColor.z;
    color.r = red;
    color.g = green;
    color.a = 0.0f;
    color.clamp();
    sGraphics8->setBlendConstantColorImpl_(color);
    sead::GraphicsCtr* sGraphics9 = sGraphics;
    sGraphics9->setStencilTestEnableImpl_(true);
    sead::GraphicsCtr* sGraphics10 = sGraphics;
    sGraphics10->setStencilTestFuncImpl_(1, 0, 0xFF);
    sead::GraphicsCtr* sGraphics11 = sGraphics;
    sGraphics11->setStencilTestOpImpl_(0, 0, 0);
    primitiveQuadArg.mCenter = *&sead::Vector3f::zero;
    copy<2>(&primitiveQuadArg.mSize, (void*)&sead::Vector3f::ones);
    primitiveQuadArg.mStartColor = *&sColorWhite;
    r = sColorWhite.r;
    g = sColorWhite.g;
    b = sColorWhite.b;
    primitiveQuadArg.mEndColor.a = sColorWhite.a;
    primitiveQuadArg.mEndColor.r = r;
    primitiveQuadArg.mEndColor.g = g;
    primitiveQuadArg.mEndColor.b = b;
    primitiveQuadArg.mIsHorizontal = false;
    primitiveQuadArg.mSize.x = sShadowVolumeQuadSize.x;
    primitiveQuadArg.mSize.y = sShadowVolumeQuadSize.y;
    primitiveQuadArg.mCenter = sShadowVolumeQuadCenter;
    renderer->begin();
    renderer->drawQuad(primitiveQuadArg);
    renderer->end();
}

void rp::drawShadowVolumeFill(bool isClearStencil)
{
    sead::PrimitiveQuadArg quadArg;
    s32 work[43];
    s32 ba0[22];
    sead::Color4f color;
    sead::Color4f* graphicsArg;
    s32 graphicsFunction;
    sead::GraphicsCtr* sGraphics11;
    f32 r;
    f32 b;
    f32 g;
    sead::Viewport viewport(0.0f, 0.0f, 400.0f, 240.0f);
    sead::PrimitiveRenderer* renderer = sPrimitiveRenderer;
    renderer->setViewport(viewport);
    new (work) sead::OrthoProjection(0.0f, 1.0f, viewport);
    renderer->setProjection(*(sead::Projection*)work);
    new (ba0) sead::OrthoCamera((sead::OrthoProjection*)work);
    renderer->setCamera(*(sead::Camera*)ba0);
    renderer->setModelMatrix(sIdentityMatrix34);
    sead::GraphicsCtr* sGraphics2 = sGraphics;
    sGraphics2->setCullingModeImpl_(1);
    sead::GraphicsCtr* sGraphics3 = sGraphics;
    if (!isClearStencil) {
        sGraphics3->setDepthTestEnableImpl_(false);
        sGraphics3->setDepthWriteEnableImpl_(false);
        sead::GraphicsCtr* sGraphics4 = sGraphics;
        sGraphics4->setStencilTestEnableImpl_(true);
        sead::GraphicsCtr* sGraphics5 = sGraphics;
        sGraphics5->setStencilTestFuncImpl_(3, 0, 0xFF);
        sead::GraphicsCtr* sGraphics6 = sGraphics;
        sGraphics6->setStencilTestOpImpl_(0, 0, 0);
        sead::GraphicsCtr* sGraphics7 = sGraphics;
        sGraphics7->setBlendEnableImpl_(true);
        sead::GraphicsCtr* sGraphics8 = sGraphics;
        sGraphics8->setBlendFactorImpl_(0, 0xB, 0, 1);
        sead::GraphicsCtr* sGraphics9 = sGraphics;
        sGraphics9->setBlendEquationImpl_(0, 0);
        al::LiveActorKit* liveActorKit = al::getLiveActorKit();
        al::ShadowVolumeColor* shadowVolumeColor = liveActorKit->mShadowVolumeColor;
        sead::GraphicsCtr* sGraphics10 = sGraphics;
        f32 red = shadowVolumeColor->mColor.x;
        f32 green = shadowVolumeColor->mColor.y;
        color.b = shadowVolumeColor->mColor.z;
        color.r = red;
        color.g = green;
        color.a = 0.0f;
        color.clamp();
        graphicsArg = &color;
        graphicsFunction = field<s32>(field<s32>(sGraphics10, 0x0), 0x38);
        sGraphics11 = sGraphics10;
    } else {
        sGraphics3->setDepthTestEnableImpl_(false);
        sGraphics3->setDepthWriteEnableImpl_(false);
        sead::GraphicsCtr* sGraphics12 = sGraphics;
        sGraphics12->setStencilTestEnableImpl_(true);
        sead::GraphicsCtr* sGraphics13 = sGraphics;
        sGraphics13->setStencilTestFuncImpl_(0, 0, 0xFF);
        sead::GraphicsCtr* sGraphics14 = sGraphics;
        sGraphics14->setStencilTestOpImpl_(2, 2, 2);
        sGraphics11 = sGraphics;
        graphicsFunction = field<s32>(field<s32>(sGraphics11, 0x0), 0x2C);
        graphicsArg = NULL;
    }
    ((void (*)(s32, s32))graphicsFunction)((s32)sGraphics11, (s32)graphicsArg);
    quadArg.mCenter = *&sead::Vector3f::zero;
    copy<2>(&quadArg.mSize, (void*)&sead::Vector3f::ones);
    quadArg.mStartColor = *&sColorWhite;
    r = sColorWhite.r;
    g = sColorWhite.g;
    b = sColorWhite.b;
    quadArg.mEndColor.a = sColorWhite.a;
    quadArg.mEndColor.r = r;
    quadArg.mEndColor.g = g;
    quadArg.mEndColor.b = b;
    quadArg.mIsHorizontal = false;
    quadArg.mSize.x = 400.0f;
    quadArg.mSize.y = 240.0f;
    renderer->begin();
    renderer->drawQuad(quadArg);
    renderer->end();
}

al::ShadowMask* al::createShadowVolume(const al::ShadowMaskInfo& maskInfo, const al::ActorInitInfo& info)
{
    al::ShadowVolume* shadowVolume = new al::ShadowVolume("\203\126\203\203\203\150\203\105\203\173\203\212\203\205\201\133\203\200" /* シャドウボリューム */);
    (shadowVolume)->initShadowVolume(maskInfo, info);
    return (al::ShadowMask*)shadowVolume;
}

al::ShadowMaskInfo::ShadowMaskInfo()
{
    mShapeType = (ShadowShapeType)0;
    mSize.x = 1.0f;
    mSize.y = 1.0f;
    mSize.z = 1.0f;
    mOffset.x = 0.0f;
    mOffset.y = 0.0f;
    mOffset.z = 0.0f;
    mRotateDegree.x = 0.0f;
    mRotateDegree.y = 0.0f;
    mRotateDegree.z = 0.0f;
    mDropLength = 0.0f;
    mShadowName = NULL;
    mArchivePath = NULL;
    mBaseMtx = NULL;
    mTransPtr = NULL;
    mScalePtr = NULL;
}

f32 al::getRandomDegree()
{
    return sGlobalRandom->getF32() * 360.0f;
}

bool al::isMsgTrample11(u32 msg)
{
    return (s32)msg == 0xB ? 1 : 0;
}

f32 nw::font::WideTextWriter::getFontWidth()
{
    nw::font::Font* font = mFont;
    s32 fontWidth = vcall<s32>(font, 0x8);
    return (f32)fontWidth * mScaleX;
}
