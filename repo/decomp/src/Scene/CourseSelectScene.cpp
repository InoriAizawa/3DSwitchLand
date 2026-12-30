#include "Scene/CourseSelectScene.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Camera/BottomScreenCameraParam.hpp"
#include "Camera/BottomScreenStereoCamera.hpp"
#include "Demo/DemoPlayerParts.hpp"
#include "Enemy/StereoCamera.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectFrame.hpp"
#include "Layout/CourseSelectLayout.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/PauseMenuMap.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflDataSource.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/HiddenMiiData.hpp"
#include "Library/Cfl/MiiDataOfficial.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Layout/LayoutKit.hpp"
#include "Library/Layout/LayoutProjection.hpp"
#include "Library/Layout/LayoutStereoCamera.hpp"
#include "Library/Layout/PaneMessage.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Library/LiveActor/ActorModelMtx.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvWait.hpp"
#include "Library/Nerve/CourseSelectSceneNrvExit.hpp"
#include "Library/Nerve/CourseSelectSceneNrvStart.hpp"
#include "Library/Nerve/CourseSelectSceneNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/DspComponent.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/SoundSystem.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Scene/ISceneObjTypes.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Scene/SceneTypes.hpp"
#include "Library/Screen/TopScreenAspect.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/HeapCurrent.hpp"
#include "Library/Sead/LookAtCameraTypes.hpp"
#include "Library/Sead/PerspectiveProjection.hpp"
#include "Library/Sead/PrimitiveRendererCtr.hpp"
#include "Library/Sead/Projection.hpp"
#include "Library/Sead/RamReadStream.hpp"
#include "Library/Sead/RandomInit.hpp"
#include "Library/Sead/Stream.hpp"
#include "Library/Sead/TickTime.hpp"
#include "Library/Sequence/Sequence.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/SeParts.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundListenerPoserCamera.hpp"
#include "Library/Sound/SoundListenerTargetCamera.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerActorInitInfo.hpp"
#include "Player/PlayerAnimArchiveNames.hpp"
#include "Player/PlayerArchiveNamesGet.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerModelCreate.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "Save/CollectCoin.hpp"
#include "Save/CourseListStageCourse.hpp"
#include "Save/CourseRecordsUpdate.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataFileCollectCoin.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Save/MetMiiListRead.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Save/WorldOpen.hpp"
#include "Scene/CourseSelectCourse.hpp"
#include "Scene/CourseSelectCourseParts.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectPlayerRunDirection.hpp"
#include "Scene/CourseSelectStateExit.hpp"
#include "Scene/CourseSelectStateStart.hpp"
#include "Scene/CourseSelectWorldIndex.hpp"
#include "Scene/FileLoader.hpp"
#include "Scene/SceneHeapSetter.hpp"
#include "Scene/SceneObjId.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Scene/StreetPassLock.hpp"
#include "Sequence/GfxVramPosition.hpp"
#include "Sequence/LastWorldSecondHalf.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateStageSceneInit.hpp"
#include "Sound/PlayerSoundReplacer.hpp"
#include "Stage/CourseType.hpp"
#include "System/Application.hpp"
#include "System/ClearTopScreenDepth.hpp"
#include "System/Container.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/HiddenMiiReaderDestructor.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern u8 data_003B16E8[];
extern f32 data_003B16FC;
extern f32 data_003B1700;
extern f32 data_003B1704;
extern f32 data_003B1708;
extern f32 data_003B170C;
extern f32 data_003B1710;
extern f32 data_003B1714;
extern f32 data_003B1718;
extern f32 data_003B171C;
extern f32 data_003B1720;
extern u8 data_003D99F0[];
extern s8 data_003E2750[];

// One pack for each of the other consoles.
s32 cfl::getUnwrapBufferSize(s32 packNum, s32 numPerPack)
{
    return (numPerPack * 0x60 + 0x18) * (packNum - 1);
}

void cfl::makeScaleMatrix(sead::Matrix34f* out, f32 x, f32 y, f32 z)
{
    out->m[0][0] = x;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = y;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = z;
    out->m[2][3] = 0.0f;
}

enum { cOfficialMiiNum = 100, cDefaultMiiNum = 6 };

CflResult cfl::getStoreData(cfl::StoreData* data, CflDataSource source, s32 index)
{
    if (!cfl::isInitialized()) return cCflResult_NotInitialized;

    cfl::MiiDataOfficial* mii = NULL;
    if (source == cCflDataSource_Official) {
        if ((u32)index >= cOfficialMiiNum) return cCflResult_InvalidParam;
        mii = cfl::getOfficialData(index, true);
    } else if (source == cCflDataSource_Default) {
        if ((u32)index >= cDefaultMiiNum) return cCflResult_InvalidParam;
        mii = cfl::getDefaultMii((cfl::DefaultMiiList*)&sDefaultMiiNum, index);
    }
    if (mii == NULL) return cCflResult_NotFound;

    cfl::makeStoreData(data, mii, true, mii->mCreatorName);
    return cCflResult_Success;
}

CflResult cfl::initUnwrapWork(cfl::UnwrapWork* work, void* buffer, s32 ownIndex, s32 packNum, s32 numPerPack)
{
    s32 v = 2;
    if (buffer) {
        cfl::UnwrapWork* unwrapWork = work;
        s32 v2 = 0;
        if ((u32)(s32)unwrapWork != (u32)v2) {
            unwrapWork = (cfl::UnwrapWork*)ownIndex;
            v2 = packNum;
        }
        if ((u32)(s32)unwrapWork < (u32)v2 && (u32)(packNum - 2) <= 0x7E && (packNum - 1) * numPerPack <= 128) {
            v = 0;
            field<s32>(work, 0x0) = v;
            work->mReceivedFlags[0] = v;
            work->mReceivedFlags[1] = v;
            work->mReceivedFlags[2] = v;
            work->mReceivedFlags[3] = v;
            work->mFinishedFlags[0] = v;
            work->mFinishedFlags[1] = v;
            work->mFinishedFlags[2] = v;
            work->mFinishedFlags[3] = v;
            work->mBuffer = v;
            work->mNumPerPack = numPerPack;
            work->mPackNum = packNum;
            work->mOwnIndex = ownIndex;
            work->mReceivedFlags[0] = v;
            work->mReceivedFlags[1] = v;
            work->mReceivedFlags[2] = v;
            work->mReceivedFlags[3] = v;
            work->mFinishedFlags[0] = v;
            work->mFinishedFlags[1] = v;
            work->mFinishedFlags[2] = v;
            work->mFinishedFlags[3] = v;
        }
        if (v == 0) work->mBuffer = (s32)buffer;
    }
    return (CflResult)v;
}

CflResult cfl::initWrappedPack(cfl::WrappedPack* pack, s32 num)
{
    s32 v = 2;
    if (pack && (u32)(num - 1) <= 0x7F) {
        if (cfl::isInitialized()) {
            __aeabi_memclr(pack, (num * 7 << 4) + 0x18);
            pack->mMagic = 0x42504643;
            pack->mValidFlags[0] = 0;
            pack->mValidFlags[1] = 0;
            pack->mValidFlags[2] = 0;
            pack->mValidFlags[3] = 0;
            pack->mNum = num;
            pack->unk16 = 0;
            return cCflResult_Success;
        }
        v = 1;
    }
    return (CflResult)v;
}

