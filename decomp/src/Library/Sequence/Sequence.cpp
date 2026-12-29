#include "Library/Sequence/Sequence.hpp"

#include "Layout/HomeNixSign.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Execute/CommandListCacheUse.hpp"
#include "Library/Fog/ViewUpdater.hpp"
#include "Library/Layout/LayoutAllocator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Memory/GfxMemoryMgr.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Model/ProjectionMatrixUpdater.hpp"
#include "Library/Model/ViewMatrixUpdater.hpp"
#include "Library/Nn/AppletParameter.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/AppletSleep.hpp"
#include "Library/Nn/AppletSleepReply.hpp"
#include "Library/Nn/AppletTransition.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/SndDspInterfaceSharedMemory.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/Camera.hpp"
#include "Library/Nw/CameraDynamicBuilder.hpp"
#include "Library/Nw/GfxResourceSetup.hpp"
#include "Library/Nw/MaterialActivator.hpp"
#include "Library/Nw/MaterialShaderParameter.hpp"
#include "Library/Nw/RenderContext.hpp"
#include "Library/Nw/RenderTarget.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Library/Nw/SceneEnvironment.hpp"
#include "Library/Nw/ShaderContext.hpp"
#include "Library/Nw/ShaderContextCreate.hpp"
#include "Library/Nw/StreamSoundPlayerCallback.hpp"
#include "Library/Nw/TaskThread.hpp"
#include "Library/Rail/RailRiderNearest.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneTypes.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Library/Sequence/SequenceTypes.hpp"
#include "Library/Shadow/ShadowKeeperFind.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Raw.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sound/SoundSystem.hpp"
#include "System/ApplicationQuit.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/PhotoWriterFunction.hpp"
#include "Types.hpp"

extern u8 data_003D819C[];
extern u8 data_003D84E8[];
extern bool sIsSoundTaskThreadLocked;

void MasterVolume::fadeOut(s32 index, s32 step)
{
    VolumeFader* fader = mFaders.unsafeAt(index);
    if (fader->mHoldFrame < 0) {
        fader->mTargetVolume = 0.0f;
        fader->mRestoreStep = -1;
        fader->mStep = step;
    }
    fader->mHoldFrame = 1;
}

void MasterVolume::fadeOutAndRestore(s32 index, s32 step, s32 restoreStep)
{
    VolumeFader* fader = mFaders.unsafeAt(index);
    if (fader->mHoldFrame < 0) {
        fader->mTargetVolume = 0.0f;
        fader->mStep = step;
        fader->mRestoreVolume = 1.0f;
        fader->mRestoreStep = restoreStep;
    }
    fader->mHoldFrame = 1;
}

// Sets the target of a fader and drops its steps, so that it holds at once.
void MasterVolume::setVolume(s32 index, f32 volume)
{
    VolumeFader* fader = mFaders.unsafeAt(index);
    fader->mTargetVolume = volume;
    fader->mStep = 0;
}

// Turns the volume off and holds the lock of the sound task thread until the system is awake again.
void rp::pauseSoundSystemForSleep()
{
    if (rp::isExistSoundSystem()) {
        SoundSystem* soundSystem = getSoundSystem();
        if (soundSystem->mIsInitialized && soundSystem) {
            soundSystem->mMasterVolume->setVolume(0, 0.0f);
            if (!sIsSoundTaskThreadLocked) {
                sIsSoundTaskThreadLocked = true;
                data_003EF04C = 1;
                nn::os::CriticalSection* criticalSection = &nw::snd::internal::TaskThread::getInstance()->mLock;
                if (tls() != criticalSection->mOwner) {
                    for (;;) {
                        s32 lockValue = ldrex((s32)criticalSection);
                        if (lockValue <= 0) break;
                        s32 isStoreFailed = strex(-lockValue, (s32)criticalSection);
                        if (isStoreFailed == 0) {
                            criticalSection->mOwner = tls();
                            goto L24;
                        }
                    }
                    clrex();
                    criticalSection->enterImplWithoutBarrier();
                }
            L24:;
                criticalSection->mLockCount++;
            }
        }
    }
}

// Gives the lock of the sound task thread back and fades the sound in.
void rp::resumeSoundSystemFromSleep()
{
    s32 lockValue;
    s32 isStoreFailed;
    s32 v5;
    s32 v6;
    if (rp::isExistSoundSystem()) {
        SoundSystem* soundSystem = getSoundSystem();
        bool isInitialized = soundSystem->mIsInitialized;
        if (isInitialized && soundSystem) {
            if (sIsSoundTaskThreadLocked) {
                nw::snd::internal::TaskThread* instance = nw::snd::internal::TaskThread::getInstance();
                s32 lockCount = instance->mLock.mLockCount - 1;
                instance->mLock.mLockCount = lockCount;
                if (lockCount == 0) {
                    instance->mLock.mOwner = 0;
                    do {
                        lockValue = ldrex((s32)&instance->mLock);
                        isStoreFailed = strex(-lockValue, (s32)&instance->mLock);
                    } while (isStoreFailed != 0);
                    if (-lockValue > 1) v5 = svc<0x22, 0x3f>(v6, sAddressArbiter, (s32)&instance->mLock, 0, 1, (s32)soundSystem, 0);
                }
                data_003EF04C = 0;
                sIsSoundTaskThreadLocked = false;
            }
            soundSystem->mMasterVolume->startFadeIn(0, 6);
        }
    }
}

