#include "Scene/CourseSelectCourseParts.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Demo/DemoEndRollPhoto.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Layout/BalloonMiiIcon.hpp"
#include "Layout/BalloonMiiIconParts.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CollectCoinBoard.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/SpotlightParts.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutHide.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/RumbleCalculatorCosMultLinear.hpp"
#include "Library/Model/AnimPlayerSklName.hpp"
#include "Library/Nerve/CollectCoinBoardNrvWait.hpp"
#include "Library/Nerve/CourseMiniatureNrvReaction.hpp"
#include "Library/Nerve/CourseMiniatureNrvWait.hpp"
#include "Library/Nerve/CourseSelectCourseNrvBoardEnd.hpp"
#include "Library/Nerve/CourseSelectCourseNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SeHoldByName.hpp"
#include "MapObj/CourseSelectWorld.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerActionPropeller.hpp"
#include "Raw.hpp"
#include "Save/CourseState.hpp"
#include "Save/CourseStateCalc.hpp"
#include "Save/GameDataCourseCtor.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Save/GameDataFlag.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Save/WorldOpen.hpp"
#include "Scene/CourseMiniature.hpp"
#include "Scene/CourseMiniatureReaction.hpp"
#include "Scene/CourseSelectCourse.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/CourseSelectSceneUtil.hpp"
#include "Scene/CourseState.hpp"
#include "Sequence/LastWorldSecondHalf.hpp"
#include "Sound/PaneMovementSoundCurve.hpp"
#include "Stage/CourseType.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void CourseSelectCourse::initPoint(const sead::Vector3f& trans, const al::ActorInitInfo& info, const CourseId& courseId)
{
    CourseState courseState;
    s32 archiveName;
    mPoint = new al::LiveActor("\203\122\201\133\203\130\203\174\203\103\203\223\203\147" /* コースポイント */);
    if (((CourseId&)courseId).isStage()) {
        archiveName = (s32)"CoursePointL";
    } else {
        archiveName = (s32)"CoursePointS";
    }
    al::initChildActorWithArchiveNameNoPlacementInfo(mPoint, info, (const char*)archiveName, NULL);
    al::setTrans(mPoint, trans);
    al::LiveActor* point = mPoint;
    point->makeActorAppeared();
    const char* actionName = "Blue";
    calcCourseState(&courseState, mSerialIndex);
    switch (courseState) {
    case cCourseState_New: case cCourseState_NewOther:
        actionName = "Red";
        break;
    case cCourseState_Closed:
        actionName = "Black";
        break;
    case cCourseState_Present:
        actionName = "Green";
        break;
    case cCourseState_Used:
        actionName = "White";
        break;
    case cCourseState_Normal: case cCourseState_NormalOther: default:
        break;
    }
    al::tryStartAction(mPoint, actionName);
}

// The layouts show when the player is halfway to the course.
void CourseSelectCourse::setFadeRate(f32 rate)
{
    CollectCoinBoard* collectCoinBoard = mCollectCoinBoard;
    if (collectCoinBoard) collectCoinBoard->setFadeRate(rate);
    BalloonMiiIcon* mysteryBoxMii = mMysteryBoxMii;
    if (mysteryBoxMii) mysteryBoxMii->setFadeRate(rate);
    BalloonMiiIcon* presentMii = mPresentMii;
    if (!presentMii) return;
    presentMii->setFadeRate(rate);
}

void CourseSelectCourse::updatePoint()
{
    CourseState courseState;
    const char* actionName = "Blue";
    calcCourseState(&courseState, mSerialIndex);
    switch (courseState) {
    case cCourseState_New: case cCourseState_NewOther:
        actionName = "Red";
        break;
    case cCourseState_Closed:
        actionName = "Black";
        break;
    case cCourseState_Present:
        actionName = "Green";
        break;
    case cCourseState_Used:
        actionName = "White";
        break;
    case cCourseState_Normal: case cCourseState_NormalOther: default:
        break;
    }
    al::tryStartAction(mPoint, actionName);
}

