#include "Scene/PhotoAlbumScene.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Demo/DemoEndRollPhoto.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CounterCollectCoin.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/HomeNixSign.hpp"
#include "Layout/PaneMiiPicture.hpp"
#include "Layout/PhotoAlbumMenu.hpp"
#include "Layout/PhotoAlbumMenuParts.hpp"
#include "Layout/PhotoLayout.hpp"
#include "Layout/WindowConfirmSingle.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutKit.hpp"
#include "Library/Layout/LayoutProjection.hpp"
#include "Library/Layout/PaneMessage.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PhotoAlbumMenuNrvAppear.hpp"
#include "Library/Nerve/PhotoAlbumMenuNrvBackEnd.hpp"
#include "Library/Nerve/PhotoAlbumMenuNrvSave.hpp"
#include "Library/Nerve/PhotoAlbumMenuNrvSelect.hpp"
#include "Library/Nerve/PhotoAlbumSceneNrvAppear.hpp"
#include "Library/Nerve/PhotoAlbumSceneNrvEnd.hpp"
#include "Library/Nerve/PhotoAlbumSceneNrvSave.hpp"
#include "Library/Nerve/PhotoAlbumSceneNrvSaveEnd.hpp"
#include "Library/Nerve/PhotoAlbumSceneNrvSaveFail.hpp"
#include "Library/Nerve/PhotoAlbumSceneNrvSelect.hpp"
#include "Library/Nerve/PhotoLayoutNrvSave.hpp"
#include "Library/Nerve/TitleSceneNrvDemoEndClose.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/AppletSleep.hpp"
#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Nw/RenderContext.hpp"
#include "Library/Rail/RailRiderNearest.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneTypes.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Library/Thread/AsyncFunctorThread.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Message/MessageTagReplacer.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Application.hpp"
#include "System/CreateSdCardAccess.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/PhotoWriteState.hpp"
#include "System/PhotoWriterAccess.hpp"
#include "System/PhotoWriterThread.hpp"
#include "System/PhotoWriterWrite.hpp"
#include "System/RootTask.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void PhotoWriter::startWrite(s32 index)
{
    al::AsyncFunctorThread* thread = mThread;
    if (!thread) {
        mState = cPhotoWriteState_Failure;
        return;
    }
    mIsErrorShown = false;
    mPhotoIndex = index;
    mState = cPhotoWriteState_Writing;
    thread->start();
}

void PhotoWriter::createThread()
{
    s32 functor[2];
    void* thread = operator new(16);
    void* p2 = thread;
    if (p2) {
        field<s32>(functor, 0x4) = (s32)&writePhotoOnThread;
        field<s32>(functor, 0x0) = (s32)data_003D5A2C;
        new (p2) al::AsyncFunctorThread("SD\203\112\201\133\203\150\216\312\220\136\225\333\221\266\203\130\203\214\203\142\203\150" /* SDカード写真保存スレッド */, *(al::FunctorBase*)functor, sPhotoWriterThreadPriority);
        thread = p2;
    }
    mThread = (al::AsyncFunctorThread*)thread;
}

void PhotoWriter::loadPhoto(s32 index, const char* objectName)
{
    sead::FormatFixedSafeString<64> path("ObjectData/%s", objectName);
    al::Resource* resource = al::findOrCreateResource(path.cstr());
    mPhotos[index].mLeft = resource->getFile("Left.bin");
    mPhotos[index].mRight = resource->getFile("Right.bin");
}

PhotoWriteState PhotoWriter::updateState()
{
    s32 error[1];
    PhotoWriteState result;
    PhotoWriteState state = mState;
    if (!mIsErrorShown && state == cPhotoWriteState_Failure) {
        GameSystem* gameSystem = getGameSystem();
        HomeNixSign* homeNixSign = gameSystem->mHomeNixSign;
        if (rp::isHomeOrPowerButtonPressed() || homeNixSign->mIsAlive) {
            result = cPhotoWriteState_NoCard;
            return result;
        }
        field<u8>(error, 0x0) = mError;
        showError(*(u8*)error);
        bool isSleepDisabled = mIsSleepDisabled;
        mIsErrorShown = true;
        if (!isSleepDisabled) goto L28;
    } else if (state != cPhotoWriteState_Success || !mIsSleepDisabled) {
        goto L28;
    }
    mIsSleepDisabled = false;
    nn::applet::enableSleep(true);
L28:;
    result = mState;
    return result;
}

void PhotoLayout::startSave()
{
    al::setNerve((al::LiveActor*)this, &sPhotoLayoutNrvSave);
}

bool rp::isPhotoOpened(s32 index)
{
    GameDataFile* currentFile = getGameDataHolder()->getCurrentFile();
    s32 v = currentFile->mPhotoFlags & lsl(1, index);
    if (v != 0) v = 1;
    return v;
}

