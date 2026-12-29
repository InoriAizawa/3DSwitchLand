#include "MapObj/NoteObjGenerator.hpp"

#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/PunpunStateBattleFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/LifeTimer.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLineNoteObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorAddRotateY.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NrvNoteObjGenerator__NoteObjGeneratorNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArg4Bool.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "MapObj/NoteObj.hpp"
#include "MapObj/NoteObjItem.hpp"
#include "MapObj/NoteObjMelody.hpp"
#include "MapObj/NoteObjTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskThread.hpp"
#include "Types.hpp"

extern u8 data_003D66D0[];

void NoteObjGenerator::init(const al::ActorInitInfo& info)
{
    s32 lifeTime;
    s32 itemType;
    NoteObj* noteObj_;
    al::initNerveAction(this, "Wait", &sNoteObjGeneratorNerveActionCollector, 0);
    al::initActor(this, info);
    al::initStageSwitchA(&((al::IUseStageSwitch&)*this), info);
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToStart(this);
    }
    al::tryGetArg0(&mMoveSpeed, info);
    lifeTime = -1;
    al::tryGetArg2(&lifeTime, info);
    s32 lifeTime2 = lifeTime;
    if (lifeTime2 > 0) mLifeTime = lifeTime2;
    al::tryGetArg3(&mMelodyIndex, info);
    s32 noteNum = sNoteObjMelodies[mMelodyIndex].mNoteNum;
    itemType = -1;
    al::tryGetArg4(&itemType, info);
    s32 itemType2 = itemType;
    if (itemType2 == -1) {
        mItem = cNoteObjItem_SuperLeaf;
    } else if (itemType2 == 1 || itemType2 == 2) {
        mItem = (NoteObjItem)itemType2;
    }
    NoteObjItem item = mItem;
    if (item == cNoteObjItem_SuperLeaf) {
        rp::initItemSuperLeaf(this, info);
    } else if (item == cNoteObjItem_FireFlower) {
        rp::initItemFireFlower(this, info);
    } else if (item == cNoteObjItem_BoomerangFlower) {
        rp::initItemBoomerangFlower(this, info);
    }
    rp::initItemOneUp(this, info, 1);
    mNoteInterval = al::getRailTotalLength(this) / (f32)(noteNum - 1);
    mLifeTimers = (LifeTimer**)operator new[](noteNum << 2);
    void* newGroup = operator new(0x14);
    if (newGroup) {
        new (newGroup) al::LiveActorGroup("NoteObjGroup", noteNum);
        field<s32>(newGroup, 0x0) = (s32)data_003D66D0;
    }
    mNoteObjGroup = (al::LiveActorGroup*)newGroup;
    for (s32 i = 0; i < noteNum; i++) {
        noteObj_ = new NoteObj(this);
        vcall<void>(noteObj_, 0x4, (s32)&info);
        al::LiveActorGroup* noteObjGroup = mNoteObjGroup;
        noteObjGroup->registerActor((al::LiveActor*)noteObj_);
        mLifeTimers[i] = new LifeTimer((al::LiveActor*)noteObj_, true, false);
    }
    mNoteObjGroup->makeActorDeadAll();
    makeActorAppeared();
    al::hideModel(this);
}

void NoteObjGenerator::kill()
{
    al::stopNoteObjBgm();
    mIsStartedBgm = false;
    al::LiveActor::kill();
}

void NoteObjGenerator::control()
{
    sead::Vector3f pos;
    mFramesSinceGet += 1.0f;
    if (!al::isNerve(this, &sNoteObjGeneratorNrvWait)) {
        al::moveSyncRail(this, mMoveSpeed);
        sead::Vector3f* trans = &al::getTrans(this);
        f32 x9 = trans->x;
        f32 y = trans->y;
        pos.z = trans->z;
        pos.x = x9;
        pos.y = y;
        pos.y = y + 70.0f;
        al::setTrans(this, pos);
    }
}

NoteObjGenerator::NoteObjGenerator(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mNoteObjGroup = NULL;
    mLifeTimers = NULL;
    mMoveSpeed = 20.0f;
    mNoteInterval = 200.0f;
    mAppearNum = 0;
    mLifeTime = 0xB4;
    mIsStartedBgm = false;
    mFramesSinceGet = 0.0f;
    mMelodyIndex = 0;
    mItem = cNoteObjItem_SuperLeaf;
}

void al::BgmLineDirector::stopNoteObjLine(s32 fadeFrames)
{
    mNoteObjLine->stop(fadeFrames, false);
    mNoteObjLine->mIsActive = false;
}

void al::stopNoteObjBgm()
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->mLineDirector->stopNoteObjLine(0x3C);
}

// Pauses the other lines.
void al::changeToNoteObjBgm()
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->mLineDirector->changeToNoteObjLine();
}

const char* NrvNoteObjGenerator::NoteObjGeneratorNrvWait::getName()
{
    return "Wait";
}

void NrvNoteObjGenerator::NoteObjGeneratorNrvWait::execute(al::NerveKeeper* a1)
{
    NoteObjGenerator* host = (NoteObjGenerator*)a1->mHost;
    if (!al::isOnStageSwitchA(&((al::IUseStageSwitch&)*host))) return;
    al::invalidateClipping(host);
    al::showModel(host);
    al::moveTransLocalAxis(host, 1, 70.0f);
    al::tryStartAction(host, "Wait");
    al::changeToNoteObjBgm();
    al::startNerveAction(host, "Move");
}