void CourseSelectCourse::initMiniature(const sead::Vector3f& trans, const char* miniatureName, const al::ActorInitInfo& info, const CourseId& courseId)
{
    sead::Vector3f offsetTrans;
    sead::Vector3f offset;
    sead::Vector3f modelTrans;
    bool isRotate;
    s32 isEmpty;
    const char* actionName;
    al::LiveActor* model;
    const char* suffix;
    const char* modelName = miniatureName;
    CourseType type = ((CourseId&)courseId).getCourseType();
    f32 x = sCourseMiniatureOffset.x;
    f32 y = sCourseMiniatureOffset.y;
    offset.z = sCourseMiniatureOffset.z;
    offset.x = x;
    offset.y = y;
    if (type == cCourseType_Championship) {
        al::findOrCreateResource("ObjectData/MiniatureChampionship");
    } else if (type != cCourseType_Dokan && type != (CourseType)9) {
        goto L3F;
    }
    if (!((CourseId&)courseId).isSpecialWorld()) {
        al::findOrCreateResource("ObjectData/MiniatureSignboard");
        al::findOrCreateResource("ObjectData/MiniatureDokan");
    } else {
        al::findOrCreateResource("ObjectData/MiniatureDokanSpecial");
    }
    if (type == (CourseType)9) {
        modelName = "MiniatureSignboard";
        offset = *&sSignboardMiniatureOffset;
    } else if (type == cCourseType_Dokan && ((CourseId&)courseId).isSpecialWorld()) {
        modelName = "MiniatureDokanSpecial";
    }
L3F:;
    offsetTrans.setAdd(trans, offset);
    modelTrans = offsetTrans;
    mMiniature = new CourseMiniature("\203\176\203\152\203\140\203\205\203\101\212\307\227\235" /* ミニチュア管理 */);
    if (((CourseId&)courseId).isSpecialWorld() && al::isEqualString(modelName, "MiniatureLavaWheel")) {
        suffix = "Special";
    } else {
        suffix = NULL;
    }
    s32 isClosed = isCourseClosed(mSerialIndex);
    if (!((CourseId&)courseId).isNormal()) {
        if (!((CourseId&)courseId).isKoopaBattleShip()) {
            isRotate = ((CourseId&)courseId).isMysteryBox();
            if (!isRotate) goto LDD;
        }
    } else if (al::isEqualString(modelName, "MiniatureTeresaHouse") || al::isEqualString(modelName, "MiniatureCaveClimb") || al::isEqualString(modelName, "MiniatureCloudLiftScroll") || al::isEqualString(modelName, "MiniatureKoopaFortress")) {
        isRotate = false;
        goto LDD;
    }
    isRotate = true;
LDD:;
    mMiniature->initModel(info, modelName, modelTrans, isRotate, isClosed, suffix);
    if (isKoopaMiniature(modelName)) {
        bool isCleared = isCourseCleared(mSerialIndex);
        mMiniature->initFlag(info, modelName, isCleared);
    }
    if (isExistCourseLock(mSerialIndex)) {
        bool isLocked = isCourseClosed(mSerialIndex);
        mMiniature->initLock(info, isLocked);
    }
    if (((CourseId&)courseId).isMysteryBox() || ((CourseId&)courseId).isKinopioHousePresent()) {
        s32 serialIndex = mSerialIndex;
        if (!((CourseId&)courseId).isMysteryBox()) {
            if (!((CourseId&)courseId).isKinopioHousePresent()) goto L120;
            KinopioHousePresentData* kinopioHousePresent = getKinopioHousePresent(serialIndex);
            if (!kinopioHousePresent->mIsEmpty) goto L120;
        } else {
            MysteryBoxData* mysteryBox = getMysteryBox(serialIndex);
            if (!mysteryBox->mIsEmpty) goto L120;
        }
        isEmpty = 1;
        goto L121;
    L120:;
        isEmpty = 0;
    L121:;
        mMiniature->initEmpty(info, modelName, isEmpty);
    }
    if (!((CourseId&)courseId).isKinopioHousePresent()) {
        if (!((CourseId&)courseId).isKinopioHouseAlbum()) goto L137;
        actionName = "Blue";
        model = mMiniature->mModel;
    } else {
        actionName = "Red";
        model = mMiniature->mModel;
    }
    al::tryStartAction(model, actionName);
L137:;
    if (((CourseId&)courseId).isMysteryBox()) al::tryStartAction(mMiniature->mModel, "Wait");
}

void CourseSelectWorld::reactMiniature()
{
    s32 courseIndex = mCourseIndex;
    ((mCourses.at(courseIndex))->mMiniature)->startReaction();
}

