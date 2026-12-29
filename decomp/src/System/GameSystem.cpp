#include "System/GameSystem.hpp"

#include "Demo/PhotoFlag.hpp"
#include "Input/HidDevices.hpp"
#include "Input/MicLevelInput.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/HomeNixSign.hpp"
#include "Layout/MessageWindowStart.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Audio/BgmPlayer.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Crt/StringCompare.hpp"
#include "Library/Effect/EffectDataTable.hpp"
#include "Library/Layout/CameraAxes.hpp"
#include "Library/Layout/FontHolder.hpp"
#include "Library/Layout/LayoutAllocator.hpp"
#include "Library/Layout/LayoutKit.hpp"
#include "Library/Layout/LayoutStereoCamera.hpp"
#include "Library/Layout/LayoutStereoCameraMatrix.hpp"
#include "Library/Layout/PaneMessage.hpp"
#include "Library/Light/LightParam.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Message/LmsBinary.hpp"
#include "Library/Message/LmsMessage.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Message/MessageProject.hpp"
#include "Library/Message/MessageProjectMemory.hpp"
#include "Library/Message/MessageSetMemory.hpp"
#include "Library/Message/MessageSetTextSize.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Model/ModelKeeperJointMtx.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nn/Applet.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/MicGain.hpp"
#include "Library/Nn/MicIirFilter.hpp"
#include "Library/Nn/MicStartSampling.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxShader.hpp"
#include "Library/Nn/NngxUniformAndProgram.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/SndVoiceImpl.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Nn/SvcMemoryBlock.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AutoStopwatch.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/Drawer.hpp"
#include "Library/Nw/FontInformation.hpp"
#include "Library/Nw/GfxCommandUniform.hpp"
#include "Library/Nw/GlBuffer.hpp"
#include "Library/Nw/GlTexParameter.hpp"
#include "Library/Nw/GlTexture.hpp"
#include "Library/Nw/GraphicsResource.hpp"
#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/HardwareManager.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/ResFont.hpp"
#include "Library/Nw/ResFontBase.hpp"
#include "Library/Nw/ResTransformAnim.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/SoundArchivePlayer.hpp"
#include "Library/Nw/TextWriterResource.hpp"
#include "Library/Rail/RailKeeperInitCamera.hpp"
#include "Library/Resource/ArchiveFileEntry.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Resource/ResourceCategoryName.hpp"
#include "Library/Resource/ResourceFind.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Resource/ResourceSystem.hpp"
#include "Library/Resource/SoundItemEntry.hpp"
#include "Library/Resource/SoundItemEntryList.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/AudioPlayer.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/CopyString.hpp"
#include "Library/Sead/DelegateThread.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/HeapMgrDestroy.hpp"
#include "Library/Sead/MethodTreeLock.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/PtrArrayBinarySearch.hpp"
#include "Library/Sead/SplitString.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Library/Sead/TreeMapNodeColor.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Library/Sequence/SequenceTypes.hpp"
#include "Library/Shadow/ShadowKeeperFind.hpp"
#include "Library/Sound/MapSoundCode.hpp"
#include "Library/Sound/MicInput.hpp"
#include "Library/Sound/SeEmitterSourceFactory.hpp"
#include "Library/Sound/SeadAudioPlayer.hpp"
#include "Library/Sound/SoundActionInfo.hpp"
#include "Library/Sound/SoundActionInfoFind.hpp"
#include "Library/Sound/SoundArchiveAccessor.hpp"
#include "Library/Sound/SoundBankList.hpp"
#include "Library/Sound/SoundDataBase.hpp"
#include "Library/Sound/SoundDirector.hpp"
#include "Library/Sound/SoundEmitterInfo.hpp"
#include "Library/Sound/SoundHeapLevelUtil.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Library/Sound/SoundNameCompare.hpp"
#include "Library/Sound/SoundPlayerHandle.hpp"
#include "Library/Sound/SoundPropertyName.hpp"
#include "Library/Sound/SoundResourceLoader.hpp"
#include "Library/Sound/SoundSystemInstance.hpp"
#include "Library/Sound/SoundUserInfo.hpp"
#include "Library/Thread/AsyncFunctorThread.hpp"
#include "Library/Util/RemoveExtension.hpp"
#include "Math/Vector.hpp"
#include "Message/MessageTagReplacer.hpp"
#include "Player/PlayerCharacter.hpp"
#include "Raw.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Save/MetMiiListRead.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Scene/FileLoader.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Sequence/PlaySessionAddCoin.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sound/HeadphoneFilter.hpp"
#include "Sound/PlayerVoiceMario.hpp"
#include "Sound/SoundSystem.hpp"
#include "Stage/CourseType.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/GameSystemNrvRun.hpp"
#include "System/Heap.hpp"
#include "System/MessageAttribute.hpp"
#include "System/MessageStyle.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoWriterWrite.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/StaticInitializersCecBox.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern u8 data_003A2290[];
extern u8 data_003A2984[];
extern u8 data_003A2EEC[];
extern u8 data_003A2EF0[];
extern u8 data_003A2EF4[];
extern const char data_003A98EC[];
extern u8 data_003A98F2[];
extern s32 data_003A99BC[];
extern u8 data_003A99DC[];
extern u8 data_003AF224[];
extern u8 data_003AF230[];
extern u8 data_003D1214[];
extern u8 data_003D67D0[];
extern u8 data_003D69D8[];
extern u8 data_003D6F68[];
extern u8 data_003D7314[];
extern u8 data_003D760C[];
extern u8 data_003D7688[];
extern u8 data_003D7798[];
extern u8 data_003D94C4[];
extern s32 data_003D9C44;
extern u8 data_003D9C50[];
extern u8 data_003DA00C[];
extern s32 data_003E264C;
extern s32 data_003E2650;
extern const char* cSoundDataPath;
extern u8 data_003E2704[];
extern u8 data_003E2AB8[];
extern u8 data_003E2B50[];
extern s32 data_003E2E14;
extern s32 data_003E2E18;
extern s32 data_003E2E1C;
extern s32 data_003E2E20;
extern const char* data_003EF638;
extern bool sIsMicFilterUsed;
extern u8 sMicRate;
extern s32 sMicSamplingBufferSize;
extern u8 data_003EF6E0;
extern u16* data_003EF6E4;
extern u16* data_003EF6E8;
extern const char* data_003EF6F8;
extern u8 data_00420018[];
extern u8 data_004200A4[];
extern u8 data_004250A8[];

const char16* wcsncpy(const char16* dst, const char16* src, s32 num)
{
    const char16* result = dst;
    for (;;) {
        num--;
        if (num == -1) break;
        *((char16*)dst) = *src;
        dst = &dst[1];
        if (*src != 0) src = &src[1];
    }
    return result;
}

s32 LMS_GetAttrInfoNum(LmsBinary* project)
{
    s32 attributeBlock = project->mAttributeBlock;
    return attributeBlock != -1 ? project->mBlocks[attributeBlock].mData->mNum : 0;
}

s32 LMS_GetAttrOffset(LmsBinary* project, s32 index)
{
    s32 attributeOffset;
    s32 attributeBlock = project->mAttributeBlock;
    if (attributeBlock != -1) {
        LmsBlockData* data = project->mBlocks[attributeBlock].mData;
        if (data->mNum > index) {
            s32 entryOffset = (index << 3) + 4;
            if ((s32)((u8*)data + entryOffset) != 0) {
                attributeOffset = field<s32>(data, entryOffset + 0x4);
                return attributeOffset;
            }
        }
    }
    attributeOffset = -1;
    return attributeOffset;
}

s32 LMS_GetAttrType(LmsBinary* project, s32 index)
{
    s32 type;
    s32 attributeBlock = project->mAttributeBlock;
    if (attributeBlock != -1) {
        LmsBlockData* data = project->mBlocks[attributeBlock].mData;
        if (data->mNum > index) {
            s32 entryOffset = (index << 3) + 4;
            if ((s32)((u8*)data + entryOffset) != 0) {
                type = field<u8>(data, entryOffset);
                return type;
            }
        }
    }
    type = 0xFF;
    return type;
}

s32 LMS_GetStyleBaseColorIndex(LmsBinary* project, s32 index)
{
    s32 styleBlock = project->mStyleBlock;
    if (styleBlock != -1) {
        LmsBlockData* data = project->mBlocks[styleBlock].mData;
        if ((u32)data->mNum > (u32)index) {
            s32 entryOffset = (index << 4) + 4;
            if ((s32)((u8*)data + entryOffset) != 0) {
                s32 colorIndex = field<s32>(data, entryOffset + 0xC);
                if (colorIndex == -1) colorIndex = -0xB;
                return colorIndex;
            }
        }
    }
    return -1;
}

s32 LMS_GetColor(LmsBinary* project, s32 index, LmsColor* color)
{
    s32 result;
    s32 dataBlock = project->mDataBlock;
    if (dataBlock == -1) {
        result = -5;
    } else {
        LmsBlockData* data = project->mBlocks[dataBlock].mData;
        if (data->mNum <= index) {
            result = -1;
        } else {
            s32 colorOffset = (index << 2) + 4;
            color->mR = field<u8>(data, colorOffset);
            color->mG = field<u8>(data, colorOffset + 0x1);
            color->mB = field<u8>(data, colorOffset + 0x2);
            color->mA = field<u8>(data, colorOffset + 0x3);
            result = 0;
        }
    }
    return result;
}

s32 LMS_GetColorNum(LmsBinary* project)
{
    s32 dataBlock = project->mDataBlock;
    return dataBlock != -1 ? project->mBlocks[dataBlock].mData->mNum : 0;
}

const char* LMS_GetContentPath(LmsBinary* project, s32 index)
{
    s32 contentBlock = project->mContentBlock;
    if (contentBlock != -1) {
        LmsBlockData* data = project->mBlocks[contentBlock].mData;
        if (data->mNum > index) return (const char*)((u8*)data + data[index + 1].mNum);
    }
    return NULL;
}

s32 LMS_GetContentNum(LmsBinary* project)
{
    s32 contentBlock = project->mContentBlock;
    return contentBlock != -1 ? project->mBlocks[contentBlock].mData->mNum : -1;
}

s32 LMS_GetStyleFontIndex(LmsBinary* project, s32 index)
{
    s32 styleBlock = project->mStyleBlock;
    if (styleBlock != -1) {
        LmsBlockData* data = project->mBlocks[styleBlock].mData;
        if ((u32)data->mNum > (u32)index) {
            s32 entryOffset = (index << 4) + 4;
            if ((s32)((u8*)data + entryOffset) != 0) {
                s32 fontIndex = field<s32>(data, entryOffset + 0x8);
                if (fontIndex == -1) fontIndex = -0xB;
                return fontIndex;
            }
        }
    }
    return -1;
}

s32 LMS_GetStyleLineNum(LmsBinary* project, s32 index)
{
    s32 lineNum;
    s32 styleBlock = project->mStyleBlock;
    if (styleBlock != -1) {
        LmsBlockData* data = project->mBlocks[styleBlock].mData;
        if ((u32)data->mNum > (u32)index) {
            s32 entryOffset = (index << 4) + 4;
            if ((s32)((u8*)data + entryOffset) != 0) {
                lineNum = field<s32>(data, entryOffset + 0x4);
                return lineNum;
            }
        }
    }
    lineNum = -1;
    return lineNum;
}

s32 LMS_GetStyleRegionWidth(LmsBinary* project, s32 index)
{
    s32 regionWidth;
    s32 styleBlock = project->mStyleBlock;
    if (styleBlock != -1) {
        LmsBlockData* data = project->mBlocks[styleBlock].mData;
        if ((u32)data->mNum > (u32)index) {
            s32 entryOffset = (index << 4) + 4;
            if ((s32)((u8*)data + entryOffset) != 0) {
                regionWidth = field<s32>(data, entryOffset);
                return regionWidth;
            }
        }
    }
    regionWidth = -1;
    return regionWidth;
}

s32 LMS_GetStyleNum(LmsBinary* project)
{
    s32 styleBlock = project->mStyleBlock;
    return styleBlock != -1 ? project->mBlocks[styleBlock].mData->mNum : 0;
}

LmsBinary* LMS_InitProject(void* data)
{
    void* project = LMSi_Malloc(64);
    field<s32>(project, 0x0) = (s32)data;
    LMSi_AnalyzeMessageBinary((LmsBinary*)project);
    field<s32>(project, 0x14) = LMSi_SearchBlockByName((LmsBinary*)project, "CLR1");
    field<s32>(project, 0x10) = LMSi_SearchBlockByName((LmsBinary*)project, "CLB1");
    field<s32>(project, 0x1C) = LMSi_SearchBlockByName((LmsBinary*)project, "ATI2");
    field<s32>(project, 0x18) = LMSi_SearchBlockByName((LmsBinary*)project, "ALB1");
    field<s32>(project, 0x20) = LMSi_SearchBlockByName((LmsBinary*)project, "ALI2");
    field<s32>(project, 0x24) = LMSi_SearchBlockByName((LmsBinary*)project, "TGG2");
    field<s32>(project, 0x28) = LMSi_SearchBlockByName((LmsBinary*)project, "TAG2");
    field<s32>(project, 0x2C) = LMSi_SearchBlockByName((LmsBinary*)project, "TGP2");
    field<s32>(project, 0x30) = LMSi_SearchBlockByName((LmsBinary*)project, "TGL2");
    field<s32>(project, 0x34) = LMSi_SearchBlockByName((LmsBinary*)project, "SYL3");
    field<s32>(project, 0x38) = LMSi_SearchBlockByName((LmsBinary*)project, "SLB1");
    field<s32>(project, 0x3C) = LMSi_SearchBlockByName((LmsBinary*)project, "CTI1");
    return (LmsBinary*)project;
}

// Replaces the current sequence if it can be disposed of.
bool GameSystem::tryCreateSequence(const sead::SafeString& name)
{
    s32 prevHeap;
    bool canDispose;
    al::Sequence* sequence = mSequence;
    if (sequence) {
        canDispose = sequence->isDisposable();
        if (!canDispose) return canDispose;
        al::Sequence* sequence2 = mSequence;
        if (sequence2) delete sequence2;
        mSequence = NULL;
        al::recreateSequenceHeap();
    }
    s32 sequenceHeap = al::getSequenceHeap();
    if (sequenceHeap == 0) {
        prevHeap = 1;
    } else {
        prevHeap = (s32)sHeapMgr->setCurrentHeap((sead::Heap*)sequenceHeap);
    }
    const char* sequenceName = name.cstr();
    if (al::isEqualString(sequenceName, "ProductSequence")) {
        void* newSequence = operator new(0x194);
        if (newSequence) {
            new (newSequence) ProductSequence(sequenceName);
            if (newSequence) {
                vcall<void>(newSequence, 0xC, (s32)&name);
                mSequence = (al::Sequence*)newSequence;
                sead::Heap* heap3 = (sead::Heap*)prevHeap;
                if (prevHeap != 1) sHeapMgr->setCurrentHeap(heap3);
                canDispose = true;
                return canDispose;
            }
        }
    }
    sead::Heap* heap = (sead::Heap*)prevHeap;
    if (prevHeap != 1) sHeapMgr->setCurrentHeap(heap);
    return false;
}

void GameSystem::destroySdCardAccess()
{
    PhotoWriter* photoWriter = mPhotoWriter;
    if (photoWriter) {
        photoWriter->finalize();
        mPhotoWriter = NULL;
    }
}

void GameSystem::createProductSequence()
{
    s32 b138[69];
    func_0027B394((S_0027B394*)b138, (const char*)data_003A2984);
    func_0027B394((S_0027B394*)((s32)b138 + 0x4C), (const char*)data_003A2984);
    func_0027B394((S_0027B394*)((s32)b138 + 0x98), (const char*)data_003A2984);
    field<u8>(b138, 0xE8) = 0;
    field<s32>(b138, 0xE4) = 1;
    ((sead::BufferedSafeString*)b138)->copy("ProductSequence");
    tryCreateSequence(*(sead::SafeString*)b138);
}

void GameSystem::createSdCardAccess(bool isInit)
{
    PhotoWriter* photoWriter_ = new PhotoWriter();
    mPhotoWriter = photoWriter_;
    if (!isInit) return;
    (photoWriter_)->createThread();
}