bool cfl::findHiddenMii(u16* index, cfl::CreateID* id)
{
    s32 isFound = 0;
    if (id && cfl::isInitialized()) {
        s32 foundIndex = -1;
        u32* p = &sCflDatabase->mHiddenMagic;
        for (s32 i = 0; i < 0xBB8; i++) {
            if (cfl::isCreateIDEqual((cfl::CreateID*)((u8*)p + i * 14 + 0x8), id)) {
                foundIndex = i;
                break;
            }
        }
        if (foundIndex >= 0) {
            isFound = 1;
            if (index) *index = foundIndex;
        }
    }
    return isFound;
}

void GameDataFile::addMetMiiIndex()
{
    s32 v = mMetMiiIndex + 1;
    if (v < 0) {
        v = 0;
    } else if (v > 128) {
        v = 128;
    }
    mMetMiiIndex = v;
}

void CourseSelectScene::drawBottom()
{
    al::Scene::drawBottom();
}

s32 MetMiiList::getNum()
{
    s32 createID[3];
    s32 i = 0;
    for (;;) {
        s32 j = 0;
        s32 v = (s32)((u8*)this + i * 10);
        field<s32>(createID, 0x0) = field<s32>(v, 0x188);
        field<s32>(createID, 0x4) = field<s32>(v, 0x18C);
        field<u16>(createID, 0x8) = field<u16>(v, 0x190);
        while (field<u8>(createID, j) == 0) {
            j++;
            if (j >= 0xA) return i;
        }
        i++;
        if (i >= 128) return 128;
    }
    return i;
}

s32 MetMiiList::getMetCount(s32 index)
{
    s32 currentFileIndex = getCurrentFileIndex();
    return mMetCounts[index * 3 + currentFileIndex] & 0x7F;
}

// An empty box is filled again 20 hours after it was emptied.
bool MysteryBoxData::tryRefill()
{
    sead::DateTime dateTime;
    sead::DateSpan dateSpan;
    s32 isRefilled;
    field<s32>(&dateTime, 0x0) = 0;
    field<s32>(&dateTime, 0x4) = 0;
    dateTime.setNow();
    sead::DateTime::diff(&dateSpan, &dateTime, field<s32>(this, 0x68), field<s32>(this, 0x6C));
    s32 v5 = field<s32>(&dateSpan, 0x0);
    s32 v6 = field<s32>(&dateSpan, 0x4);
    s32 minutesHigh = (s32)((join(v5, v6) / join(0x3C, 0)) >> 32);
    s32 minutes = (s32)(join(v5, v6) / join(0x3C, 0));
    if (minutesHigh - (((u32)minutes >= 0x4B0) ^ 1) < 0) {
        isRefilled = 0;
    } else {
        mIsEmpty = false;
        __aeabi_memclr(this, 0x60);
        mStarNum = 0;
        mIsReceived = false;
        isRefilled = 1;
        mIsOpened = false;
    }
    return isRefilled;
}

bool MysteryBoxData::readMessage(sead::RamReadStream* stream, cfl::WrappedPack* wrappedPack, cfl::UnwrapWork* unwrapWork)
{
    s32 mii[24];
    s32 starNum[1];
    s32 isValid;
    __aeabi_memclr(this, 0x60);
    mStageType = 0xFF;
    mStarNum = 0;
    mIsAssistBlockUnused = false;
    mIsEmpty = true;
    mIsReceived = false;
    mIsOpened = false;
    field<s32>(this, 0x68) = 0;
    field<s32>(this, 0x6C) = 0;
    stream->readMemBlock(wrappedPack, getMiiPackSize(1));
    CflResult result = cfl::unwrap(unwrapWork, wrappedPack, 1);
    if ((result == cCflResult_Success || result != (CflResult)5) && cfl::getUnwrappedStoreData((cfl::StoreData*)mii, unwrapWork, 1, 0) == cCflResult_Success) {
        memcpy(this, mii, 0x60);
        field<u8>(starNum, 0x0) = 0;
        stream->readS8(&mStageType);
        stream->readS8((s8*)starNum);
        updateCourseRecords((u16*)&stream->mRamSrc.mBuffer[stream->mRamSrc.mPos], &mMii);
        u8 v15 = field<u8>(starNum, 0x0);
        mStarNum = v15 & 0x7F;
        mIsAssistBlockUnused = (u32)(v15 & 128) >> 7;
        mIsEmpty = false;
        mIsReceived = true;
        mTime.setNow();
        if ((u32)mStageType < 0x23 && (u32)mStarNum < 6) {
            isValid = 1;
            return isValid;
        }
    }
    isValid = 0;
    return isValid;
}

void MysteryBoxData::read(sead::RamReadStream* stream)
{
    s32 b20[2];
    s32 b18[2];
    __aeabi_memclr(this, 0x60);
    mStageType = 0xFF;
    mStarNum = 0;
    mIsAssistBlockUnused = false;
    mIsEmpty = true;
    mIsReceived = false;
    mIsOpened = false;
    field<s32>(this, 0x68) = 0;
    field<s32>(this, 0x6C) = 0;
    stream->readMemBlock(this, 0x60);
    stream->readS8(&mStageType);
    stream->readS8(&mStarNum);
    stream->readU8((u8*)b20);
    s32 v11 = field<u8>(b20, 0x0);
    if (v11 != 0) v11 = 1;
    mIsEmpty = v11;
    stream->readU64((u64*)b18);
    ::copy<2>(&mTime, b18);
    mIsReceived = isMiiFilled(&mMii);
}

void MysteryBoxData::copy(MysteryBoxData* other)
{
    memcpy(this, other, 0x60);
    mStageType = (u8)other->mStageType;
    mStarNum = (u8)other->mStarNum;
    mIsAssistBlockUnused = other->mIsAssistBlockUnused;
    mIsEmpty = other->mIsEmpty;
    mIsReceived = other->mIsReceived;
    mIsOpened = other->mIsOpened;
    mTime = other->mTime;
}

const char**getCourseSelectAnimationNames()
{
    return &sPlayerAnimArchiveNamesDemo.mDemoAnim;
}