CourseSelectCourse::CourseSelectCourse(s32 serialIndex, const sead::Vector3f& trans, const char* miniatureName, s32 collectCoinNum, const al::ActorInitInfo& info, const al::LayoutInitInfo& layoutInfo)
{
    sead::Vector3f miniatureTrans;
    s32 courseId[2];
    mSerialIndex = serialIndex;
    mMiniature = NULL;
    mPoint = NULL;
    mCollectCoinBoard = NULL;
    mMysteryBoxMii = NULL;
    mPresentMii = NULL;
    initNerve(&sCourseSelectCourseNrvWait, 0);
    new (courseId) CourseId(serialIndex);
    initMiniature(trans, miniatureName, info, *(CourseId*)courseId);
    CourseMiniature* miniature = mMiniature;
    if (miniature) {
        sead::Vector3f* modelTrans = &al::getTrans(miniature->mModel);
        f32 x9 = modelTrans->x;
        f32 y = modelTrans->y;
        miniatureTrans.z = modelTrans->z;
        miniatureTrans.x = x9;
        miniatureTrans.y = y;
    }
    initPoint(trans, info, *(CourseId*)courseId);
    if (isCourseClosed(serialIndex)) {
        mCollectCoinBoard = new CollectCoinBoard(collectCoinNum, miniatureTrans, layoutInfo);
    }
    if (!((CourseId*)courseId)->isMysteryBox()) {
        if (((CourseId*)courseId)->isKinopioHousePresent()) {
            KinopioHousePresentData* kinopioHousePresent = getKinopioHousePresent(serialIndex);
            if (!kinopioHousePresent->mIsEmpty && kinopioHousePresent->hasPresent() && !kinopioHousePresent->mIsTaken) {
                void* p2 = operator new(0x54);
                void* p3 = p2;
                if (p3) {
                    new (p3) BalloonMiiIcon(layoutInfo, kinopioHousePresent->mMii, 0, false, miniatureTrans);
                    p2 = p3;
                }
                mPresentMii = (BalloonMiiIcon*)p2;
                ((BalloonMiiIcon*)p2)->setOffset(sCourseMiiIconOffset);
            }
        }
    } else {
        MysteryBoxData* mysteryBox = getMysteryBox(serialIndex);
        if (!mysteryBox->mIsEmpty && mysteryBox->mIsReceived && !mysteryBox->mIsOpened) {
            BalloonMiiIcon* p4 = new BalloonMiiIcon(layoutInfo, &mysteryBox->mMii, mysteryBox->mStarNum, mysteryBox->mIsAssistBlockUnused, miniatureTrans);
            mMysteryBoxMii = p4;
            (p4)->setOffset(sCourseMiiIconOffset);
        }
    }
    CollectCoinBoard* collectCoinBoard7 = mCollectCoinBoard;
    if (collectCoinBoard7) collectCoinBoard7->setFadeRate(0.0f);
    BalloonMiiIcon* mysteryBoxMii = mMysteryBoxMii;
    if (mysteryBoxMii) mysteryBoxMii->setFadeRate(0.0f);
    BalloonMiiIcon* presentMii = mPresentMii;
    if (presentMii) presentMii->setFadeRate(0.0f);
}

void CourseMiniature::initFlag(const al::ActorInitInfo& info, const char* miniatureName, bool isCleared)
{
    mFlagModel = new al::MapObjActor("\212\370\203\202\203\146\203\213" /* 旗モデル */);
    sead::FormatFixedSafeString<64> archiveName("%sFlag", miniatureName);
    const char* archiveNameStr = archiveName.cstr();
    al::initChildActorWithArchiveNameNoPlacementInfo(mFlagModel, info, archiveNameStr, NULL);
    al::copyPose(mFlagModel, mModel);
    al::LiveActor* flagModel = mFlagModel;
    if (!isCleared) {
        flagModel->makeActorDead();
        return;
    }
    flagModel->makeActorAppeared();
    al::tryStartAction(mFlagModel, "Wait");
}

