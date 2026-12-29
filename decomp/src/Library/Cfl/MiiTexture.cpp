#include "Library/Cfl/MiiTexture.hpp"

#include "Library/Cfl/MiiIconDrawerDefault.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Execute/CommandListCacheUse.hpp"
#include "Library/Model/ProjectionMatrixUpdater.hpp"
#include "Library/Model/ViewMatrixUpdater.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Nw/Camera.hpp"
#include "Library/Nw/MaterialShaderParameter.hpp"
#include "Library/Nw/RenderContext.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ShaderContext.hpp"
#include "Library/Nw/ShaderContextCreate.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Sead/Projection.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Raw.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

MiiTexture::MiiTexture(s32 width, s32 height, s32 format, u32 backgroundColor)
{
    mFormat = format;
    mBackgroundColor = backgroundColor;
    mWidth = width;
    mHeight = height;
    mBuffer = sead::allocFromCurrentHeap((format != 0 && (format == 2 || format == 3 || format == 4) ? 2 : 4) * (width * height), 128);
}

void MiiTextureHolder::drawAll(s32 a1, s32 a2, s32 a3)
{
    MiiIconDrawer* iconDrawer;
    mIsDrawn = true;
    MiiTextureEntry* first = mFirst;
    while ((s32)first != (s32)this) {
        MiiTextureEntry* entry = first->mEntry;
        cfl::StoreData* storeData = entry->mStoreData;
        MiiTexture* texture = entry->mTexture;
        if (getMiiSystem()) {
            al::MiiSystem* miiSystem = getMiiSystem();
            if (miiSystem->mIconDrawer) {
                if (!getMiiSystem()) {
                    iconDrawer = NULL;
                } else {
                    al::MiiSystem* miiSystem2 = getMiiSystem();
                    iconDrawer = miiSystem2->mIconDrawer;
                }
                iconDrawer->drawStoreData(storeData, texture, a3);
            }
        }
        first = first->mNext;
    }
}

MiiTextureHolder::MiiTextureHolder()
{
    mFirst = (MiiTextureEntry*)this;
    mEntryNum = 0;
    mLast = (MiiTextureEntry*)this;
    mIsDrawn = false;
}

void al::ModelRenderer::startDraw(sead::Camera* camera, sead::Projection* projection)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    liveActorKit->mLightDirector->setBlackLight();
    mRenderContext->reset();
    mProjectionUpdater->mProjection = projection;
    mViewUpdater->mCamera = camera;
    mCamera->updateMatrices();
    mRenderContext->setRenderTarget(mRenderTarget);
    mRenderContext->setCamera(mCamera, false);
    nw::gfx::ResShader* resShader = nw::gfx::resolveShaderReference(&unk28.unk0);
    s32 programsOffset = resShader->mProgramsOffset;
    nw::gfx::ResShaderProgram* resShaderProgram = NULL;
    s32 v12 = (s32)(programsOffset != 0 ? (u8*)resShader + programsOffset + 0x2C : (u8*)resShaderProgram);
    s32 v13 = field<s32>(v12, 0x0);
    if (v13 != 0) resShaderProgram = (nw::gfx::ResShaderProgram*)(v13 + v12);
    mRenderContext->mShaderContext->setShaderProgram(resShaderProgram);
    if (sBoundFrameBuffer) {
        sead::Viewport viewport;
        al::setScissorByViewport(viewport);
    }
}