// Received boxes go to empty places first, then to boxes that came with the game, then to the oldest received one.
void MysteryBoxStreetPass::receiveAll()
{
    s32 courseId2[2];
    sead::PtrArrayImpl emptyBoxes;
    s32 b7c[8];
    sead::PtrArrayImpl ownBoxes;
    s32 b50[8];
    s32 courseId[2];
    s32 streetPassLock[1];
    s32 random;
    void** ptrs;
    MysteryBoxData* box;
    if (getGameDataHolder()->getCurrentFile()->isFlagOn("\203\176\203\130\203\145\203\212\201\133\203\173\203\142\203\116\203\130\217\211\203\166\203\214\203\103" /* ミステリーボックス初プレイ */)) {
        new (((StreetPassLock*)streetPassLock)) StreetPassLock();
        if (!((StreetPassLock*)streetPassLock)->isFailed()) {
            s32 streetPassMessageNum = getStreetPassMessageNum();
            for (s32 i = 0; (u32)streetPassMessageNum > (u32)i; i++) {
                emptyBoxes.mPtrNum = 0;
                emptyBoxes.mPtrNumMax = 0;
                emptyBoxes.mPtrs = NULL;
                emptyBoxes.setBuffer(8, b7c);
                ownBoxes.mPtrNum = 0;
                ownBoxes.mPtrNumMax = 0;
                ownBoxes.mPtrs = NULL;
                ownBoxes.setBuffer(8, b50);
                MysteryBoxData* oldestBox = NULL;
                GameDataFile* currentFile2 = getGameDataHolder()->getCurrentFile();
                s32 courseNum = currentFile2->mCourseNum;
                for (s32 j = 0; j < courseNum; j++) {
                    new (courseId) CourseId(j);
                    if (((CourseId*)courseId)->isMysteryBox() && ((CourseId*)courseId)->isWorldOpen()) {
                        MysteryBoxData* mysteryBox = getGameDataHolder()->getCurrentFile()->getMysteryBox(j);
                        if (!mysteryBox->mIsEmpty) {
                            if (!mysteryBox->mIsOpened) {
                                if (!mysteryBox->mIsReceived) {
                                    if (ownBoxes.mPtrNum < ownBoxes.mPtrNumMax) {
                                        ownBoxes.mPtrs[ownBoxes.mPtrNum] = mysteryBox;
                                        ownBoxes.mPtrNum++;
                                    }
                                } else {
                                    if (oldestBox) {
                                        s32 v6 = field<s32>(mysteryBox, 0x6C);
                                        s32 v7 = field<s32>(oldestBox, 0x6C);
                                        s32 v8 = field<s32>(mysteryBox, 0x68);
                                        s32 v9 = field<s32>(oldestBox, 0x68);
                                        if ((s32)((join(v6, 0) + join(~v7, 0) + join(((u32)v8 >= (u32)v9), 0)) >> 32) != 0) goto L64;
                                    }
                                    oldestBox = mysteryBox;
                                }
                            }
                        } else if (emptyBoxes.mPtrNumMax > emptyBoxes.mPtrNum) {
                            emptyBoxes.mPtrs[emptyBoxes.mPtrNum] = mysteryBox;
                            emptyBoxes.mPtrNum++;
                        }
                    }
                L64:;
                }
                s32 ptrNum = emptyBoxes.mPtrNum;
                if (ptrNum == 0) {
                    s32 ptrNum2 = ownBoxes.mPtrNum;
                    if (ptrNum2 == 0) {
                        if (!oldestBox) break;
                        box = oldestBox;
                        goto L84;
                    }
                    random = getRandom(ptrNum2);
                    if ((u32)ownBoxes.mPtrNum <= (u32)random) goto L83;
                    ptrs = ownBoxes.mPtrs;
                } else {
                    random = getRandom(ptrNum);
                    if ((u32)emptyBoxes.mPtrNum <= (u32)random) goto L83;
                    ptrs = emptyBoxes.mPtrs;
                }
                box = (MysteryBoxData*)ptrs[random];
                goto L84;
            L83:;
                box = NULL;
            L84:;
                if (!receive(box)) break;
            }
        }
        ((StreetPassLock*)streetPassLock)->~StreetPassLock();
    }
    GameDataFile* currentFile5 = getGameDataHolder()->getCurrentFile();
    s32 courseNum2 = currentFile5->mCourseNum;
    for (s32 k = 0; k < courseNum2; k++) {
        new (courseId2) CourseId(k);
        if (((CourseId*)courseId2)->isMysteryBox() && ((CourseId*)courseId2)->isWorldOpen()) {
            MysteryBoxData* mysteryBox2 = getGameDataHolder()->getCurrentFile()->getMysteryBox(k);
            if (mysteryBox2->mIsEmpty) {
                if (mysteryBox2->mStageType >= 0) {
                    mysteryBox2->tryRefill();
                } else {
                    s32 worldIndex = field<s32>(courseId2, 0x0);
                    mysteryBox2->setStageType((s8)getGameDataHolder()->getCurrentFile()->decideMysteryBoxStageType(worldIndex));
                }
            }
        }
    }
}

// Each Mii met and not yet handled brings a present to a Toad House of an open world, at most 3 at a time.
void HiddenMiiReader::placeKinopioHousePresents()
{
    sead::PtrArrayImpl freePresents;
    s32 b134[9];
    sead::PtrArrayImpl emptyPresents;
    s32 b104[9];
    sead::PtrArrayImpl waitingPresents;
    s32 bd4[13];
    s32 courseId[2];
    cfl::StoreData storeData;
    s32 courseId2[2];
    s32 random;
    void** ptrs;
    void* present;
    s32 metMiiIndex2;
    GameDataHolder* gameDataHolder = getGameDataHolder();
    if (gameDataHolder->mCommonData->mIsStreetPassAllowed && getGameDataHolder()->getCurrentFile()->isFlagOn("\203\114\203\155\203\163\203\111\203\156\203\105\203\130\203\166\203\214\203\133\203\223\203\147\217\211\203\166\203\214\203\103" /* キノピオハウスプレゼント初プレイ */)) {
        s32 metNum = getGameDataHolder()->mCommonData->mMetMiiList->getNum();
        s32 metMiiIndex_ = getGameDataHolder()->getCurrentFile()->getMetMiiIndex();
        if (metNum > metMiiIndex_) {
            do {
                GameDataFile* currentFile3 = getGameDataHolder()->getCurrentFile();
                s32 v4 = currentFile3->mCourseNum;
                emptyPresents.mPtrNum = 0;
                emptyPresents.mPtrNumMax = 0;
                emptyPresents.mPtrs = NULL;
                emptyPresents.setBuffer(9, b104);
                waitingPresents.mPtrNum = 0;
                waitingPresents.mPtrNumMax = 0;
                waitingPresents.mPtrs = NULL;
                waitingPresents.setBuffer(9, bd4);
                freePresents.mPtrNum = 0;
                freePresents.mPtrNumMax = 0;
                freePresents.mPtrs = NULL;
                freePresents.setBuffer(9, b134);
                for (s32 i = 0; i < v4; i++) {
                    new (courseId) CourseId(i);
                    if (((CourseId*)courseId)->isKinopioHousePresent() && ((CourseId*)courseId)->isWorldOpen()) {
                        KinopioHousePresentData* kinopioHousePresent = getGameDataHolder()->getCurrentFile()->getKinopioHousePresent(i);
                        if (!kinopioHousePresent->mIsEmpty) {
                            if (!kinopioHousePresent->mIsTaken) {
                                if (!kinopioHousePresent->hasPresent()) {
                                    if (freePresents.mPtrNum < freePresents.mPtrNumMax) {
                                        freePresents.mPtrs[freePresents.mPtrNum] = kinopioHousePresent;
                                        freePresents.mPtrNum++;
                                    }
                                } else if (waitingPresents.mPtrNum < waitingPresents.mPtrNumMax) {
                                    waitingPresents.mPtrs[waitingPresents.mPtrNum] = kinopioHousePresent;
                                    waitingPresents.mPtrNum++;
                                }
                            }
                        } else if (kinopioHousePresent->isRefillable() && emptyPresents.mPtrNumMax > emptyPresents.mPtrNum) {
                            emptyPresents.mPtrs[emptyPresents.mPtrNum] = kinopioHousePresent;
                            emptyPresents.mPtrNum++;
                        }
                    }
                }
                if (waitingPresents.mPtrNum >= 3) break;
                s32 ptrNum = emptyPresents.mPtrNum;
                if (ptrNum == 0) {
                    s32 ptrNum2 = freePresents.mPtrNum;
                    if (ptrNum2 == 0) break;
                    random = getRandom(ptrNum2);
                    if ((u32)freePresents.mPtrNum <= (u32)random) goto L97;
                    ptrs = freePresents.mPtrs;
                } else {
                    random = getRandom(ptrNum);
                    if ((u32)emptyPresents.mPtrNum <= (u32)random) goto L97;
                    ptrs = emptyPresents.mPtrs;
                }
                present = ptrs[random];
                goto L98;
            L97:;
                present = NULL;
            L98:;
                field<s32>(bd4, 0x24) = metMiiIndex_;
                GameDataHolder* gameDataHolder2 = getGameDataHolder();
                MetMiiList* metMiiList = gameDataHolder2->mCommonData->mMetMiiList;
                cfl::CreateID* createID = metMiiList->getCreateID(field<s32>(bd4, 0x24));
                field<s32>(bd4, 0x2C) = (s32)createID;
                if (findMii(&storeData, createID) && metMiiList->isNew(field<s32>(bd4, 0x24))) {
                    GameDataFile* currentFile6 = getGameDataHolder()->getCurrentFile();
                    s32 courseNum = currentFile6->mCourseNum;
                    for (s32 j = 0; j < courseNum; j++) {
                        new (courseId2) CourseId(j);
                        if (((CourseId*)courseId2)->isMysteryBox()) {
                            MysteryBoxData* mysteryBox = getGameDataHolder()->getCurrentFile()->getMysteryBox(j);
                            if (!mysteryBox->mIsEmpty && mysteryBox->mIsReceived) {
                                MysteryBoxData* mysteryBox2 = getGameDataHolder()->getCurrentFile()->getMysteryBox(j);
                                if (!mysteryBox2->mIsOpened && isMiiCreateID(&mysteryBox2->mMii, (cfl::CreateID*)field<s32>(bd4, 0x2C))) goto LED;
                            }
                        }
                    }
                    s32 metCount = metMiiList->getMetCount(field<s32>(bd4, 0x24));
                    ((KinopioHousePresentData*)present)->setPresent(&storeData, metCount + 1, field<s32>(bd4, 0x24));
                }
            LED:;
                getGameDataHolder()->getCurrentFile()->addMetMiiIndex();
                metMiiIndex2 = getGameDataHolder()->getCurrentFile()->getMetMiiIndex();
                metMiiIndex_ = metMiiIndex2;
            } while (metMiiIndex2 < metNum);
        }
    }
}

