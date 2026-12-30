#include "Item/SuperStar.hpp"

#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemMoveParam.hpp"
#include "Item/ItemStateAppearOnSpot.hpp"
#include "Item/ItemStateAppearPopUpAbove.hpp"
#include "Item/ItemStateAppearPopUpForward.hpp"
#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Library/Audio/BgmDirector.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/SuperStarNrvAppearOnSpot.hpp"
#include "Library/Nerve/SuperStarNrvAppearPopUpAbove.hpp"
#include "Library/Nerve/SuperStarNrvAppearPopUpForward.hpp"
#include "Library/Nerve/SuperStarNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Sound/SceneAudio.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "MapObj/PresentBox.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAnimatorTypes.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerDamageInvalidTimer.hpp"
#include "Player/PlayerEffect.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerSuperStar.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

extern s32 data_003B747C;
extern s32 data_003B7480;

void PlayerSuperStar::start()
{
    s32 string2[2];
    s32 string[2];
    PlayerConst* playerConst = rp::getPlayerConst();
    mRestFrame = playerConst->getSuperStarFrame();
    if (!mIsActive) {
        mIsActive = true;
        mIsEnding = false;
        PlayerAnimator* animator = mAnimator;
        new (((sead::SafeString*)string)) sead::SafeString("SuperStarStart");
        animator->startMclAnim((*(sead::SafeString*)string));
        PlayerEffect* effect = mEffect;
        effect->emit("SuperStar");
        PlayerDamageInvalidTimer* damageInvalidTimer = mDamageInvalidTimer;
        damageInvalidTimer->invalidate();
    } else if (mIsEnding) {
        PlayerAnimator* animator2 = mAnimator;
        new (((sead::SafeString*)string2)) sead::SafeString("SuperStarStart");
        animator2->startMclAnim((*(sead::SafeString*)string2));
        mIsEnding = false;
    }
    if (0 == 0) {
        rp::startLineStarBgm("Invincible");
        mIsPlayingBgm = true;
    }
}

void rp::startLineStarBgm(const char* name)
{
    al::SceneAudio* sceneAudio = al::getSceneAudio();
    sceneAudio->mBgmDirector->startLineStarBgm(name);
}

void rp::startPlayerSuperStar(al::HitSensor* playerSensor)
{
    if (field<s32>(field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0x40), 0x0) == 6) return;
    ((PlayerSuperStar*)field<s32>(field<s32>(playerSensor->mParentActor, 0x74), 0x54))->start();
}

bool SuperStar::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!rp::isMsgItemGet(msg)) return rp::receiveMsgItemCommon(msg, other, self, this, mScaleState);
    rp::startPlayerSuperStar(other);
    al::startHitReactionGet(this);
    kill();
    return true;
}

void SuperStar::appearPopUpForward(const sead::Vector3f& trans, const sead::Quatf& quat)
{
    rp::appearItem(this, trans, quat, &sSuperStarNrvAppearPopUpForward);
}

void SuperStar::init(const al::ActorInitInfo& info)
{
    al::FunctorBase functorBase;
    al::initActorWithArchiveName(this, info, "SuperStar", NULL);
    al::initNerve(this, &sSuperStarNrvWait, 3);
    mMoveParam = new ItemMoveParam();
    mScaleState = (al::NerveStateBase*)rp::createItemScaleState();
    ItemStateAppearOnSpot* appearOnSpotState = new ItemStateAppearOnSpot(this);
    al::initNerveState(this, (al::NerveStateBase*)appearOnSpotState, &sSuperStarNrvAppearOnSpot, "\202\273\202\314\217\352\217\157\214\273" /* その場出現 */);
    ItemStateAppearPopUpAbove* popUpAboveState = new ItemStateAppearPopUpAbove(this, mMoveParam, true, true);
    al::initNerveState(this, (al::NerveStateBase*)popUpAboveState, &sSuperStarNrvAppearPopUpAbove, "\222\265\202\313\217\343\202\260\217\157\214\273(\221\117\225\373)" /* 跳ね上げ出現(前方) */);
    ItemStateAppearPopUpForward* popUpForwardState = new ItemStateAppearPopUpForward(this, mMoveParam, true, true);
    al::initNerveState(this, (al::NerveStateBase*)popUpForwardState, &sSuperStarNrvAppearPopUpForward, "\222\265\202\313\217\343\202\260\217\157\214\273(\220\136\217\343)" /* 跳ね上げ出現(真上) */);
    s32 v16 = data_003B7480;
    functorBase.mFunction = data_003B747C;
    functorBase.mFunctionAdjustment = v16;
    field<s32>(&functorBase, 0x0) = (s32)data_003D5E6C;
    functorBase.mObject = this;
    if (!al::listenStageSwitchOnAppear(&((al::IUseStageSwitch&)*this), functorBase)) {
        makeActorAppeared();
        return;
    }
    makeActorDead();
}

void SuperStar::control()
{
    rp::updateItemScaleState(this, mScaleState);
}

SuperStar::SuperStar(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mMoveParam = NULL;
    mScaleState = NULL;
}

void SuperStarNrvWait::execute(al::NerveKeeper* a1)
{
    SuperStar* host = (SuperStar*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    rp::startItemWait(host, "Wait");
}
