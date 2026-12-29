#include "MapObj/NoteObj.hpp"

#include "Enemy/EnemyStateBlowDownDir.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppearPopUp.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineDirector.hpp"
#include "Library/Audio/BgmLineFanfare.hpp"
#include "Library/Audio/BgmLineNoteObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorPoseKeeperTFSV.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/GyroLauncherParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/NoteObjGenerator.hpp"
#include "MapObj/NoteObjItem.hpp"
#include "MapObj/NoteObjMelody.hpp"
#include "MapObj/NoteObjTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFigureSuperOrMini.hpp"
#include "Player/PlayerHeadPos.hpp"
#include "Player/PlayerPowerUpCheck.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Sequence/CourseIdUtil.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

extern u8 data_003D3838[];
extern u8 data_003D3844[];
extern u8 data_003D3858[];

// Plays the melody's next note, faster if the player is quick; the last note lets the item out.
void NoteObjGenerator::onGetNote()
{
    sead::Quatf itemQuat;
    sead::Vector3f headPos;
    sead::Vector3f frontDir;
    sead::Vector3f upDir;
    if (!mIsStartedBgm) {
        al::startNoteObjBgm(sNoteObjMelodies[mMelodyIndex].mBgmName);
        mIsStartedBgm = true;
    } else {
        f32 tempoRate = 16.0f / mFramesSinceGet;
        if (0.4f > tempoRate) {
            tempoRate = 0.4f;
        } else if (tempoRate > 2.0f) {
            tempoRate = 2.0f;
        }
        al::LiveActorGroup* noteObjGroup = mNoteObjGroup;
        s32 gotNum = 0;
        s32 noteIndex = gotNum;
        s32 actorNum = noteObjGroup->mActorNum;
        while (actorNum > noteIndex) {
            al::LiveActor* noteObj = noteObjGroup->mActors[noteIndex];
            noteIndex++;
            if (field<u8>(noteObj, 0x70) != 0) gotNum++;
        }
        al::playNoteObjBgmNote(gotNum, tempoRate);
    }
    al::LiveActorGroup* noteObjGroup2 = mNoteObjGroup;
    s32 j = 0;
    s32 actorNum2 = noteObjGroup2->mActorNum;
    while (actorNum2 > j) {
        if (field<u8>(noteObjGroup2->mActors[j], 0x70) != 0) {
            j++;
            continue;
        }
    L83:;
        mFramesSinceGet = 0.0f;
        return;
    }
    al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSyNoteObjComplete");
    headPos = *&sead::Vector3f::zero;
    rp::getPlayerHeadPos(&headPos);
    frontDir = *&sead::Vector3f::ez;
    al::calcFrontDir(&frontDir, this);
    copy<4>(&itemQuat, (void*)&sead::Quatf::unit);
    upDir = *&sead::Vector3f::ey;
    al::makeQuatFrontUp(&itemQuat, frontDir, upDir);
    if (!rp::isPlayerFigureSuperOrMini()) {
        if (rp::isPlayerPowerUp()) rp::appearOneUpPopUpForward(this, headPos, itemQuat);
    } else {
        NoteObjItem item = mItem;
        if (item == cNoteObjItem_SuperLeaf) {
            rp::appearItemSuperLeafPopUp(this, headPos, itemQuat);
        } else if (item == cNoteObjItem_FireFlower) {
            rp::appearItemFireFlowerPopUp(this, headPos, itemQuat);
        } else if (item == cNoteObjItem_BoomerangFlower) {
            rp::appearItemBoomerangFlowerPopUp(this, headPos, itemQuat);
        }
    }
    al::startNerveAction(this, "Success");
    goto L83;
}

void al::BgmLineNoteObj::start(const char* name)
{
    mNoteIndex = 0;
    mRestNoteNum = 0;
    al::BgmLine::start(name);
    writeVariable(0, 0);
}

void al::BgmLineDirector::startNoteObjLine(const char* name)
{
    mNoteObjLine->start(name);
    mStageLine->setStartFromFirstBeat(false);
    mFanfareLine->stop(0x1E, false);
    mFanfareLine->mIsActive = false;
}