void GameSystem::init()
{
    initNerve(&sGameSystemNrvRun, 0);
    al::setFileLoaderThreadPriority(cFileLoadPriorityBoot);
    SoundSystem* soundSystem = func_00268E58();
    soundSystem->init();
    soundSystem->setPlayerSoundMario();
    soundSystem->loadTables();
    soundSystem->requestStationedBanks();
    soundSystem->loadUserInfos();
    soundSystem->requestObjectSounds();
    createEffectSystem();
    mCourseList = new CourseList();
    mGameDataHolder = new GameDataHolder(mCourseList);
    mPlaySession = new PlaySession();
    al::LayoutAllocator* layoutAllocator = new al::LayoutAllocator(NULL);
    mLayoutAllocator = layoutAllocator;
    al::setLayoutAllocator(layoutAllocator, layoutAllocator);
    mFontHolder = new al::FontHolder();
    mLayoutSystem = new al::LayoutSystem();
    mMessageSystem = new al::MessageSystem();
    al::LayoutKit* layoutKit = new al::LayoutKit(mFontHolder);
    mLayoutKit = layoutKit;
    field<s32>(layoutKit, 0x14) = (s32)mLayoutSystem;
    mLayoutKit->createExecuteDirector(1);
    al::LayoutInitInfo layoutInitInfo;
    al::initLayoutInitInfo(&layoutInitInfo, mLayoutKit);
    mHomeNixSign = new HomeNixSign("HOME\203\173\203\136\203\223\213\326\216\176\203\101\203\103\203\122\203\223" /* HOMEボタン禁止アイコン */, "HomeNixSign", layoutInitInfo, NULL);
    mLayoutKit->createExecutorListTable();
    alProjectInterface::getSystemKit()->createMiiShader();
    alProjectInterface::getSystemKit()->createStreetPassSystem(0x540, "ObjectData/StreetPassConfig");
    al::createCategoryShader("\217\355\222\223" /* 常駐 */);
    al::createCategoryShader("\217\355\222\223[\203\215\201\133\203\112\203\211\203\103\203\131]" /* 常駐[ローカライズ] */);
    al::createPlayerShaderVariation(*(sead::SafeString*)"\203\175\203\212\203\111" /* マリオ */);
    mPlayerCharacter = new PlayerCharacter();
    soundSystem->initAfterResourceLoad();
    al::createSequenceHeap();
    createProductSequence();
    al::setFileLoaderThreadPriority(cFileLoadPriorityPlay);
    setDefaultClearColor();
}

void GameSystem::drawBottom()
{
    al::Sequence* sequence = mSequence;
    if (sequence) sequence->unk3();
    mLayoutKit->endInit();
    mLayoutKit->draw("\202\121\202\143\203\170\201\133\203\130\201\151\211\272\211\346\226\312\201\152" /* ２Ｄベース（下画面） */);
}

void GameSystem::drawMain()
{
    al::Sequence* sequence = mSequence;
    if (!sequence) return;
    sequence->unk1();
}

void GameSystem::drawSub()
{
    al::Sequence* sequence = mSequence;
    if (!sequence) return;
    sequence->unk2();
}

GameSystem::GameSystem()
{
    mSequence = NULL;
    mLayoutAllocator = NULL;
    mFontHolder = NULL;
    mLayoutKit = NULL;
    mLayoutSystem = NULL;
    mMessageSystem = NULL;
    mGameDataHolder = NULL;
    mPlaySession = NULL;
    mCourseList = NULL;
    mPlayerCharacter = NULL;
    mPhotoWriter = NULL;
    mHomeNixSign = NULL;
}

void Application::setClearColor(const sead::Color4f& color)
{
    f32 g = color.g;
    f32 b = color.b;
    f32 a = color.a;
    sead::Color4f* color4f = &mFramework->mCreateArg.mClearColor;
    color4f->r = color.r;
    color4f->g = g;
    color4f->b = b;
    color4f->a = a;
}

void createEffectSystem()
{
    Application* application = al::getApplication();
    application->mEffectDataTable = new al::EffectDataTable();
}

void GameDataFile::init(CourseList* courseList)
{
    s32 courseNum2;
    s32 worldNum2;
    mCourseList = courseList;
    s32 totalCourseNum = courseList->getTotalCourseNum();
    if (totalCourseNum > 0) {
        void* courses = allocFromHeap(totalCourseNum << 5, NULL, 4);
        if (courses) constructArray(courses, (void*)&construct<GameDataCourse>, 32, totalCourseNum);
        if (courses) {
            mCourses = (GameDataCourse*)courses;
            mCourseNum = totalCourseNum;
        }
    }
    s32 i = 0;
    s32 worldIndex = i;
    s32 worldNum = mCourseList->getWorldNum();
    if (worldNum > 0) {
        do {
            s32 j = 0;
            s32 courseNum = mCourseList->getCourseNum(worldIndex);
            if (courseNum > 0) {
                do {
                    const char* stageName = mCourseList->getStageName(worldIndex, j);
                    s32 serialIndex = mCourseList->calcSerialIndex(worldIndex, j);
                    ((u32)mCourseNum > (u32)i ? &mCourses[i] : mCourses)->mStageName = stageName;
                    CourseType courseType = mCourseList->getCourseType(serialIndex);
                    if (courseType == cCourseType_MysteryBox) {
                        MysteryBoxData* mysteryBox = new MysteryBoxData();
                        ((u32)mCourseNum > (u32)i ? &mCourses[i] : mCourses)->mMysteryBox = mysteryBox;
                    } else if (courseType == cCourseType_KinopioHousePresent) {
                        KinopioHousePresentData* presentData = new KinopioHousePresentData();
                        ((u32)mCourseNum > (u32)i ? &mCourses[i] : mCourses)->mKinopioHousePresent = presentData;
                    }
                    i++;
                    j++;
                    courseNum2 = mCourseList->getCourseNum(worldIndex);
                } while (courseNum2 > j);
            }
            worldIndex++;
            worldNum2 = mCourseList->getWorldNum();
        } while (worldNum2 > worldIndex);
    }
    clear();
}

GameDataCommon::GameDataCommon(CourseList* courseList)
{
    mFlags = NULL;
    mMetMiiList = NULL;
    field<s32>(this, 0x30) = 0;
    field<s32>(this, 0x34) = 0;
    mIsDateInitialized = false;
    mIsStreetPassSettingShown = false;
    mIsInTitle = false;
    mPresentBoxOpenNum = 0;
    mIsView3DBack = false;
    mFlags = new NamedFlags((const char**)data_003E2704, 3);
    mMetMiiList = new MetMiiList();
    void* courseRecordTable = operator new(0xC);
    if (courseRecordTable) {
        s32 stageCourseNum = courseList->mStageCourseNum;
        field<s32>(courseRecordTable, 0x0) = stageCourseNum;
        field<s32>(courseRecordTable, 0x4) = (s32)operator new[](stageCourseNum * 0x60);
        field<s32>(courseRecordTable, 0x8) = (s32)operator new[](stageCourseNum << 1);
        s32 recordNum = field<s32>(courseRecordTable, 0x0);
        __aeabi_memclr((void*)field<s32>(courseRecordTable, 0x4), recordNum * 0x60);
        __aeabi_memclr((void*)field<s32>(courseRecordTable, 0x8), field<s32>(courseRecordTable, 0x0) << 1);
    }
    mCourseRecords = (CourseRecordTable*)courseRecordTable;
    mIsDateInitialized = false;
    mIsStreetPassSettingShown = false;
    mIsInTitle = false;
    mPresentBoxOpenNum = 0;
    mIsView3DBack = false;
    mReserved[0] = 0;
    mReserved[1] = 0;
    mReserved[2] = 0;
    mReserved[3] = 0;
    mReserved[4] = 0;
    mReserved[5] = 0;
    mReserved[6] = 0;
    mReserved[7] = 0;
    mMetMiiList->clear();
    CourseRecordTable* courseRecords = mCourseRecords;
    s32 courseNum = courseRecords->mCourseNum;
    __aeabi_memclr(courseRecords->mMiis, courseNum * 0x60);
    __aeabi_memclr(courseRecords->mTimes, courseRecords->mCourseNum << 1);
    mFlags->clear();
}

GameDataHolder::GameDataHolder(CourseList* courseList)
{
    mCommonData = NULL;
    mFiles = NULL;
    mFileIndex = 0;
    mSaveDataAccessSequence = NULL;
    mCommonData = new GameDataCommon(courseList);
    void* files = operator new[](0x120);
    if (files) constructArray(files, (void*)&construct<GameDataFile>, 0x60, 3);
    mFiles = (GameDataFile*)files;
    for (s32 i = 0; i < 3; i++) {
        mFiles[i].init(courseList);
    }
}

MetMiiList::MetMiiList()
{
    field<s32>(this, 0x0) = 0;
    field<s32>(this, 0x4) = 0;
    mNewNum = 0;
    field<s32>(this, 0x0) = 0;
    field<s32>(this, 0x4) = 0;
    __aeabi_memclr((void*)mMetCounts, 0x180);
    __aeabi_memclr((void*)mCreateIDs, 0x500);
}

void SoundSystem::setPlayerSoundMario()
{
    mAudioPlayer->mLoadSoundFunc = (void*)&rp::loadSoundMario;
    mSoundDirector->mPlayerSoundReplacer = &sPlayerSoundReplacer;
    field<s32>(mResourceLoader, 0x18) = (s32)&sPlayerSoundReplacer;
}

void SoundSystem::initAfterResourceLoad()
{
    nngxSetInternalDriverPrioMode(1);
    void* p = operator new(4);
    if (p) func_001B9964((C_003D72CC*)p);
    mBgmPlayer = new al::BgmPlayer();
    MicLevelInput* micInput = new MicLevelInput();
    mMicInput = micInput;
    ((al::MicInput*)micInput)->init();
    mMicInput->start();
    HeadphoneFilter* headphoneFilter_ = new HeadphoneFilter();
    mHeadphoneFilter = headphoneFilter_;
    (headphoneFilter_)->init(mAudioPlayer->mAudioPlayer);
    mMasterVolume->reset();
    mAudioPlayer->mLoadSoundFunc = (void*)&rp::loadSoundMario;
    mSoundDirector->mPlayerSoundReplacer = &sPlayerSoundReplacer;
    field<s32>(mResourceLoader, 0x18) = (s32)&sPlayerSoundReplacer;
    mResourceLoader->loadStationed(mDataBase);
    al::SoundResourceLoader* resourceLoader = mResourceLoader;
    al::SoundUserInfo* soundUserInfo = mDataBaseHolder->findUserInfo("Player");
    soundUserInfo->loadSounds(resourceLoader, NULL);
    soundUserInfo->loadSounds(resourceLoader, "Normal");
    soundUserInfo->loadSounds(resourceLoader, "Mini");
    mIsInitialized = true;
}

void SoundSystem::loadUserInfos()
{
    mDataBase->loadUserInfos(cSoundDataPath);
}

void SoundSystem::loadTables()
{
    mDataBase->loadTables(cSoundDataPath);
}

void SoundSystem::requestStationedBanks()
{
    mDataBase->requestBankList("\217\355\222\223" /* 常駐 */);
}

void SoundSystem::requestObjectSounds()
{
    mDataBase->requestObjects();
    al::SoundUserInfo* soundUserInfo = mDataBaseHolder->findUserInfo("Player");
    soundUserInfo->requestSounds(NULL);
    soundUserInfo->requestSounds("Normal");
    soundUserInfo->requestSounds("Mini");
}

void CourseList::init(al::Resource* resource)
{
    void* table;
    void* p = operator new(8);
    if (!p) {
        table = NULL;
    } else {
        table = p;
        al::ByamlIter byamlIter(resource->getByml("CourseList"));
        field<s32>(table, 0x0) = 0;
        field<s32>(table, 0x4) = 0;
        al::ByamlIter byamlIter3;
        if (byamlIter.tryGetIterByKey(&byamlIter3, "Worlds")) {
            s32 size = byamlIter3.getSize();
            field<s32>(table, 0x4) = size;
            if (size != 0) {
                field<s32>(table, 0x0) = (s32)operator new[](size << 2);
                for (s32 i = 0; field<s32>(table, 0x4) > i; i++) {
                    al::ByamlIter byamlIter2;
                    if (!byamlIter3.tryGetIterByIndex(&byamlIter2, i)) {
                        field<s32>(field<s32>(table, 0x0), i * 4) = 0;
                    } else {
                        field<s32>(field<s32>(table, 0x0), i * 4) = (s32)new WorldEntry(byamlIter2);
                    }
                }
            }
        }
    }
    s32 j = 0;
    mWorldTable = (WorldTable*)table;
    mStageCourseNum = 0;
    for (;;) {
        WorldTable* worldTable = mWorldTable;
        if (worldTable->mWorldNum <= j) break;
        WorldEntry* worlds = worldTable->mWorlds[j];
        for (s32 k = 0; worlds->mCourseNum > k; k++) {
            if (isCourseTypeStage(worlds->mCourses[k]->mType)) mStageCourseNum++;
        }
        j++;
    }
}

CourseList::CourseList()
{
    mWorldTable = NULL;
    init(al::findOrCreateResource("ObjectData/GameSystemDataTable"));
}

KinopioHousePresentData::KinopioHousePresentData()
{
    mIsEmpty = false;
    field<s32>(this, 0x8) = 0;
    field<s32>(this, 0xC) = 0;
    mMii = NULL;
    mMetCount = 0;
    mHasPresent = false;
    mIsRefilled = false;
    mMetMiiIndex = 0;
    mIsTaken = false;
    void* mii = operator new(0x60);
    mMii = (cfl::StoreData*)mii;
    mIsEmpty = true;
    field<s32>(this, 0x8) = 0;
    field<s32>(this, 0xC) = 0;
    __aeabi_memclr(mii, 0x60);
    mMetCount = 0;
    mHasPresent = false;
    mIsRefilled = false;
    mMetMiiIndex = 0;
    mIsTaken = false;
}

PlaySession::PlaySession()
{
    mCoinNum = 0;
    mPowerUp = 0;
    mStockItem = 0;
    mCheckpointIndex = 0;
    mTimeLeft = 0;
    mElapsedTime = 0;
    mDemoStageName = NULL;
    mCourseIndex = -1;
    mMissNum = 0;
    mFlags = NULL;
    mMysteryBox = NULL;
    mKinopioHousePresent = NULL;
    mFlags = new NamedFlags((const char**)data_003E2AB8, 2);
    clear();
}

void HeadphoneFilter::init(sead::AudioPlayer* player)
{
    mAudioPlayer = player;
    mIsHeadphone = nn::snd::getHeadphoneStatus();
    for (s32 i = 64; i < 0x58; i++) {
        if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
        sHardwareManager.setBiquadFilterCallback(i, (void*)&sHeadphoneBiquadFilterCallback);
    }
    s32 playerCount = mAudioPlayer->nw::snd::SoundArchivePlayer::mSoundPlayerCount;
    mPlayerNum = playerCount;
    mIsFiltered = (bool*)operator new[](playerCount);
    for (s32 j = 0; mPlayerNum > j; j++) {
        sead::SoundPlayerHandle soundPlayerHandle;
        mAudioPlayer->getPlayerHandle(&soundPlayerHandle, j);
        bool* isFiltered = mIsFiltered;
        if (soundPlayerHandle.mPlayerId - 0xC != 0x4000002) {
            isFiltered[j] = true;
        } else {
            isFiltered[j] = false;
        }
    }
    apply(nn::snd::getHeadphoneStatus());
}

HeadphoneFilter::HeadphoneFilter()
{
    mAudioPlayer = NULL;
    mIsHeadphone = false;
    mIsFiltered = NULL;
    mPlayerNum = 0;
}

void setDefaultClearColor()
{
    al::getApplication()->setClearColor(cDefaultClearColor);
}

PlayerCharacter::PlayerCharacter()
{
    mIsLuigi = false;
}

void MasterVolume::reset()
{
    s32 i = 0;
    if (mFaders.mPtrNum > 0) {
        do {
            VolumeFader* fader = mFaders.unsafeAt(i);
            i++;
            fader->mVolume = 1.0f;
            fader->mTargetVolume = 1.0f;
            fader->mStep = -1;
            fader->mRestoreVolume = 0.0f;
            fader->mRestoreStep = -1;
            fader->mHoldFrame = -1;
        } while (mFaders.mPtrNum > i);
    }
    f32 baseVolume = mBaseVolume;
    if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
    sHardwareManager.setMasterVolume(0, baseVolume);
    mVolume = baseVolume;
}

void MasterVolume::startFadeIn(s32 index, s32 step)
{
    VolumeFader* fader = mFaders.unsafeAt(index);
    fader->mTargetVolume = 1.0f;
    fader->mStep = step;
}

// Unlike fadeOut, starts again with every call.
void MasterVolume::startFadeOut(s32 index, s32 step)
{
    VolumeFader* fader = mFaders.unsafeAt(index);
    fader->mTargetVolume = 0.0f;
    fader->mStep = step;
}

void func_001B9964(C_003D72CC* a0)
{
    new (a0) C_003D72CC();
    field<s32>(a0, 0x0) = (s32)data_003D1214;
}

