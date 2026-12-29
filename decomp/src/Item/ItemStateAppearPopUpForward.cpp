#include "Item/ItemStateAppearPopUpForward.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemMoveUtil.hpp"
#include "Item/ItemMoveVelocity.hpp"
#include "Item/ItemStateAppearTakeOutExeAppear.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/ItemStateAppearPopUpForwardNrvFall.hpp"
#include "Library/Nerve/ItemStateAppearPopUpForwardNrvStart.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

extern f32 data_003F1C40[];

void ItemStateAppearPopUpForward::appear()
{
    sead::Vector3f popUpVelocity;
    sead::Vector3f upVelocity;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Vector3f frontVelocity;
    sead::Vector3f frontDir;
    al::calcFrontDir(&frontDir, mActor);
    frontVelocity.setMul(frontDir, 10.0f);
    vector = frontVelocity;
    upVelocity.setMul(al::getGravity(mActor), -9.0f);
    vector2 = upVelocity;
    popUpVelocity.setAdd(vector, vector2);
    mPopUpVelocity = popUpVelocity;
    al::setNerve((al::LiveActor*)this, &sItemStateAppearPopUpForwardNrvStart);
    if (mIsTurnToCamera) rp::turnToCamera(mActor);
    al::startActionWithoutInteraction(mActor, "Fall");
    mIsDead = false;
}

ItemStateAppearPopUpForward::ItemStateAppearPopUpForward(al::MapObjActor* actor, ItemMoveParam* moveParam, bool isTurnToCamera, bool isStartWaitAction)
{
    mActor = actor;
    mIsTurnToCamera = isTurnToCamera;
    mIsStartWaitAction = isStartWaitAction;
    f32 s_001EBDCC = flt((s32)data_004305D8);
    f32 x = data_004305DC;
    mPopUpVelocity.x = sead::Vector3f::ey.x;
    mPopUpVelocity.y = s_001EBDCC;
    mPopUpVelocity.z = x;
    mMoveParam = moveParam;
    initNerve(&sItemStateAppearPopUpForwardNrvFall, 0);
}

void ItemStateAppearPopUpForwardNrvFall::execute(al::NerveKeeper* a1)
{
    ItemStateAppearPopUpForward* host = (ItemStateAppearPopUpForward*)a1->mHost;
    if (al::isStep((al::IUseNerve*)host, 8)) al::validateHitSensors(host->mActor);
    if (host->mIsStartWaitAction && al::isActionEnd(host->mActor)) al::tryStartAction(host->mActor, "Wait");
    rp::addVelocityItemMove(host->mActor, host->mMoveParam);
    if (!al::isOnGround(host->mActor, 0)) return;
    al::validateHitSensors(host->mActor);
    host->kill();
}

void ItemStateAppearPopUpForwardNrvStart::execute(al::NerveKeeper* a1)
{
    ItemStateAppearPopUpForward* host = (ItemStateAppearPopUpForward*)a1->mHost;
    f32* transY = &al::getTransPtr(host->mActor)->y;
    s32 step = al::getNerveStep((al::IUseNerve*)host);
    *transY = data_003F1C40[step] + *transY;
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 2)) return;
    al::setVelocity(host->mActor, host->mPopUpVelocity);
    al::setNerve((al::LiveActor*)host, &sItemStateAppearPopUpForwardNrvFall);
}