void al::playNoteObjBgmNote(s32 noteIndex, f32 tempoRate)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->mLineDirector->playNoteObjLineNote(noteIndex, tempoRate);
}

void al::startNoteObjBgm(const char* name)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->mLineDirector->startNoteObjLine(name);
}

void al::addVelocityToGravity(al::LiveActor* actor, f32 accel)
{
    al::ActorPoseKeeperBase* poseKeeper = actor->mPoseKeeper;
    sead::Vector3f* velocity = (sead::Vector3f*)vcall<s32>(poseKeeper, 0x20);
    velocity->setMulAdd(accel, al::getGravity(actor), *velocity);
}

bool NoteObj::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    bool isReceived;
    if ((!al::isSensorPlayer(other) || !rp::isMsgItemGet(msg)) && !al::isMsgKickKouraAttack(msg)) {
        isReceived = al::isMsgPlayerBoomerangAttack(msg);
        if (!isReceived) return isReceived;
    }
    if (mIsGot) {
        isReceived = false;
    } else {
        al::startHitReaction(this, "\203\121\203\142\203\147" /* ゲット */);
        mIsGot = true;
        kill();
        NoteObjGenerator* generator = mGenerator;
        if (generator) generator->onGetNote();
        isReceived = true;
    }
    return isReceived;
}

void NoteObj::initAfterPlacement()
{

}

void NoteObj::init(const al::ActorInitInfo& info)
{
    if (!al::isPlaced(info)) {
        al::initChildActorWithArchiveNameNoPlacementInfo(this, info, "NoteObj", NULL);
        makeActorDead();
        return;
    }
    al::initActorWithArchiveName(this, info, "NoteObj", NULL);
    sead::Quatf* quat = &al::getQuat(this);
    f32 x17 = quat->x;
    f32 y = quat->y;
    f32 z = quat->z;
    mStartQuat.w = quat->w;
    mStartQuat.x = x17;
    mStartQuat.y = y;
    mStartQuat.z = z;
    al::moveTransLocalAxis(this, 1, 70.0f);
    sead::Vector3f* trans = &al::getTrans(this);
    f32 x22 = trans->x;
    f32 y2 = trans->y;
    mStartTrans.z = trans->z;
    mStartTrans.x = x22;
    mStartTrans.y = y2;
    al::invalidateClipping(this);
}

void NoteObj::control()
{
    if (!mIsFloat) al::addVelocityToGravity(this, 0.5f);
    al::setQuatRotatedYDirDegree(this, mStartQuat, rp::getCoinRotateY());
}

NoteObj::NoteObj(NoteObjGenerator* generator)
    : al::MapObjActor("\211\271\225\204\203\111\203\165\203\127\203\106" /* 音符オブジェ */)
{
    f32 y;
    f32 z;
    f32 x5 = flt((s32)data_00430504);
    f32 x6 = data_00430508;
    f32 x7 = flt((s32)data_0043050C);
    mStartQuat.x = sead::Quatf::unit.x;
    mStartQuat.y = x5;
    mStartQuat.z = x6;
    mStartQuat.w = x7;
    mIsGot = false;
    mIsFloat = true;
    unk74 = -1;
    y = sead::Vector3f::zero.y;
    z = sead::Vector3f::zero.z;
    mStartTrans.x = sead::Vector3f::zero.x;
    mStartTrans.y = y;
    mStartTrans.z = z;
    mGenerator = generator;
    rp::createCoinRotater();
}

NoteObj::NoteObj(const char* name)
    : al::MapObjActor(name), mStartQuat(sead::Quatf::unit), mIsGot(false), mIsFloat(true), unk74(-1),
      mStartTrans(sead::Vector3f::zero), mGenerator(NULL)
{
    field<s32>(this, 0x4) = (s32)data_003D3838;
    field<s32>(this, 0x8) = (s32)data_003D3844;
    field<s32>(this, 0xC) = (s32)data_003D3858;
    rp::createCoinRotater();
}