const char**rp::getPhotoFileNames()
{
    return &sPhotoFileNames[0];
}

void rp::startWritePhoto(s32 index)
{
    PhotoWriter* photoWriter = rp::getPhotoWriter();
    if (!photoWriter) return;
    photoWriter->startWrite(index);
}

void rp::loadPhotos(const char**names, s32 num)
{
    PhotoWriter* photoWriter = rp::getPhotoWriter();
    if (photoWriter && photoWriter->mPhotoNum == 0) {
        photoWriter->createPhotos(num);
        for (s32 i = 0; num > i; i++) {
            photoWriter->loadPhoto(i, names[i]);
        }
    }
}

PhotoWriteState rp::updatePhotoWrite()
{
    PhotoWriter* photoWriter = rp::getPhotoWriter();
    if (!photoWriter) return (PhotoWriteState)(s32)photoWriter;
    return photoWriter->updateState();
}

bool rp::isPhotosLoaded()
{
    PhotoWriter* photoWriter = rp::getPhotoWriter();
    s32 photoNum = photoWriter->mPhotoNum;
    if (photoNum != 0) photoNum = 1;
    return photoNum;
}

void PhotoAlbumMenu::startSelect()
{
    if (!al::isNerve((al::LiveActor*)this, &sPhotoAlbumMenuNrvAppear)) return;
    al::setNerve((al::LiveActor*)this, &sPhotoAlbumMenuNrvSelect);
}

void PhotoAlbumScene::init()
{
    initSceneObjHolder();
    initSound("PhotoAlbumScene", 0, NULL, "\203\112\203\201\203\211\210\312\222\165" /* カメラ位置 */, NULL, 4);
    initLiveActorKit();
    initLayoutKit();
    al::LayoutKit* layoutKit = mLayoutKit;
    layoutKit->mLayoutSystem = al::getLayoutSystem();
    mLayoutKit->createExecuteDirector(0x100);
    mLayoutKit->createEffectSystem();
    al::LayoutInitInfo layoutInitInfo;
    al::initLayoutInitInfo(&layoutInitInfo, mLayoutKit);
    mPhotoNum = 0xC;
    PhotoAlbumMenu* p = new PhotoAlbumMenu(mPhotoNum);
    mMenu = p;
    vcall<void>(p, 0x28, (s32)&layoutInitInfo);
    mPhotoLayouts = (PhotoLayout**)operator new[](mPhotoNum << 2);
    s32 i = 0;
    if (mPhotoNum > 0) {
        do {
            if (!rp::isPhotoOpened(i)) {
                mPhotoLayouts[i] = new PhotoLayout("PhotoUnknown", "PhotoUnknown", layoutInitInfo, NULL);
                mMenu->invalidateSave(i);
            } else {
                void* photoLayout_ = operator new(0x48);
                void* p4 = photoLayout_;
                if (p4) {
                    const char* layoutName = rp::getPhotoLayoutName(i);
                    new (p4) PhotoLayout(rp::getPhotoLayoutName(i), layoutName, layoutInitInfo, NULL);
                    photoLayout_ = p4;
                }
                mPhotoLayouts[i] = (PhotoLayout*)photoLayout_;
            }
            PhotoLayout* photoLayouts = mPhotoLayouts[i];
            i++;
            photoLayouts->mIsStopMovement = false;
        } while (mPhotoNum > i);
    }
    mSavedWindow = rp::createWindowPhotoSaved(layoutInitInfo);
    mFade = new al::WipeSimple("\203\164\203\106\201\133\203\150(\217\343\211\346\226\312)" /* フェード(上画面) */, "WipeDark", layoutInitInfo, NULL);
    al::SimpleLayoutAppearWaitEnd* savingWindow = new al::SimpleLayoutAppearWaitEnd("\203\132\201\133\203\165\222\206\203\105\203\102\203\223\203\150\203\105(\211\272\211\346\226\312)" /* セーブ中ウィンドウ(下画面) */, "WindowSaving", layoutInitInfo, "Bottom");
    mSavingWindow = savingWindow;
    rp::setPaneSystemMessage((al::LayoutActor*)savingWindow, "TxtMessage", "GuideLine", "PhotoAlbum_Save");
    rp::createSdCardAccess(true);
    if (!rp::isPhotosLoaded()) rp::loadPhotos(rp::getPhotoFileNames(), 0xC);
    mLayoutKit->createExecutorListTable();
    initNerve(&sPhotoAlbumSceneNrvAppear, 0);
}

void PhotoAlbumScene::appear()
{
    al::Scene::appear();
    al::setNerve((al::LiveActor*)this, &sPhotoAlbumSceneNrvAppear);
}

void PhotoAlbumScene::control()
{
    mLayoutKit->update();
}

