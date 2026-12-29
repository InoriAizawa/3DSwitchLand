#include "System/Application.hpp"

#include "Library/Crt/CLocale.hpp"
#include "Library/Crt/CppInitialize.hpp"
#include "Library/Crt/Printf.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Eft/EditorCamera.hpp"
#include "Library/Eft/EditorModelParts.hpp"
#include "Library/Execute/CommandListCacheUse.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RumbleCalculator.hpp"
#include "Library/Nn/Applet.hpp"
#include "Library/Nn/AppletParameter.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/AppletSleepReply.hpp"
#include "Library/Nn/AppletTransition.hpp"
#include "Library/Nn/CfgCommands.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxLowRequest.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/Os/ThreadArgument.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nn/SharedMemoryBlock.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/Decompressor.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/FileDeviceMgr.hpp"
#include "Library/Sead/Framework.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GameFrameworkCtrCreateArg.hpp"
#include "Library/Sead/GfxMemoryMgrCtr.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Library/Sead/MethodType.hpp"
#include "Library/Sead/PrimitiveRenderer.hpp"
#include "Library/Sead/PrimitiveRendererCtrTypes.hpp"
#include "Library/Sead/ResourceFactory.hpp"
#include "Library/Sead/ResourceLoadArg.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/TaskBase.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Library/System/SystemKit.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Scene/FileLoader.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "System/ApplicationDisposer.hpp"
#include "System/Heap.hpp"
#include "System/RootTask.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern nn::Handle cCurrentProcess_003A2014;
extern s32 data_003A201C;
extern const char* data_003A20D8;
extern u8 data_003D581C[];
extern u8 data_003D95F4[];
extern u8 data_003D9EFC[];
extern u8 data_003DA0D0[];
extern u8 data_003DA0E0[];
extern u8 data_003DA260[];
extern u8 data_003DA460[];
extern u8 data_003E0E50[];
extern u8 sRegion;
extern bool sIsAppletUsed;
extern bool sIsAppletStarted;
extern u8 sStartReason;
extern s32 sStartSenderId;
extern u32 sStartParameterSize;
extern s32 sMainThreadLocalStorage;
extern bool sIsCrc16TableInitialized;
extern u8 data_003F83F0[];
extern nn::os::AddressSpaceManager sSharedMemoryAddressSpace;
extern u16 sCrc16Table[256];
extern s32 data_00431058[];
extern s32 data_003F39D8[];

void start()
{
    clearBss();
    nninitLocale();
    nninitSystem();
    nninitStartUp();
    __cpp_initialize__aeabi_();
    nninitCallStaticInitializers();
    nninitSetup();
    nnMain();
    nn::svc::ExitProcess();
}

void clearBss()
{
    for (s32* word = data_003F39D8; word < data_00431058; ++word) *word = 0;
}

s32 _printf_percent(PrintfState* state, s32 conversion, void** args)
{
    if (conversion == 0x6E) return _printf_n(state, conversion, args);
    if (conversion == 0x70) return _printf_p(state, conversion, args);
    if (conversion == 0x66) return _printf_fp(state, conversion, args);
    if (conversion == 0x65) return _printf_fp(state, conversion, args);
    if (conversion == 0x67) return _printf_fp(state, conversion, args);
    return _printf_percent_rest(state, conversion, args);
}

// Goes on with the comparisons of _printf_percent for the rest of the conversions.
s32 _printf_percent_rest(PrintfState* state, s32 conversion, void** args)
{
    u32 flags = state->mFlags;
    if ((flags >> 7 & 1) != 0) conversion |= 128;
    if (conversion == 0x69) return _printf_int_dec(state, conversion, args);
    if (conversion == 0x64) return _printf_int_dec(state, conversion, args);
    if (conversion == 0x75) return _printf_int_dec(state, conversion, args);
    if (conversion == 0x6F) return _printf_int_oct(state, conversion, args);
    if (conversion == 0x78) return _printf_int_hex(state, conversion, args);
    if (conversion == 0xE9) return _printf_longlong_dec(state, conversion, args_at(args));
    if (conversion == 0xE4) return _printf_longlong_dec(state, conversion, args_at(args));
    if (conversion == 0xF5) return _printf_longlong_dec(state, conversion, args_at(args));
    if (conversion == 0xEF) return _printf_longlong_oct(state, conversion, args);
    if (conversion == 0xF8) return _printf_longlong_hex(state, conversion, args);
    u32 flags2 = state->mFlags;
    if ((flags2 >> 6 & 1) != 0) conversion |= 128;
    if (conversion == 0x63) return _printf_char(state, conversion, args);
    return _printf_s(state, conversion, args);
}

void _printf_s(PrintfState* a0, s32 a1, void* a2)
{
    if (a1 == 0x73) {
        _printf_string(a0, a1, a2);
        return;
    }
    if (a1 == 0xE3) {
        _printf_wchar(a0, a1, a2);
        return;
    }
    if (a1 == 0xF3) {
        _printf_wstring(a0, a1, a2);
        return;
    }
    _printf_percent_end();
}

s32 _printf_percent_end()
{
    return 0;
}

void nnMain()
{
    nn::ndm::suspendScheduler(true);
    nn::cfg::initialize();
    nn::fs::ForceDisableLatencyEmulation();
    initializeFramework();
    createInstance(sRootHeapNum != 0 ? *sRootHeaps : NULL);
    sApplication->init();
    sApplication->run();
}