void al::clearFileLoaderEntries()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mFileLoader->clearEntries();
}

void al::FileLoader::clearEntries()
{
    mArchiveEntries->clear();
    mSoundItemEntries->clear();
    mIsRequested = false;
}

void al::setFileLoaderThreadPriority(s32 priority)
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    sead::DelegateThread* thread = systemKit->mFileLoader->mThread->mThread;
    thread->setPriority(priority);
}

void al::requestPreLoadFiles(const al::ByamlIter& list, sead::Heap* heap)
{
    al::SeadAudioPlayer* seadAudioPlayer = al::getSeadAudioPlayer();
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mFileLoader->requestPreLoadFiles(list, heap, seadAudioPlayer);
}

void al::FileLoader::requestPreLoadFiles(const al::ByamlIter& list, sead::Heap* heap, al::SeadAudioPlayer* player)
{
    const char* name;
    const char* type;
    const char* b3c;
    al::ArchiveEntry* archiveEntry;
    al::FileLoaderThread* thread;
    if (!mIsRequested) {
        s32 i = 0;
        if (((al::ByamlIter&)list).getSize() > 0) {
            do {
                al::ByamlIter byamlIter;
                ((al::ByamlIter&)list).tryGetIterByIndex(&byamlIter, i);
                byamlIter.tryGetStringByKey(&type, "Type");
                if (!al::isEqualString(type, "SoundItem")) {
                    if (!al::isEqualString(type, "Archive")) goto L59;
                    byamlIter.tryGetStringByKey(&b3c, "Path");
                    s32 v10 = (s32)b3c;
                    if (mArchiveEntries->find((const char*)v10)) goto L59;
                    archiveEntry = mArchiveEntries->add((const char*)v10, heap, mFileDevice);
                    thread = mThread;
                } else {
                    byamlIter.tryGetStringByKey(&name, "Name");
                    s32 itemId = al::getSoundItemId(name);
                    if (itemId == cInvalidSoundId || mSoundItemEntries->find(itemId)) goto L59;
                    archiveEntry = (al::ArchiveEntry*)mSoundItemEntries->add(itemId, -1, player);
                    thread = mThread;
                }
                thread->request(archiveEntry);
            L59:;
                i++;
            } while (((al::ByamlIter&)list).getSize() > i);
        }
        mIsRequested = true;
    }
}

bool al::FileLoader::requestLoadArchive(const sead::SafeString& path, sead::Heap* heap, sead::FileDevice* device)
{
    s32 isRequested;
    al::ArchiveEntry* archiveEntry = mArchiveEntries->find(path);
    if (archiveEntry) {
        isRequested = 0;
    } else {
        sead::FileDevice* fileDevice = device;
        if (!fileDevice) fileDevice = mFileDevice;
        al::ArchiveEntry* archiveEntry2 = mArchiveEntries->add(path, heap, fileDevice);
        mThread->request(archiveEntry2);
        isRequested = 1;
    }
    return isRequested;
}

void al::requestLoadSoundItem(s32 itemId)
{
    al::SeadAudioPlayer* seadAudioPlayer = al::getSeadAudioPlayer();
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mFileLoader->requestLoadSoundItem(itemId, seadAudioPlayer);
}

bool al::FileLoader::requestLoadSoundItem(s32 itemId, al::SeadAudioPlayer* player)
{
    s32 isRequested;
    if (mSoundItemEntries->find(itemId)) {
        isRequested = 0;
    } else {
        al::SoundItemEntry* soundItemEntry = mSoundItemEntries->add(itemId, -1, player);
        mThread->request(soundItemEntry);
        isRequested = 1;
    }
    return isRequested;
}

al::FontHolder::FontHolder()
{
    nw::font::ResFont* resFont;
    mFonts = NULL;
    mResource = NULL;
    sead::FormatFixedSafeString<128> string2;
    al::makeLocalizedArchivePath(&string2, "LayoutData/Font");
    mResource = al::findOrCreateResource(string2);
    void* fontList = operator new(0xC);
    if (fontList) {
        field<s32>(fontList, 0x4) = (s32)((u8*)fontList + 0x4);
        field<s32>(fontList, 0x0) = 0;
        field<s32>(fontList, 0x8) = (s32)((u8*)fontList + 0x4);
    }
    mFonts = (nw::ut::internal::LinkListImpl*)fontList;
    s32 entryNum = mResource->getEntryNum("/");
    for (s32 i = 0; (u32)i < (u32)entryNum; i++) {
        sead::FormatFixedSafeString<128> string;
        mResource->getEntryName(&string, "/", i);
        resFont = new nw::font::ResFont();
        (resFont)->setResource((nw::ut::BinaryFileHeader*)mResource->getFile(string.cstr()));
        (resFont)->setDrawBuffer(sead::allocFromCurrentHeap(nw::font::ResFont::getDrawBufferSize((nw::ut::BinaryFileHeader*)mResource->getFile(string.cstr())), 4));
        const char* fontName = string.cstr();
        nw::lyt::registerFont(mFonts, fontName, resFont, false);
    }
}

void al::MemorySystem::createSequenceHeap()
{
    mSequenceHeap = create(0, "SequenceHeap", NULL, 1, false);
}

void al::MemorySystem::freeAllSequenceHeap()
{
    sead::Heap* sequenceHeap = mSequenceHeap;
    vcall<void>(sequenceHeap, 0x24);
}

void al::ArchiveEntryList::clear()
{
    for (s32 i = 0; mEntryNum > i; i++) {
        ((u32)mMaxEntryNum > (u32)i ? &mEntries[i] : NULL)->clear();
    }
    mEntryNum = 0;
}

void al::MessageHolder::init(const char* archivePath, const char* name)
{
    al::Resource* resource = al::findOrCreateResource(sead::SafeString(archivePath));
    sead::FormatFixedSafeString<128> string("%s.msbt", name);
    void* file = resource->getFile(string);
    mMessageSet->init(file, NULL);
}

al::MessageSystem::MessageSystem()
{
    const char* path;
    mProject = NULL;
    mSystemMessages.mRoot = NULL;
    mSystemMessages.mFreeNodes = NULL;
    mSystemMessages.mWork = NULL;
    mSystemMessages.mNodeNum = 0;
    mSystemMessages.mMaxNodeNum = 0;
    mLayoutMessages.mRoot = NULL;
    mLayoutMessages.mFreeNodes = NULL;
    mLayoutMessages.mWork = NULL;
    mLayoutMessages.mNodeNum = 0;
    mLayoutMessages.mMaxNodeNum = 0;
    al::MessageProject* messageProject = new al::MessageProject();
    mProject = messageProject;
    (messageProject)->load();
    s32 contentNum = mProject->mContentNum;
    if (contentNum > 0) {
        void* systemNodes = allocFromHeap(contentNum * 0x44, NULL, 4);
        if (systemNodes) {
            mSystemMessages.mMaxNodeNum = contentNum;
            mSystemMessages.mFreeNodes = (sead::StrTreeMapNode*)systemNodes;
            if (contentNum - 1 > 0) {
                s32 v6 = 0;
                s32 systemNodeRest = contentNum - 1;
                do {
                    systemNodeRest--;
                    field<s32>(systemNodes, v6 * 4) = (s32)((u8*)systemNodes + v6 * 4 + 0x44);
                    v6 += 0x11;
                } while (systemNodeRest != 0);
            }
            field<s32>(systemNodes, contentNum * 68 - 0x44) = 0;
            mSystemMessages.mWork = systemNodes;
        }
    }
    if (contentNum > 0) {
        void* layoutNodes = allocFromHeap(contentNum * 0x44, NULL, 4);
        if (layoutNodes) {
            mLayoutMessages.mMaxNodeNum = contentNum;
            mLayoutMessages.mFreeNodes = (sead::StrTreeMapNode*)layoutNodes;
            if (contentNum - 1 > 0) {
                s32 v9 = 0;
                s32 layoutNodeRest = contentNum - 1;
                do {
                    layoutNodeRest--;
                    field<s32>(layoutNodes, v9 * 4) = (s32)((u8*)layoutNodes + v9 * 4 + 0x44);
                    v9 += 0x11;
                } while (layoutNodeRest != 0);
            }
            field<s32>(layoutNodes, contentNum * 68 - 0x44) = 0;
            mLayoutMessages.mWork = layoutNodes;
        }
    }
    for (s32 i = 0; i < contentNum; i++) {
        al::MessageProject* project = mProject;
        s32 contentIndex = i;
        if ((u32)project->mContentNum <= (u32)contentIndex) {
            path = NULL;
        } else {
            path = LMS_GetContentPath(project->mBinary, contentIndex);
        }
        if (!tryAddMessageHolder(&mSystemMessages, path, "SystemMessage", "SystemMessage*")) tryAddMessageHolder(&mLayoutMessages, path, "LayoutMessage", "LayoutMessage*");
    }
}

void al::SoundBankList::allocItems(s32 num)
{
    mItemIds = (s32*)operator new[](num << 2);
    mItemNum = num;
}

void al::SoundItemEntryList::clear()
{
    for (s32 i = 0; mEntryNum > i; i++) {
        ((u32)mMaxEntryNum > (u32)i ? &mEntries[i] : NULL)->clear();
    }
    mEntryNum = 0;
}

s32 al::getSequenceHeap()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    return (s32)systemKit->mMemorySystem->mSequenceHeap;
}

void al::MicInput::start()
{
    mIsStopFailed = false;
    mIsSampling = true;
    s32 startResult = nn::mic::StartSampling(3, 3, 0, mSampleNum << 1, true);
    if ((startResult & (s32)0x80000000) < 0) {
        if (startResult != (s32)(s32)0xC9408C01 && (s32)((u32)startResult >> 0x1F) != 0) {
            nn::dbg::callResultPanicHandler(startResult, (const char*)data_003A2A94, 0, (const char*)data_003A2A94);
            nn::dbg::Break(0);
        }
        mIsStartFailed = true;
        return;
    }
    mIsStartFailed = false;
    s32 addressResult = nn::mic::GetLastSamplingAddress(&mCurrentAddress);
    if ((s32)((u32)addressResult >> 0x1F) != 0) {
        nn::dbg::callResultPanicHandler(addressResult, (const char*)data_003A2A94, 0, (const char*)data_003A2A94);
        nn::dbg::Break(0);
    }
    mPrevAddress = mCurrentAddress;
}

void al::MicInput::init()
{
    s32 gain[1];
    s32 bufferSize;
    s32 initResult = nn::mic::Initialize();
    if ((s32)((u32)initResult >> 0x1F) != 0) {
        nn::dbg::callResultPanicHandler(initResult, "", 0, "");
        nn::dbg::Break(0);
    }
    s32 setBufferResult = nn::mic::SetBuffer(mBuffer, mBufferSize);
    if ((s32)((u32)setBufferResult >> 0x1F) != 0) {
        nn::dbg::callResultPanicHandler(setBufferResult, "", 0, "");
        nn::dbg::Break(0);
    }
    s32 getSizeResult = nn::mic::GetSamplingBufferSize(&bufferSize);
    if ((s32)((u32)getSizeResult >> 0x1F) != 0) {
        nn::dbg::callResultPanicHandler(getSizeResult, "", 0, "");
        nn::dbg::Break(0);
    }
    mSampleNum = (u32)bufferSize >> 1;
    s32 getGainResult = nn::mic::GetAmpGain(&mPrevAmpGain);
    if ((s32)((u32)getGainResult >> 0x1F) != 0) {
        nn::dbg::callResultPanicHandler(getGainResult, "", 0, "");
        nn::dbg::Break(0);
    }
    s32 setGainResult = nn::mic::SetAmpGain(0x37);
    if ((s32)((u32)setGainResult >> 0x1F) != 0) {
        nn::dbg::callResultPanicHandler(setGainResult, "", 0, "");
        nn::dbg::Break(0);
    }
    s32 ampResult = nn::mic::SetAmp(true);
    if ((s32)((u32)ampResult >> 0x1F) != 0) {
        nn::dbg::callResultPanicHandler(ampResult, "", 0, "");
        nn::dbg::Break(0);
    }
    s32 clampResult = nn::mic::SetClamp(true);
    if ((s32)((u32)clampResult >> 0x1F) != 0) {
        nn::dbg::callResultPanicHandler(clampResult, "", 0, "");
        nn::dbg::Break(0);
    }
    field<u8>(gain, 0x0) = 0;
    nn::mic::GetAmpGain((u8*)gain);
    nn::mic::GetBottomNoiseRange(&mNoiseMax, &mNoiseMin, 3, field<u8>(gain, 0x0));
}

void al::LayoutSystem::loadShaders()
{
    s32 b11c[61];
    field<s32>(b11c, 0xD8) = (s32)mGraphicsResource;
    field<s32>(b11c, 0xDC) = (s32)al::findOrCreateResource("LayoutData/shaders");
    s32 i = 0;
    const char16* resourcePath = ((nw::lyt::GraphicsResource*)field<s32>(b11c, 0xD8))->getResourcePath(0);
    if (resourcePath) {
        field<s32>(b11c, 0xE0) = (s32)data_003DA00C;
        do {
            field<s32>(b11c, 0x4) = (s32)b11c + 0xC;
            field<s32>(b11c, 0x8) = 64;
            field<u8>(b11c, 0x4B) = 0;
            field<s32>(b11c, 0x54) = 64;
            s32 v2 = field<s32>(b11c, 0xE0);
            field<u8>(b11c, 0xC) = 0;
            field<u16>(b11c, 0xD6) = 0;
            field<s32>(b11c, 0x0) = (s32)data_003D9D0C;
            field<u16>(b11c, 0x58) = 0;
            field<s32>(b11c, 0x4C) = v2;
            field<s32>(b11c, 0xE8) = (s32)resourcePath;
            field<s32>(b11c, 0x50) = (s32)b11c + 0x58;
            field<s32>(b11c, 0xE4) = (s32)data_003D9C60;
            ((al::BufferedWideString*)((s32)b11c + 0x4C))->copyBaseName(*(sead::SafeString*)((s32)b11c + 0xE4));
            s32 v5 = ((sead::WSafeString*)((s32)b11c + 0x4C))->calcLength();
            s32 v6 = field<s32>(b11c, 0x8);
            s32 v7 = field<s32>(b11c, 0x4);
            if (v6 <= v5) v5 = v6 - 1;
            const char* srcLetters = ((sead::SafeString*)((s32)b11c + 0x4C))->cstr();
            if (v5 > 0) {
                const char* src = &srcLetters[-2];
                s32 dst = v7 - 1;
                if ((v5 & 1) != 0) {
                    u16 v9 = field<u16>(src, 0x2);
                    src = &src[2];
                    field<u8>(dst, 0x1) = v9;
                    dst++;
                }
                s32 pairNum = v5 >> 1;
                if (pairNum != 0) {
                    do {
                        pairNum--;
                        field<u8>(dst, 0x1) = field<u16>(src, 0x2);
                        u16 v11 = field<u16>(src, 0x4);
                        src = &src[4];
                        field<u8>(dst, 0x2) = v11;
                        dst += 2;
                    } while (pairNum != 0);
                }
            }
            field<u8>(v7, v5) = 0;
            u32 fileSize_ = ((al::Resource*)field<s32>(b11c, 0xDC))->getFileSize(*(sead::SafeString*)b11c);
            void* file = ((al::Resource*)field<s32>(b11c, 0xDC))->getFile(*(sead::SafeString*)b11c);
            ((nw::lyt::GraphicsResource*)field<s32>(b11c, 0xD8))->setResource(i, file, fileSize_, false);
            i++;
            resourcePath = ((nw::lyt::GraphicsResource*)field<s32>(b11c, 0xD8))->getResourcePath(i);
        } while (resourcePath);
    }
    ((nw::lyt::GraphicsResource*)field<s32>(b11c, 0xD8))->finishSetup();
    mDrawInfo->mGraphicsResource = mGraphicsResource;
    mDrawer->init(mGraphicsResource, NULL);
}