void CourseMiniature::initLock(const al::ActorInitInfo& info, bool isClosed)
{
    mLockModel = new al::MapObjActor("\203\215\203\142\203\116\203\202\203\146\203\213" /* ロックモデル */);
    al::initChildActorWithArchiveNameNoPlacementInfo(mLockModel, info, "MiniatureBox", NULL);
    al::copyPose(mLockModel, mModel);
    al::LiveActor* lockModel = mLockModel;
    if (isClosed) {
        lockModel->makeActorAppeared();
        al::tryStartAction(mLockModel, "Wait");
        al::LiveActor* model = mModel;
        model->makeActorDead();
        lockModel = mFlagModel;
        if (!lockModel) return;
    }
    lockModel->makeActorDead();
}

void CourseMiniature::initEmpty(const al::ActorInitInfo& info, const char* miniatureName, bool isEmpty)
{
    mEmptyModel = new al::MapObjActor("\213\363\203\202\203\146\203\213" /* 空モデル */);
    sead::FormatFixedSafeString<64> archiveName("%sEmpty", miniatureName);
    al::initChildActorWithArchiveNameNoPlacementInfo(mEmptyModel, info, archiveName, NULL);
    al::copyPose(mEmptyModel, mModel);
    al::LiveActor* emptyModel = mEmptyModel;
    if (!isEmpty) {
        emptyModel->makeActorDead();
        return;
    }
    emptyModel->makeActorAppeared();
    al::LiveActor* model = mModel;
    model->makeActorDead();
}

void CourseMiniature::startReaction()
{
    al::setNerve(this, &sCourseMiniatureNrvReaction);
}

void CourseMiniature::initModel(const al::ActorInitInfo& info, const char* miniatureName, const sead::Vector3f& trans, bool isRotate, bool isClosed, const char* suffix)
{
    al::initExecutorMapObjMovement(this, info);
    al::invalidateClipping(this);
    al::initNerve(this, &sCourseMiniatureNrvWait, 0);
    makeActorAppeared();
    mModel = new al::MapObjActor(miniatureName);
    al::initChildActorWithArchiveNameNoPlacementInfo(mModel, info, miniatureName, suffix);
    al::setTrans(mModel, trans);
    if (isRotate) mRotateSpeed = -0.8f;
    mScaleSpring = new al::RumbleCalculatorCosMultLinear(0xF, 3.5f, 1.5707964f, 0.04f);
    bool isExistOpen = al::isExistAction(mModel, "Open");
    if (isExistOpen) al::tryStartAction(mModel, isClosed ? "LockWait" : "OpenWait");
    al::LiveActor* model = mModel;
    model->makeActorAppeared();
}

void CollectCoinBoard::setFadeRate(f32 rate)
{
    if (al::isNerve((al::LiveActor*)this, &sCollectCoinBoardNrvWait)) {
        if (rate < 0.5f) {
            al::hideLayout(this);
            return;
        }
        al::startFreezeLayoutAnim(this, "Fade", (1.0f - al::normalize(rate, 0.5f, 0.9f)) * 10.0f);
        al::showLayout(this);
    }
}

CourseType CourseList::getCourseType(s32 worldIndex, s32 courseIndex)
{
    return mWorldTable->mWorlds[worldIndex]->mCourses[courseIndex]->mType;
}

s32 CourseList::getWorldNumber(s32 worldIndex)
{
    s32 worldNumber;
    if (rp::isSpecialWorld(worldIndex)) {
        worldNumber = worldIndex - 8;
    } else {
        worldNumber = worldIndex + 1;
        if (worldNumber < 1) {
            worldNumber = 1;
        } else if (worldNumber > 8) {
            worldNumber = 8;
        }
    }
    return worldNumber;
}