void nninitCallStaticInitializers()
{
    s32 v = (s32)data_003E0E50;
    while ((u32)v < (s32)data_003E0E50) {
        ((void (*)())field<s32>(v, 0x0))();
        v += 4;
    }
}

s32 nninitLocale()
{
    CLocale* cLocale = __rt_locale();
    cLocale->mCtype = _get_lc_ctype(0, NULL) + 1;
    s32 v2 = _get_lc_numeric(0, NULL);
    cLocale->mNumeric = (s32*)v2;
    return v2;
}

s32 nninitSetup()
{
    nninitSetupServices();
    func_001008B0(0);
    nn::applet::initialize(0);
    return nninitSetupDaemons();
}

s32 nn::applet::initialize(s32 attributes)
{
    s32 v3;
    if (sIsAppletUsed) {
        sHasGraphicsRight = true;
        nn::srv::registerNotificationHandler(&sTerminateHandler, 0x100);
        v3 = nn::applet::initializeApplet(0x300, attributes & ~7, 0xF);
        if ((v3 >> 0x1F) + 1 == 0) return v3;
    }
    v3 = 0;
    return v3;
}

Application* createInstance(sead::Heap* a1)
{
    Application* application;
    Application* sApplication2 = sApplication;
    if (sApplication2) {
        application = sApplication2;
    } else {
        application = (Application*)allocFromHeap(0x60, a1, 4);
        Application* application2 = application;
        if (!application2) {
            sApplicationDisposer = (ApplicationDisposer*)application2;
        } else {
            new (application) sead::IDisposer();
            application->unk0 = (s32)data_003D581C;
            sApplicationDisposer = (ApplicationDisposer*)application;
            application2->mAwakeEvent = NULL;
            application2->mFramework = NULL;
            application2->mSystemKit = NULL;
            new (&application2->mUpperViewport) sead::Viewport(0.0f, 0.0f, 0.0f, 0.0f);
            new (&application2->mLowerViewport) sead::Viewport(0.0f, 0.0f, 0.0f, 0.0f);
            application = application2;
            application->mCurrentScene = NULL;
            application->mSceneObjHolder = NULL;
            application->mLiveActorKit = NULL;
            application->mEffectDataTable = NULL;
            application->mPlayer = NULL;
        }
        sApplication = application;
    }
    return application;
}

void Application::run()
{
    sead::TaskClassID taskClassID;
    taskClassID.mType = 2;
    taskClassID.mFactory = (void*)&createRootTask;
    mFramework->runWithRootTask(mSystemKit->mMemorySystem->mStationedHeap, taskClassID);
}

void Application::init()
{
    s32 v37;
    sead::Heap* previousHeap;
    sead::Heap* previousHeap2;
    s32 rootHeapNum = sRootHeapNum;
    sead::Heap* heap = rootHeapNum != 0 ? *sRootHeaps : NULL;
    if (!heap) {
        previousHeap = (sead::Heap*)1;
    } else {
        previousHeap = sHeapMgr->setCurrentHeap(heap);
    }
    al::SystemKit* systemKit = new al::SystemKit();
    mSystemKit = systemKit;
    (systemKit)->createMemorySystem(heap);
    sead::Heap* heap3 = previousHeap;
    if ((u32)(s32)previousHeap != (u32)1) sHeapMgr->setCurrentHeap(heap3);
    sead::Heap* stationedHeap = mSystemKit->mMemorySystem->mStationedHeap;
    if (!stationedHeap) {
        previousHeap2 = (sead::Heap*)1;
    } else {
        previousHeap2 = sHeapMgr->setCurrentHeap(stationedHeap);
    }
    al::setRegionByName("Us");
    al::initializeLanguage();
    mSystemKit->createFileLoader(sFileLoaderThreadPriority);
    mSystemKit->createResourceSystem();
    al::addResourceCategory("\217\355\222\223" /* 常駐 */, 0x50, al::getStationedHeap());
    al::addResourceCategory("\221\346\223\361\217\355\222\223" /* 第二常駐 */, 0x46, al::getStationed2ndHeap());
    al::createCategoryResourceAll("\217\355\222\223" /* 常駐 */);
    al::addResourceCategory("\217\355\222\223[\203\215\201\133\203\112\203\211\203\103\203\131]" /* 常駐[ローカライズ] */, 4, al::getStationedHeap());
    al::createCategoryResourceAll("\217\355\222\223[\203\215\201\133\203\112\203\211\203\103\203\131]" /* 常駐[ローカライズ] */);
    al::createPlayerResourceCategory(*(sead::SafeString*)"\203\175\203\212\203\111" /* マリオ */);
    mSystemKit->createSaveDataSystem(0x4800, sSaveDataThreadPriority);
    initializeCrc16Table();
    initializeCrc32Table();
    void* awakeEvent = operator new(4);
    if (awakeEvent) field<s32>(awakeEvent, 0x0) = 0;
    mAwakeEvent = (nn::os::LightEvent*)awakeEvent;
    do {
        s32 v36 = ldrex((s32)awakeEvent);
        v37 = strex(-1, (s32)awakeEvent);
    } while (v37 != 0);
    nn::applet::setSleepQueryCallback((void*)&onSleepQuery, NULL);
    nn::applet::setSleepCanceledCallback((void*)&onSleepCanceled, NULL);
    nn::applet::setAwakeCallback((void*)&onAwake, NULL);
    nn::applet::enable(true);
    bool isCloseExpected = nn::applet::isExpectedToCloseApplication();
    if (isCloseExpected || nn::applet::isOrderedToClose()) nn::applet::closeApplication(NULL, 0, sNoHandle);
    nn::applet::enableSleep(true);
    sead::GameFrameworkCtrStereo* gameFrameworkCtrStereo = al::createGameFramework(2);
    mFramework = gameFrameworkCtrStereo;
    f32 r = sColorBlack.r;
    f32 g = sColorBlack.g;
    f32 b = sColorBlack.b;
    gameFrameworkCtrStereo->mCreateArg.mClearColor.a = sColorBlack.a;
    gameFrameworkCtrStereo->mCreateArg.mClearColor.r = r;
    gameFrameworkCtrStereo->mCreateArg.mClearColor.g = g;
    gameFrameworkCtrStereo->mCreateArg.mClearColor.b = b;
    mSystemKit->createCommandListCaches();
    mSystemKit->createCommandListPatcher();
    sead::GameFrameworkCtrStereo* framework = mFramework;
    mUpperViewport.setByFrameBuffer(*framework->getMethodFrameBuffer(cMethodType_TopAppDraw));
    sead::GameFrameworkCtrStereo* framework2 = mFramework;
    mLowerViewport.setByFrameBuffer(*framework2->getMethodFrameBuffer(cMethodType_BottomAppDraw));
    u8* shaderBinary = al::loadFile("SystemData/primitive_renderer_ctr.bsm", 0);
    sead::PrimitiveRenderer::createInstance(NULL);
    sead::Heap* current = sead::Heap::getCurrent();
    sPrimitiveRenderer->prepare(current, shaderBinary, 0);
    sead::Heap* heap6 = previousHeap2;
    if ((u32)(s32)previousHeap2 == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap6);
}