void KinopioHousePresentData::setPresent(cfl::StoreData* mii, s32 metCount, s32 metMiiIndex)
{
    if (mIsEmpty) mIsRefilled = true;
    mIsEmpty = false;
    copyMemory(mMii, mii, 0x60);
    mHasPresent = true;
    mIsTaken = false;
    mMetCount = metCount;
    mMetMiiIndex = metMiiIndex;
}

CourseSelectCursor::CourseSelectCursor(ProductStageStartParam* startParam)
{
    mCourseId.mWorldIndex = 0;
    mStartParam = startParam;
    mCourseId.mCourseIndex = 0;
    mTargetCourseIndex = -1;
    mTouchedCourseIndex = -1;
    s32 v = startParam->calcSerialIndex();
    mStartParam->findWorldAndCourse(&mCourseId.mWorldIndex, &mCourseId.mCourseIndex, v);
}

void CourseSelectScene::init()
{
    s32 courseId[35];
    BottomScreenCameraParam bottomScreenCameraParam2;
    s32 layoutInitInfo[4];
    BottomScreenCameraParam bottomScreenCameraParam;
    s32 courseId3[4];
    s32 courseId2[2];
    rp::createMiiParts();
    initRandomSeed();
    sead::FormatFixedSafeString<32> stageName;
    CourseId::fromStartParam((CourseId*)((sead::FormatFixedSafeString<128>*)courseId), mStartParam);
    if (!((CourseId*)((sead::FormatFixedSafeString<128>*)courseId))->isSpecialWorld()) {
        ProductStageStartParam* startParam = mStartParam;
        stageName.format("CourseSelectW%dStage", startParam->getWorldIndex() + 1);
    } else {
        stageName.format("CourseSelectS%dStage", ((CourseId*)((sead::FormatFixedSafeString<128>*)courseId))->getWorldNumber());
    }
    sead::Heap* heap = al::getCourseSelectResourceHeap();
    initAndLoadStageResource(stageName.cstr(), 1, heap);
    ProductStageStartParam* startParam2 = mStartParam;
    s32 worldIndex_ = startParam2->getWorldIndex();
    s32 courseNum = mStartParam->getCourseNum(worldIndex_);
    for (s32 i = 0; i < courseNum; i++) {
        field<s32>(courseId2, 0x0) = worldIndex_;
        field<s32>(courseId2, 0x4) = i;
        if (((CourseId*)courseId2)->isStage()) {
            new (((sead::FormatFixedSafeString<128>*)courseId)) sead::FormatFixedSafeString<128>();
            ((al::LayoutInitInfo*)layoutInitInfo)->unkC = mStartParam->getScenario(worldIndex_, i);
            const char* stageName2 = mStartParam->getStageName(worldIndex_, i);
            al::makeStageDataArchivePath(((sead::FormatFixedSafeString<128>*)courseId), stageName2, ((al::LayoutInitInfo*)layoutInitInfo)->unkC, "Map");
            requestLoadStageArchive((*(sead::FormatFixedSafeString<128>*)courseId), al::getCourseSelectResourceHeap());
        }
    }
    MysteryBoxStreetPass* p = new MysteryBoxStreetPass();
    mMysteryBoxStreetPass = p;
    (p)->receiveAll();
    al::MiiSystem* miiSystem = getMiiSystem();
    miiSystem->mHiddenMiiReader->placeKinopioHousePresents();
    initSceneObjHolder();
    initActorFactory();
    initLiveActorKit();
    copy<5>(&bottomScreenCameraParam2.mDistance, (void*)data_003B16E8);
    bottomScreenCameraParam2.mFactor = data_003B16FC;
    bottomScreenCameraParam2.mTarget = *&sead::Vector3f::zero;
    void* p2 = operator new(0x38);
    void* p3 = p2;
    if (p3) {
        new (p3) BottomScreenStereoCamera("\217\343\211\346\226\312\202\122\202\143" /* 上画面３Ｄ */, bottomScreenCameraParam2, al::getTopScreenAspect());
        p2 = p3;
    }
    mMainCamera = (BottomScreenStereoCamera*)p2;
    setSceneCamera((sead::LookAtCamera*)field<s32>(p2, 0x4), (sead::PerspectiveProjection*)field<s32>(p2, 0x8), (sead::StereoCamera*)field<s32>(p2, 0x2C));
    f32 x63 = data_003B1704;
    f32 x64 = data_003B1708;
    f32 x65 = data_003B170C;
    f32 x66 = data_003B1710;
    f32 x67 = data_003B1714;
    f32 x68 = data_003B1718;
    f32 x69 = data_003B171C;
    bottomScreenCameraParam.mTarget.x = data_003B1700;
    bottomScreenCameraParam.mTarget.y = x63;
    bottomScreenCameraParam.mTarget.z = x64;
    bottomScreenCameraParam.mDistance = x65;
    bottomScreenCameraParam.mPitchDegree = x66;
    bottomScreenCameraParam.mYawDegree = x67;
    bottomScreenCameraParam.mFovyDegree = x68;
    bottomScreenCameraParam.mDepthLevel = x69;
    bottomScreenCameraParam.mFactor = data_003B1720;
    bottomScreenCameraParam.mTarget.x = -474.0f;
    bottomScreenCameraParam.mTarget.y = -103.0f;
    bottomScreenCameraParam.mTarget.z = 0.0f;
    void* p4 = operator new(0x38);
    void* p5 = p4;
    if (p5) {
        new (p5) BottomScreenStereoCamera("\203\101\203\103\203\145\203\200\203\130\203\147\203\142\203\116" /* アイテムストック */, bottomScreenCameraParam, al::getTopScreenAspect());
        p4 = p5;
    }
    mItemStockCamera = (BottomScreenStereoCamera*)p4;
    initLayoutKit();
    new (((al::LayoutInitInfo*)layoutInitInfo)) al::LayoutInitInfo();
    al::initLayoutInitInfo(((al::LayoutInitInfo*)layoutInitInfo), mLiveActorKit);
    al::ByamlIter byamlIter;
    al::ActorInitInfo actorInitInfo;
    al::initActorInitInfo(&actorInitInfo, byamlIter, ((al::LayoutInitInfo*)layoutInitInfo), mLiveActorKit);
    initSound("CourseSelectScene", 0, &sSoundListenerTargetCamera, "\203\122\201\133\203\130\203\132\203\214\203\116\203\147\220\352\227\160\203\212\203\130\203\151\201\133\210\312\222\165" /* コースセレクト専用リスナー位置 */, "CourseSelectScene", 4);
    rp::createCameraShaker(mMainCamera->mProjection);
    void* p6 = operator new(8);
    void* p7 = p6;
    if (p7) {
        ProductStageStartParam* startParam3 = mStartParam;
        p6 = p7;
        new (p6) CourseSelectWorldIndex(startParam3->getWorldIndex());
    }
    al::setSceneObj((al::ISceneObj*)p6, cSceneObjId_CourseSelectWorldIndex);
    CommonLayoutHolder* p8 = new CommonLayoutHolder();
    al::setSceneObj((al::ISceneObj*)p8, cSceneObjId_CommonLayoutHolder);
    rp::useMessageWindow();
    initFog(mStageResourceKeeper->getResourceDesign(), 1);
    initLight(mStageResourceKeeper->getResourceDesign(), 1);
    mCursor = new CourseSelectCursor(mStartParam);
    void* p10 = operator new(64);
    void* p11 = p10;
    if (p11) {
        ProductStageStartParam* startParam4 = mStartParam;
        p10 = p11;
        new (p10) CourseSelectPlayer("\203\122\201\133\203\130\221\111\221\360\203\166\203\214\203\103\203\204\201\133" /* コース選択プレイヤー */, startParam4->getCourseIndex(), 0x320);
    }
    mPlayer = (CourseSelectPlayer*)p10;
    ((CourseSelectPlayer*)p10)->init(&actorInitInfo);
    BottomScreenStereoCamera* mainCamera = mMainCamera;
    sead::Vector3f* trans = &mPlayer->getTrans();
    mainCamera->mTarget.x = trans->x;
    mainCamera->mTarget.y = 190.0f;
    mainCamera->mTarget.z = 0.0f;
    void* p12 = operator new(0x8C);
    void* p13 = p12;
    if (p13) {
        new (p13) CourseSelectWorld(mStartParam, mCursor->mCourseId.mWorldIndex, actorInitInfo, (*(al::LayoutInitInfo*)layoutInitInfo));
        p12 = p13;
    }
    mWorld = (CourseSelectWorld*)p12;
    al::initCreateActorNoPlacementInfo((al::LiveActor*)p12, actorInitInfo);
    mWorld->mCourseIndex = mCursor->mCourseId.mCourseIndex;
    mWorld->updateIcons(mPlayer);
    mLayout = new CourseSelectLayout("\203\122\201\133\203\130\203\132\203\214\203\116\203\147\203\214\203\103\203\101\203\105\203\147" /* コースセレクトレイアウト */, mStartParam, &actorInitInfo, (s32)((al::LayoutInitInfo*)layoutInitInfo));
    mCinemaFrame = new al::WipeSimple("\203\126\203\154\203\175\203\164\203\214\201\133\203\200" /* シネマフレーム */, "CinemaFrame", (*(al::LayoutInitInfo*)layoutInitInfo), NULL);
    mPauseMenu = new PauseMenuMap("\203\174\201\133\203\131\203\201\203\152\203\205\201\133" /* ポーズメニュー */, (*(al::LayoutInitInfo*)layoutInitInfo));
    mWipeFadeWhite = new DualWipe("\224\222\203\164\203\106\201\133\203\150" /* 白フェード */, "WipeFadeWhite", "WipeFadeWhiteD", (*(al::LayoutInitInfo*)layoutInitInfo), 0);
    al::initPlacementMap(this, mStageResourceKeeper->getResourceMap(), actorInitInfo, "ObjInfo");
    rp::getCommonLayoutHolder()->createLayouts((*(al::LayoutInitInfo*)layoutInitInfo));
    endInit(actorInitInfo);
    initNerve(&sCourseSelectSceneNrvWait, 2);
    mStateStart = new CourseSelectStateStart(this, mStartParam, mMysteryBoxStreetPass, actorInitInfo, (*(al::LayoutInitInfo*)layoutInitInfo));
    mStateExit = new CourseSelectStateExit(this, mStartParam);
    al::initNerveState((al::IUseNerve*)this, mStateStart, &sCourseSelectSceneNrvStart, "Start");
    al::initNerveState((al::IUseNerve*)this, mStateExit, &sCourseSelectSceneNrvExit, "Exit");
    mLiveActorKit->endInit();
    ProductStageStartParam* startParam5 = mStartParam;
    s32 worldIndex2_ = startParam5->getWorldIndex();
    s32 courseNum3 = mStartParam->getCourseNum(worldIndex2_);
    for (s32 j = 0; j < courseNum3; j++) {
        field<s32>(courseId3, 0x0) = worldIndex2_;
        field<s32>(courseId3, 0x4) = j;
        if (((CourseId*)courseId3)->isStage()) {
            new (((sead::FormatFixedSafeString<128>*)courseId)) sead::FormatFixedSafeString<128>();
            s32 v93 = mStartParam->getScenario(worldIndex2_, j);
            al::makeStageDataArchivePath(((sead::FormatFixedSafeString<128>*)courseId), mStartParam->getStageName(worldIndex2_, j), v93, "Map");
            al::findOrCreateResource((*(sead::FormatFixedSafeString<128>*)courseId));
        }
    }
}

