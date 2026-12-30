#include "Layout/DualWipe.hpp"

#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonBase_14.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/TitleMenu.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Execute/CommandListCacheUse.hpp"
#include "Library/Fog/FogDirector.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/ProjectionMatrixUpdater.hpp"
#include "Library/Model/ViewMatrixUpdater.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/Camera.hpp"
#include "Library/Nw/MaterialShaderParameter.hpp"
#include "Library/Nw/ParticleModel.hpp"
#include "Library/Nw/RenderContext.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ShaderContext.hpp"
#include "Library/Nw/ShaderContextCreate.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Sead/Projection.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Library/Shadow/ShadowKeeperFind.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool rp::isPadHoldRight(s32 port)
{
    return al::isPadHoldLeftStickRight(port);
}

bool al::isPadHoldLeftStickRight(s32 port)
{
    return al::isPadHold(port, 0x800000);
}

bool rp::isPadHoldLeft(s32 port)
{
    return al::isPadHoldLeftStickLeft(port);
}

bool al::isPadHoldLeftStickLeft(s32 port)
{
    return al::isPadHold(port, (s32)data_00400000);
}

bool al::isPadHoldR(s32 port)
{
    return al::isPadHold(port, 0x4000);
}

bool al::isPadHoldL(s32 port)
{
    return al::isPadHold(port, 0x2000);
}

bool al::isPadHoldY(s32 port)
{
    return al::isPadHold(port, 16);
}

bool al::isPadHoldX(s32 port)
{
    return al::isPadHold(port, 8);
}

bool al::isPadHoldB(s32 port)
{
    return al::isPadHold(port, 2);
}

bool al::isPadHoldA(s32 port)
{
    return al::isPadHold(port, 1);
}

void rp::decideButton(ButtonGroup* group, s32 id)
{
    ButtonBase* buttonBase = rp::getButton(group, id);
    buttonBase->decide();
}

bool TitleMenu::isStartBackButtonDecided()
{
    return rp::isButtonDecided(mButtons, 1);
}

bool rp::isButtonDecided(ButtonGroup* group, s32 id)
{
    ButtonBase* button = rp::getButton(group, id);
    if (((ButtonBase_14&)*button).isDisabled()) return false;
    ButtonBase* decidedButton = rp::getButton(group, id);
    return ((ButtonBase_14&)*decidedButton).isDecided();
}

void al::ModelRenderer::startRecord(sead::Camera* camera, sead::Projection* projection)
{
    nngxValidateState(1 * 0x3FFF, true);
    glGetError();
    mRenderContext->reset();
    mProjectionUpdater->mProjection = projection;
    mViewUpdater->mCamera = camera;
    mRenderContext->setRenderTarget(mRenderTarget);
    mCamera->updateMatrices();
    mRenderContext->setCamera(mCamera, true);
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::FogDirector* fogDirector = liveActorKit->mFogDirector;
    nw::gfx::ResShaderProgram* resShaderProgram = NULL;
    fogDirector->mIsSuspended = (s32)resShaderProgram;
    fogDirector->setCamera(mCamera);
    fogDirector->draw();
    nw::gfx::ResShader* resShader = nw::gfx::resolveShaderReference(&unk28.unk0);
    s32 programsOffset = resShader->mProgramsOffset;
    s32 firstProgramOffset = (s32)(programsOffset != 0 ? (u8*)resShader + programsOffset + 0x2C : (u8*)resShaderProgram);
    s32 programOffset = field<s32>(firstProgramOffset, 0x0);
    if (programOffset != 0) resShaderProgram = (nw::gfx::ResShaderProgram*)(programOffset + firstProgramOffset);
    mRenderContext->mShaderContext->setShaderProgram(resShaderProgram);
    if (sBoundFrameBuffer) {
        sead::Viewport viewport;
        al::setScissorByViewport(viewport);
    }
}

DualWipe::DualWipe(const char* name, const char* upperLayoutName, const char* lowerLayoutName, const al::LayoutInitInfo& info, s32 unk)
{
    void* upperName;
    mUpperWipe = NULL;
    mLowerWipe = NULL;
    void* upperNameBuffer = operator new(0x4C);
    if (!upperNameBuffer) {
        upperName = NULL;
    } else {
        field<s32>(upperNameBuffer, 0x4) = (s32)((u8*)upperNameBuffer + 0xC);
        field<s32>(upperNameBuffer, 0x8) = 64;
        upperName = upperNameBuffer;
        field<u8>(field<s32>(upperNameBuffer, 0x4), 0x3F) = 0;
        field<u8>(field<s32>(upperNameBuffer, 0x4), 0x0) = 0;
        field<s32>(upperNameBuffer, 0x0) = (s32)data_003D9D0C;
    }
    ((sead::BufferedSafeString*)upperName)->format("%s(\217\343\211\346\226\312)" /* %s(上画面) */, name);
    void* lowerName = operator new(0x4C);
    if (lowerName) {
        field<s32>(lowerName, 0x4) = (s32)((u8*)lowerName + 0xC);
        field<s32>(lowerName, 0x8) = 64;
        field<u8>(field<s32>(lowerName, 0x4), 0x3F) = 0;
        field<u8>(field<s32>(lowerName, 0x4), 0x0) = 0;
        field<s32>(lowerName, 0x0) = (s32)data_003D9D0C;
    }
    ((sead::BufferedSafeString*)lowerName)->format("%s(\211\272\211\346\226\312)" /* %s(下画面) */, name);
    void* upperWipe = operator new(0x34);
    void* upperWipeBuffer = upperWipe;
    if (upperWipeBuffer) {
        new (upperWipeBuffer) al::WipeSimple(((sead::SafeString*)upperName)->cstr(), upperLayoutName, info, (const char*)unk);
        upperWipe = upperWipeBuffer;
    }
    mUpperWipe = (al::WipeSimple*)upperWipe;
    void* lowerWipe = operator new(0x34);
    void* lowerWipeBuffer = lowerWipe;
    if (lowerWipeBuffer) {
        new (lowerWipeBuffer) al::WipeSimple(((sead::SafeString*)lowerName)->cstr(), lowerLayoutName, info, (const char*)unk);
        lowerWipe = lowerWipeBuffer;
    }
    mLowerWipe = (al::WipeSimple*)lowerWipe;
}

void TitleSceneStateStreetPass::openBackground()
{
    mBackground->startOpen(-1);
}

void DualWipe::startOpen(s32 step)
{
    mUpperWipe->startOpen(step);
    mLowerWipe->startOpen(step);
}