void initializeFramework()
{
    sead::FrameworkInitializeArg frameworkInitializeArg;
    frameworkInitializeArg.mHeapSize = nn::os::getDeviceMemorySize();
    sead::initializeGameFrameworkCtr(frameworkInitializeArg);
}

void nn::fs::ForceDisableLatencyEmulation()
{
    sIsLatencyEmulationEnabled = false;
}

u32 nn::os::getAppMemorySize()
{
    return (*(s32*)0x1FF80040);
}

u32 nn::os::getUsingMemorySize()
{
    s32 limitName;
    s32 currentValues[2];
    nn::Handle handle;
    s32 v4;
    s32 v6;
    handle.mValue = 0;
    limitName = data_003A201C;
    nn::svc::GetResourceLimit(&handle, cCurrentProcess_003A2014);
    s32 v3 = ::svc<0x3a, 0xf>(v4, (s32)currentValues, handle.mValue, (s32)&limitName, 1);
    s32 v5 = ::svc<0x23, 0x1>(v6, handle.mValue);
    return field<s32>(currentValues, 0x0);
}

void nninitStartUp()
{
    nn::os::initialize();
    u32 v3 = nn::os::getAppMemorySize();
    nn::os::setDeviceMemorySize(v3 - nn::os::getUsingMemorySize());
}

s32 nn::os::setDeviceMemorySize(u32 size)
{
    u32 b1010;
    u32 b10;
    s32 v3;
    s32 result = (s32)(s32)0xE0E01BF2;
    if ((s32)(size << 0x14) == 0) {
        u32 sDeviceMemorySize2 = sDeviceMemorySize;
        u32 sDeviceMemoryAddress2 = sDeviceMemoryAddress;
        if (size <= sDeviceMemorySize2) {
            result = nn::svc::ControlMemory(&b10, sDeviceMemoryAddress2 + size, 0, sDeviceMemorySize2 - size, 1, 0);
            if ((result >> 0x1F) + 1 == 0) return result;
            if ((s32)size != 0) goto L21;
            v3 = 0;
        } else {
            if ((s32)sDeviceMemorySize2 != 0 && (s32)((sDeviceMemorySize2 | size) << 0xC) != 0) return result;
            s32 addedSize = size - sDeviceMemorySize2;
            if ((s32)sDeviceMemorySize2 != 0) sDeviceMemorySize2 += sDeviceMemoryAddress2;
            result = nn::svc::ControlMemory(&b1010, sDeviceMemorySize2, 0, addedSize, 0x10003, 3);
            if ((result >> 0x1F) + 1 == 0) return result;
            if ((s32)sDeviceMemorySize != 0) goto L21;
            v3 = b1010;
        }
        sDeviceMemoryAddress = v3;
    L21:;
        sDeviceMemorySize = size;
    }
    return result;
}

void func_001008B0(s32 a0)
{
    data_003E23A4 = a0;
}

s32 nn::svc::GetResourceLimit(nn::Handle* out, nn::Handle process)
{
    s32 v2;
    s32 v = ::svc<0x38, 0x2>(v2, process.mValue);
    out->mValue = v2;
    return v;
}