void CourseSelectScene::appear()
{
    al::Scene::appear();
}

void CourseSelectScene::drawSub()
{
    sead::StereoCamera* stereoCamera = mMainCamera->mStereoCamera;
    sead::StereoCamera* stereoCamera2 = mItemStockCamera->mStereoCamera;
    drawModel(&stereoCamera->mRightCamera, &stereoCamera->mRightProjection, false);
    drawUpperLayout(&stereoCamera2->mRightCamera, &stereoCamera2->mRightProjection, false);
}

void CourseSelectScene::drawMain()
{
    sead::StereoCamera* stereoCamera = mMainCamera->mStereoCamera;
    sead::StereoCamera* stereoCamera2 = mItemStockCamera->mStereoCamera;
    drawModel(&stereoCamera->mLeftCamera, &stereoCamera->mLeftProjection, true);
    drawUpperLayout(&stereoCamera2->mLeftCamera, &stereoCamera2->mLeftProjection, true);
}

// The layouts of the upper screen for one eye (main or sub), with the stocked item (3D) between them.
void CourseSelectScene::drawUpperLayout(sead::Camera* camera, sead::Projection* projection, bool isLeftEye)
{
    al::LayoutStereoCamera* layoutCamera = rp::getUpperLayoutCamera(mLayoutKit);

    rp::setLayoutProjection(mLayoutKit, isLeftEye, true);
    al::drawKit(mLiveActorKit, "\202\121\202\143\203\101\203\103\203\122\203\223\201\151\217\343\211\346\226\312\201\152" /* ２Ｄアイコン（上画面） */);
    if (isLeftEye) {
        mLiveActorKit->mEffectSystem->drawGroup(layoutCamera->mProjectionLeft, layoutCamera->mViewLeft, 2);
    } else {
        mLiveActorKit->mEffectSystem->drawGroup(layoutCamera->mProjectionRight, layoutCamera->mViewRight, 2);
    }

    rp::setLayoutProjection(mLayoutKit, isLeftEye, false);
    al::drawKit(mLiveActorKit, "\202\121\202\143\203\170\201\133\203\130\201\151\217\343\211\346\226\312\201\152" /* ２Ｄベース（上画面） */);

    al::clearTopScreenDepth();
    mLayout->drawFrame(&camera->mMatrix);
    sGraphics->lockDrawContext();
    mLiveActorKit->mModelRenderer->startRecord(camera, projection);
    al::drawKit(mLiveActorKit, "\202\122\202\143\201\151\203\101\203\103\203\145\203\200\203\130\203\147\203\142\203\116\201\152" /* ３Ｄ（アイテムストック） */);
    nngxUpdateState(0x3FFF);
    sGraphics->unlockDrawContext();

    al::drawKit(mLiveActorKit, "\202\121\202\143\201\151\217\343\211\346\226\312\201\152" /* ２Ｄ（上画面） */);
    if (isLeftEye) {
        mLiveActorKit->mEffectSystem->drawGroup(layoutCamera->mProjectionLeft, layoutCamera->mViewLeft, 3);
    } else {
        mLiveActorKit->mEffectSystem->drawGroup(layoutCamera->mProjectionRight, layoutCamera->mViewRight, 3);
    }
}