al::LayoutSystem::LayoutSystem()
{
    sead::Matrix34f matrix;
    sead::Matrix44f matrix44f;
    f32 m;
    unk0 = (s32)data_003D67D0;
    mGraphicsResource = new nw::lyt::GraphicsResource();
    mDrawInfo = new nw::lyt::DrawInfo();
    mDrawer = new nw::lyt::Drawer();
    mUpperCamera = new al::LayoutStereoCamera();
    mWorldCamera = new al::LayoutStereoCamera();
    if ((sIdentityMtx44Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx44Guard)) {
        sIdentityMtx44.m[0] = 1.0f;
        sIdentityMtx44.m[1] = 0.0f;
        sIdentityMtx44.m[2] = 0.0f;
        sIdentityMtx44.m[3] = 0.0f;
        sIdentityMtx44.m[4] = 0.0f;
        sIdentityMtx44.m[5] = 1.0f;
        sIdentityMtx44.m[6] = 0.0f;
        sIdentityMtx44.m[7] = 0.0f;
        sIdentityMtx44.m[8] = 0.0f;
        sIdentityMtx44.m[9] = 0.0f;
        sIdentityMtx44.m[10] = 1.0f;
        sIdentityMtx44.m[11] = 0.0f;
        sIdentityMtx44.m[12] = 0.0f;
        sIdentityMtx44.m[13] = 0.0f;
        sIdentityMtx44.m[14] = 0.0f;
        sIdentityMtx44.m[15] = 1.0f;
    }
    nn::math::MTX44Copy(&mProjection, &sIdentityMtx44);
    mProjection.m[1] = 0.0f;
    mProjection.m[2] = 0.0f;
    mProjection.m[4] = 0.0f;
    mProjection.m[6] = 0.0f;
    mProjection.m[8] = 0.0f;
    mProjection.m[9] = 0.0f;
    mProjection.m[12] = 0.0f;
    mProjection.m[13] = 0.0f;
    mProjection.m[14] = 0.0f;
    mProjection.m[0] = 0.00625f;
    mProjection.m[5] = 0.008333334f;
    mProjection.m[10] = 0.002f;
    mProjection.m[11] = 0.0f;
    mProjection.m[15] = 1.0f;
    mProjection.m[3] = -(0.0f * 0.003125f);
    mProjection.m[7] = -(0.0f * 0.004166667f);
    f32 x42 = -mProjection.m[3];
    m = mProjection.m[4];
    f32 m2 = mProjection.m[5];
    f32 m3 = mProjection.m[7];
    mProjection.m[4] = -0.00625f;
    mProjection.m[7] = x42;
    mProjection.m[3] = m3;
    mProjection.m[5] = -0.0f;
    mProjection.m[6] = -0.0f;
    mProjection.m[0] = m;
    mProjection.m[1] = m2;
    matrix.m[0][0] = 1.0f;
    matrix.m[0][1] = 0.0f;
    matrix.m[0][2] = 0.0f;
    matrix.m[1][0] = 0.0f;
    matrix.m[1][1] = 1.0f;
    matrix.m[1][2] = 0.0f;
    matrix.m[2][0] = 0.0f;
    matrix.m[0][3] = -0.0f;
    matrix.m[1][3] = -0.0f;
    matrix.m[2][3] = -10.0f;
    matrix.m[2][1] = 0.0f;
    matrix.m[2][2] = 1.0f;
    nn::math::MTX34Copy((sead::Matrix34f*)&matrix44f, &matrix);
    matrix44f.m[14] = 0.0f;
    matrix44f.m[13] = 0.0f;
    matrix44f.m[12] = 0.0f;
    matrix44f.m[15] = 1.0f;
    nn::math::MTX44Mult(&mProjection, &mProjection, &matrix44f);
    loadShaders();
}

void al::MessageProject::load()
{
    init(al::findOrCreateResource("LocalizedData/Common/ProjectData")->getFile("ProjectData.msbp"), NULL);
}

al::SoundBankListTable::SoundBankListTable(s32 num)
{
    mLists = NULL;
    mNum = 0;
    void* lists = operator new[](num * 0xC);
    if (lists) constructArray(lists, (void*)&construct<al::SoundBankList>, 0xC, num);
    mLists = (al::SoundBankList*)lists;
    mNum = num;
}

void al::SoundPlayInfo::clear()
{
    mSoundId = cInvalidSoundId;
    mStartFrame = 0.0f;
    mEndFrame = -1.0f;
    mIsLevel = false;
    mIsOneTime = false;
    mEmitterName = NULL;
}

al::SoundPlayInfo::SoundPlayInfo()
{
    unk0 = (s32)data_003D69D8;
    mSoundId = cInvalidSoundId;
    mStartFrame = 0.0f;
    mEndFrame = -1.0f;
    mIsLevel = false;
    mIsOneTime = false;
    mEmitterName = NULL;
    mProperty = NULL;
}

static const char16 cSlash[] = {'/', 0};

void al::BufferedWideString::copyBaseName(const sead::SafeString& path)
{
    s32 b70[19];
    s32 v9;
    field<s32>(b70, 0x8) = ((sead::WSafeString*)&path)->calcLength() + 1;
    field<s32>(b70, 0x4) = (s32)&path;
    field<s32>(b70, 0x0) = (s32)data_003D9C50;
    field<s32>(b70, 0xC) = (s32)data_003D9C60;
    field<s32>(b70, 0x10) = (s32)cSlash;
    s32 v = field<s32>(b70, 0x8);
    s32 v2 = ((sead::WSafeString*)field<s32>(b70, 0x4))->calcLength();
    if (v != 0) {
        if (v == 1) {
            field<s32>(b70, 0x8) = 0;
        } else if (v >= 0 && v2 + 1 >= v) {
            s32 v3 = v - 2;
            do {
                s32 v4 = field<s32>(field<s32>(b70, 0x4), 0x4) + (v3 << 1);
                if (field<u16>(v4, 0x0) == 0 || ((sead::WSafeString*)((s32)b70 + 0xC))->include(field<u16>(v4, 0x0))) break;
                v3--;
            } while ((u32)(v3 + 1) >= 1);
            field<s32>(b70, 0x8) = v3 + 1;
        }
    }
    s32 v5 = field<s32>(b70, 0x4);
    field<s32>(b70, 0x24) = (s32)data_003D9C50;
    field<s32>(b70, 0x28) = v5;
    field<s32>(b70, 0x2C) = field<s32>(b70, 0x8);
    field<s32>(b70, 0x30) = (s32)data_003D9C60;
    sead::WSafeString* wSafeString = (sead::WSafeString*)field<s32>(b70, 0x28);
    s32 v6 = field<s32>(b70, 0x2C);
    field<s32>(b70, 0x34) = field<s32>(b70, 0x10);
    s32 v7 = wSafeString->calcLength();
    if (v6 >= 0 && v7 >= v6) {
        for (;;) {
            s32 v8 = field<s32>(field<s32>(b70, 0x28), 0x4) + (v6 << 1);
            if (field<u16>(v8, 0x0) == 0 || ((sead::WSafeString*)((s32)b70 + 0x30))->include(field<u16>(v8, 0x0))) break;
            v6++;
        }
        v9 = v6 + 1;
        field<s32>(b70, 0x2C) = v9;
    } else {
        v9 = field<s32>(b70, 0x2C);
    }
    s32 v10 = field<s32>(b70, 0x8);
    sead::WSafeString* wSafeString2 = (sead::WSafeString*)field<s32>(b70, 0x4);
    s32 v11 = v9 - v10 - 1;
    const char16* stringTop = (const char16*)wSafeString2->calcLength();
    const char16* p = (const char16*)v10;
    s32 v12 = 0;
    if ((s32)p >= v12) {
        p = stringTop;
        v12 = v10;
        if ((s32)p >= v12) stringTop = wSafeString2->mStringTop;
    }
    field<s32>(b70, 0x38) = (s32)data_003D9C60;
    field<s32>(b70, 0x3C) = (s32)((s32)p < v12 ? sEmptyWideString.mStringTop : &stringTop[v10]);
    ((sead::WBufferedSafeString*)this)->copy(*(sead::WSafeString*)((s32)b70 + 0x38), v11);
}

void al::MiiShader::createProgram()
{
    if (mProgram == 0x500) {
        mProgram = glCreateProgram();
        mVertexShader = glCreateShader(0x8B31);
        glShaderBinary(1, &mVertexShader, 0x6000, (void*)data_003E2B50, 0x2B4);
        glAttachShader(mProgram, mVertexShader);
        glAttachShader(mProgram, -1);
        glBindAttribLocation(mProgram, 0, "aPosition");
        glBindAttribLocation(mProgram, 1, "aNormal");
        glBindAttribLocation(mProgram, 2, "aTexCoord");
        glLinkProgram(mProgram);
        glUseProgram(mProgram);
    }
    glGenTextures(1, &mSpecularTexture);
    glBindTexture(0x6610, mSpecularTexture);
    glTexImage1D(0x6610, 0, 0x6605, 0x200, 0, 0x6605, 0x1406, (void*)mSpecularTable);
    s32 texCoord = glGetAttribLocation(mProgram, "aTexCoord");
    s32 normal = glGetAttribLocation(mProgram, "aNormal");
    s32 v30 = glGetAttribLocation(mProgram, "aPosition");
    s32 texMtx = glGetUniformLocation(mProgram, "uTexMtx");
    s32 nrmMtx = glGetUniformLocation(mProgram, "uNrmMtx");
    s32 posMtx = glGetUniformLocation(mProgram, "uPosMtx");
    s32 projMtx = glGetUniformLocation(mProgram, "uProjMtx");
    cfl::setShader(mProgram, projMtx, posMtx, nrmMtx, texMtx, 0, v30, normal, texCoord, 0x84C0);
}

void al::MiiShader::use()
{
    glEnable(0xB71);
    glDepthFunc(0x201);
    glFrontFace(0x901);
    s32 program = mProgram;
    if (program == 0x500) return;
    glUseProgram(program);
    glBindTexture(0x6610, mSpecularTexture);
    glTexImage1D(0x6610, 0, 0x6605, 0x200, 0, 0x6605, 0x1406, (void*)mSpecularTable);
    s32 texCoord = glGetAttribLocation(mProgram, "aTexCoord");
    s32 normal = glGetAttribLocation(mProgram, "aNormal");
    s32 position = glGetAttribLocation(mProgram, "aPosition");
    s32 texMtx = glGetUniformLocation(mProgram, "uTexMtx");
    s32 nrmMtx = glGetUniformLocation(mProgram, "uNrmMtx");
    s32 posMtx = glGetUniformLocation(mProgram, "uPosMtx");
    s32 projMtx = glGetUniformLocation(mProgram, "uProjMtx");
    cfl::setShader(mProgram, projMtx, posMtx, nrmMtx, texMtx, 0, position, normal, texCoord, 0x84C0);
    glUniform4f(glGetUniformLocation(mProgram, "dmp_FragmentMaterial.emission"), 0.0f, 0.0f, 0.0f, 1.0f);
    glUniform4f(glGetUniformLocation(mProgram, "dmp_FragmentMaterial.ambient"), 0.0f, 0.0f, 0.0f, 1.0f);
    glUniform4f(glGetUniformLocation(mProgram, "dmp_FragmentMaterial.diffuse"), 1.0f, 1.0f, 1.0f, 1.0f);
    glUniform4f(glGetUniformLocation(mProgram, "dmp_FragmentMaterial.specular0"), 1.0f, 1.0f, 1.0f, 1.0f);
    glUniform4f(glGetUniformLocation(mProgram, "dmp_FragmentMaterial.specular1"), 0.0f, 0.0f, 0.0f, 1.0f);
    glUniform1i(glGetUniformLocation(mProgram, "dmp_FragmentMaterial.samplerD0"), 0);
    glUniform1i(glGetUniformLocation(mProgram, "dmp_LightEnv.config"), 0x62B0);
    glUniform1i(glGetUniformLocation(mProgram, "dmp_LightEnv.clampHighlights"), 0);
    glUniform1i(glGetUniformLocation(mProgram, "dmp_LightEnv.lutEnabledD0"), 1);
    glUniform1i(glGetUniformLocation(mProgram, "dmp_LightEnv.absLutInputD0"), 1);
    glUniform1i(glGetUniformLocation(mProgram, "dmp_LightEnv.lutInputD0"), 0x62A0);
    glUniform1f(glGetUniformLocation(mProgram, "dmp_LightEnv.lutScaleD0"), 1.0f);
    glUniform1i(glGetUniformLocation(mProgram, "dmp_FragmentLighting.enabled"), 1);
    glUniform1i(glGetUniformLocation(mProgram, "dmp_FragmentLightSource[0].enabled"), 1);
    glUniform4f(glGetUniformLocation(mProgram, "dmp_FragmentLightSource[0].ambient"), 0.0f, 0.0f, 0.0f, 1.0f);
    glUniform4f(glGetUniformLocation(mProgram, "dmp_FragmentLightSource[0].diffuse"), 1.0f, 1.0f, 1.0f, 1.0f);
    glUniform4f(glGetUniformLocation(mProgram, "dmp_FragmentLightSource[0].specular0"), 0.8f, 0.8f, 0.8f, 1.0f);
    glUniform4f(glGetUniformLocation(mProgram, "dmp_FragmentLightSource[0].specular1"), 0.0f, 0.0f, 0.0f, 1.0f);
    glUniform4f(glGetUniformLocation(mProgram, "dmp_FragmentLightSource[0].position"), -0.5f, 0.5f, 0.6f, 0.0f);
}

void al::setMiiShaderCombiners()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mMiiShader->setCombiners();
}

void al::MiiShader::setCombiners()
{
    s32 prevMode;
    nngxGetCommandGenerationMode(&prevMode);
    nngxSetCommandGenerationMode(0x801);
    s32 program = mProgram;
    if (program != 0x500) {
        glUniform1i(glGetUniformLocation(program, "dmp_TexEnv[1].combineRgb"), 0x2100);
        glUniform3i(glGetUniformLocation(mProgram, "dmp_TexEnv[1].srcRgb"), 0x6210, 0x8576, 0x8578);
        s32 v11 = 0x300 | 0x300 >> 9;
        glUniform3i(glGetUniformLocation(mProgram, "dmp_TexEnv[1].operandRgb"), v11, 0x300, 0x300);
        s32 v15 = 0x8578 | 0x8578 >> 0xA;
        glUniform2i(glGetUniformLocation(mProgram, "dmp_TexEnv[1].bufferInput"), 0x8578, v15);
        glUniform4f(glGetUniformLocation(mProgram, "dmp_TexEnv[1].constRgba"), 0.08f, 0.09f, 0.1f, 1.0f);
        glUniform1i(glGetUniformLocation(mProgram, "dmp_TexEnv[2].combineRgb"), v11 + 0x6100);
        glUniform3i(glGetUniformLocation(mProgram, "dmp_TexEnv[2].srcRgb"), 0x8578, v15, 0x6211);
        glUniform3i(glGetUniformLocation(mProgram, "dmp_TexEnv[2].operandRgb"), v11, 0x300, 0x300);
    }
    nngxValidateState(32, true);
    nngxSetCommandGenerationMode(prevMode);
}

al::MiiShader::MiiShader()
{
    s32 b410[257];
    mProgram = 0x500;
    mVertexShader = 0x500;
    mSpecularTexture = 0x500;
    memcpy(b410, (void*)data_003A2290, 0x400);
    memcpy((void*)mSpecularTable, b410, 0x400);
    f32 prevValue = field<f32>(b410, 0x0);
    s32 i = 0;
    s32 j = 0xFF;
    s32 tableEntry = (s32)b410 + 4;
    do {
        f32 value = field<f32>(tableEntry, 0x0);
        tableEntry += 4;
        f32* differences = &mSpecularTable[i + 253];
        j--;
        i++;
        f32 difference = value - prevValue;
        prevValue = value;
        differences[3] = difference;
    } while (j != 0);
    mSpecularTable[511] = 0.0f;
    createProgram();
}

void al::SoundActionInfo::clear()
{
    mActionName = NULL;
    mActionGroupName = NULL;
}