bool CourseId::isKoopaBattleShip()
{
    s32 v;
    if (getCourseType() == cCourseType_KoopaBattleShip) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

bool CourseId::isNormal()
{
    s32 v;
    if (getCourseType() == cCourseType_Normal) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

CourseType CourseId::getCourseType()
{
    CourseList* courseList = rp::getCourseList();
    CourseType courseType = courseList->getCourseType(mWorldIndex, mCourseIndex);
    CourseType type = courseType;
    if (courseType == cCourseType_Dokan) {
        if (rp::getCourseList()->isSpecialWorld(mWorldIndex)) return type;
        if (isLastWorldSecondHalf(mWorldIndex) || !::isWorldOpen(mWorldIndex + 9)) type = (CourseType)9;
        if (rp::getCourseList()->getWorldNumber(mWorldIndex) == 8 && isGameDataFlagOn("\203\140\203\203\203\223\203\163\203\111\203\223\203\126\203\142\203\166\217\157\214\273" /* チャンピオンシップ出現 */)) {
            type = (CourseType)9;
            return type;
        }
    }
    if (type == cCourseType_Championship && !isGameDataFlagOn("\203\140\203\203\203\223\203\163\203\111\203\223\203\126\203\142\203\166\217\157\214\273" /* チャンピオンシップ出現 */)) type = cCourseType_Dokan;
    return type;
}

void BalloonMiiIcon::setFadeRate(f32 rate)
{
    bool isAlive = mIsAlive;
    if (rate >= 0.5f) {
        if (!isAlive) {
            appear();
            if (mIsEmitEffect) {
                s32 starNum = mStarNum;
                if (starNum > 0) emitStarEffect(starNum);
            }
        }
        al::startFreezeLayoutAnim(this, "Fade", (1.0f - al::normalize(rate, 0.5f, 0.9f)) * 10.0f);
    } else if (isAlive) {
        kill();
    }
}

bool isCourseCleared(s32 serialIndex)
{
    return getGameDataHolder()->getCurrentFile()->isCourseCleared(serialIndex);
}

bool GameDataFile::isCourseCleared(s32 courseIndex)
{
    GameDataCourse* courses = mCourses;
    if ((u32)mCourseNum > (u32)courseIndex) courses = &courses[courseIndex];
    return courses->mState == 2 ? 1 : 0;
}

MysteryBoxData* getMysteryBox(s32 serialIndex)
{
    return getGameDataHolder()->getCurrentFile()->getMysteryBox(serialIndex);
}

MysteryBoxData* GameDataFile::getMysteryBox(s32 courseIndex)
{
    return ((u32)mCourseNum > (u32)courseIndex ? &mCourses[courseIndex] : NULL)->mMysteryBox;
}

KinopioHousePresentData* getKinopioHousePresent(s32 serialIndex)
{
    return getGameDataHolder()->getCurrentFile()->getKinopioHousePresent(serialIndex);
}

// The more medals the sender got, the better the effect.
void BalloonMiiIcon::emitStarEffect(s32 starNum)
{
    BalloonMiiIcon* self = this;
    if (starNum == 1) {
        if (self) self = (BalloonMiiIcon*)(void*)&((al::IUseEffectKeeper&)*self);
        al::emitEffect((al::IUseEffectKeeper*)(void*)self, "Single", NULL);
        return;
    }
    if (starNum == 2) {
        if (self) self = (BalloonMiiIcon*)(void*)&((al::IUseEffectKeeper&)*self);
        al::emitEffect((al::IUseEffectKeeper*)(void*)self, "Double", NULL);
        return;
    }
    if (starNum == 3) {
        if (self) self = (BalloonMiiIcon*)(void*)&((al::IUseEffectKeeper&)*self);
        al::emitEffect((al::IUseEffectKeeper*)(void*)self, "Triple", NULL);
        return;
    }
    if (starNum == 4) {
        if (self) self = (BalloonMiiIcon*)(void*)&((al::IUseEffectKeeper&)*self);
        al::emitEffect((al::IUseEffectKeeper*)(void*)self, "Quadruple", NULL);
        return;
    }
    if (starNum != 5) return;
    if (self) self = (BalloonMiiIcon*)(void*)&((al::IUseEffectKeeper&)*self);
    al::emitEffect((al::IUseEffectKeeper*)(void*)self, "Complete", NULL);
}

void BalloonMiiIcon::setOffset(const sead::Vector3f& offset)
{
    sead::Vector2f layoutPos;
    sead::Vector3f newTrans;
    sead::Vector3f layoutTrans;
    sead::Vector3f offsetTrans;
    f32 x = offset.x;
    f32 y = offset.y;
    mOffset.z = offset.z;
    mOffset.x = x;
    mOffset.y = y;
    layoutPos = *&sead::Vector2f::zero;
    al::calcLayoutPosFromWorldPos(&layoutPos, mTargetTrans);
    copy<2>(&layoutTrans, &layoutPos);
    layoutTrans.z = 0.0f;
    offsetTrans.setAdd(layoutTrans, mOffset);
    newTrans = offsetTrans;
    al::setRootPaneTrans(this, newTrans);
}