void PhotoAlbumScene::drawBottom()
{
    mLayoutKit->endInit();
    mLayoutKit->draw("\202\121\202\143\203\170\201\133\203\130\201\151\211\272\211\346\226\312\201\152" /* ２Ｄベース（下画面） */);
    mLayoutKit->draw("\202\121\202\143\201\151\211\272\211\346\226\312\201\152" /* ２Ｄ（下画面） */);
}

void PhotoAlbumScene::drawMain()
{
    al::ModelRenderer* modelRenderer = mLiveActorKit->mModelRenderer;
    modelRenderer->mRenderContext->setRenderTarget(modelRenderer->mRenderTarget);
    nngxUpdateState(0x3FFF);
    rp::setLayoutProjection(mLayoutKit, 1, 0);
    mLayoutKit->draw("\202\121\202\143\203\170\201\133\203\130\201\151\217\343\211\346\226\312\201\152" /* ２Ｄベース（上画面） */);
    mLayoutKit->draw("\202\121\202\143\201\151\217\343\211\346\226\312\201\152" /* ２Ｄ（上画面） */);
}

void PhotoAlbumScene::drawSub()
{
    nngxUpdateState(0x3FFF);
    rp::setLayoutProjection(mLayoutKit, 0, 0);
    mLayoutKit->draw("\202\121\202\143\203\170\201\133\203\130\201\151\217\343\211\346\226\312\201\152" /* ２Ｄベース（上画面） */);
    mLayoutKit->draw("\202\121\202\143\201\151\217\343\211\346\226\312\201\152" /* ２Ｄ（上画面） */);
}

PhotoAlbumScene::PhotoAlbumScene()
{
    mMenu = NULL;
    mPhotoLayouts = NULL;
    mFade = NULL;
    mSavedWindow = NULL;
    mPhotoNum = 0;
    mPhotoIndex = 0;
}

PhotoAlbumScene::~PhotoAlbumScene()
{
    rp::destroySdCardAccess(&((al::IUseAudioKeeper&)*this));
}

void rp::destroySdCardAccess(al::IUseAudioKeeper* a0)
{
    RootTask* rootTask = al::getApplication()->getRootTask();
    rootTask->mGameSystem->destroySdCardAccess();
}

void rp::createSdCardAccess(bool isInit)
{
    ::createSdCardAccess(isInit);
}

void func_001CEAF0(al::EffectSystem* a0)
{
    a0->mSystem = NULL;
    a0->mDataTable = NULL;
}

void al::LayoutKit::createEffectSystem()
{
    al::EffectSystem* effectSystem = new al::EffectSystem();
    mEffectSystem = effectSystem;
    (effectSystem)->init();
}

al::EffectSystem::EffectSystem()
{
    func_001CEAF0(this);
    mGroupNum = 6;
    mDrawers = NULL;
}

const char* rp::getPhotoLayoutName(s32 index)
{
    return sPhotoLayoutNames[index];
}

void PhotoWriter::createPhotos(s32 num)
{
    mPhotoNum = num;
    void* photos = operator new[](num << 3);
    mPhotos = (PhotoData*)photos;
    __aeabi_memclr(photos, mPhotoNum << 3);
}

void rp::setPaneSystemMessage(al::LayoutActor* actor, const char* paneName, const char* messageName, const char* label)
{
    MessageTagReplacer messageTagReplacer;
    field<s32>(&messageTagReplacer, 0x0) = (s32)label;
    const char16* text_ = rp::getSystemMessage(messageName)->getText(label);
    field<s32>(&messageTagReplacer, 0x0) = (s32)data_003D1184;
    rp::setPaneStringWithTagProcessor(actor, paneName, text_, &messageTagReplacer);
}

WindowConfirmSingle* rp::createWindowPhotoSaved(const al::LayoutInitInfo& info)
{
    return rp::createWindowConfirmSingle("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:SD\202\311\225\333\221\266\202\265\202\334\202\265\202\275" /* 確認ウインドウ:SDに保存しました */, "PhotoAlbumImageSaved", info);
}

// Opens the console's error message that fits what the SD card answered.
void PhotoWriter::showError(const u8& error)
{
    switch ((s8)*&error) {
    case 0:
        return;
    case 3:
        rp::showErrorMessage("SDCard_04");
        return;
    case 5:
        if (*mSdCardEvent >= 0) {
            rp::showErrorMessage("SDCard_07");
            return;
        }
        break;
    case 8:
        rp::showErrorMessage("SDCard_01");
        return;
    case 9:
        rp::showErrorMessage("SDCard_02");
        return;
    case 10:
        rp::showErrorMessage("SDCard_03");
        return;
    case 14:
        rp::showErrorMessage("SDCard_00");
        return;
    case 1: case 2: case 4: case 6: case 7: case 11: case 12: case 13: default:
        break;
    }
    rp::showErrorMessage("SDCard_06");
}