al::SoundUserInfo* al::SoundDataBase::createUserInfo(const al::ByamlIter& iter, const sead::SafeString& name)
{
    s32 firstEmitterName2[3];
    const char* firstEmitterName;
    const char* soundName;
    al::SoundEmitterInfo* emitterInfo;
    al::SoundActionInfo* actionInfo;
    al::SoundPlayInfo* playInfo;
    al::SoundEmitterInfo* defaultEmitter;
    al::SoundUserInfo* userInfo = new al::SoundUserInfo();
    (userInfo)->clear();
    s32 v4 = name.calcLength();
    void* nameBuffer = operator new[](v4 + 1);
    snprintf((const char*)nameBuffer, v4 + 1, "%s", name.cstr());
    field<s32>(userInfo, 0x4) = (s32)nameBuffer;
    al::ByamlIter byamlIter5;
    ((al::ByamlIter&)iter).tryGetIterByKey(&byamlIter5, "EmitterList");
    s32 size = byamlIter5.getSize();
    s32 v11 = size;
    s32 v12 = 0;
    if (size > 0) {
        al::ByamlIter byamlIter4;
        firstEmitterName = NULL;
        byamlIter5.tryGetIterByIndex(&byamlIter4, 0);
        byamlIter4.tryGetStringByKey(&firstEmitterName, "EmitterName");
        v12 = al::isEqualString(firstEmitterName, data_003EF638);
        if (v12 != 0) goto L4A;
    }
    v11++;
L4A:;
    (userInfo)->allocEmitterInfos(v11);
    if (v12 == 0) {
        defaultEmitter = new al::SoundEmitterInfo();
        (defaultEmitter)->clear();
        field<s32>(defaultEmitter, 0x4) = (s32)data_003EF638;
        s32 defaultIndex = field<s32>(userInfo, 0x8);
        if (defaultIndex < field<s32>(userInfo, 0xC)) {
            field<s32>(field<s32>(userInfo, 0x10), defaultIndex * 4) = (s32)defaultEmitter;
            field<s32>(userInfo, 0x8)++;
        }
    }
    for (s32 i = 0; i < size; i++) {
        emitterInfo = new al::SoundEmitterInfo();
        al::ByamlIter byamlIter3;
        byamlIter5.tryGetIterByIndex(&byamlIter3, i);
        (emitterInfo)->clear();
        byamlIter3.tryGetStringByKey((const char**)((u8*)emitterInfo + 0x4), "EmitterName");
        byamlIter3.tryGetStringByKey((const char**)((u8*)emitterInfo + 0x8), "JointName");
        al::ByamlIter byamlIter8;
        if (byamlIter3.tryGetIterByKey(&byamlIter8, "Offset")) {
            byamlIter8.tryGetFloatByKey((f32*)((u8*)emitterInfo + 0xC), (const char*)data_003A2EF4);
            byamlIter8.tryGetFloatByKey((f32*)((u8*)emitterInfo + 0x10), (const char*)data_003A2EF0);
            byamlIter8.tryGetFloatByKey((f32*)((u8*)emitterInfo + 0x14), (const char*)data_003A2EEC);
        }
        al::ByamlIter byamlIter2;
        if (byamlIter3.tryGetIterByKey(&byamlIter2, "SoundSource")) field<s32>(emitterInfo, 0x18) = (s32)al::createSoundSource(byamlIter2);
        s32 emitterIndex = field<s32>(userInfo, 0x8);
        if (emitterIndex < field<s32>(userInfo, 0xC)) {
            field<s32>(field<s32>(userInfo, 0x10), emitterIndex * 4) = (s32)emitterInfo;
            field<s32>(userInfo, 0x8)++;
        }
    }
    al::ByamlIter byamlIter9;
    ((al::ByamlIter&)iter).tryGetIterByKey(&byamlIter9, "ActionList");
    s32 size3 = byamlIter9.getSize();
    field<s32>(firstEmitterName2, 0x0) = size3;
    if (size3 > 0) {
        (userInfo)->allocActionInfos(size3);
        s32 j = 0;
        do {
            al::ByamlIter byamlIter6;
            byamlIter9.tryGetIterByIndex(&byamlIter6, j);
            actionInfo = new al::SoundActionInfo();
            (actionInfo)->clear();
            byamlIter6.tryGetStringByKey((const char**)((u8*)actionInfo + 0x4), "ActionName");
            byamlIter6.tryGetStringByKey((const char**)((u8*)actionInfo + 0x8), "ActionGroupName");
            al::ByamlIter byamlIter7;
            byamlIter6.tryGetIterByKey(&byamlIter7, "SoundList");
            s32 size5 = byamlIter7.getSize();
            if (size5 > 0) {
                (actionInfo)->allocPlayInfos(size5, NULL);
                s32 k = 0;
                do {
                    al::ByamlIter byamlIter;
                    byamlIter7.tryGetIterByIndex(&byamlIter, k);
                    playInfo = new al::SoundPlayInfo();
                    (playInfo)->clear();
                    soundName = NULL;
                    byamlIter.tryGetStringByKey(&soundName, "SoundName");
                    field<s32>(playInfo, 0x4) = al::getSoundId(soundName);
                    byamlIter.tryGetFloatByKey((f32*)((u8*)playInfo + 0x8), "StartFrame");
                    byamlIter.tryGetFloatByKey((f32*)((u8*)playInfo + 0xC), "EndFrame");
                    byamlIter.tryGetBoolByKey((bool*)((u8*)playInfo + 0x10), "IsLevel");
                    byamlIter.tryGetBoolByKey((bool*)((u8*)playInfo + 0x11), "IsOneTime");
                    byamlIter.tryGetStringByKey((const char**)((u8*)playInfo + 0x14), "EmitterName");
                    field<s32>(playInfo, 0x18) = (s32)findProperty(field<s32>(playInfo, 0x4));
                    s32 playInfos = (s32)((u8*)actionInfo + 0xC);
                    s32 playIndex = field<s32>(playInfos, 0x0);
                    if (playIndex < field<s32>(playInfos, 0x4)) {
                        field<s32>(field<s32>(playInfos, 0x8), playIndex * 4) = (s32)playInfo;
                        field<s32>(playInfos, 0x0)++;
                    }
                    k++;
                } while (k < size5);
            }
            s32 actionIndex = field<s32>(userInfo, 0x14);
            if (field<s32>(userInfo, 0x18) > actionIndex) {
                field<s32>(field<s32>(userInfo, 0x1C), actionIndex * 4) = (s32)actionInfo;
                field<s32>(userInfo, 0x14)++;
            }
            j++;
        } while (j < field<s32>(firstEmitterName2, 0x0));
    }
    field<u8>(firstEmitterName2, 0x0) = 0;
    ((al::ByamlIter&)iter).tryGetBoolByKey((bool*)firstEmitterName2, "IsUseMapSoundCode");
    if (field<u8>(firstEmitterName2, 0x0) != 0) (userInfo)->initMapSoundCodes();
    return userInfo;
}

void al::SoundDataBase::loadProperties(const al::ByamlIter& iter)
{
    const char* soundName;
    bool isOn;
    al::SoundProperty* property;
    s32 size = ((al::ByamlIter&)iter).getSize();
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mProperties, size, NULL, 4);
    for (s32 i = 0; i < size; i++) {
        al::ByamlIter byamlIter2;
        ((al::ByamlIter&)iter).tryGetIterByIndex(&byamlIter2, i);
        property = new al::SoundProperty();
        soundName = NULL;
        byamlIter2.tryGetStringByKey(&soundName, "SoundName");
        field<s32>(property, 0x0) = al::getSoundId(soundName);
        al::ByamlIter byamlIter;
        if (byamlIter2.tryGetIterByKey(&byamlIter, "BitFlag")) {
            for (s32 j = 0; j < 5; j++) {
                if (byamlIter.tryGetBoolByKey(&isOn, al::getSoundPropertyName(j)) && isOn) field<s32>(property, 0x4) = lsl(1, j);
            }
        }
        byamlIter2.tryGetIntByKey((s32*)((u8*)property + 0x8), "LimitPlayingNum");
        byamlIter2.tryGetIntByKey((s32*)((u8*)property + 0xC), "LimitFrameFrame");
        byamlIter2.tryGetIntByKey((s32*)((u8*)property + 0x10), "LimitFramePlayingNum");
        s32 ptrNum = mProperties.mPtrNum;
        if (mProperties.mPtrNumMax > ptrNum) {
            mProperties.ptrs()[ptrNum] = property;
            mProperties.mPtrNum++;
        }
    }
    heapSortPtrArray((sead::PtrArrayImpl*)&mProperties, (void*)&compareValues);
}

al::SoundSource* al::createSoundSource(const al::ByamlIter& iter)
{
    f32 radius;
    void* source = NULL;
    al::ByamlIter byamlIter;
    radius = 0.0f;
    if (!((al::ByamlIter&)iter).tryGetFloatByKey(&radius, "Radius")) {
        if (!((al::ByamlIter&)iter).tryGetIterByKey(&byamlIter, "Vector3f")) {
            if (!((al::ByamlIter&)iter).tryGetIterByKey(&byamlIter, "Box2f")) return (al::SoundSource*)source;
            void* boxSource = operator new(0x18);
            if (!boxSource) {
                source = NULL;
            } else {
                source = boxSource;
                field<s32>(source, 0x0) = (s32)data_003D760C;
                field<s32>(source, 0x4) = 0;
                field<f32>(boxSource, 0x8) = 0.0f;
                field<f32>(boxSource, 0x10) = 0.0f;
                field<f32>(boxSource, 0xC) = 0.0f;
                field<f32>(boxSource, 0x14) = 0.0f;
            }
            byamlIter.tryGetFloatByKey((f32*)((u8*)source + 0x8), "MinX");
            byamlIter.tryGetFloatByKey((f32*)((u8*)source + 0xC), "MinY");
            byamlIter.tryGetFloatByKey((f32*)((u8*)source + 0x10), "MaxX");
            byamlIter.tryGetFloatByKey((f32*)((u8*)source + 0x14), "MaxY");
        } else {
            source = operator new(0x14);
            if (source) {
                field<s32>(source, 0x0) = (s32)data_003D7798;
                field<s32>(source, 0x4) = 0;
                field<f32>(source, 0x8) = 0.0f;
                field<f32>(source, 0xC) = 0.0f;
                field<f32>(source, 0x10) = 0.0f;
            }
            byamlIter.tryGetFloatByKey((f32*)((u8*)source + 0x8), "x");
            byamlIter.tryGetFloatByKey((f32*)((u8*)source + 0xC), "y");
            byamlIter.tryGetFloatByKey((f32*)((u8*)source + 0x10), "z");
        }
    } else {
        void* sphereSource = operator new(0xC);
        if (sphereSource) {
            field<s32>(sphereSource, 0x0) = 0;
            field<s32>(sphereSource, 0x4) = 0;
            field<s32>(sphereSource, 0x8) = 0;
            field<s32>(sphereSource, 0x0) = (s32)data_003D7688;
            field<s32>(sphereSource, 0x4) = 0;
        }
        source = sphereSource;
        field<s32>(sphereSource, 0x8) = bits(radius);
    }
    if (source) ((al::ByamlIter&)iter).tryGetStringByKey((const char**)((u8*)source + 0x4), "SoundSourceName");
    return (al::SoundSource*)source;
}

void al::SoundUserInfo::allocActionInfos(s32 num)
{
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mActionInfos, num, NULL, 4);
}

void al::SoundUserInfo::allocEmitterInfos(s32 num)
{
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mEmitterInfos, num, NULL, 4);
}

void al::SoundUserInfo::initMapSoundCodes()
{
    mIsUseMapSoundCode = true;
    void* soundCodes = operator new(0xC);
    if (soundCodes) {
        field<s32>(soundCodes, 0x0) = 0;
        field<s32>(soundCodes, 0x4) = 0;
        field<s32>(soundCodes, 0x8) = 0;
    }
    mMapSoundCodes = (sead::PtrArray<al::MapSoundCode>*)soundCodes;
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)soundCodes, 3, NULL, 4);
    for (s32 i = 0; mActionInfos.mPtrNum > i; i++) {
        al::SoundActionInfo* actionInfo = mActionInfos.unsafeAt(i);
        for (s32 j = 0; actionInfo->mPlayInfos.mPtrNum > j; j++) {
            al::SoundPlayInfo* playInfo = actionInfo->getPlayInfo(j);
            addMapSoundCode(playInfo->mSoundId);
        }
    }
}

void al::SoundUserInfo::clear()
{
    mName = NULL;
    mIsUseMapSoundCode = false;
    mMapSoundCodes = NULL;
}

void al::SoundEmitterInfo::clear()
{
    mName = NULL;
    mJointName = NULL;
    mOffset.x = 0.0f;
    mOffset.y = 0.0f;
    mOffset.z = 0.0f;
    mSoundSource = NULL;
}

al::StreetPassSystem::StreetPassSystem(s32 uniqueId, const char* configPath)
{
    s32 byamlIter4[2];
    s32 version;
    MessageTagReplacer messageTagReplacer;
    mAllocator = NULL;
    mResource = NULL;
    mTitleId = nn::cec::makeCecTitleId(uniqueId, 0);
    mBoxTitle = NULL;
    mMessageInfo = NULL;
    mMaxOutBoxMessageNum = 1;
    mMaxInBoxMessageNum = 0xA;
    mMaxMessageSize = 0x2800;
    mVersion = 0;
    mLargeIcon = NULL;
    mSmallIcon = NULL;
    mMessageBuffer = NULL;
    mMessageBox = NULL;
    mResource = al::findOrCreateResource(configPath);
    al::ByamlIter byamlIter3;
    al::ByamlIter byamlIter(mResource->getByml("Config"));
    (*(al::ByamlIter*)byamlIter4) = byamlIter;
    al::ByamlIter byamlIter2;
    ((al::ByamlIter*)byamlIter4)->tryGetIterByKey(&byamlIter2, "StreetPassConfig");
    if (byamlIter2.isExistKey("UseHeap")) {
        sead::Heap* heap = create(0xC800, "\202\267\202\352\210\341\202\242\222\312\220\115\203\161\201\133\203\166" /* すれ違い通信ヒープ */, NULL, 1, false);
        void* allocator = operator new(8);
        if (allocator) {
            field<s32>(allocator, 0x0) = (s32)data_003D6F68;
            field<s32>(allocator, 0x4) = (s32)heap;
        }
        mAllocator = (nn::fnd::IAllocator*)allocator;
        nn::cec::initialize((nn::fnd::IAllocator*)allocator);
    }
    byamlIter2.tryGetIntByKey(&mMaxInBoxMessageNum, "NumInBoxMessage");
    byamlIter2.tryGetIntByKey(&mMaxOutBoxMessageNum, "NumOutBoxMessage");
    version = 0;
    byamlIter2.tryGetIntByKey(&version, "Version");
    mVersion = version;
    mMessageInfo = (const char16*)operator new[](0x100);
    mMessageBuffer = (u8*)operator new[](mMaxMessageSize);
    mMessageBox = new nn::cec::MessageBox(false);
    mBoxTitle = (const char16*)operator new[](128);
    field<s32>(&messageTagReplacer, 0x0) = (s32)data_003D7314;
    const char16* boxTitle = rp::getSystemMessageText("StreetPassConfig", "StreetPass_BoxTitle");
    messageTagReplacer.replace(mBoxTitle, boxTitle);
    const char16* messageInfo = rp::getSystemMessageText("StreetPassConfig", "StreetPass_MessageInfo");
    wcsncpy(mMessageInfo, messageInfo, 128);
    s32 largeIconSize = (s32)mResource->getFileSize((const char*)data_003E264C) + 0x7F & ~0x7F;
    mLargeIcon = sead::allocFromCurrentHeap(largeIconSize, 128);
    void* largeIconFile = mResource->getFile((const char*)data_003E264C);
    copyMemory(mLargeIcon, largeIconFile, largeIconSize);
    s32 smallIconSize = (s32)mResource->getFileSize((const char*)data_003E2650) + 0x7F & ~0x7F;
    mSmallIcon = sead::allocFromCurrentHeap(smallIconSize, 128);
    void* smallIconFile = mResource->getFile((const char*)data_003E2650);
    copyMemory(mSmallIcon, smallIconFile, smallIconSize);
}

void al::createSequenceHeap()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mMemorySystem->createSequenceHeap();
    al::SystemKit* systemKit2 = alProjectInterface::getSystemKit();
    al::addResourceCategory("\203\126\201\133\203\120\203\223\203\130" /* シーケンス */, 16, systemKit2->mMemorySystem->mSequenceHeap);
    al::setCurrentCategoryName("\203\126\201\133\203\120\203\223\203\130" /* シーケンス */);
    al::clearFileLoaderEntries();
    al::pushSoundHeapLevel("\203\126\201\133\203\120\203\223\203\130" /* シーケンス */);
}

void al::recreateSequenceHeap()
{
    al::removeResourceCategory("\203\126\201\133\203\120\203\223\203\130" /* シーケンス */);
    al::tryPopSoundHeapLevel("\203\166\203\214\203\103\203\204\201\133" /* プレイヤー */);
    al::popSoundHeapLevel("\203\126\201\133\203\120\203\223\203\130" /* シーケンス */);
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mMemorySystem->freeAllSequenceHeap();
    al::SystemKit* systemKit2 = alProjectInterface::getSystemKit();
    al::addResourceCategory("\203\126\201\133\203\120\203\223\203\130" /* シーケンス */, 16, systemKit2->mMemorySystem->mSequenceHeap);
    al::setCurrentCategoryName("\203\126\201\133\203\120\203\223\203\130" /* シーケンス */);
    al::clearFileLoaderEntries();
    al::pushSoundHeapLevel("\203\126\201\133\203\120\203\223\203\130" /* シーケンス */);
}

void al::SystemKit::createMiiShader()
{
    mMiiShader = new al::MiiShader();
}

void al::SystemKit::createStreetPassSystem(s32 uniqueId, const char* configPath)
{
    mStreetPassSystem = new al::StreetPassSystem(uniqueId, configPath);
}