void sead::initializeGameFrameworkCtr(const sead::FrameworkInitializeArg& arg)
{
    sead::Heap* previousHeap;
    sead::Heap* previousHeap2;
    sead::initializeFramework(arg);
    s32* r0_2 = &sRootHeapNum;
    s32 rootHeapNum = *r0_2;
    if (rootHeapNum != 0) r0_2 = (s32*)r0_2[2];
    s32 rootHeap = rootHeapNum != 0 ? *r0_2 : 0;
    sead::Heap* systemHeap = create(vcall<s32>(rootHeap, 0x38, 4), "sead::SystemManagers", (sead::Heap*)rootHeap, 1, false);
    sead::Heap* resourceHeap = create(vcall<s32>(systemHeap, 0x38, 4), "sead::ResourceMgr", systemHeap, 1, false);
    if (!resourceHeap) {
        previousHeap = (sead::Heap*)1;
    } else {
        previousHeap = sHeapMgr->setCurrentHeap(resourceHeap);
    }
    sead::ResourceMgr::createInstance(resourceHeap);
    vcall<void>(resourceHeap, 0x10);
    sead::Heap* heap4 = previousHeap;
    if ((u32)(s32)previousHeap != (u32)1) sHeapMgr->setCurrentHeap(heap4);
    sead::Heap* fileDeviceHeap = create(vcall<s32>(systemHeap, 0x38, 4), "sead::FileDeviceMgr", systemHeap, 1, false);
    if (!fileDeviceHeap) {
        previousHeap2 = (sead::Heap*)1;
    } else {
        previousHeap2 = sHeapMgr->setCurrentHeap(fileDeviceHeap);
    }
    sead::FileDeviceMgr::createInstance(fileDeviceHeap);
    vcall<void>(fileDeviceHeap, 0x10);
    sead::Heap* heap8 = previousHeap2;
    if ((u32)(s32)previousHeap2 != (u32)1) sHeapMgr->setCurrentHeap(heap8);
    vcall<void>(systemHeap, 0x10);
}

void sead::GameFrameworkCtrStereo::runWithRootTask(sead::Heap* heap, const sead::TaskClassID& rootTaskClass)
{
    sead::TaskCreateArg taskCreateArg(rootTaskClass);
    taskCreateArg.mHeapPolicies[taskCreateArg.mPrimaryHeapIndex].mParent = heap;
    taskCreateArg.mHeapPolicies[taskCreateArg.mPrimaryHeapIndex].mIsAdjusted = true;
    run(heap, &taskCreateArg);
}

sead::GameFrameworkCtrStereo* al::createGameFramework(s32 vsyncInterval)
{
    sead::Color4f color;
    sead::GameFrameworkCtrCreateArg gameFrameworkCtrCreateArg;
    sead::Vector2f upperSize;
    sead::Vector2f lowerSize;
    f32 g;
    f32 b;
    f32 a;
    sead::GameFrameworkCtrStereo* framework;
    gameFrameworkCtrCreateArg.mUpperWidth = 0x100;
    gameFrameworkCtrCreateArg.mUpperHeight = 0x1A0;
    gameFrameworkCtrCreateArg.mLowerWidth = 0x100;
    gameFrameworkCtrCreateArg.mLowerHeight = 0x140;
    gameFrameworkCtrCreateArg.mUpperX = 0;
    gameFrameworkCtrCreateArg.mUpperY = 0;
    gameFrameworkCtrCreateArg.mLowerX = 0;
    gameFrameworkCtrCreateArg.mLowerY = 0;
    gameFrameworkCtrCreateArg.mVSyncInterval = 1;
    f32 cColorElementMax2 = cColorElementMax;
    color.r = 0.3f;
    color.g = 0.3f;
    color.b = 1.0f;
    color.a = cColorElementMax2;
    color.clamp();
    gameFrameworkCtrCreateArg.mGfxMemoryMgr = NULL;
    gameFrameworkCtrCreateArg.mGfxHeapSize = 0x600000;
    gameFrameworkCtrCreateArg.mDisplayBufferFormat = 0x8051;
    field<s32>(&gameFrameworkCtrCreateArg, 0x48) = 0;
    field<s32>(&gameFrameworkCtrCreateArg, 0x4C) = 0x4000;
    gameFrameworkCtrCreateArg.mCommandBufferSize = 0x100000;
    gameFrameworkCtrCreateArg.mCommandRequestNum = 0x100;
    gameFrameworkCtrCreateArg.mUpperWidth = 0xF0;
    gameFrameworkCtrCreateArg.mUpperHeight = 0x190;
    gameFrameworkCtrCreateArg.mLowerWidth = 0xF0;
    gameFrameworkCtrCreateArg.mLowerHeight = 0x140;
    g = cDefaultClearColor.g;
    b = cDefaultClearColor.b;
    a = cDefaultClearColor.a;
    gameFrameworkCtrCreateArg.mClearColor.r = cDefaultClearColor.r;
    gameFrameworkCtrCreateArg.mClearColor.g = g;
    gameFrameworkCtrCreateArg.mClearColor.b = b;
    gameFrameworkCtrCreateArg.mClearColor.a = a;
    gameFrameworkCtrCreateArg.mDisplayBufferFormat = 0x8D62;
    gameFrameworkCtrCreateArg.mVSyncInterval = vsyncInterval;
    gameFrameworkCtrCreateArg.mCommandBufferSize = 0x180000;
    gameFrameworkCtrCreateArg.mCommandRequestNum = 0x400;
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    gameFrameworkCtrCreateArg.mGfxMemoryMgr = (sead::GfxMemoryMgrCtr*)systemKit->mMemorySystem->mGfxMemoryMgr;
    framework = new sead::GameFrameworkCtrStereo(gameFrameworkCtrCreateArg);
    lowerSize.x = 320.0f;
    lowerSize.y = 240.0f;
    upperSize.x = 400.0f;
    upperSize.y = 240.0f;
    (framework)->initializeGraphicsSystem(sead::Heap::getCurrent(), upperSize, lowerSize);
    return framework;
}