bool PhotoAlbumMenu::isDecidedSave()
{
    return al::isNerve((al::LiveActor*)this, &sPhotoAlbumMenuNrvSave);
}

bool PhotoAlbumMenu::isDecidedBack()
{
    return al::isNerve((al::LiveActor*)this, &sPhotoAlbumMenuNrvBackEnd);
}

void PhotoAlbumSceneNrvSelect::execute(al::NerveKeeper* a1)
{
    PhotoAlbumScene* host = (PhotoAlbumScene*)a1->mHost;
    if (host->mMenu->isDecidedSave()) {
        al::setNerve((al::LiveActor*)host, &sPhotoAlbumSceneNrvSave);
        return;
    }
    s32 photoIndex = host->mPhotoIndex;
    if (photoIndex != host->mMenu->mSelectIndex) {
        host->mPhotoLayouts[photoIndex]->startEnd();
        s32 selectIndex = host->mMenu->mSelectIndex;
        host->mPhotoIndex = selectIndex;
        PhotoLayout* photoLayouts = host->mPhotoLayouts[selectIndex];
        photoLayouts->appear();
    }
    if (!host->mMenu->isDecidedBack()) return;
    al::setNerve((al::LiveActor*)host, &sPhotoAlbumSceneNrvEnd);
}

void PhotoAlbumSceneNrvSave::execute(al::NerveKeeper* a1)
{
    PhotoAlbumScene* host = (PhotoAlbumScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        host->mFade->startClose(-1);
        al::SimpleLayoutAppearWaitEnd* savingWindow = host->mSavingWindow;
        savingWindow->appear();
        host->mPhotoLayouts[host->mPhotoIndex]->startSave();
        rp::startWritePhoto(host->mPhotoIndex);
    }
    PhotoWriteState writeState = rp::updatePhotoWrite();
    if (writeState == cPhotoWriteState_NoCard) {
        al::SimpleLayoutAppearWaitEnd* savingWindow2 = host->mSavingWindow;
        savingWindow2->kill();
        return;
    }
    if (writeState == cPhotoWriteState_Writing) return;
    if (writeState == cPhotoWriteState_Success) {
        host->mSavingWindow->end();
        al::setNerve((al::LiveActor*)host, &sPhotoAlbumSceneNrvSaveEnd);
        return;
    }
    al::WipeSimple* fade = host->mFade;
    fade->kill();
    al::SimpleLayoutAppearWaitEnd* savingWindow3 = host->mSavingWindow;
    savingWindow3->kill();
    al::setNerve((al::LiveActor*)host, &sPhotoAlbumSceneNrvSaveFail);
}

void PhotoAlbumSceneNrvEnd::execute(al::NerveKeeper* a1)
{
    PhotoAlbumScene* host = (PhotoAlbumScene*)a1->mHost;
    if (!al::isFirstStep((al::IUseNerve*)host)) return;
    host->kill();
}

void PhotoAlbumSceneNrvAppear::execute(al::NerveKeeper* a1)
{
    PhotoAlbumScene* host = (PhotoAlbumScene*)a1->mHost;
    if (!al::isFirstStep((al::IUseNerve*)host)) return;
    al::startStageBgm("Stage");
    rp::changeBgmVolume(2, 0);
    PhotoAlbumMenu* menu = host->mMenu;
    menu->appear();
    PhotoLayout* photoLayouts = host->mPhotoLayouts[host->mPhotoIndex];
    photoLayouts->appear();
    host->mMenu->startSelect();
    al::setNerve((al::LiveActor*)host, &sPhotoAlbumSceneNrvSelect);
}

void PhotoAlbumSceneNrvSaveFail::execute(al::NerveKeeper* a1)
{
    PhotoAlbumScene* host = (PhotoAlbumScene*)a1->mHost;
    if (!al::isGreaterStep((al::IUseNerve*)host, 0xA)) return;
    host->mPhotoLayouts[host->mPhotoIndex]->startWait();
    host->mMenu->restartSelect();
    al::setNerve((al::LiveActor*)host, &sPhotoAlbumSceneNrvSelect);
}

void PhotoAlbumSceneNrvSaveEnd::execute(al::NerveKeeper* a1)
{
    PhotoAlbumScene* host = (PhotoAlbumScene*)a1->mHost;
    if (al::isFirstStep((al::IUseNerve*)host)) {
        WindowConfirmSingle* savedWindow = host->mSavedWindow;
        savedWindow->appear();
        host->mMenu->invalidateSave(host->mPhotoIndex);
    }
    if (!host->mSavedWindow->isEnd()) return;
    host->mFade->startOpen(-1);
    host->mPhotoLayouts[host->mPhotoIndex]->startWait();
    host->mMenu->restartSelect();
    al::setNerve((al::LiveActor*)host, &sPhotoAlbumSceneNrvSelect);
}