void PhotoWriter::finalize()
{
    if (mIsSleepDisabled) {
        mIsSleepDisabled = false;
        nn::applet::enableSleep(true);
    }
    al::AsyncFunctorThread* thread = mThread;
    if (thread) {
        delete thread;
        mThread = NULL;
    }
    s32 unsubscribeResult = nn::srv::ipcUnsubscribe(0x209);
    if ((s32)((u32)unsubscribeResult >> 0x1F) != 0) nn::err::throwFatalResult(unsubscribeResult);
    nn::srv::unregisterNotificationHandler(0x209);
}

void nn::os::SharedMemoryBlock::initialize(s32 address, s32 size, s32 myPermission, s32 otherPermission)
{
    nn::Handle handle;
    s32 result;
    if (mAddress != 0) {
        result = 0x8A01BF9;
    } else if (address << 0x14 != 0) {
        result = (s32)(s32)0xE0E01BF1;
    } else if (size << 0x14 != 0) {
        result = (s32)(s32)0xE0E01BF2;
    } else {
        handle.mValue = 0;
        result = nn::svc::CreateMemoryBlock(&handle, address, size, myPermission, otherPermission);
        if ((s32)((u32)result >> 0x1F) == 0) {
            s32 value = handle.mValue;
            mAddress = address;
            mSize = size;
            mHandle = value;
        }
    }
    if ((s32)((u32)result >> 0x1F) == 0) return;
    nn::err::handleFailedResult(result);
}

s32 nn::cec::initialize(nn::fnd::IAllocator* allocator)
{
    nn::cec::setAllocator(allocator);
    if (!sIsCecInitialized) {
        s32 connectResult = nn::cec::connect();
        if ((s32)((u32)connectResult >> 0x1F) == 0) {
            nn::cec::waitForConnection();
            if ((nn::ndm::initialize() & (s32)0x80000000) >= 0) {
                nn::cfg::initialize();
                sIsCecDebugMode = nn::cfg::isDebugMode();
                nn::cfg::finalize();
                sIsCecInitialized = true;
            }
        }
    }
    return 0;
}

s32 nn::cec::makeCecTitleId(s32 uniqueId, s32 variation)
{
    return variation | (uniqueId & ~0xF00000) << 8;
}

bool nn::cfg::isDebugMode()
{
    s32 configInfo[1];
    if (((*(u8*)0x1FF80014) & 1) == 0) {
        s32 configResult = nn::cfg::ipcGetConfigInfoBlk2(configInfo, 4, 0x130000);
        if ((s32)((u32)configResult >> 0x1F) != 0) nn::err::throwFatalResult(configResult);
        if ((field<u8>(configInfo, 0x1) & 1) != 0) return true;
    }
    return false;
}

s32 nn::mic::Initialize()
{
    return nn::mic::InitializeImpl((nn::Handle*)&sMicSession, data_003A98EC);
}

s32 nn::mic::StartSampling(s32 type, s32 rate, s32 offset, s32 size, bool isLoop)
{
    s32 filterResult;
    if (((size | offset) & 1) == 0) {
        if ((u32)(offset + size) > (u32)sMicSamplingBufferSize) return (s32)(s32)0xE1008FF3;
        if (sIsMicFilterUsed) {
            filterResult = nn::mic::ipcSetIirFilter((void*)(rate * 0x32 + (s32)data_003A98F2), 0x32);
            if ((filterResult & (s32)0x80000000) < 0) return filterResult;
        }
        s32 startResult = nn::mic::ipcStartSampling(type, rate, offset, size, isLoop);
        if ((startResult >> 0x1F) + 1 != 0) sMicRate = rate;
        return startResult;
    }
    filterResult = (s32)(s32)0xE0E08FF2;
    return filterResult;
}

bool nn::mic::GetBottomNoiseRange(s32* max, s32* min, s32 type, u8 gain)
{
    s32 gainLevel;
    s32 minValue;
    if (gain > 0x43) {
        if (gain > 0x5B) {
            if (gain <= 0x67) {
                gainLevel = 6;
            } else {
                if (gain > 0x77) return false;
                gainLevel = 7;
            }
        } else {
            gainLevel = gain > 0x50 ? 5 : 4;
        }
    } else {
        gainLevel = gain > 0x2B ? (gain > 0x37 ? 3 : 2) : (gain > 0x1F ? 1 : 0);
    }
    if (type == 0) {
        *max = gainLevel != 7 ? data_003A99BC[gainLevel] + 128 : 0xFF;
        minValue = 128 - data_003A99BC[gainLevel];
    } else {
        if (type != 1) {
            if (type == 2) {
                *max = gainLevel != 7 ? data_003A99BC[gainLevel] : 0x7F;
                *min = -data_003A99BC[gainLevel];
                return true;
            }
            if (type != 3) return false;
            *max = gainLevel != 7 ? data_003A99BC[gainLevel] << 8 : 0x7FFF;
            *min = -(data_003A99BC[gainLevel] << 8);
            return true;
        }
        *max = gainLevel != 7 ? (data_003A99BC[gainLevel] << 8) + 0x8000 : 0xFFFF;
        minValue = (-data_003A99BC[gainLevel] << 8) + 0x8000;
    }
    *min = minValue;
    return true;
}

s32 nn::mic::GetSamplingBufferSize(s32* size)
{
    s32 result;
    if (sIsMicBufferSet) {
        *size = sMicSamplingBufferSize;
        result = 0;
    } else {
        result = (s32)(s32)0xD8208FF8;
    }
    return result;
}

s32 nn::mic::InitializeImpl(nn::Handle* session, const char* serviceName)
{
    if (sIsMicInitialized) return (s32)(s32)0xD8208FF9;
    s32 srvResult = nn::srv::initialize();
    if ((s32)(s32)0xFE400000 != srvResult << 0x16 && (s32)((u32)srvResult >> 0x1F) != 0) {
        nn::dbg::callResultPanicHandler(srvResult, (const char*)data_003A99DC, 0, (const char*)data_003A99DC);
        nn::dbg::Break(0);
    }
    s32 result = nn::srv::GetServiceHandle(session, serviceName, strlen(serviceName), 1);
    if ((result & (s32)0x80000000) < 0) {
        if (result == (s32)(s32)0xD0401834) return (s32)(s32)0xC8A08FF9;
        if ((s32)((u32)result >> 0x1F) != 0) {
            nn::dbg::callResultPanicHandler(result, (const char*)data_003A99DC, 0, (const char*)data_003A99DC);
            nn::dbg::Break(0);
        }
    }
    sIsMicInitialized = true;
    return result;
}

s32 nn::mic::ipcMapSharedMemory(s32 handle, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x8C) = handle;
    field<s32>(tls(), 0x84) = size;
    field<s32>(tls(), 0x88) = 0;
    field<s32>(tls(), 0x80) = 0x10042;
    s32 v = ::svc<0x32, 0x1>(v2, sMicSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::mic::GetAmpGain(u8* gain)
{
    return nn::mic::ipcGetGain(gain);
}

s32 nn::mic::SetClamp(bool isClamp)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xD0040;
    field<u8>(tls(), 0x84) = isClamp;
    s32 v = ::svc<0x32, 0x1>(v2, sMicSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::mic::SetBuffer(void* buffer, s32 size)
{
    if (sIsMicBufferSet) return (s32)(s32)0xD8208FF9;
    if (size << 0x14 != 0) return (s32)(s32)0xE0E08FF2;
    if ((s32)buffer << 0x14 != 0) return (s32)(s32)0xE0E08FF1;
    sMicSharedMemory.initialize((s32)buffer, size, 3, 3);
    s32 mapResult = nn::mic::ipcMapSharedMemory(sMicSharedMemory.mHandle, size);
    sMicSamplingBufferSize = size - 4;
    if ((mapResult >> 0x1F) + 1 != 0) sIsMicBufferSet = true;
    return mapResult;
}

s32 nn::ndm::ipcResumeDaemons(u32 daemons)
{
    s32 v2;
    field<s32>(tls(), 0x84) = daemons;
    field<s32>(tls(), 0x80) = 0x70040;
    s32 result = ::svc<0x32, 0x1>(v2, sNdmSession);
    if ((result & (s32)0x80000000) >= 0) result = field<s32>(tls(), 0x84);
    return result;
}

s32 nn::srv::ipcUnsubscribe(u32 notificationId)
{
    s32 v2;
    field<s32>(tls(), 0x84) = notificationId;
    field<s32>(tls(), 0x80) = 0xA0040;
    s32 v = ::svc<0x32, 0x1>(v2, sSrvSession);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

void al::SoundResourceLoader::loadStationed(al::SoundDataBase* dataBase)
{
    dataBase->loadStationed(this);
}

void al::SoundDataBase::loadStationed(al::SoundResourceLoader* loader)
{
    s32 string3[2];
    s32 string[2];
    al::SoundBankList* soundBankList = mBankLists->find("\217\355\222\223" /* 常駐 */);
    for (s32 i = 0; soundBankList->mItemNum > i; i++) {
        loader->loadItem(soundBankList->mItemIds[i], -1);
    }
    for (s32 objectIndex = 0; mObjectNum > objectIndex; objectIndex++) {
        f32 objectNames = flt((s32)mObjectNames[objectIndex]);
        sead::FormatFixedSafeString<128> string2;
        field<s32>(((sead::SafeString*)string), 0x0) = (s32)data_003D9C3C;
        (f32&)((sead::SafeString*)string)->mStringTop = objectNames;
        s32 v5 = al::findColonIndex((*(sead::SafeString*)string));
        field<s32>(((sead::SafeString*)string3), 0x0) = (s32)data_003D9C3C;
        (f32&)((sead::SafeString*)string3)->mStringTop = objectNames;
        al::splitString((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(&cEmptyString[0]), &string2, (sead::SafeString*)&(const sead::SafeString&)sead::SafeString(&cEmptyString[0]), (*(sead::SafeString*)string3), v5);
        s32 userInfoIndex = al::binarySearchPtrArray((sead::PtrArrayImpl*)&mUserInfos, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(&cEmptyString[0]))->cstr(), (void*)(s32 (*)(al::SoundUserInfo*, const char*))&al::compareSoundUserInfoName);
        al::SoundUserInfo* soundUserInfo = userInfoIndex >= 0 ? mUserInfos.unsafeAt(userInfoIndex) : NULL;
        soundUserInfo->loadSounds(loader, ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(&cEmptyString[0]))->cstr());
    }
}

s32 nn::mic::GetLastSamplingAddress(s32* address)
{
    if (!sIsMicBufferSet) return (s32)(s32)0xD8208FF8;
    s32 address2 = sMicSharedMemory.mAddress;
    *address = address2 + field<s32>(address2, sMicSamplingBufferSize);
    return 0;
}

bool al::MessageSystem::tryAddMessageHolder(sead::StrTreeMap* holders, const char* path, const char* archiveName, const char* pattern)
{
    s32 b268[145];
    sead::StrTreeMapNode* strTreeMapNode;
    al::MessageHolder* holder;
    field<s32>(b268, 0x194) = (s32)pattern;
    bool isMatched = sead::isMatchPattern(path, (const char**)((s32)b268 + 0x194));
    if (isMatched) {
        al::removeExtensionString((const char*)b268, 0x100, al::getBaseName(path));
        new ((void*)((s32)b268 + 0x1A0)) sead::SafeString((const char*)b268);
        holder = new al::MessageHolder();
        field<s32>(b268, 0x104) = (s32)b268 + 0x10C;
        field<s32>(b268, 0x108) = 128;
        field<u8>(field<s32>(b268, 0x104), 0x7F) = 0;
        field<u8>(b268, 0x10C) = 0;
        field<s32>(b268, 0x100) = (s32)data_003D7ABC;
        new ((void*)((s32)b268 + 0x1A8)) sead::FormatFixedSafeString<128>("MessageData/%s", archiveName);
        al::makeLocalizedArchivePath((sead::BufferedSafeString*)((s32)b268 + 0x100), *(sead::SafeString*)((s32)b268 + 0x1A8));
        (holder)->init(((sead::SafeString*)((s32)b268 + 0x100))->cstr(), (const char*)b268);
        if (holders->mMaxNodeNum <= holders->mNodeNum) {
            void** foundValue = holders->find(*(sead::SafeString*)((s32)b268 + 0x1A0));
            if (foundValue) *foundValue = holder;
        } else {
            sead::StrTreeMapNode* freeNodes = holders->mFreeNodes;
            if (!freeNodes) {
                strTreeMapNode = NULL;
            } else {
                holders->mFreeNodes = (sead::StrTreeMapNode*)freeNodes->unk0;
                new (&freeNodes->mKey) sead::SafeString(&cEmptyString[0]);
                freeNodes->mLeft = NULL;
                freeNodes->mRight = NULL;
                freeNodes->mColor = cTreeMapNodeColor_Red;
                freeNodes->unk0 = (S_001072F0__0*)data_003D94C4;
                freeNodes->mMap = holders;
                freeNodes->mValue = holder;
                field<s32>(b268, 0x110) = (s32)data_003DA510;
                field<s32>(b268, 0x114) = (s32)freeNodes->mKeyBuffer;
                field<s32>(b268, 0x118) = 0x21;
                freeNodes->mKeyBuffer[32] = 0;
                ((sead::BufferedSafeString*)((s32)b268 + 0x110))->copy(*(sead::SafeString*)((s32)b268 + 0x1A0));
                strTreeMapNode = freeNodes;
                freeNodes->mKey.mStringTop = (const char*)field<s32>(b268, 0x114);
            }
            holders->mNodeNum++;
            sead::StrTreeMapNode* strTreeMapNode2 = holders->insert(holders->mRoot, strTreeMapNode);
            holders->mRoot = strTreeMapNode2;
            strTreeMapNode2->mColor = cTreeMapNodeColor_Black;
        }
        isMatched = true;
    }
    return isMatched;
}

void** sead::StrTreeMap::find(const sead::SafeString& key)
{
    s32 keyLetter;
    void** value;
    sead::StrTreeMapNode* root = mRoot;
    if (root) {
    L6:;
        for (;;) {
            vcall<void>(&key, 0x8);
            const char* searchedKey = key.cstr();
            const char* nodeKey = root->mKey.cstr();
            if (searchedKey == nodeKey) break;
            const char* stringTop = key.mStringTop;
            s32 i = 0;
            for (;;) {
                keyLetter = (s8)stringTop[i];
                if (keyLetter == 0 && nodeKey[i] == 0) goto L29;
                if (keyLetter != 0) {
                    s32 nodeLetter = (s8)nodeKey[i];
                    if (nodeLetter == 0) break;
                    if (keyLetter >= nodeLetter) {
                        if (keyLetter > nodeLetter) break;
                        i++;
                        if (0xFFFF > i) continue;
                        goto L29;
                    }
                }
                root = root->mLeft;
            L30:;
                if (root) goto L6;
                goto L32;
            }
            root = root->mRight;
            goto L30;
        }
    L29:;
        if (root) {
            value = &root->mValue;
            return value;
        }
    }
L32:;
    value = NULL;
    return value;
}

s32 al::getSoundItemId(const sead::SafeString& name)
{
    al::SoundArchiveAccessor* sSoundArchiveAccessor2 = sSoundArchiveAccessor;
    return sSoundArchiveAccessor2->getSoundId(name);
}

void al::SoundUserInfo::requestSounds(const char* actionGroupName)
{
    for (s32 i = 0; mActionInfos.mPtrNum > i; i++) {
        al::SoundActionInfo* actionInfo = mActionInfos.unsafeAt(i);
        if (actionInfo->isInGroup(actionGroupName)) {
            for (s32 j = 0; actionInfo->mPlayInfos.mPtrNum > j; j++) {
                al::SoundPlayInfo* playInfo = actionInfo->getPlayInfo(j);
                al::requestLoadSoundItem(playInfo->mSoundId);
            }
        }
    }
}

void al::SoundDataBase::loadTables(const sead::SafeString& path)
{
    const char* itemName;
    al::Resource* resource = al::findOrCreateResource(path);
    al::ByamlIter byamlIter5(resource->getByml((const char*)data_003E2E14));
    loadProperties(byamlIter5);
    al::ByamlIter byamlIter4(resource->getByml((const char*)data_003E2E18));
    al::ByamlIter byamlIter3;
    byamlIter4.tryGetIterByKey(&byamlIter3, "BankListTable");
    s32 size = byamlIter3.getSize();
    if (size > 0) {
        mBankLists = new al::SoundBankListTable(size);
        for (s32 i = 0; mBankLists->mNum > i; i++) {
            al::ByamlIter byamlIter;
            byamlIter3.tryGetIterByIndex(&byamlIter, i);
            al::SoundBankList* soundBankList = &mBankLists->mLists[i];
            byamlIter.tryGetStringByKey(&soundBankList->mName, "BankListName");
            al::ByamlIter byamlIter2;
            byamlIter.tryGetIterByKey(&byamlIter2, "BankList");
            s32 size3 = byamlIter2.getSize();
            soundBankList->allocItems(size3);
            for (s32 j = 0; size3 > j; j++) {
                itemName = NULL;
                byamlIter2.tryGetStringByIndex(&itemName, j);
                soundBankList->mItemIds[j] = al::getSoundItemId(itemName);
            }
        }
    }
    al::ByamlIter byamlIter6;
    byamlIter4.tryGetIterByKey(&byamlIter6, "ObjectList");
    s32 size5 = byamlIter6.getSize();
    if (size5 > 0) {
        void* objectNames = allocFromHeap(size5 << 2, NULL, 4);
        if (objectNames) {
            mObjectNames = (const char**)objectNames;
            mObjectNum = size5;
        }
        s32 k = 0;
        do {
            byamlIter6.tryGetStringByIndex(&mObjectNames[k], k);
            k++;
        } while (k < size5);
    }
}

void al::SoundDataBase::load(const sead::SafeString& path)
{
    loadTables(path);
    loadUserInfos(path);
}

void al::SoundDataBase::loadUserInfos(const sead::SafeString& path)
{
    s32 b124[35];
    s32 b88[10];
    s32 b60[5];
    s32 string[2];
    s32 j;
    s32 hasExtension;
    field<s32>(b88, 0x18) = (s32)al::findOrCreateResource(path);
    if ((data_003E2E20 & 1) != 0) {
        if ((data_003E2E1C & 1) != 0) goto L28;
    } else if (!__cxa_guard_acquire((s32*)&data_003E2E20)) {
        if ((data_003E2E1C & 1) != 0) goto L28;
    } else {
        new ((void*)data_00420018) sead::FormatFixedSafeString<128>("%s.byml", data_003E2E14);
        if ((data_003E2E1C & 1) != 0) goto L28;
    }
    if (__cxa_guard_acquire((s32*)&data_003E2E1C)) new ((void*)data_004200A4) sead::FormatFixedSafeString<128>("%s.byml", data_003E2E18);
L28:;
    s32 entryNum = ((al::Resource*)field<s32>(b88, 0x18))->getEntryNum("/");
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mUserInfos, entryNum, NULL, 4);
    s32 i = 0;
    if (entryNum > 0) {
        field<s32>(b60, 0xC) = (s32)b124 + 0xB;
        field<s32>(b60, 0x10) = (s32)b88;
        do {
            al::Resource* resource = (al::Resource*)field<s32>(b88, 0x18);
            sead::FormatFixedSafeString<128> string2;
            resource->getEntryName(&string2, "/", i);
            if (!al::isEqualString(string2, sead::SafeString(((sead::SafeString*)data_00420018)->cstr())) && !al::isEqualString(string2, sead::SafeString(((sead::SafeString*)data_004200A4)->cstr()))) {
                al::ByamlIter byamlIter((u8*)((al::Resource*)field<s32>(b88, 0x18))->getFile(string2));
                const char* fileName = string2.cstr();
                field<s32>(b124, 0x4) = (s32)b124 + 0xC;
                field<s32>(b124, 0x8) = 128;
                field<u8>(field<s32>(b60, 0xC), 0x80) = 0;
                field<u8>(b124, 0xC) = 0;
                s32 v10 = field<s32>(b60, 0x10);
                field<s32>(b124, 0x0) = (s32)data_003D7ABC;
                ((sead::BufferedSafeString*)b124)->formatV(fileName, args_at(v10));
                new (b60) sead::SafeString(".byml");
                s32 v13 = ((sead::SafeString*)b124)->calcLength();
                s32 v14 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(".byml"))->calcLength();
                if (v14 <= v13) {
                    const char* p6 = (const char*)(field<s32>(b124, 0x4) + (v13 - v14));
                    field<s32>(b88, 0x8) = v13 - v14;
                    new (((sead::SafeString*)string)) sead::SafeString(p6);
                    field<s32>(b88, 0x10) = (s32)b60;
                    s32 v15 = v14;
                    ((void (*)(s32))data_003D9C44)((s32)((sead::SafeString*)string));
                    const char* p7 = ((sead::SafeString*)string)->cstr();
                    ((void (*)(s32))field<s32>(field<s32>(b60, 0x0), 0x8))(field<s32>(b88, 0x10));
                    s32 v20 = field<s32>(b60, 0x4);
                    if ((u32)(s32)p7 != (u32)v20) {
                        if (v15 >= 0x10000) {
                            v15 = 0xFFFF;
                            j = 0;
                        } else {
                            j = 0;
                            if (v15 <= 0) goto LDD;
                        }
                        const char* stringTop = ((sead::SafeString*)string)->mStringTop;
                        for (;;) {
                            s32 stringTop2 = (s8)stringTop[j];
                            if (stringTop2 == 0 && field<u8>(v20, j) == 0) goto LDD;
                            if (stringTop2 == 0) break;
                            s8 v21 = field<s8>(v20, j);
                            if (v21 == 0 || stringTop2 != v21) break;
                            j++;
                            if (j >= v15) goto LDD;
                        }
                        hasExtension = 0;
                        goto LEE;
                    }
                LDD:;
                    hasExtension = 1;
                LEE:;
                    if (hasExtension != 0) field<u8>(field<s32>(b124, 0x4), field<s32>(b88, 0x8)) = 0;
                }
                al::SoundUserInfo* soundUserInfo = createUserInfo(byamlIter, *(sead::SafeString*)b124);
                mUserInfos.pushBack(soundUserInfo);
            }
            i++;
        } while (i < entryNum);
    }
    heapSortPtrArray((sead::PtrArrayImpl*)&mUserInfos, (void*)(s32 (*)(al::SoundUserInfo*, al::SoundUserInfo*))&al::compareSoundUserInfoName);
}