CourseSelectScene::CourseSelectScene(ProductStageStartParam* startParam, WipeHolder* wipeHolder)
{
    mCursor = NULL;
    mPlayer = NULL;
    mWorld = NULL;
    mLayout = NULL;
    mStateStart = NULL;
    mStateExit = NULL;
    mMainCamera = NULL;
    mItemStockCamera = NULL;
    mCinemaFrame = NULL;
    mMysteryBoxStreetPass = NULL;
    mStartParam = startParam;
    mWipeHolder = wipeHolder;
}

CourseSelectScene::~CourseSelectScene()
{
    rp::finalizeMiiSystem();
}

void CourseSelectWorld::updateIcons(CourseSelectPlayer* player)
{
    s32 nearestCourse;
    s32 rate[2];
    nearestCourse = -1;
    field<f32>(rate, 0x0) = 0.0f;
    player->calcNearestCourse(&nearestCourse, (f32*)rate);
    for (s32 i = 0; mCourses.mPtrNum > i; i++) {
        if ((u32)mCourses.mPtrNum > (u32)i) {
            CourseSelectCourse* icon = mCourses.unsafeAt(i);
            if (icon) icon->setFadeRate(i != nearestCourse ? 0.0f : field<f32>(rate, 0x0));
        }
    }
}

void CourseSelectLayout::drawFrame(sead::Matrix34f* projection)
{
    al::LiveActor* stockItem = mFrame->mStockItem;
    if (!stockItem) return;
    al::setModelMtx(stockItem, projection);
}

void CourseSelectPlayer::init(al::ActorInitInfo* info)
{
    s32 playerActorInitInfo[4];
    PlayerSoundReplacer* playerSoundReplacer = rp::getPlayerSoundReplacer();
    const char**p = getCourseSelectAnimationNames();
    ((PlayerActorInitInfo*)playerActorInitInfo)->mArchiveNames = rp::getPlayerArchiveNames();
    ((PlayerActorInitInfo*)playerActorInitInfo)->mAnimArchiveNames = (PlayerAnimArchiveNames*)p;
    ((PlayerActorInitInfo*)playerActorInitInfo)->mSoundReplacer = playerSoundReplacer;
    mActor = rp::createPlayerModel((PlayerFigure)rp::getStartPlayerFigure(), *info, (*(PlayerActorInitInfo*)playerActorInitInfo), sead::Vector3f::zero, sead::Vector3f::zero, NULL, NULL);
    if (rp::getStartPlayerFigure() == 1) {
        nw::snd::writeSequenceGlobalVariable(0, 1);
    } else {
        nw::snd::writeSequenceGlobalVariable(0, 0);
    }
    al::LiveActor* actor = mActor;
    actor->appear();
    al::LiveActor* actor2 = mActor;
    al::AudioKeeper* audioKeeper = actor2->getAudioKeeper();
    al::setSeVolume(audioKeeper->mVolumeControl, 0.8f);
    al::onDrawClipping(mActor);
    if (rp::calcClearedCourseNum() == 0) mWaitActionName = "WaitPanic";
    initNerve(&sCourseSelectPlayerNrvWait, 0);
    s32 courseIndex = mCourseIndex;
    mIsRunOn = false;
    setTargetCourse(courseIndex, false);
    mPrevCourseIndex = mCourseIndex;
    f32 y = mTargetTrans.y;
    f32 z = mTargetTrans.z;
    mStartTrans.x = mTargetTrans.x;
    mStartTrans.y = y;
    mStartTrans.z = z;
    al::setTrans(mActor, mTargetTrans);
    mRunStep = 0;
    al::setNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvWait);
}

bool MysteryBoxStreetPass::receive(MysteryBoxData* box)
{
    MysteryBoxData mysteryBoxData;
    bool v = readMessage(&mysteryBoxData);
    if (v) {
        box->copy(&mysteryBoxData);
        v = true;
    }
    return v;
}