// Called every frame; true as soon as nothing can be heard. The sound comes back by itself.
bool rp::fadeOutSoundForHomeButton()
{
    if (rp::isExistSoundSystem()) {
        SoundSystem* soundSystem = getSoundSystem();
        bool isInitialized = soundSystem->mIsInitialized;
        if (isInitialized && soundSystem) {
            soundSystem->mMasterVolume->fadeOutAndRestore(0, 6, 6);
            return soundSystem->mMasterVolume->isSilent(0);
        }
    }
    return true;
}

bool rp::fadeOutSoundForPowerButton()
{
    bool isSilent;
    if (rp::isExistSoundSystem()) {
        SoundSystem* soundSystem = getSoundSystem();
        if (soundSystem->mIsInitialized && soundSystem) {
            soundSystem->mMasterVolume->fadeOut(0, 6);
            if (soundSystem->mMasterVolume->isFadeEnd(0)) soundSystem->stopAll(0);
            isSilent = soundSystem->mMasterVolume->isSilent(0);
            if (!isSilent) return isSilent;
        }
    }
    isSilent = true;
    return isSilent;
}

void al::ModelRenderer::reset()
{
    glGetError();
    mRenderContext->reset();
    mRenderContext->setRenderTarget(mRenderTarget);
    if (sBoundFrameBuffer) {
        sead::Viewport viewport;
        al::setScissorByViewport(viewport);
    }
}

void al::ModelRenderer::init()
{
    s32 b68[2];
    nw::gfx::RenderContextDescription renderContextDescription;
    nw::gfx::CameraDynamicBuilder cameraDescription;
    s32 shaderPtr;
    sGraphics->lockDrawContext();
    sDefaultAllocator = (nw::os::IAllocator*)((u8*)this + 0x14);
    renderContextDescription.unk0 = 32;
    renderContextDescription.unk4 = 128;
    renderContextDescription.unk8 = 32;
    renderContextDescription.unkC = 4;
    renderContextDescription.mMaterialActivator = NULL;
    mRenderContext = nw::gfx::createRenderContext(&renderContextDescription, (nw::os::IAllocator*)((u8*)this + 0x14));
    nw::gfx::RenderTarget* renderTarget = (nw::gfx::RenderTarget*)vcall<s32>(((u8*)this + 0x14), 0x8, 0x48, 4);
    if (renderTarget) {
        field<s32>(b68, 0x0) = 0xF0;
        new (renderTarget) nw::gfx::RenderTarget((nw::os::IAllocator*)((u8*)this + 0x14), &sBoundRenderBuffer, 0x190, field<s32>(b68, 0x0));
    }
    mRenderTarget = renderTarget;
    al::Resource* resource = al::findOrCreateResource("ObjectData/Shader");
    al::setupResourceGraphicsFile(resource, "Shader.bcsdr", NULL, false);
    nw::gfx::ResGraphicsFileData* data = resource->mGraphicsFile->mData;
    s32 shadersOffset = data->mShadersOffset;
    s32 v9 = (s32)(shadersOffset != 0 ? (u8*)data + shadersOffset + 0x40 : NULL);
    field<s32>(b68, 0x0) = v9;
    if (v9 != 0) {
        nw::ut::ResDictionaryNode* resDictionaryNode = nw::ut::findDictionaryNode((nw::ut::ResDictionary**)b68, "FastShader", strlen("FastShader"));
        if (resDictionaryNode) {
            s32 v13 = field<s32>(resDictionaryNode, 0xC);
            shaderPtr = (s32)(v13 == 0 ? NULL : (u8*)resDictionaryNode + v13 + 0xC);
            goto L4C;
        }
    }
    shaderPtr = 0;
L4C:;
    unk28.unk0 = (nw::gfx::ResShader*)shaderPtr;
    nw::gfx::setupShader(&unk28.unk0, (nw::os::IAllocator*)((u8*)this + 0x14));
    nw::gfx::ResShader* resShader = nw::gfx::resolveShaderReference(&unk28.unk0);
    s32 programsOffset = resShader->mProgramsOffset;
    s32 programTable = (s32)(programsOffset != 0 ? (u8*)resShader + programsOffset + 0x2C : NULL);
    nw::gfx::ResShaderProgram* resShaderProgram = (nw::gfx::ResShaderProgram*)field<s32>(programTable, 0x0);
    nw::gfx::ResShaderProgram* resShaderProgram2 = resShaderProgram;
    if (resShaderProgram2) resShaderProgram = (nw::gfx::ResShaderProgram*)((u8*)resShaderProgram + programTable);
    nw::gfx::RenderContext* renderContext = mRenderContext;
    if (!resShaderProgram2) resShaderProgram = NULL;
    renderContext->mShaderContext->setShaderProgram(resShaderProgram);
    mProjectionUpdater = al::ProjectionMatrixUpdater::create((nw::os::IAllocator*)((u8*)this + 0x14), NULL);
    mViewUpdater = al::ViewMatrixUpdater::create((nw::os::IAllocator*)((u8*)this + 0x14), NULL);
    cameraDescription.mDescription.mIsFixedSizeMemory = true;
    cameraDescription.mDescription.mIsAnimationEnabled = true;
    cameraDescription.mProjectionUpdater = NULL;
    cameraDescription.mIsProjectionUpdaterOwner = true;
    cameraDescription.mViewUpdater = NULL;
    cameraDescription.mDescription.mMaxAnimObjectNumPerGroup = 1;
    cameraDescription.mIsViewUpdaterOwner = true;
    cameraDescription.mDescription.mMaxChildNum = 0;
    cameraDescription.mDescription.mMaxCallbackNum = 0;
    al::ViewMatrixUpdater* viewUpdater = mViewUpdater;
    field<s32>(b68, 0x0) = (s32)viewUpdater;
    field<u8>(b68, 0x4) = 1;
    if ((u32)(s32)&cameraDescription.mViewUpdater != (u32)(s32)b68) {
        s32 v22 = field<s32>(b68, 0x4);
        nw::gfx::ViewUpdater* viewUpdater2 = cameraDescription.mViewUpdater;
        cameraDescription.mViewUpdater = (nw::gfx::ViewUpdater*)viewUpdater;
        cameraDescription.mIsViewUpdaterOwner = v22;
        field<s32>(b68, 0x0) = (s32)viewUpdater2;
    }
    if (field<s32>(b68, 0x0) != 0) {
        s32 v23 = field<s32>(b68, 0x0);
        if (1 != 0) {
            vcall<void>(v23, 0x0);
            s32 v26 = field<s32>(v23, 0x4);
            vcall<void>(v26, 0xC, v23);
        }
    }
    al::ProjectionMatrixUpdater* projectionUpdater = mProjectionUpdater;
    field<s32>(b68, 0x0) = (s32)projectionUpdater;
    field<u8>(b68, 0x4) = 1;
    if ((u32)(s32)&cameraDescription.mProjectionUpdater != (u32)(s32)b68) {
        s32 v29 = field<s32>(b68, 0x4);
        field<s32>(b68, 0x0) = (s32)cameraDescription.mProjectionUpdater;
        bool isProjectionUpdaterOwner = cameraDescription.mIsProjectionUpdaterOwner;
        cameraDescription.mProjectionUpdater = (nw::gfx::ProjectionUpdater*)projectionUpdater;
        cameraDescription.mIsProjectionUpdaterOwner = v29;
        field<u8>(b68, 0x4) = isProjectionUpdaterOwner;
    }
    if (field<s32>(b68, 0x0) != 0) {
        s32 v30 = field<s32>(b68, 0x0);
        if (field<u8>(b68, 0x4) != 0) {
            vcall<void>(v30, 0x0);
            s32 v33 = field<s32>(v30, 0x4);
            vcall<void>(v33, 0xC, v30);
        }
    }
    mCamera = cameraDescription.create((nw::os::IAllocator*)((u8*)this + 0x14));
    if (cameraDescription.mProjectionUpdater) {
        nw::gfx::ProjectionUpdater* projectionUpdater2 = cameraDescription.mProjectionUpdater;
        if (cameraDescription.mIsProjectionUpdaterOwner) {
            vcall<void>(projectionUpdater2, 0x0);
            nw::os::IAllocator* allocator = projectionUpdater2->mAllocator;
            vcall<void>(allocator, 0xC, (s32)projectionUpdater2);
        }
    }
    if (cameraDescription.mViewUpdater) {
        nw::gfx::ViewUpdater* viewUpdater3 = cameraDescription.mViewUpdater;
        if (cameraDescription.mIsViewUpdaterOwner) {
            vcall<void>(viewUpdater3, 0x0);
            nw::os::IAllocator* allocator2 = viewUpdater3->mAllocator;
            vcall<void>(allocator2, 0xC, (s32)viewUpdater3);
        }
    }
    mCamera->mWScale = 0.0f;
    sGraphics->unlockDrawContext();
}