void al::pushSoundHeapLevel(const sead::SafeString& name)
{
    al::getSoundResourceLoader()->pushLevel(name);
}

SoundSystem* func_00268E58()
{
    return getSoundSystem();
}

void al::SoundActionInfo::allocPlayInfos(s32 num, sead::Heap* heap)
{
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mPlayInfos, num, heap, 4);
}

s32 CourseList::getCourseNum(s32 worldIndex)
{
    WorldTable* worldTable = mWorldTable;
    if (worldTable) worldTable = (WorldTable*)worldTable->mWorlds[worldIndex]->mCourseNum;
    return (s32)worldTable;
}

s32 CourseList::getWorldNum()
{
    WorldTable* worldTable = mWorldTable;
    if (worldTable) worldTable = (WorldTable*)worldTable->mWorldNum;
    return (s32)worldTable;
}

void GameSystem::update()
{
    updateNerve();
    mLayoutKit->update();
}

s32 nn::gxlow::ipcSetInternalPriorities(s32 priority0, s32 priority1)
{
    s32 v2;
    s32* session = nn::gxlow::getSession();
    field<s32>(tls(), 0x84) = priority0;
    field<s32>(tls(), 0x88) = priority1;
    field<s32>(tls(), 0x80) = 0x1E0080;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

void nw::lyt::GraphicsResource::finishSetup()
{
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard)) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    nn::math::MTX34Copy(&mMatrix, &sIdentityMtx34);
    createVertexBuffers();
    s32 i = 0;
    s32 v5 = i;
    do {
        const char* uniformName = (const char*)((s32*)&data_003EF6F8)[i];
        if (!uniformName) {
            mUniforms[i] = v5;
        } else {
            mUniforms[i] = glGetUniformLocation(mProgram, uniformName);
        }
        i++;
    } while (i < 0x4F);
    mIsInitialized = true;
}

void nw::lyt::GraphicsResource::setResource(s32 index, void* data, s32 size, bool isDelete)
{
    s32 vertexShader;
    if (index == 0) {
        void* fontShader = nw::lyt::allocMemory(size, 4);
        mFontShader = fontShader;
        mFontShaderSize = size;
        memcpy(fontShader, data, size);
        if (!isDelete) return;
    } else {
        if (index != 1) {
            if (index == 2) {
                mProgram = glCreateProgram();
                vertexShader = glCreateShader(0x8B31);
                glShaderBinary(1, &vertexShader, 0x6000, data, size);
                glAttachShader(mProgram, vertexShader);
                glAttachShader(mProgram, -1);
                glDeleteShader(vertexShader);
                glBindAttribLocation(mProgram, 0, "aVertexIndex");
                glLinkProgram(mProgram);
                glUseProgram(mProgram);
                glUniform1i(glGetUniformLocation(mProgram, "dmp_FragOperation.mode"), 0x6030);
                glUniform1i(glGetUniformLocation(mProgram, "dmp_FragmentLighting.enabled"), 0);
                if (!isDelete) return;
            } else {
                if (index != 3) return;
                mSimpleProgram = glCreateProgram();
                vertexShader = glCreateShader(0x8B31);
                glShaderBinary(1, &vertexShader, 0x6000, data, size);
                glAttachShader(mSimpleProgram, vertexShader);
                glAttachShader(mSimpleProgram, -1);
                glDeleteShader(vertexShader);
                glBindAttribLocation(mSimpleProgram, 0, "aPosition");
                glLinkProgram(mSimpleProgram);
                if (!isDelete) return;
            }
            nw::lyt::freeMemory(data);
            return;
        }
        mTextWriterResource.init(data, size);
        mTextWriter.mResource = &mTextWriterResource;
        if (!isDelete) return;
    }
    nw::lyt::freeMemory(data);
    return;
}

const char16* nw::lyt::GraphicsResource::getResourcePath(s32 index)
{
    s32 v = data_003EF6E0;
    if (v == 0) {
        u16* dirPath = data_003EF6E4;
        s32 i = 0;
        do {
            s32 pathBuffer = (i << 9) + (s32)data_004250A8;
            s32 j = 0;
            if (*dirPath != 0) {
                do {
                    s32 v3 = pathBuffer + (j << 1);
                    u16 p2 = dirPath[j];
                    j++;
                    field<u16>(v3, 0x0) = p2;
                } while (dirPath[j] != 0);
            }
            s32 fileNameBuffer = pathBuffer + (j << 1);
            s32 k = 0;
            field<u16>(fileNameBuffer, 0x0) = dirPath[j];
            s32 fileName = ((s32*)&data_003EF6E8)[i];
            if (field<u16>(fileName, 0x0) != 0) {
                do {
                    s32 v6 = fileNameBuffer + (k << 1);
                    u16 v7 = field<u16>(fileName, k * 2);
                    k++;
                    field<u16>(v6, 0x0) = v7;
                } while (field<u16>(fileName, k * 2) != 0);
            }
            i++;
            field<u16>(fileNameBuffer, k * 2) = field<u16>(fileName, k * 2);
        } while (i < 4);
        v = 1;
        data_003EF6E0 = v;
    }
    if ((u32)index < 4) v = (index << 9) + (s32)data_004250A8;
    if ((u32)index >= 4) v = 0;
    return (const char16*)v;
}

void nw::lyt::GraphicsResource::createVertexBuffers()
{
    glGenBuffers(2, (s32*)((u8*)this + 0x194));
    glBindBuffer(0x8893, field<s32>(this, 0x194));
    glBufferData(0x8893, 0xC, (void*)data_003AF224, 0x88E4);
    glBindBuffer(0x8893, 0);
    glBindBuffer(0x8892, field<s32>(this, 0x198));
    glBufferData(0x8892, 16, (void*)data_003AF230, 0x88E4);
    glBindBuffer(0x8892, 0);
}

nw::lyt::GraphicsResource::GraphicsResource()
{
    mFontShader = NULL;
    mFontShaderSize = 0;
    mProgram = 0;
    mSimpleProgram = 0;
    mIsInitialized = false;
}

void nw::lyt::Drawer::init(nw::lyt::GraphicsResource* resource, void* buffer)
{
    void* workBuffer = nw::lyt::allocFromLayoutAllocator(nw::lyt::Drawer::getCommandBufferSize(resource->mFontShader) + (buffer ? 0 : 0x9C0), 4);
    s32 fontShaderSize = resource->mFontShaderSize;
    if (buffer) {
        initWithBuffers(buffer, workBuffer, resource->mFontShader, fontShaderSize);
        return;
    }
    initWithBuffer(workBuffer, resource->mFontShader, fontShaderSize);
}

void al::setLayoutAllocator(al::LayoutAllocator* allocator, al::LayoutAllocator* sameAllocator)
{
    nw::lyt::setAllocator(allocator);
    sLayoutAllocator = sameAllocator;
}

void nw::snd::internal::driver::HardwareManager::setMasterVolume(s32 fadeFrames, f32 volume)
{
    if (volume < 0.0f) volume = 0.0f;
    mMasterVolume.setTarget((u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xCCCCCCCD * (u32)(fadeFrames + 4))) >> 32) >> 2, volume);
    if (fadeFrames != 0) return;
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    void* command = instance->allocCommand(5);
    field<s32>(command, 0xC) = instance->mWriteIndex;
    field<u8>(command, 0x4) = 0x36;
    field<s32>(command, 0x10) = 64;
    instance->pushCommand(command);
}

void nw::snd::internal::driver::HardwareManager::setBiquadFilterCallback(s32 type, void* callback)
{
    if (type != 0) mBiquadFilterTable[type] = (s32)callback;
}

void nw::lyt::Drawer::initWithBuffer(void* buffer, void* shader, s32 size)
{
    s32 v = (s32)((u8*)shader + field<s32>(shader, 0x4) * 4);
    s32 v2 = field<s32>(v, 0x14);
    s32 v3 = ((u32)v2 >> 7) * 0x84;
    if ((v2 & 0x7F) != 0) v3 = v3 + ((v2 & 0x7F) + 4 & ~1);
    s32 v4 = field<s32>(v, 0x1C);
    s32 v5 = ((u32)v4 >> 7) * 0x84;
    if ((v4 & 0x7F) != 0) v5 = v5 + ((v4 & 0x7F) + 4 & ~1);
    buildCommands((u8*)buffer + v3 * 4 + v5 * 4 + 0x3F8, buffer, shader, size, true);
}

void nw::lyt::Drawer::initWithBuffers(void* vertexBuffer, void* buffer, void* shader, s32 size)
{
    buildCommands(vertexBuffer, buffer, shader, size, false);
}

void nw::font::TextWriterResource::init(void* shader, s32 size)
{
    s32 vertexShader;
    mProgram = glCreateProgram();
    vertexShader = glCreateShader(0x8B31);
    glShaderBinary(1, &vertexShader, 0x6000, shader, size);
    glAttachShader(mProgram, vertexShader);
    glDeleteShader(vertexShader);
    glAttachShader(mProgram, -1);
    glBindAttribLocation(mProgram, 0, "aPosition");
    glBindAttribLocation(mProgram, 1, "aPositionZ");
    glBindAttribLocation(mProgram, 2, "aColor");
    glBindAttribLocation(mProgram, 3, "aTexCoord");
    glLinkProgram(mProgram);
    glGenTextures(1, &mTexture);
    mUniforms[0] = glGetUniformLocation(mProgram, "uProjection");
    mUniforms[1] = glGetUniformLocation(mProgram, "uModelView");
    mUniforms[2] = glGetUniformLocation(mProgram, "dmp_FragmentLighting.enabled");
    mUniforms[3] = glGetUniformLocation(mProgram, "dmp_Texture[0].samplerType");
    mUniforms[4] = glGetUniformLocation(mProgram, "dmp_Fog.mode");
    mUniforms[5] = glGetUniformLocation(mProgram, "dmp_FragOperation.enableAlphaTest");
    mUniforms[6] = glGetUniformLocation(mProgram, "dmp_TexEnv[3].srcRgb");
    mUniforms[7] = glGetUniformLocation(mProgram, "dmp_TexEnv[3].srcAlpha");
    mUniforms[8] = glGetUniformLocation(mProgram, "dmp_TexEnv[3].operandRgb");
    mUniforms[9] = glGetUniformLocation(mProgram, "dmp_TexEnv[3].operandAlpha");
    mUniforms[10] = glGetUniformLocation(mProgram, "dmp_TexEnv[3].combineRgb");
    mUniforms[11] = glGetUniformLocation(mProgram, "dmp_TexEnv[3].combineAlpha");
    mUniforms[12] = glGetUniformLocation(mProgram, "dmp_TexEnv[3].scaleRgb");
    mUniforms[13] = glGetUniformLocation(mProgram, "dmp_TexEnv[3].scaleAlpha");
    mUniforms[14] = glGetUniformLocation(mProgram, "dmp_TexEnv[3].constRgba");
    mUniforms[15] = glGetUniformLocation(mProgram, "dmp_TexEnv[4].srcRgb");
    mUniforms[16] = glGetUniformLocation(mProgram, "dmp_TexEnv[4].srcAlpha");
    mUniforms[17] = glGetUniformLocation(mProgram, "dmp_TexEnv[4].operandRgb");
    mUniforms[18] = glGetUniformLocation(mProgram, "dmp_TexEnv[4].operandAlpha");
    mUniforms[19] = glGetUniformLocation(mProgram, "dmp_TexEnv[4].combineRgb");
    mUniforms[20] = glGetUniformLocation(mProgram, "dmp_TexEnv[4].combineAlpha");
    mUniforms[21] = glGetUniformLocation(mProgram, "dmp_TexEnv[4].scaleRgb");
    mUniforms[22] = glGetUniformLocation(mProgram, "dmp_TexEnv[4].scaleAlpha");
    mUniforms[23] = glGetUniformLocation(mProgram, "dmp_TexEnv[4].constRgba");
    mUniforms[24] = glGetUniformLocation(mProgram, "dmp_TexEnv[5].srcRgb");
    mUniforms[25] = glGetUniformLocation(mProgram, "dmp_TexEnv[5].srcAlpha");
    mUniforms[26] = glGetUniformLocation(mProgram, "dmp_TexEnv[5].operandRgb");
    mUniforms[27] = glGetUniformLocation(mProgram, "dmp_TexEnv[5].operandAlpha");
    mUniforms[28] = glGetUniformLocation(mProgram, "dmp_TexEnv[5].combineRgb");
    mUniforms[29] = glGetUniformLocation(mProgram, "dmp_TexEnv[5].combineAlpha");
    mUniforms[30] = glGetUniformLocation(mProgram, "dmp_TexEnv[5].scaleRgb");
    mUniforms[31] = glGetUniformLocation(mProgram, "dmp_TexEnv[5].scaleAlpha");
    mUniforms[32] = glGetUniformLocation(mProgram, "dmp_TexEnv[5].constRgba");
    mIsInitialized = true;
}

