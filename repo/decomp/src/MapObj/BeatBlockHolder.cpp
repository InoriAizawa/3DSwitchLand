#include "MapObj/BeatBlockHolder.hpp"

#include "Boss/BunbunStateBattle.hpp"
#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/BeatBlockHolderNrvAppear.hpp"
#include "Library/Nerve/BeatBlockHolderNrvAppearDisappear.hpp"
#include "Library/Nerve/BeatBlockHolderNrvSwitch.hpp"
#include "Library/Nerve/BirdNrvFlyStart.hpp"
#include "Library/Nerve/BirdNrvFlyWait.hpp"
#include "Library/Nerve/BlindCloudNrvStandBy.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/BeatBlock.hpp"
#include "MapObj/BeatBlockAppear.hpp"
#include "MapObj/Bird.hpp"
#include "MapObj/BlindCloud.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/KickStone.hpp"
#include "Math/Vector.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCecBox.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

extern u8 data_003D66E8[];

void BlindCloud::start()
{
    if (!al::isNerve(this, &sBlindCloudNrvStandBy)) return;
    al::startNerveAction(this, "Wait");
}

void BeatBlockHolderNrvSwitch::execute(al::NerveKeeper* a1)
{
    ((BeatBlockHolder*)a1->mHost)->exeSwitch();
}

void BeatBlockHolderNrvAppear::execute(al::NerveKeeper* a1)
{
    ((BeatBlockHolder*)a1->mHost)->exeAppear();
}

// The groups appear one after the other, then go one after the other.
void BeatBlockHolderNrvAppearDisappear::execute(al::NerveKeeper* a1)
{
    BeatBlockHolder* host = (BeatBlockHolder*)a1->mHost;
    s32 timer = host->mTimer + 1;
    host->mTimer = timer;
    if (!host->mIsSyncBgm) {
        if (timer < host->mInterval) return;
    } else {
        bool isBeat = rp::isBgmBeat(host->mOrder + 2);
        if (!isBeat) return;
    }
    s32 order = host->mOrder + 1;
    s32 orderMax = host->mOrderMax;
    host->mOrder = order;
    host->mTimer = 0;
    if (order <= orderMax) {
        al::LiveActorGroup* blocks = host->mBlocks;
        if (!host->mIsAppearing) {
            if (blocks) {
                s32 actorNum = blocks->mActorNum;
                for (s32 i = 0; i < actorNum; i++) {
                    al::LiveActor* actors = host->mBlocks->mActors[i];
                    if (field<s32>(actors, 0x60) == order) ((BeatBlock*)actors)->startDisappear();
                }
            }
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyBeatBlockTrgSubBack");
        } else {
            if (blocks) {
                s32 actorNum2 = blocks->mActorNum;
                for (s32 j = 0; j < actorNum2; j++) {
                    al::LiveActor* actors2 = host->mBlocks->mActors[j];
                    if (field<s32>(actors2, 0x60) == order) ((BeatBlock*)actors2)->startAppear();
                }
            }
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyBeatBlockTrgSub");
        }
    } else {
        bool isAppearing = host->mIsAppearing;
        host->mOrder = -1;
        host->mIsAppearing = !isAppearing ? 1 : 0;
        al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyBeatBlockTrgMain");
    }
    s32 beat = host->mBeat + 1;
    host->mBeat = beat;
    if (beat >= 8) host->mBeat = 0;
    f32 beatRate = 15.0f / (f32)host->mInterval;
    bool starBgmState = rp::isPlayingStarBgm();
    if (!starBgmState) {
        switch (host->mBeat) {
        case 0:
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyBeatStageBeat2_4")->mTempoRatio = beatRate;
            break;
        case 1:
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyBeatStageBeat1_1")->mTempoRatio = beatRate;
            break;
        case 2:
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyBeatStageBeat1_2")->mTempoRatio = beatRate;
            break;
        case 3:
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyBeatStageBeat1_3")->mTempoRatio = beatRate;
            break;
        case 4:
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyBeatStageBeat1_4")->mTempoRatio = beatRate;
            break;
        case 5:
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyBeatStageBeat2_1")->mTempoRatio = beatRate;
            break;
        case 6:
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyBeatStageBeat2_2")->mTempoRatio = beatRate;
            break;
        case 7:
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyBeatStageBeat2_3")->mTempoRatio = beatRate;
            break;
        default:
            break;
        }
        s32 random1 = al::getRandom(0, 8);
        if (random1 == 1) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyBeatStageRandom1")->mTempoRatio = beatRate;
        s32 random2 = al::getRandom(0, 0xC);
        if (random2 == 1) al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyBeatStageRandom2")->mTempoRatio = beatRate;
    }
}