bool MysteryBoxStreetPass::readMessage(MysteryBoxData* box)
{
    s32 stream[8];
    s32 result;
    s32 v = getMiiPackSize(1);
    s32 messageSize = v + (getStageCourseNum() << 1) + 5 & ~3;
    if (popStreetPassMessage(mBuffer, messageSize) != 0) {
        result = 0;
    } else {
        new (stream) sead::RamReadStream(mBuffer, messageSize, 0);
        s32 v7 = box->readMessage((sead::RamReadStream*)stream, mWrappedPack, mUnwrapWork);
        field<s32>(stream, 0x0) = (s32)data_003D99F0;
        result = v7;
    }
    return result;
}

bool HiddenMiiReader::findMii(cfl::StoreData* mii, cfl::CreateID* id)
{
    cfl::HiddenMiiData hiddenMiiData;
    u16 index;
    void* buffer = mBuffer;
    s32 v = (s32)mii & ~0xFF | 0;
    if (!mIsOpen && cfl::openHiddenDatabase(buffer) == cCflResult_Success) {
        v = v & ~0xFF | 1;
        mIsOpen = true;
    }
    cfl::getHiddenDatabaseBufferSize();
    if (!cfl::findHiddenMii(&index, id)) {
        if ((s8)v == 0) return false;
    } else {
        s32 isOpenedHere = (s8)v;
        if (cfl::getHiddenMii(&hiddenMiiData, index) == cCflResult_Success) {
            if (isOpenedHere != 0) {
                mIsOpen = false;
                cfl::closeHiddenDatabase();
            }
            makeStoreData(mii, &hiddenMiiData);
            return true;
        }
        if (isOpenedHere == 0) return false;
    }
    mIsOpen = false;
    cfl::closeHiddenDatabase();
    return false;
}

StreetPassLock::StreetPassLock()
{
    mResult = alProjectInterface::getSystemKit()->mStreetPassSystem->lock();
}

StreetPassLock::~StreetPassLock()
{
    if (mResult == 0) {
        al::SystemKit* systemKit = alProjectInterface::getSystemKit();
        systemKit->mStreetPassSystem->unlock();
    }
}

void initRandomSeed()
{
    sead::TickTime tickTime;
    initRandom(sGlobalRandom, tickTime.mTickLow);
}

s32 popStreetPassMessage(void* buffer, s32 size)
{
    s32 index = alProjectInterface::getSystemKit()->mStreetPassSystem->getMessageNum(0) - 1;
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    s32 result = systemKit->mStreetPassSystem->readMessage(buffer, size, index, 0);
    if (result != 0) return result;
    return alProjectInterface::getSystemKit()->mStreetPassSystem->deleteMessage(index, 0);
}

s32 getStreetPassMessageNum()
{
    return alProjectInterface::getSystemKit()->mStreetPassSystem->getMessageNum(0);
}

s32 ProductStageStartParam::getScenario(s32 worldIndex, s32 courseIndex)
{
    return rp::getCourseList()->getScenario(worldIndex, courseIndex);
}

MysteryBoxStreetPass::MysteryBoxStreetPass()
{
    mBuffer = NULL;
    mWrappedPack = NULL;
    mUnwrapWork = NULL;
    s32 v = getMiiPackSize(1);
    mBuffer = (u8*)operator new[](v + (getStageCourseNum() << 1) + 5 & ~3);
    void* p = operator new[](getMiiPackSize(1));
    mWrappedPack = (cfl::WrappedPack*)p;
    cfl::initWrappedPack((cfl::WrappedPack*)p, 1);
    mUnwrapWork = (cfl::UnwrapWork*)operator new(0x28);
    void* p2 = sead::allocFromCurrentHeap(cfl::getUnwrapBufferSize(2, 1), 4);
    cfl::initUnwrapWork(mUnwrapWork, p2, 0, 2, 1);
}

sead::Heap* al::getCourseSelectResourceHeap()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    return systemKit->mMemorySystem->mCourseSelectResourceHeap;
}

void requestLoadStageArchive(const sead::SafeString& path, sead::Heap* heap)
{
    sead::FormatFixedSafeString<256> string("%s.szs", path.cstr());
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    systemKit->mFileLoader->requestLoadArchive(string, heap, NULL);
}

sead::Heap* al::getSceneResourceHeap()
{
    al::SystemKit* systemKit = alProjectInterface::getSystemKit();
    return systemKit->mMemorySystem->mSceneResourceHeap;
}

void al::makeStageDataArchivePath(sead::BufferedSafeString* path, const char* stageName, s32 scenario, const char* dataName)
{
    path->format("StageData/%s%s%d", stageName, dataName, scenario);
}

bool CourseId::isWorldOpen()
{
    s32 worldIndex = mWorldIndex;
    s32 v = worldIndex;
    if (isLastWorldSecondHalf(worldIndex)) v--;
    return ::isWorldOpen(v);
}

s32 GameDataFile::getMetMiiIndex()
{
    s32 metMiiIndex = mMetMiiIndex;
    if (metMiiIndex < 0) {
        metMiiIndex = 0;
    } else if (metMiiIndex > 128) {
        metMiiIndex = 128;
    }
    return metMiiIndex;
}

void MysteryBoxData::setStageType(s32 stageType)
{
    __aeabi_memclr(this, 0x60);
    mStageType = stageType;
    mStarNum = 0;
    mIsAssistBlockUnused = false;
    field<s32>(this, 0x68) = 0;
    field<s32>(this, 0x6C) = 0;
    mIsEmpty = false;
    mIsReceived = false;
    mIsOpened = false;
}

s32 decideMysteryBoxStageType(s32 worldIndex)
{
    return getGameDataHolder()->getCurrentFile()->decideMysteryBoxStageType(worldIndex);
}

// The next one of a fixed order for each world; stages from 30 on only for a save file with at least two stars.
s32 GameDataFile::decideMysteryBoxStageType(s32 worldIndex)
{
    s32 starNum = calcStarNum();
    s32 stageType = getMysteryBoxStageType(worldIndex, mMysteryBoxOrder);
    s32 nextOrder = (s8)modi(mMysteryBoxOrder + 0x1E, 0x1D);
    mMysteryBoxOrder = nextOrder;
    if (starNum < 2 && stageType >= 0x1E) {
        stageType = getMysteryBoxStageType(worldIndex, nextOrder);
        mMysteryBoxOrder = modi(mMysteryBoxOrder + 0x1E, 0x1D);
    }
    return stageType;
}

s32 getRandom(s32 max)
{
    return toInt(0.0f + sGlobalRandom->getF32() * (f32)max);
}

s32 getMiiPackSize(s32 num)
{
    return (num * 7 << 4) + 0x18;
}

void sead::DateTime::diff(sead::DateSpan* span, sead::DateTime* time, s32 otherLow, s32 otherHigh)
{
    s32 v = field<s32>(time, 0x0);
    s32 v2 = field<s32>(time, 0x4) - otherHigh - (((u32)v >= (u32)otherLow) ^ 1);
    field<s32>(span, 0x0) = v - otherLow;
    field<s32>(span, 0x4) = v2;
}