nw::font::TextWriterResource::TextWriterResource()
{
    mPositionZ = 0.0f;
    mIsInitialized = false;
    mLoadedSheet = NULL;
}

nw::font::ResFontBase::~ResFontBase()
{

}

bool nw::font::ResFont::setResource(nw::ut::BinaryFileHeader* data)
{
    s32 fontInfo = 0;
    if (!mFile) {
        if ((s32)data->mSignature != 0x554E4643) {
            if (!nw::ut::isValidBinaryFile(data, 0x544E4643, 0x3000000, 2)) return false;
            fontInfo = 0;
            s32 blockIndex = fontInfo;
            s32 block = (s32)((u8*)data + data->mHeaderSize);
            if (data->mBlockNum > 0) {
                for (;;) {
                    s32 blockSignature = field<s32>(block, 0x0);
                    if (blockSignature == 0x50414D43) {
                        s32 v6 = field<s32>(block, 0x10);
                        s32 v7 = block + 8;
                        if (v6 != 0) field<s32>(v7, 0x8) = (s32)((u8*)data + v6);
                    } else if (blockSignature > 0x50414D43) {
                        if (blockSignature + (s32)(s32)0xAFB3B8AC == 0) {
                            field<s32>(block, 0x1C) = (s32)((u8*)data + field<s32>(block, 0x1C));
                        } else if (blockSignature + (s32)(s32)0xAFB3B8AC != 0x1FB04F3) {
                            break;
                        }
                    } else if (blockSignature + (s32)(s32)0xB9B1B6BA == 0) {
                        fontInfo = block + 8;
                        field<s32>(block, 0x10) = (s32)((u8*)data + field<s32>(block, 0x10));
                        s32 v8 = field<s32>(block, 0x14);
                        if (v8 != 0) field<s32>(fontInfo, 0xC) = (s32)((u8*)data + v8);
                        s32 v9 = field<s32>(fontInfo, 0x10);
                        if (v9 != 0) field<s32>(fontInfo, 0x10) = (s32)((u8*)data + v9);
                    } else {
                        if (blockSignature + (s32)(s32)0xB9B1B6BA != 0x1F60DFD) break;
                        s32 v10 = field<s32>(block, 0xC);
                        s32 v11 = block + 8;
                        if (v10 != 0) field<s32>(v11, 0x4) = (s32)((u8*)data + v10);
                    }
                    blockIndex++;
                    block += field<s32>(block, 0x4);
                    if (data->mBlockNum <= blockIndex) goto L62;
                }
                fontInfo = 0;
                goto L63;
            }
        L62:;
            data->mSignature = 0x554E4643;
        } else {
            u16 blockNum = data->mBlockNum;
            s32 i = 0;
            s32 searchedBlock = (s32)((u8*)data + data->mHeaderSize);
            if (blockNum <= 0) return false;
            while (field<s32>(searchedBlock, 0x0) != 0x464E4946) {
                i++;
                searchedBlock += field<s32>(searchedBlock, 0x4);
                if (blockNum <= i) goto L63;
            }
            fontInfo = searchedBlock + 8;
        }
    L63:;
        if (fontInfo != 0) {
            mFile = data;
            mFontInfo = (nw::font::FontInformation*)fontInfo;
            return true;
        }
    }
    return false;
}

void* nw::font::ResFont::setDrawBuffer(void* buffer)
{
    void* drawBuffer = mDrawBuffer;
    if (drawBuffer == buffer) return buffer;
    if (drawBuffer) deleteTextures();
    mDrawBuffer = buffer;
    if (buffer) initTextures();
    return drawBuffer;
}

u32 nw::font::ResFont::getDrawBufferSize(nw::ut::BinaryFileHeader* data)
{
    s32 bufferSize;
    s32 textureGlyph = 0;
    if ((s32)data->mSignature == 0x554E4643 || nw::ut::isValidBinaryFile(data, 0x544E4643, 0x3000000, 2)) {
        u16 blockNum = data->mBlockNum;
        s32 i = 0;
        s32 block = (s32)((u8*)data + data->mHeaderSize);
        if (blockNum > 0) {
            do {
                if (field<s32>(block, 0x0) == 0x504C4754) {
                    textureGlyph = block + 8;
                    break;
                }
                i++;
                block += field<s32>(block, 0x4);
            } while (blockNum > i);
            if (textureGlyph != 0) {
                u16 sheetNum = field<u16>(textureGlyph, 0x8);
                bufferSize = sheetNum * 0x14;
                return bufferSize;
            }
        }
    }
    bufferSize = 0;
    return bufferSize;
}

bool al::MessageProject::init(void* data, sead::Heap* heap)
{
    LmsColor lmsColor;
    s32* p8;
    s32* p9;
    s32* p4;
    s32* p5;
    sMessageProjectHeap = heap;
    LMS_SetMemFuncs((void*)&al::allocMessageProjectMemory, (void*)&al::freeMessageProjectMemory);
    mBinary = LMS_InitProject(data);
    LMS_SetMemFuncs(NULL, NULL);
    sMessageProjectHeap = NULL;
    s32 colorCount = LMS_GetColorNum(mBinary);
    if (colorCount > 0) {
        void* colors = allocFromHeap((colorCount << 2) + 8, heap, 4);
        if (colors) {
            field<s32>(colors, 0x0) = 4;
            field<s32>(colors, 0x4) = colorCount;
            constructArray((u8*)colors + 0x8, (void*)&construct<sead::Color4u8>, 4, colorCount);
            colors = (u8*)colors + 0x8;
        }
        if (colors) {
            mColors = (u32*)colors;
            mColorNum = colorCount;
        }
        s32 colorNum = mColorNum;
        s32 i = 0;
        if (colorNum != 0) {
            do {
                LMS_GetColor(mBinary, i, &lmsColor);
                u8 g = lmsColor.mG;
                u32* color = &mColors[i];
                u8 b = lmsColor.mB;
                u8 a = lmsColor.mA;
                field<u8>(color, 0x3) = lmsColor.mR;
                field<u8>(color, 0x2) = g;
                p4 = &mColorNum;
                p5 = &mColorNum;
                i++;
                field<u8>(color, 0x1) = b;
                if (p4 == p5) {
                    p4 = (s32*)i;
                    p5 = (s32*)colorNum;
                }
                field<u8>(color, 0x0) = a;
            } while (p4 != p5);
        }
    }
    s32 styleCount = LMS_GetStyleNum(mBinary);
    if (styleCount > 0) {
        void* styles = allocFromHeap(styleCount << 4, heap, 4);
        if (styles) {
            mStyles = (al::MessageStyle*)styles;
            mStyleNum = styleCount;
        }
        s32 styleNum = mStyleNum;
        s32 j = 0;
        if (styleNum != 0) {
            do {
                al::MessageStyle* messageStyle = &mStyles[j];
                messageStyle->mRegionWidth = LMS_GetStyleRegionWidth(mBinary, j);
                al::MessageStyle* messageStyle2 = &mStyles[j];
                messageStyle2->mLineNum = LMS_GetStyleLineNum(mBinary, j);
                s32 fontIndex = LMS_GetStyleFontIndex(mBinary, j);
                if (fontIndex >= 0) {
                    mStyles[j].mFontIndex = fontIndex;
                } else {
                    mStyles[j].mFontIndex = -1;
                }
                s32 baseColorIndex = LMS_GetStyleBaseColorIndex(mBinary, j);
                if (baseColorIndex >= 0) {
                    mStyles[j].mBaseColorIndex = baseColorIndex;
                } else {
                    mStyles[j].mBaseColorIndex = -1;
                }
                j++;
            } while (&mStyleNum != &mStyleNum || j != styleNum);
        }
    }
    s32 attributeCount = LMS_GetAttrInfoNum(mBinary);
    if (attributeCount > 0) {
        void* attributes = allocFromHeap(attributeCount << 3, heap, 4);
        if (attributes) {
            mAttributes = (al::MessageAttribute*)attributes;
            mAttributeNum = attributeCount;
        }
        s32 attributeNum = mAttributeNum;
        s32 k = 0;
        if (attributeNum != 0) {
            do {
                al::MessageAttribute* messageAttribute = &mAttributes[k];
                messageAttribute->mType = LMS_GetAttrType(mBinary, k);
                al::MessageAttribute* messageAttribute2 = &mAttributes[k];
                s32 attributeOffset = LMS_GetAttrOffset(mBinary, k);
                p8 = &mAttributeNum;
                p9 = &mAttributeNum;
                k++;
                if (p8 == p9) {
                    p8 = (s32*)k;
                    p9 = (s32*)attributeNum;
                }
                messageAttribute2->mOffset = attributeOffset;
            } while (p8 != p9);
        }
    }
    s32 contentNum = LMS_GetContentNum(mBinary);
    if (contentNum < 0) contentNum = 0;
    mContentNum = contentNum;
    return true;
}

bool al::MessageSet::init(void* data, sead::Heap* heap)
{
    sMessageSetHeap = heap;
    LMS_SetMemFuncs((void*)&al::allocMessageSetMemory, (void*)&al::freeMessageSetMemory);
    LmsBinary* lmsBinary = LMS_InitMessage(data);
    mBinary = lmsBinary;
    s32 textNum = LMS_GetTextNum(lmsBinary);
    if (textNum >= 0) {
        mTextNum = textNum;
    } else {
        LMS_CloseMessage(mBinary);
        mBinary = NULL;
        mTextNum = 0;
    }
    LMS_SetMemFuncs(NULL, NULL);
    sMessageSetHeap = NULL;
    return (textNum >> 0x1F) + 1;
}

WorldEntry::WorldEntry(const al::ByamlIter& iter)
{
    const char* courseType;
    const char* worldType;
    s32 typeValue;
    void* course;
    mCourses = NULL;
    mCourseNum = 0;
    mIsSpecial = false;
    worldType = "World";
    if (((al::ByamlIter&)iter).tryGetStringByKey(&worldType, "Type")) {
        mIsSpecial = al::isEqualString(worldType, "Special");
        al::ByamlIter byamlIter2;
        if (((al::ByamlIter&)iter).tryGetIterByKey(&byamlIter2, "Course")) {
            s32 size = byamlIter2.getSize();
            mCourseNum = size;
            if (size != 0) {
                mCourses = (CourseEntry**)operator new[](size << 2);
                for (s32 i = 0; mCourseNum > i; i++) {
                    al::ByamlIter byamlIter;
                    if (!byamlIter2.tryGetIterByIndex(&byamlIter, i)) {
                        mCourses[i] = NULL;
                    } else {
                        void* p = operator new(0x14);
                        if (!p) {
                            course = NULL;
                        } else {
                            course = p;
                            field<s32>(p, 0x0) = 0;
                            field<s32>(course, 0x4) = 0;
                            field<s32>(course, 0x8) = -1;
                            field<s32>(p, 0xC) = (s32)"Miniature";
                            field<s32>(p, 0x10) = 0;
                            courseType = "Normal";
                            byamlIter.tryGetStringByKey(&courseType, "Type");
                            if (al::isEqualString(courseType, "KoopaCastle")) {
                                field<s32>(course, 0x0) = 1;
                            } else {
                                if (al::isEqualString(courseType, "KoopaFortress")) {
                                    typeValue = 2;
                                } else if (al::isEqualString(courseType, "KoopaBattleShip")) {
                                    typeValue = 3;
                                } else if (al::isEqualString(courseType, "Championship")) {
                                    typeValue = 4;
                                } else if (al::isEqualString(courseType, "KinopioHousePresent")) {
                                    typeValue = 5;
                                } else if (al::isEqualString(courseType, "KinopioHouseAlbum")) {
                                    typeValue = 6;
                                } else if (al::isEqualString(courseType, "MysteryBox")) {
                                    typeValue = 7;
                                } else if (al::isEqualString(courseType, "Dokan")) {
                                    typeValue = 8;
                                } else {
                                    if (!al::isEqualString(courseType, "Empty")) goto L80;
                                    typeValue = 0xA;
                                }
                                field<s32>(course, 0x0) = typeValue;
                            }
                        L80:;
                            byamlIter.tryGetStringByKey((const char**)((u8*)course + 0x4), "Stage");
                            byamlIter.tryGetIntByKey((s32*)((u8*)course + 0x8), "Scenario");
                            byamlIter.tryGetStringByKey((const char**)((u8*)course + 0xC), "Miniature");
                            byamlIter.tryGetIntByKey((s32*)((u8*)course + 0x10), "CollectCoinNum");
                        }
                        mCourses[i] = (CourseEntry*)course;
                    }
                }
            }
        }
    }
}

// Counts all entries, not only the courses with a stage.
s32 CourseList::getTotalCourseNum()
{
    WorldTable* worldTable = mWorldTable;
    s32 totalNum = 0;
    s32 worldNum = worldTable ? worldTable->mWorldNum : 0;
    s32 worldIndex = totalNum;
    if (worldNum > 0) {
        do {
            WorldEntry* courseNum = worldTable ? worldTable->mWorlds[worldIndex] : NULL;
            worldIndex++;
            if (worldTable) courseNum = (WorldEntry*)courseNum->mCourseNum;
            totalNum = (s32)((u8*)courseNum + totalNum);
        } while (worldIndex < worldNum);
    }
    return totalNum;
}

void al::SoundDataBase::requestBankList(const sead::SafeString& name)
{
    al::SoundBankList* soundBankList = mBankLists->find(name);
    for (s32 i = 0; soundBankList->mItemNum > i; i++) {
        al::requestLoadSoundItem(soundBankList->mItemIds[i]);
    }
}

void al::SoundDataBase::requestObjects()
{
    for (s32 i = 0; i < mObjectNum; i++) {
        // USER:ACTION, or only the user.
        const char* objectName = mObjectNames[i];
        sead::FixedSafeString<128> buffer;
        sead::SafeString userName;
        sead::SafeString actionGroupName;
        al::splitString(&userName, &buffer, &actionGroupName, objectName, al::findColonIndex(objectName));
        s32 index = al::binarySearchPtrArray(&mUserInfos, (void*)userName.cstr(), (void*)(s32 (*)(al::SoundUserInfo*, const char*))&al::compareSoundUserInfoName);
        al::SoundUserInfo* userInfo = index >= 0 ? mUserInfos.unsafeAt(index) : NULL;
        userInfo->requestSounds(actionGroupName.cstr());
    }
}

void nngxSetInternalDriverPrioMode(s32 mode)
{
    s32 priority0 = 16;
    s32 priority1 = 0x11;
    if (mode != 0 && mode == 1) {
        priority0 = 0x19;
        priority1 = 0x1A;
    }
    nn::gxlow::ipcSetInternalPriorities(priority0, priority1);
}