void BeatBlockHolder::init(const al::ActorInitInfo& info)
{
    s32 syncArg;
    s32 typeArg[3];
    al::initExecutorMapObjMovement(this, info);
    al::initActorSeKeeper(this, sead::SafeString("BeatBlockHolder"), 0xB);
    mInterval = 0x14;
    al::tryGetArg0(&mInterval, info);
    syncArg = -1;
    al::tryGetArg1(&syncArg, info);
    if (syncArg > 0) {
        mIsSyncBgm = true;
    } else {
        mIsSyncBgm = false;
    }
    field<s32>(typeArg, 0x0) = -1;
    al::tryGetArg2((s32*)typeArg, info);
    s32 type = field<s32>(typeArg, 0x0);
    if (type == 0) {
        al::initNerve(this, &sBeatBlockHolderNrvAppearDisappear, 0);
    } else if (type == 1) {
        al::initNerve(this, &sBeatBlockHolderNrvSwitch, 0);
    } else {
        al::initNerve(this, &sBeatBlockHolderNrvAppear, 0);
    }
    s32 blockNum = al::calcLinkChildNum(info);
    if (blockNum <= 0) {
        makeActorDead();
        return;
    }
    void* group = operator new(0x14);
    if (group) {
        new (group) al::LiveActorGroup("\203\162\201\133\203\147\203\165\203\215\203\142\203\116\212\307\227\235" /* ビートブロック管理 */, blockNum);
        field<s32>(group, 0x0) = (s32)data_003D66E8;
    }
    s32 i = 0;
    mBlocks = (al::LiveActorGroup*)group;
    mOrderMax = 0;
    do {
        void* block = operator new(0x68);
        void* createdBlock = block;
        if (createdBlock) {
            new (createdBlock) BeatBlock(al::getLinksActorObjectName(info, i));
            block = createdBlock;
            createdBlock = block;
        }
        al::initLinksActor((al::LiveActor*)block, info, i);
        s32 blockOrder = field<s32>(createdBlock, 0x60);
        if (blockOrder > mOrderMax) mOrderMax = blockOrder;
        al::LiveActorGroup* blocks = mBlocks;
        blocks->registerActor((al::LiveActor*)createdBlock);
        i++;
    } while (i < blockNum);
    al::initStageSwitchAppear(&((al::IUseStageSwitch&)*this), info);
    al::trySyncStageSwitchAppear(this);
}

BeatBlockHolder::BeatBlockHolder(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mBlocks = NULL;
    mOrderMax = 0;
    mOrder = -1;
    mTimer = 0;
    mInterval = 0x14;
    mIsSyncBgm = false;
    mIsAppearing = true;
    mBeat = 0;
}

void Bird::startFlyWait()
{
    al::setNerve(this, &sBirdNrvFlyWait);
}

void BirdNrvFlyWait::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    Bird* host = (Bird*)a1->mHost;
    if (!al::isLessStep(host, 2) && (al::isGreaterEqualStep(host, 0xA) || (al::isIntervalStep(host, 2) && al::getRandom(0, 3) == 0))) {
        sead::Vector3f* vector3f = &al::getTrans(host);
        vector.setSub(*vector3f, *al::getSceneCameraPos());
        vector2 = vector;
        al::verticalizeVec(&vector2, sead::Vector3f::ey, vector2);
        al::normalizeOrDirZ(&vector2);
        host->mFlyDir = vector2;
        al::makeQuatFrontUp(al::getQuatPtr(host), host->mFlyDir, sead::Vector3f::ey);
        host->mFlyDir.y = 1.0f;
        al::normalizeOrZero(&host->mFlyDir);
        al::invalidateClipping(host);
        al::setNerve(host, &sBirdNrvFlyStart);
    }
}

const char* BlindCloudNrvStandBy::getActionName()
{
    return "StandBy";
}

void BlindCloudNrvStandBy::execute(al::NerveKeeper* a1)
{

}