al::ModelRenderer::ModelRenderer()
{
    mRenderContext = NULL;
    mRenderTarget = NULL;
    mCamera = NULL;
    mProjectionUpdater = NULL;
    mViewUpdater = NULL;
    new ((u8*)this + 0x14) al::LayoutAllocator(NULL);
    mCacheIndex = 0;
    unk28.unk0 = NULL;
    mShaderSetterAfterShadow = NULL;
    mShaderSetterAfterPlayerShadow = NULL;
    field<s32>(this, 0x34) = 0;
    mCommandListCaches[0] = NULL;
    mCommandListCaches[1] = NULL;
    field<s32>(this, 0x18) = (s32)sead::Heap::getCurrent();
}

bool al::SystemKit::isInitializingMiiSystem()
{
    al::MiiSystem* miiSystem = mMiiSystem;
    if (miiSystem) miiSystem = (al::MiiSystem*)miiSystem->mIsInitializing;
    return (s32)miiSystem;
}

void nn::applet::finishHomeButton()
{
    sPendingHomeButtonState = 0;
    nn::applet::unlockTransition(1);
    nn::applet::sleepIfShellClosed();
}

void nn::applet::processHomeButtonAndWait()
{
    bool isSleepEnabled = sIsSleepEnabled;
    if (isSleepEnabled) {
        sIsSleepEnabled = false;
        sSleepReplyState = 3;
        nn::applet::sendSleepQueryReply(0);
    }
    if ((sIsWakeupToJumpHome || sPendingHomeButtonState != 0) && nn::applet::tryLockTransition(1)) {
        sIsWakeupToJumpHome = false;
        if (nn::applet::getAppletType() == 0 || nn::applet::getAppletType() == 2) {
            nn::applet::cancelLibraryApplet(false, NULL);
            void* leaveCallback = sLeaveCallback;
            if (leaveCallback) ((void (*)(s32))leaveCallback)((s32)sLeaveCallbackArg);
        }
        nn::applet::prepareToJumpToHomeMenu();
        nn::applet::jumpToHomeMenu(NULL, 0, sNoHandle);
    }
    nn::applet::waitForStarting(NULL, NULL, 0, NULL, NULL, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
    if (!isSleepEnabled) return;
    sIsSleepEnabled = true;
    nn::applet::sleepIfShellClosed();
}

void nn::applet::processPowerButtonAndWait()
{
    s32 b1c;
    s32 b18;
    bool isSleepEnabled = sIsSleepEnabled;
    if (isSleepEnabled) {
        sIsSleepEnabled = false;
        sSleepReplyState = 3;
        nn::applet::sendSleepQueryReply(0);
    }
    if (nn::applet::getAppletType() == 0 || nn::applet::getAppletType() == 2) nn::applet::cancelLibraryApplet(false, NULL);
    void* leaveCallback = sLeaveCallback;
    if (leaveCallback) ((void (*)(s32))leaveCallback)((s32)sLeaveCallbackArg);
    nn::applet::getAppletManInfo(2, NULL, &b18, &b1c, NULL);
    s32 v9 = b18;
    if (v9 != 0 && v9 != b1c) {
        nn::applet::prepareToStartSystemApplet(v9);
        nn::applet::startSystemApplet(b18, NULL, 0, sNoHandle);
    } else {
        nn::applet::prepareToJumpToHomeMenu();
        nn::applet::jumpToHomeMenu(NULL, 0, sNoHandle);
    }
    nn::applet::waitForStarting(NULL, NULL, 0, NULL, NULL, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
    if (!isSleepEnabled) return;
    sIsSleepEnabled = true;
    nn::applet::sleepIfShellClosed();
}

bool nn::applet::isExpectedToReplySleepQuery()
{
    s32 sSleepReplyState2 = sSleepReplyState;
    if (sSleepReplyState2 != 1) sSleepReplyState2 = 0;
    return sSleepReplyState2;
}

bool nn::applet::tryLockTransition(s32 transition)
{
    s32 isLocked[1];
    s32 resultSize;
    s32 transitionArg[1];
    field<s32>(transitionArg, 0x0) = transition;
    nn::applet::callAppletUtility(6, transitionArg, 4, isLocked, 1, &resultSize);
    return field<s8>(isLocked, 0x0);
}

void nw::gfx::MaterialHashCache::invalidate(u32 flags)
{
    s32 v = (u16)1 & ~flags;
    if (v == 0) unk0 = -1;
    s32 v2 = (u16)2 & ~flags;
    if (v2 == 0) unk4 = -1;
    s32 v3 = ((0 != 0) != 0);
    s32 v4 = (u16)4 & ~flags;
    if (v4 == 0) unk8 = -1;
    s32 v5 = (u16)8 & ~flags;
    if (v5 == 0) unkC = -1;
    s32 v6 = ((v3 != 0) != 0);
    s32 v7 = (u16)16 & ~flags;
    if (v7 == 0) unk10 = -1;
    s32 v8 = (u16)32 & ~flags;
    if (v8 == 0) unk14 = -1;
    s32 v9 = ((v6 != 0) != 0);
    s32 v10 = (u16)128 & ~flags;
    if (v10 == 0) unk18 = -1;
    s32 v11 = (u16)0x100 & ~flags;
    if (v11 == 0) unk1C = -1;
    s32 v12 = ((v9 != 0) != 0);
    s32 v13 = (u16)0x200 & ~flags;
    if (v13 == 0) unk20 = -1;
    s32 v14 = (u16)0x800 & ~flags;
    if (v14 == 0) unk24 = -1;
    if ((s32)((u16)0x400 & ~flags) == 0) unk28 = -1;
}

// Creates the shader context, the material activator if there is none, and the arrays that the description gives the sizes of.
nw::gfx::RenderContext* nw::gfx::createRenderContext(nw::gfx::RenderContextDescription* description, nw::os::IAllocator* allocator)
{
    nw::gfx::SceneEnvironmentDescription sceneEnvironmentDescription;
    s32 b64[4];
    s32 b54[4];
    s32 b44[4];
    s32 b34[4];
    s32 renderContext = vcall<s32>(allocator, 0x8, 0x140, 4);
    if (renderContext != 0) {
        nw::gfx::ShaderContext* shaderContext = (nw::gfx::ShaderContext*)vcall<s32>(allocator, 0x8, 0x4C, 4);
        if (shaderContext) {
            new (shaderContext) nw::gfx::ShaderContext(allocator);
            sceneEnvironmentDescription.unk48 = shaderContext;
            sceneEnvironmentDescription.unk4C = 1;
            nw::gfx::MaterialActivator* materialActivator = description->mMaterialActivator;
            if (!materialActivator) {
                materialActivator = nw::gfx::createMaterialActivator(allocator);
                description->mMaterialActivator = materialActivator;
            }
            sceneEnvironmentDescription.unk40 = (S_0024D528_12C*)materialActivator;
            s32 v6 = sceneEnvironmentDescription.unkC;
            sceneEnvironmentDescription.unk44 = 1;
            sceneEnvironmentDescription.unk8 = 0;
            sceneEnvironmentDescription.unkC = v6 & 0;
            s32 v7 = sceneEnvironmentDescription.unk1C;
            sceneEnvironmentDescription.unk4 = 0;
            sceneEnvironmentDescription.unk18 = 0;
            sceneEnvironmentDescription.unk1C = v7 & 0;
            s32 v8 = sceneEnvironmentDescription.unk2C;
            sceneEnvironmentDescription.unk0 = NULL;
            sceneEnvironmentDescription.unk14 = 0;
            sceneEnvironmentDescription.unk28 = 0;
            sceneEnvironmentDescription.unk2C = v8 & 0;
            s32 v9 = sceneEnvironmentDescription.unk3C;
            sceneEnvironmentDescription.unk10 = NULL;
            sceneEnvironmentDescription.unk20 = NULL;
            sceneEnvironmentDescription.unk24 = 0;
            sceneEnvironmentDescription.unk30 = NULL;
            sceneEnvironmentDescription.unk34 = 0;
            sceneEnvironmentDescription.unk38 = 0;
            sceneEnvironmentDescription.unk3C = v9 & 0;
            s32 v10 = description->unkC;
            field<s32>(b34, 0x0) = (s32)allocator;
            if (v10 == 0) {
                field<s32>(b34, 0x4) = 0;
            } else {
                field<s32>(b34, 0x4) = vcall<s32>(allocator, 0x8, v10 << 2, 32);
            }
            field<s32>(b34, 0x8) = field<s32>(b34, 0x4);
            field<s32>(b34, 0xC) = (field<s32>(b34, 0xC) & (s32)0xC0000000 | v10) & 0x3FFFFFFF;
            if ((u32)(s32)&sceneEnvironmentDescription.unk30 != (u32)(s32)b34) {
                s32 v12 = field<s32>(b34, 0x4);
                s32 v13 = field<s32>(b34, 0x8);
                field<s32>(b34, 0x4) = sceneEnvironmentDescription.unk34;
                s32 v14 = field<s32>(b34, 0xC);
                s32 v15 = field<s32>(b34, 0x0);
                field<s32>(b34, 0x8) = sceneEnvironmentDescription.unk38;
                s32 v16 = sceneEnvironmentDescription.unk3C;
                sceneEnvironmentDescription.unk34 = v12;
                sceneEnvironmentDescription.unk3C = v14;
                field<s32>(b34, 0xC) = v16;
                nw::os::IAllocator* iAllocator = sceneEnvironmentDescription.unk30;
                sceneEnvironmentDescription.unk38 = v13;
                sceneEnvironmentDescription.unk30 = (nw::os::IAllocator*)v15;
                field<s32>(b34, 0x0) = (s32)iAllocator;
            }
            field<s32>(b34, 0x8) = field<s32>(b34, 0x4);
            if (field<s32>(b34, 0x0) != 0) {
                s32 v17 = field<s32>(b34, 0x4);
                if (v17 != 0) {
                    s32 v18 = field<s32>(b34, 0x0);
                    vcall<void>(v18, 0xC, v17);
                }
            }
            s32 v21 = description->unk0;
            field<s32>(b44, 0x0) = (s32)allocator;
            if (v21 == 0) {
                field<s32>(b44, 0x4) = 0;
            } else {
                field<s32>(b44, 0x4) = vcall<s32>(allocator, 0x8, v21 << 2, 32);
            }
            field<s32>(b44, 0x8) = field<s32>(b44, 0x4);
            field<s32>(b44, 0xC) = (field<s32>(b44, 0xC) & (s32)0xC0000000 | v21) & 0x3FFFFFFF;
            if ((u32)(s32)&sceneEnvironmentDescription != (u32)(s32)b44) {
                s32 v23 = field<s32>(b44, 0x4);
                s32 v24 = field<s32>(b44, 0x8);
                field<s32>(b44, 0x4) = sceneEnvironmentDescription.unk4;
                s32 v25 = field<s32>(b44, 0xC);
                s32 v26 = field<s32>(b44, 0x0);
                field<s32>(b44, 0x8) = sceneEnvironmentDescription.unk8;
                s32 v27 = sceneEnvironmentDescription.unkC;
                sceneEnvironmentDescription.unk8 = v24;
                sceneEnvironmentDescription.unk4 = v23;
                field<s32>(b44, 0xC) = v27;
                nw::os::IAllocator* iAllocator2 = sceneEnvironmentDescription.unk0;
                sceneEnvironmentDescription.unkC = v25;
                sceneEnvironmentDescription.unk0 = (nw::os::IAllocator*)v26;
                field<s32>(b44, 0x0) = (s32)iAllocator2;
            }
            field<s32>(b44, 0x8) = field<s32>(b44, 0x4);
            if (field<s32>(b44, 0x0) != 0) {
                s32 v28 = field<s32>(b44, 0x4);
                if (v28 != 0) {
                    s32 v29 = field<s32>(b44, 0x0);
                    vcall<void>(v29, 0xC, v28);
                }
            }
            s32 v32 = description->unk8;
            field<s32>(b54, 0x0) = (s32)allocator;
            if (v32 == 0) {
                field<s32>(b54, 0x4) = 0;
            } else {
                field<s32>(b54, 0x4) = vcall<s32>(allocator, 0x8, v32 << 2, 32);
            }
            field<s32>(b54, 0x8) = field<s32>(b54, 0x4);
            field<s32>(b54, 0xC) = (field<s32>(b54, 0xC) & (s32)0xC0000000 | v32) & 0x3FFFFFFF;
            if ((u32)(s32)&sceneEnvironmentDescription.unk10 != (u32)(s32)b54) {
                s32 v34 = field<s32>(b54, 0x4);
                s32 v35 = field<s32>(b54, 0x8);
                field<s32>(b54, 0x4) = sceneEnvironmentDescription.unk14;
                s32 v36 = field<s32>(b54, 0xC);
                s32 v37 = field<s32>(b54, 0x0);
                field<s32>(b54, 0x8) = sceneEnvironmentDescription.unk18;
                s32 v38 = sceneEnvironmentDescription.unk1C;
                sceneEnvironmentDescription.unk14 = v34;
                sceneEnvironmentDescription.unk1C = v36;
                field<s32>(b54, 0xC) = v38;
                nw::os::IAllocator* iAllocator3 = sceneEnvironmentDescription.unk10;
                sceneEnvironmentDescription.unk18 = v35;
                sceneEnvironmentDescription.unk10 = (nw::os::IAllocator*)v37;
                field<s32>(b54, 0x0) = (s32)iAllocator3;
            }
            field<s32>(b54, 0x8) = field<s32>(b54, 0x4);
            if (field<s32>(b54, 0x0) != 0) {
                s32 v39 = field<s32>(b54, 0x4);
                if (v39 != 0) {
                    s32 v40 = field<s32>(b54, 0x0);
                    vcall<void>(v40, 0xC, v39);
                }
            }
            s32 v43 = description->unk4;
            field<s32>(b64, 0x0) = (s32)allocator;
            if (v43 == 0) {
                field<s32>(b64, 0x4) = 0;
            } else {
                field<s32>(b64, 0x4) = vcall<s32>(allocator, 0x8, v43 << 2, 32);
            }
            field<s32>(b64, 0x8) = field<s32>(b64, 0x4);
            field<s32>(b64, 0xC) = (field<s32>(b64, 0xC) & (s32)0xC0000000 | v43) & 0x3FFFFFFF;
            if ((u32)(s32)&sceneEnvironmentDescription.unk20 != (u32)(s32)b64) {
                s32 v45 = field<s32>(b64, 0x4);
                s32 v46 = field<s32>(b64, 0x8);
                field<s32>(b64, 0x4) = sceneEnvironmentDescription.unk24;
                s32 v47 = field<s32>(b64, 0xC);
                s32 v48 = field<s32>(b64, 0x0);
                field<s32>(b64, 0x8) = sceneEnvironmentDescription.unk28;
                s32 v49 = sceneEnvironmentDescription.unk2C;
                sceneEnvironmentDescription.unk24 = v45;
                sceneEnvironmentDescription.unk28 = v46;
                field<s32>(b64, 0xC) = v49;
                nw::os::IAllocator* iAllocator4 = sceneEnvironmentDescription.unk20;
                sceneEnvironmentDescription.unk2C = v47;
                sceneEnvironmentDescription.unk20 = (nw::os::IAllocator*)v48;
                field<s32>(b64, 0x0) = (s32)iAllocator4;
            }
            field<s32>(b64, 0x8) = field<s32>(b64, 0x4);
            if (field<s32>(b64, 0x0) != 0) {
                s32 v50 = field<s32>(b64, 0x4);
                if (v50 != 0) {
                    s32 v51 = field<s32>(b64, 0x0);
                    vcall<void>(v51, 0xC, v50);
                }
            }
            sceneEnvironmentDescription.unk58 = sceneEnvironmentDescription.unk48;
            sceneEnvironmentDescription.unk5C = sceneEnvironmentDescription.unk4C;
            S_0024D528_12C* s_0024D528_12C = sceneEnvironmentDescription.unk40;
            sceneEnvironmentDescription.unk48 = NULL;
            sceneEnvironmentDescription.unk50 = s_0024D528_12C;
            sceneEnvironmentDescription.unk54 = sceneEnvironmentDescription.unk44;
            sceneEnvironmentDescription.unk40 = NULL;
            field<s32>(renderContext, 0x0) = (s32)data_003D819C;
            field<s32>(renderContext, 0x4) = (s32)allocator;
            field<s32>(renderContext, 0x8) = (s32)sceneEnvironmentDescription.unk58;
            field<u8>(renderContext, 0xC) = sceneEnvironmentDescription.unk5C;
            sceneEnvironmentDescription.unk58 = NULL;
            field<u8>(renderContext, 0x10) = 0;
            field<u8>(renderContext, 0x11) = 0;
            field<u8>(renderContext, 0x12) = 1;
            field<u8>(renderContext, 0x13) = 1;
            field<s32>(renderContext, 0x14) = 0;
            field<s32>(renderContext, 0x18) = 0;
            field<s32>(renderContext, 0x1C) = 0;
            field<s32>(renderContext, 0x20) = 0;
            field<s32>(renderContext, 0x24) = 0;
            field<s32>(renderContext, 0x28) = 0;
            new ((void*)(renderContext + 64)) nw::gfx::SceneEnvironment(&sceneEnvironmentDescription);
            ((nw::gfx::MaterialHashCache*)(renderContext + 0x100))->invalidate(0x1FFF);
            field<s32>(renderContext, 0x12C) = (s32)sceneEnvironmentDescription.unk50;
            field<u8>(renderContext, 0x130) = sceneEnvironmentDescription.unk54;
            nw::gfx::ShaderContext* shaderContext2 = sceneEnvironmentDescription.unk58;
            sceneEnvironmentDescription.unk50 = NULL;
            if (shaderContext2 && sceneEnvironmentDescription.unk5C != 0) {
                shaderContext2->vf00();
                nw::os::IAllocator* allocator2 = shaderContext2->mAllocator;
                vcall<void>(allocator2, 0xC, (s32)shaderContext2);
            }
            sceneEnvironmentDescription.unk38 = sceneEnvironmentDescription.unk34;
            if (sceneEnvironmentDescription.unk30) {
                s32 v60 = sceneEnvironmentDescription.unk34;
                if (v60 != 0) {
                    nw::os::IAllocator* iAllocator5 = sceneEnvironmentDescription.unk30;
                    vcall<void>(iAllocator5, 0xC, v60);
                }
            }
            sceneEnvironmentDescription.unk28 = sceneEnvironmentDescription.unk24;
            if (sceneEnvironmentDescription.unk20) {
                s32 v63 = sceneEnvironmentDescription.unk24;
                if (v63 != 0) {
                    nw::os::IAllocator* iAllocator6 = sceneEnvironmentDescription.unk20;
                    vcall<void>(iAllocator6, 0xC, v63);
                }
            }
            sceneEnvironmentDescription.unk18 = sceneEnvironmentDescription.unk14;
            if (sceneEnvironmentDescription.unk10) {
                s32 v66 = sceneEnvironmentDescription.unk14;
                if (v66 != 0) {
                    nw::os::IAllocator* iAllocator7 = sceneEnvironmentDescription.unk10;
                    vcall<void>(iAllocator7, 0xC, v66);
                }
            }
            sceneEnvironmentDescription.unk8 = sceneEnvironmentDescription.unk4;
            if (sceneEnvironmentDescription.unk0) {
                s32 v69 = sceneEnvironmentDescription.unk4;
                if (v69 != 0) {
                    nw::os::IAllocator* iAllocator8 = sceneEnvironmentDescription.unk0;
                    vcall<void>(iAllocator8, 0xC, v69);
                }
            }
            S_0024D528_12C* s_0024D528_12C2 = sceneEnvironmentDescription.unk40;
            if (s_0024D528_12C2 && sceneEnvironmentDescription.unk44 != 0) {
                vcall<void>(s_0024D528_12C2, 0x0);
                S_0024D528_12C_4* s_0024D528_12C_4 = s_0024D528_12C2->unk4;
                vcall<void>(s_0024D528_12C_4, 0xC, (s32)s_0024D528_12C2);
            }
            nw::gfx::ShaderContext* shaderContext3 = sceneEnvironmentDescription.unk48;
            if (shaderContext3 && sceneEnvironmentDescription.unk4C != 0) {
                shaderContext3->vf00();
                nw::os::IAllocator* allocator3 = shaderContext3->mAllocator;
                vcall<void>(allocator3, 0xC, (s32)shaderContext3);
            }
            return (nw::gfx::RenderContext*)renderContext;
        }
    }
    return NULL;
}

// Takes over the arrays of the description and clears them.
nw::gfx::SceneEnvironment::SceneEnvironment(nw::gfx::SceneEnvironmentDescription* description)
{
    unk0 = 0;
    unk4 = 0;
    unk8 = description->unk30;
    unkC = (s32*)description->unk34;
    unk10 = description->unk38;
    unk14 = description->unk3C;
    description->unk34 = 0;
    description->unk38 = 0;
    description->unk3C &= (s32)0xC0000000;
    unk20 = 0;
    unk24 = &unk40;
    unk28 = &unk40;
    unk60 = 0;
    unk2C = (s32)(s32)0x80000008;
    mCamera = NULL;
    unk68 = description->unk0;
    unk6C = description->unk4;
    unk70 = description->unk8;
    unk74 = description->unkC;
    description->unk4 = 0;
    description->unk8 = 0;
    description->unkC &= (s32)0xC0000000;
    unk78 = -1;
    unk7C = description->unk10;
    unk80 = description->unk14;
    unk84 = description->unk18;
    unk88 = description->unk1C;
    description->unk14 = 0;
    description->unk18 = 0;
    description->unk1C &= (s32)0xC0000000;
    unk8C = description->unk20;
    unk90 = description->unk24;
    unk94 = description->unk28;
    unk98 = description->unk2C;
    description->unk24 = 0;
    description->unk28 = 0;
    description->unk2C &= (s32)0xC0000000;
    unkA0 = 0;
    unk9C = -1;
    unkA4 = 0;
    unkA8 = 1;
    unkA9 = 1;
    unkAA = 1;
    unkAB = 1;
    unkAC = 1;
    unk28 = &unk24[(unk2C & 0x3FFFFFFF)];
    unk10 = (s32)&unkC[(unk14 & 0x3FFFFFFF)];
    s32 v = unk6C;
    s32 v2 = v + ((unk74 & 0x3FFFFFFF) << 2);
    unk70 = v2;
    s32 v3 = v2 - v;
    if (v3 >> 2 > 0) {
        if (v3 << 0x1D < 0) {
            field<s32>(v, 0x0) = 0;
            v += 4;
        }
        s32 v4 = v3 >> 3;
        if (v4 != 0) {
            do {
                field<s32>(v, 0x0) = 0;
                field<s32>(v, 0x4) = 0;
                v4--;
                v += 8;
            } while (v4 != 0);
        }
    }
    s32 v5 = unk80;
    s32 v6 = v5 + ((unk88 & 0x3FFFFFFF) << 2);
    unk84 = v6;
    s32 v7 = v6 - v5;
    if (v7 >> 2 > 0) {
        if (v7 << 0x1D < 0) {
            field<s32>(v5, 0x0) = 0;
            v5 += 4;
        }
        s32 v8 = v7 >> 3;
        if (v8 != 0) {
            do {
                field<s32>(v5, 0x0) = 0;
                field<s32>(v5, 0x4) = 0;
                v8--;
                v5 += 8;
            } while (v8 != 0);
        }
    }
    s32 v9 = unk90;
    s32 v10 = v9 + ((unk98 & 0x3FFFFFFF) << 2);
    unk94 = v10;
    s32 v11 = v10 - v9;
    if (v11 >> 2 > 0) {
        if (v11 << 0x1D < 0) {
            field<s32>(v9, 0x0) = 0;
            v9 += 4;
        }
        s32 v12 = v11 >> 3;
        if (v12 != 0) {
            do {
                field<s32>(v9, 0x0) = 0;
                field<s32>(v9, 0x4) = 0;
                v12--;
                v9 += 8;
            } while (v12 != 0);
        }
    }
}

nw::gfx::MaterialActivator* nw::gfx::createMaterialActivator(nw::os::IAllocator* allocator)
{
    s32 activator = vcall<s32>(allocator, 0x8, 8, 4);
    if (activator != 0) {
        field<s32>(activator, 0x0) = (s32)data_003D84E8;
        field<s32>(activator, 0x4) = (s32)allocator;
    }
    return (nw::gfx::MaterialActivator*)activator;
}

s32 nw::gfx::setupShader(nw::gfx::ResShader** shader, nw::os::IAllocator* allocator)
{
    nw::gfx::ResShader* shader2 = *shader;
    s32 result = 0;
    u32 shaderType = shader2->mTypeInfo;
    if ((s32)shaderType == (s32)(s32)0x80000001) {
        result |= ((s32 (*)(s32, s32))sSetupReferenceShaderFunc)((s32)allocator, (s32)shader2);
    } else if ((s32)shaderType == (s32)(s32)0x80000002) {
        result |= ((s32 (*)(s32, s32))sSetupBinaryShaderFunc)((s32)allocator, (s32)shader2);
    }
    return result;
}

void al::Sequence::init()
{

}

// Draws the lower screen of the scene.
void al::Sequence::unk3()
{
    al::Scene* currentScene = mCurrentScene;
    if (!currentScene) return;
    currentScene->drawBottom();
}

// Draws the main pass of the scene.
void al::Sequence::unk1()
{
    al::Scene* currentScene = mCurrentScene;
    if (!currentScene) return;
    currentScene->drawMain();
}

// Draws the second pass of the scene, for the other eye.
void al::Sequence::unk2()
{
    al::Scene* currentScene = mCurrentScene;
    if (!currentScene) return;
    currentScene->drawSub();
}

al::Sequence::Sequence(const char* name)
    : mName(name)
{
    mCurrentScene = NULL;
    al::ModelRenderer* modelRenderer = new al::ModelRenderer();
    mModelRenderer = modelRenderer;
    modelRenderer->init();
}

al::Sequence::~Sequence()
{

}

bool MasterVolume::isFadeEnd(s32 index)
{
    return mFaders.unsafeAt(index)->mStep == 0 ? 1 : 0;
}

bool al::Sequence::isDisposable()
{
    return true;
}

void al::Sequence::update()
{
    updateNerve();
    updateApplet();
}

void al::Sequence::updateApplet()
{
    if (nn::applet::isHomeButtonPressed()) {
        GameSystem* gameSystem = getGameSystem();
        HomeNixSign* homeNixSign = gameSystem->mHomeNixSign;
        s32 isInvalidHome = unk4();
        bool isAlive = homeNixSign->mIsAlive;
        if (isInvalidHome == 0) {
            if (!isAlive) {
                s32 isSilent = rp::fadeOutSoundForHomeButton();
                if ((isEnableApplet() & isSilent) == 0) goto L52;
                nngxWaitCmdlistDone();
                nngxWaitVSync(0x402);
                nn::os::sleep(0x2FAF080, 0);
                nn::applet::processHomeButtonAndWait();
                if (!nn::applet::isExpectedToCloseApplication() && !nn::applet::isOrderedToClose()) {
                    mGraphicsContext.apply();
                    nngxUpdateState(0x3FFF);
                    al::GfxMemoryMgr::useSystemHeap();
                    nngxValidateState(0x3FFF, true);
                    al::GfxMemoryMgr::useSceneHeap();
                    mModelRenderer->reset();
                } else {
                    rp::quitThreadsAndCloseApplication();
                }
            }
        } else if (!isAlive) {
            homeNixSign->appear();
        }
        nn::applet::finishHomeButton();
    }
L52:;
    if (nn::applet::isPowerButtonPressed()) {
        s32 isSilentForPower = rp::fadeOutSoundForPowerButton();
        if ((isEnableApplet() & isSilentForPower) != 0) {
            nngxWaitCmdlistDone();
            nngxWaitVSync(0x402);
            nn::applet::processPowerButtonAndWait();
            if (!nn::applet::isExpectedToCloseApplication() && !nn::applet::isOrderedToClose()) {
                mGraphicsContext.apply();
                nngxUpdateState(0x3FFF);
                al::GfxMemoryMgr::useSystemHeap();
                nngxValidateState(0x3FFF, true);
                al::GfxMemoryMgr::useSceneHeap();
                mModelRenderer->reset();
            } else {
                rp::quitThreadsAndCloseApplication();
            }
        }
    }
    if (nn::applet::isExpectedToCloseApplication() || nn::applet::isOrderedToClose()) rp::quitThreadsAndCloseApplication();
    if (!nn::applet::isExpectedToReplySleepQuery()) return;
    if (unk5() != 0) {
        nn::applet::replySleepQuery(2);
        return;
    }
    rp::pauseSoundSystemForSleep();
    nn::applet::replySleepQuery(1);
    Application* application = al::getApplication();
    application->mAwakeEvent->wait();
    nngxStartLcdDisplay();
    rp::resumeSoundSystemFromSleep();
}

// Whether the system must not go to sleep now.
s32 al::Sequence::unk5()
{
    return isEnableApplet() ^ 1;
}

// Whether the HOME button is refused: then a sign is shown instead of the HOME menu.
s32 al::Sequence::unk4()
{
    return 0;
}

bool al::Sequence::isEnableApplet()
{
    bool isEnable = al::isDoneSaveData();
    if (isEnable) {
        if (!rp::isWritingPhoto() && !alProjectInterface::getSystemKit()->isInitializingMiiSystem()) {
            isEnable = true;
        } else {
            isEnable = false;
        }
    }
    return isEnable;
}