void al::initializeLanguage()
{
    s32 languageId;
    u8 sRegion2 = sRegion;
    s32 language = nn::cfg::getLanguage(0, 0, 0, 0);
    if (sRegion2 == 16) {
        languageId = 16;
    } else if (sRegion2 == 32) {
        if (language != 1) {
            if (language == 2) {
                languageId = 0x22;
                goto L22;
            }
            if (language == 5) {
                languageId = 0x25;
                goto L22;
            }
        }
        languageId = 0x21;
    } else {
        if (sRegion2 != 0) return;
        switch (language) {
        case 2:
            languageId = 2;
            break;
        case 3:
            languageId = 3;
            break;
        case 4:
            languageId = 4;
            break;
        case 5:
            languageId = 5;
            break;
        case 8:
            languageId = 8;
            break;
        case 9:
            languageId = 9;
            break;
        case 10:
            languageId = 0xA;
            break;
        case 0: case 1: case 6: case 7: default:
            languageId = 1;
            break;
        }
    }
L22:;
    sLanguage = languageId;
}

void al::SystemKit::createFileLoader(s32 threadPriority)
{
    mFileLoader = new al::FileLoader(threadPriority);
}

void al::SystemKit::createMemorySystem(sead::Heap* heap)
{
    s32 previousHeap;
    if (!heap) {
        previousHeap = 1;
    } else {
        previousHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    al::MemorySystem* memorySystem = new al::MemorySystem(heap);
    sead::Heap* heap2 = (sead::Heap*)previousHeap;
    mMemorySystem = memorySystem;
    if (previousHeap == 1) return;
    sHeapMgr->setCurrentHeap(heap2);
}

void al::SystemKit::createCommandListCaches()
{
    mCommandListCaches[0] = new al::CommandListCache(0x100000, 0x100, false, false);
    mCommandListCaches[1] = new al::CommandListCache(0x100000, 0x100, false, false);
}

void al::SystemKit::createResourceSystem()
{
    s32 szsName[2];
    const u32 cWorkSize = 0x80000;
    sead::Decompressor* decompressor;
    void* factory;
    void* archiveFactory = operator new(0x4C);
    if (!archiveFactory) {
        factory = NULL;
    } else {
        field<s32>(archiveFactory, 0x10) = 0;
        field<s32>(archiveFactory, 0x14) = 0;
        field<s32>(archiveFactory, 0x18) = (s32)archiveFactory;
        field<s32>(archiveFactory, 0x1C) = 0;
        new (archiveFactory) sead::IDisposer();
        factory = archiveFactory;
        field<s32>(archiveFactory, 0x0) = (s32)data_003D9D60;
        field<s32>(factory, 0x24) = (s32)((u8*)archiveFactory + 0x2C);
        field<s32>(factory, 0x28) = 32;
        field<u8>(archiveFactory, 0x4B) = 0;
        field<u8>(field<s32>(archiveFactory, 0x24), 0x0) = 0;
        field<s32>(archiveFactory, 0x20) = (s32)data_003D9CE4;
        field<s32>(factory, 0x0) = (s32)data_003DA460;
    }
    sResourceMgr->registerFactory((sead::ResourceFactory*)factory, "narc");
    void* workBuffer = operator new[](cWorkSize);
    new (szsName) sead::SafeString("szs");
    void* szsDecompressor = operator new(0x54);
    if (!szsDecompressor) {
        decompressor = NULL;
    } else {
        field<s32>(szsDecompressor, 0x10) = 0;
        field<s32>(szsDecompressor, 0x14) = 0;
        field<s32>(szsDecompressor, 0x18) = (s32)szsDecompressor;
        field<s32>(szsDecompressor, 0x1C) = 0;
        new (szsDecompressor) sead::IDisposer();
        field<s32>(szsDecompressor, 0x0) = (s32)data_003D95F4;
        field<s32>(szsDecompressor, 0x20) = (s32)data_003DA510;
        field<s32>(szsDecompressor, 0x24) = (s32)((u8*)szsDecompressor + 0x2C);
        field<s32>(szsDecompressor, 0x28) = 32;
        field<u8>(szsDecompressor, 0x4B) = 0;
        field<s32>(szsDecompressor, 0x20) = (s32)data_003DA260;
        ((sead::BufferedSafeString*)((u8*)szsDecompressor + 0x20))->copy("szs");
        field<s32>(szsDecompressor, 0x20) = (s32)data_003D9CE4;
        decompressor = (sead::Decompressor*)szsDecompressor;
        field<s32>(szsDecompressor, 0x0) = (s32)data_003D9EFC;
        field<s32>(szsDecompressor, 0x4C) = cWorkSize;
        field<s32>(szsDecompressor, 0x50) = (s32)workBuffer;
    }
    sResourceMgr->registerDecompressor(decompressor, *(sead::SafeString*)szsName);
    void* resourceSystem = operator new(0x58);
    if (resourceSystem) new (resourceSystem) al::ResourceSystem();
    mResourceSystem = (al::ResourceSystem*)resourceSystem;
}

void al::SystemKit::createSaveDataSystem(u32 workBufferSize, s32 threadPriority)
{
    mSaveDataDirector = new al::SaveDataDirector(workBufferSize, threadPriority);
}

void al::SystemKit::createCommandListPatcher()
{
    mCommandListPatcher = new al::CommandListPatcher(0x400);
}

al::SystemKit::SystemKit()
{
    mMemorySystem = NULL;
    mFileLoader = NULL;
    mResourceSystem = NULL;
    mSaveDataDirector = NULL;
    mStreetPassSystem = NULL;
    mMiiSystem = NULL;
    mMiiShader = NULL;
    unk1C = 0;
    mCommandListCaches[0] = NULL;
    mCommandListCaches[1] = NULL;
    mCommandListPatcher = NULL;
}

void al::setRegionByName(const char* name)
{
    s32 region;
    if (al::isEqualString(name, "Eu")) {
        region = 0;
    } else if (al::isEqualString(name, "Jp")) {
        region = 16;
    } else if (al::isEqualString(name, "Us")) {
        region = 32;
    } else if (al::isEqualString(name, "Cn")) {
        region = 0x30;
    } else if (al::isEqualString(name, "Kr")) {
        region = 64;
    } else {
        if (!al::isEqualString(name, "As")) return;
        region = 0x50;
    }
    sRegion = region;
}

void nn::os::initializeAddressArbiter()
{
    nn::Handle handle;
    if (sAddressArbiter == 0) {
        handle.mValue = 0;
        if ((nn::svc::CreateAddressArbiter(&handle) >> 0x1F) + 1 != 0) sAddressArbiter = handle.mValue;
    }
}

void nninitSetupServices()
{
    nn::srv::initialize();
    nn::srv::startNotificationThread();
    sMainThreadLocalStorage = tls();
}

void nn::os::initializeSharedMemoryAddressSpace()
{
    sSharedMemoryAddressSpace.initialize(0xE000000, 0x2000000);
}

void nn::os::initializeMemoryBlockAddressSpace()
{
    sMemoryBlockAddressSpace.initialize(0x10000000, 0x4000000);
}

void nn::cfg::initialize()
{
    s32 result;
    if (sCfgInitializeCount == 0) {
        const char* serviceName = data_003A20D8;
        s32 initializeResult = nn::srv::initialize();
        if ((s32)((u32)initializeResult >> 0x1F) != 0) {
            nn::dbg::callResultPanicHandler(initializeResult, "", 0, "");
            nn::dbg::Break(0);
        }
        if (sCfgSession != 0) {
            result = (s32)(s32)0xD8A103F9;
        } else {
            s32 handleResult = nn::srv::GetServiceHandle((nn::Handle*)&sCfgSession, serviceName, strlen(serviceName), 0);
            result = handleResult;
            if ((s32)((u32)handleResult >> 0x1F) != 0) {
                nn::dbg::callResultPanicHandler(handleResult, "", 0, "");
                nn::dbg::Break(0);
            }
        }
        if ((result >> 0x1F) + 1 != 0) sIsCfgInitialized = true;
    }
    sCfgInitializeCount++;
}

s32 nninitSetupDaemons()
{
    nn::ndm::setupDaemonsDefault();
    return 0;
}

void nn::ndm::setupDaemonsDefault()
{
    if (nn::applet::isInitialized() && nn::applet::getAppletType() == 0) {
        s32 result = nn::ndm::initialize();
        if ((s32)((u32)result >> 0x1F) != 0) {
            nn::dbg::callResultPanicHandler(result, "", 0, "");
            nn::dbg::Break(0);
        }
        nn::ndm::overrideDefaultDaemons(0xF);
        if ((nn::ndm::suspendDaemons(6) & (s32)0x80000000) < 0) func_001029E0();
    }
}

s32 nn::ndm::suspendScheduler(bool isInBackground)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x80040;
    field<u8>(tls(), 0x84) = isInBackground;
    s32 result = ::svc<0x32, 0x1>(v2, sNdmSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::srv::startNotificationThread()
{
    nn::os::ThreadArgumentInfo threadArgumentInfo;
    nn::Handle handle;
    handle.mValue = 0;
    s32 result = nn::srv::ipcEnableNotification(&handle);
    if ((result >> 0x1F) + 1 != 0) {
        sSrvNotificationSemaphore = handle.mValue;
        handle.mValue = (s32)&nn::srv::notificationThread;
        threadArgumentInfo.mSize = 4;
        threadArgumentInfo.mCopy = (void*)&nn::os::copyFunctionArgument;
        threadArgumentInfo.mDestroy = (void*)&nn::os::destroyFunctionArgument;
        threadArgumentInfo.mInvoke = (void*)&nn::os::invokeFunctionArgument;
        s32 threadResult = nn::os::startThread(&sSrvNotificationThread, &threadArgumentInfo, (void*)&nn::os::callFunction, &handle, (s32)sCrc16Table, 0x5109D500, -2, false);
        if ((s32)((u32)threadResult >> 0x1F) != 0) nn::err::handleFailedResult(threadResult);
    }
    return result;
}

void nn::applet::setAwakeCallback(void* callback, void* arg)
{
    sAwakeCallback = callback;
    sAwakeCallbackArg = arg;
}

void nn::applet::setSleepQueryCallback(void* callback, void* arg)
{
    sSleepQueryCallback = callback;
    sSleepQueryCallbackArg = arg;
}

void nn::applet::setSleepCanceledCallback(void* callback, void* arg)
{
    sSleepCanceledCallback = callback;
    sSleepCanceledCallbackArg = arg;
}

s32 nn::applet::initializeApplet(s32 appletId, s32 attributes, s32 threadPriority)
{
    nn::os::ThreadArgumentInfo threadArgumentInfo;
    nn::Handle handle4;
    nn::Handle handle3;
    nn::Handle handle2;
    s32 b28;
    s32 b24;
    nn::Handle handle;
    s32 v34;
    s32 v42;
    s32 v20;
    s32 v26;
    if (sIsAppletInitialized) return (s32)(s32)0xE0A0CFF9;
    sIsAppletInitialized = true;
    nn::applet::openSession();
    handle.mValue = 0;
    s32 result = nn::applet::ipcGetLockHandle(&handle, attributes, &b24, &b28);
    if ((result >> 0x1F) + 1 == 0) {
        nn::applet::closeSession();
        return result;
    }
    sAptMutex = handle.mValue;
    s32 v5 = b28;
    s32 v6 = b24;
    sIsPowerButtonPressed = v5 & 1;
    sIsExpectedToCloseApplication = (u32)(v5 & 2) >> 1;
    nn::applet::closeSession();
    sAppletAttributes = v6;
    sAppletId = appletId;
    if ((v6 & 7) == 6) return 0;
    nn::applet::lockAndOpenSession();
    sIsAppletActive = true;
    handle.mValue = 0;
    handle2.mValue = 0;
    s32 initializeResult = nn::applet::ipcInitialize(sAppletId, sAppletAttributes, &handle2, &handle);
    if ((s32)((u32)initializeResult >> 0x1F) != 0) nn::applet::handleFailedResult(initializeResult);
    handle3.mValue = 0;
    s32 v15 = nn::svc::CreateEvent(&handle3, 0);
    if ((s32)((u32)v15 >> 0x1F) == 0) {
        sAptParameterEvent = handle3.mValue;
        v15 = 0;
    }
    if ((s32)((u32)v15 >> 0x1F) != 0) nn::err::handleFailedResult(v15);
    s32 sAptParameterEvent2 = sAptParameterEvent;
    if (sAptParameterEvent2 != 0) {
        s32 v19 = ::svc<0x23, 0x1>(v20, sAptParameterEvent2);
        sAptParameterEvent = 0;
    }
    sAptParameterEvent = handle.mValue;
    handle4.mValue = 0;
    s32 v21 = nn::svc::CreateEvent(&handle4, 0);
    if ((s32)((u32)v21 >> 0x1F) == 0) {
        sAptNotificationEvent = handle4.mValue;
        v21 = 0;
    }
    if ((s32)((u32)v21 >> 0x1F) != 0) nn::err::handleFailedResult(v21);
    s32 sAptNotificationEvent2 = sAptNotificationEvent;
    if (sAptNotificationEvent2 != 0) {
        s32 v25 = ::svc<0x23, 0x1>(v26, sAptNotificationEvent2);
        sAptNotificationEvent = 0;
    }
    sAptNotificationEvent = handle2.mValue;
    handle.mValue = 0;
    s32 v27 = nn::svc::CreateEvent(&handle, 0);
    if ((s32)((u32)v27 >> 0x1F) == 0) {
        sAptThreadExitEvent = handle.mValue;
        v27 = 0;
    }
    if ((s32)((u32)v27 >> 0x1F) != 0) nn::err::handleFailedResult(v27);
    nn::applet::clearCallbacks();
    do {
        s32 v33 = ldrex((s32)&sAptParameterReceivedEvent);
        v34 = strex(-2, (s32)&sAptParameterReceivedEvent);
    } while (v34 != 0);
    sIsAptThreadExiting = false;
    threadArgumentInfo.mSize = 4;
    handle.mValue = 0;
    threadArgumentInfo.mCopy = (void*)&nn::os::copyFunctionPointer;
    threadArgumentInfo.mDestroy = (void*)&nn::os::destroyFunctionPointer;
    threadArgumentInfo.mInvoke = (void*)&nn::os::invokeFunctionPointer;
    s32 threadResult = nn::os::startThread(&sAptNotificationThread, &threadArgumentInfo, (void*)&nn::applet::notificationThread, &handle, (s32)data_003F83F0, threadPriority, -2, false);
    if ((s32)((u32)threadResult >> 0x1F) != 0) nn::err::handleFailedResult(threadResult);
    nn::applet::closeSession();
    s32 unlockResult = ::svc<0x14, 0x1>(v42, sAptMutex);
    if ((s32)((u32)unlockResult >> 0x1F) != 0) nn::err::handleFailedResult(unlockResult);
    if ((sAppletAttributes & 7) != 0) nn::gxlow::setVramShared();
    return 0;
}

void nn::applet::enable(bool isSleepEnabled)
{
    s32 v12;
    if (isSleepEnabled) nn::applet::enableSleep(false);
    nn::applet::lockAndOpenSession();
    s32 result = nn::applet::ipcEnable(sAppletAttributes);
    if ((s32)((u32)result >> 0x1F) != 0) nn::applet::handleFailedResult(result);
    nn::applet::closeSession();
    s32 unlockResult = ::svc<0x14, 0x1>(v12, sAptMutex);
    if ((s32)((u32)unlockResult >> 0x1F) != 0) nn::err::handleFailedResult(unlockResult);
    s32 sAppletAttributes2 = sAppletAttributes;
    if ((sAppletAttributes2 & 7) == 0 && (sAppletAttributes2 & 32) == 0) {
        sStartReason = nn::applet::waitForStarting(&sStartSenderId, (void*)data_003F83F0, 0x1000, &sStartParameterSize, NULL, 0, sInfiniteTimeoutLow, sInfiniteTimeoutHigh);
        sIsAppletStarted = true;
    }
}

void onAwake()
{
    if (nn::applet::isActive()) sApplication->mAwakeEvent->signal();
    updateGameDataDate();
}

s32 onSleepQuery()
{
    s32 v2;
    sApplication->mAwakeEvent->clearSignal();
    if (nn::applet::isActive()) {
        v2 = 2;
    } else {
        v2 = 1;
    }
    return v2;
}

void onSleepCanceled()
{
    if (!nn::applet::isActive()) return;
    nn::applet::replySleepQuery(0);
}

sead::PrimitiveRenderer* sead::PrimitiveRenderer::createInstance(sead::Heap* heap)
{
    sead::PrimitiveRenderer* primitiveRenderer;
    sead::PrimitiveRenderer* sPrimitiveRenderer2 = sPrimitiveRenderer;
    if (sPrimitiveRenderer2) {
        primitiveRenderer = sPrimitiveRenderer2;
    } else {
        void* p = allocFromHeap(0x54, heap, 4);
        sead::IDisposer* iDisposer = (sead::IDisposer*)((u8*)p + 0x10);
        if (iDisposer) {
            new (iDisposer) sead::IDisposer();
            field<s32>(iDisposer, 0x0) = (s32)data_003DA0D0;
        }
        sPrimitiveRendererDisposer = iDisposer;
        if (!p) {
            primitiveRenderer = NULL;
        } else {
            new (p) sead::IDisposer();
            field<s32>(p, 0x0) = (s32)data_003DA0E0;
            field<s32>(p, 0x20) = 0;
            nn::math::MTX34Copy((sead::Matrix34f*)((u8*)p + 0x24), &sIdentityMatrix34);
            primitiveRenderer = (sead::PrimitiveRenderer*)p;
        }
        sPrimitiveRenderer = primitiveRenderer;
    }
    return primitiveRenderer;
}

void sead::PrimitiveRenderer::prepare(sead::Heap* heap, void* shaderBinary, u32 shaderBinarySize)
{
    void* p = newFromHeap(0x48EC, heap, 4);
    if (p) new (p) sead::PrimitiveRendererCtr();
    mRendererImpl = (sead::PrimitiveRendererCtr*)p;
    vcall<void>(p, 0x0, (s32)heap, (s32)shaderBinary, shaderBinarySize);
}

sead::FrameworkInitializeArg::FrameworkInitializeArg()
{
    mHeapSize = 0x3000000;
    mArena = NULL;
}

void initializeCrc16Table()
{
    s32 i = 0;
    do {
        s32 crc = i;
        for (s32 j = 4; j != 0; j--) {
            s32 shiftedCrc = (crc & 1) != 0 ? (s32)(0xA001 ^ (u32)crc >> 1) : (s32)((u32)crc >> 1);
            crc = (shiftedCrc & 1) != 0 ? (s32)(0xA001 ^ (u32)shiftedCrc >> 1) : (s32)((u32)shiftedCrc >> 1);
        }
        u16* entry = &sCrc16Table[i];
        i++;
        *entry = crc;
    } while ((u32)i < 0x100);
    sIsCrc16TableInitialized = true;
}

void initializeCrc32Table()
{
    for (s32 i = 0; (u32)i < 0x100; i++) {
        s32 crc = i;
        for (s32 j = 4; j != 0; j--) {
            s32 shiftedCrc = (crc & 1) != 0 ? (s32)((s32)0xEDB88320 ^ (u32)crc >> 1) : (s32)((u32)crc >> 1);
            crc = (shiftedCrc & 1) != 0 ? (s32)((s32)0xEDB88320 ^ (u32)shiftedCrc >> 1) : (s32)((u32)shiftedCrc >> 1);
        }
        sCrc32Table[i] = crc;
    }
    sIsCrc32TableInitialized = true;
}

sead::TaskBase* createRootTask(const sead::TaskConstructArg& arg)
{
    sead::HeapArray* heapArray = arg.mHeapArray;
    void* p = newFromHeap(0x1C0, heapArray->mHeaps[heapArray->mPrimaryHeapIndex], 4);
    if (!p) return (sead::TaskBase*)p;
    new (p) RootTask(arg);
    return (sead::TaskBase*)p;
}

s32 nn::svc::CreateAddressArbiter(nn::Handle* out)
{
    s32 v2;
    s32 v = ::svc<0x21, 0x0>(v2);
    out->mValue = v2;
    return v;
}

u8* al::loadFile(const sead::SafeString& path, s32 alignment)
{
    return alProjectInterface::getSystemKit()->mFileLoader->loadFile(path, alignment, NULL);
}

u8* al::FileLoader::loadFile(const sead::SafeString& path, s32 alignment, sead::FileDevice* device)
{
    sead::FileLoadArg fileLoadArg;
    new (&fileLoadArg) sead::SafeString(&cEmptyString[0]);
    fileLoadArg.mBuffer = NULL;
    fileLoadArg.mBufferSize = 0;
    fileLoadArg.mHeap = NULL;
    fileLoadArg.mDivSize = 0;
    fileLoadArg.mReadSize = 0;
    fileLoadArg.mRoundupSize = 0;
    fileLoadArg.mNeedsUnload = false;
    fileLoadArg.mAlignment = alignment;
    fileLoadArg.mPath.mStringTop = path.mStringTop;
    sead::FileDevice* fileDevice = device;
    if (!fileDevice) fileDevice = mFileDevice;
    return fileDevice->tryLoad(&fileLoadArg);
}