s32 getCurrentFileIndex()
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    return gameDataHolder->mFileIndex;
}

void setSceneCamera(sead::LookAtCamera* camera, sead::PerspectiveProjection* projection, sead::StereoCamera* stereoCamera)
{
    al::getLiveActorKit();
    al::getLiveActorKit()->mSceneCameraInfo->mLookAtCamera = camera;
    al::getLiveActorKit();
    al::getLiveActorKit()->mSceneCameraInfo->mProjection = projection;
    al::getLiveActorKit();
    al::getLiveActorKit()->mSceneCameraInfo->mStereoCamera = stereoCamera;
}

bool CourseList::findWorldAndCourse(s32* worldIndex, s32* courseIndex, s32 serialIndex)
{
    s32 firstIndex = 0;
    WorldTable* worldTable = mWorldTable;
    s32 world = firstIndex;
    s32 worldNum = worldTable ? worldTable->mWorldNum : 0;
    if (worldNum > 0) {
        for (;;) {
            s32 courseNum = worldTable ? worldTable->mWorlds[world]->mCourseNum : 0;
            if (firstIndex <= serialIndex && serialIndex < firstIndex + courseNum) break;
            world++;
            firstIndex += courseNum;
            if (world >= worldNum) return false;
        }
        *worldIndex = world;
        *courseIndex = serialIndex - firstIndex;
        return true;
    }
    return false;
}

void NamedFlags::clear()
{
    mFlags = 0;
}

MysteryBoxData::MysteryBoxData()
{
    mStageType = -1;
    mStarNum = 0;
    mIsAssistBlockUnused = false;
    mIsEmpty = true;
    mIsReceived = false;
    mIsOpened = false;
    field<s32>(this, 0x68) = 0;
    field<s32>(this, 0x6C) = 0;
    __aeabi_memclr(this, 0x60);
    mStageType = -1;
    mStarNum = 0;
    mIsAssistBlockUnused = false;
    mIsEmpty = true;
    mIsReceived = false;
    mIsOpened = false;
    field<s32>(this, 0x68) = 0;
    field<s32>(this, 0x6C) = 0;
}

s32 ProductStageStartParam::calcSerialIndex()
{
    return rp::getCourseList()->calcSerialIndex(mWorldIndex, mCourseIndex);
}

// Numbers the courses of all worlds in one row.
s32 CourseList::calcSerialIndex(s32 worldIndex, s32 courseIndex)
{
    WorldTable* worldTable = mWorldTable;
    s32 serialIndex = 0;
    s32 world = 0;
    if (worldIndex > 0) {
        do {
            WorldEntry* courseNum = worldTable ? worldTable->mWorlds[world] : NULL;
            world++;
            if (worldTable) courseNum = (WorldEntry*)courseNum->mCourseNum;
            serialIndex = (s32)((u8*)courseNum + serialIndex);
        } while (world < worldIndex);
    }
    return serialIndex + courseIndex;
}

const char* ProductStageStartParam::getStageName(s32 worldIndex, s32 courseIndex)
{
    return rp::getCourseList()->getStageName(worldIndex, courseIndex);
}

const char* CourseList::getStageName(s32 worldIndex, s32 courseIndex)
{
    return mWorldTable->mWorlds[worldIndex]->mCourses[courseIndex]->mStageName;
}

s32 ProductStageStartParam::getCourseNum(s32 worldIndex)
{
    return rp::getCourseList()->getCourseNum(worldIndex);
}

s32 modi(s32 a, s32 b)
{
    return a % b;
}

s32 getMysteryBoxStageType(s32 worldIndex, s32 order)
{
    return data_003E2750[worldIndex * 29 + order];
}

bool CourseId::isKinopioHousePresent()
{
    s32 v;
    if (getCourseType() == cCourseType_KinopioHousePresent) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

bool isMiiCreateID(cfl::StoreData* mii, cfl::CreateID* id)
{
    cfl::AdditionalInfo additionalInfo;
    bool v2;
    if (cfl::getAdditionalInfo(&additionalInfo, cCflDataSource_StoreDataOfficial, mii, 0, false) != cCflResult_Success) {
        v2 = false;
    } else {
        v2 = cfl::isCreateIDEqual(&additionalInfo.mCreateID, id);
        if (v2) v2 = true;
    }
    return v2;
}

bool isEqualMii(cfl::StoreData* a, cfl::StoreData* b)
{
    cfl::AdditionalInfo additionalInfo;
    s32 b50[17];
    bool v3;
    if (cfl::getAdditionalInfo(&additionalInfo, cCflDataSource_StoreDataOfficial, a, 0, false) == cCflResult_Success && cfl::getAdditionalInfo((cfl::AdditionalInfo*)b50, cCflDataSource_StoreDataOfficial, b, 0, false) == cCflResult_Success) {
        v3 = cfl::isCreateIDEqual(&additionalInfo.mCreateID, (cfl::CreateID*)((s32)b50 + 0x2C));
        if (v3) return true;
    } else {
        v3 = false;
    }
    return v3;
}

void makeStoreData(cfl::StoreData* storeData, cfl::HiddenMiiData* mii)
{
    cfl::makeStoreData(storeData, mii, true, NULL);
}

cfl::CreateID* MetMiiList::getCreateID(s32 index)
{
    return &mCreateIDs[index];
}

void MetMiiList::write(sead::Stream* stream)
{
    stream->writeMemBlock(this, 8);
    stream->writeMemBlock((void*)mMetCounts, 0x180);
    stream->writeMemBlock((void*)mCreateIDs, 0x500);
}

bool MetMiiList::isNew(s32 index)
{
    s32 currentFileIndex = getCurrentFileIndex();
    return 1 & ~(mMetCounts[index * 3 + currentFileIndex] >> 7);
}

// An empty house can get a new present after 20 hours.
bool KinopioHousePresentData::isRefillable()
{
    sead::DateTime dateTime;
    sead::DateSpan dateSpan;
    s32 result;
    if (!mIsEmpty) {
        result = mHasPresent ^ 1;
    } else {
        field<s32>(&dateTime, 0x0) = 0;
        field<s32>(&dateTime, 0x4) = 0;
        dateTime.setNow();
        sead::DateTime::diff(&dateSpan, &dateTime, field<s32>(this, 0x8), field<s32>(this, 0xC));
        s32 v6 = field<s32>(&dateSpan, 0x0);
        s32 v7 = field<s32>(&dateSpan, 0x4);
        s32 minutesHigh = (s32)((join(v6, v7) / join(0x3C, 0)) >> 32);
        s32 minutes = (s32)(join(v6, v7) / join(0x3C, 0));
        result = minutesHigh - (((u32)minutes >= 0x4B0) ^ 1) >= 0 ? 1 : 0;
    }
    return result;
}

void ProductStageStartParam::findWorldAndCourse(s32* worldIndex, s32* courseIndex, s32 serialIndex)
{
    rp::getCourseList()->findWorldAndCourse(worldIndex, courseIndex, serialIndex);
}

bool StreetPassLock::isFailed()
{
    s32 result = mResult;
    if (result != 0) result = 1;
    return result;
}
