#include "Item/ItemStateAppearPopUpAbove.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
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
#include "Library/Nerve/ItemStateAppearPopUpAboveNrvFall.hpp"
#include "Library/Nerve/ItemStateAppearPopUpAboveNrvStart.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

extern f32 data_003F1C2C[];

void ItemStateAppearPopUpAbove::appear()
{
    al::setNerve((al::LiveActor*)this, &sItemStateAppearPopUpAboveNrvStart);
    if (mIsTurnToCamera) rp::turnToCamera(mActor);
    al::startActionWithoutInteraction(mActor, "Fall");
    mIsDead = false;
}

ItemStateAppearPopUpAbove::ItemStateAppearPopUpAbove(al::MapObjActor* actor, ItemMoveParam* moveParam, bool isTurnToCamera, bool isStartWaitAction)
{
    mActor = actor;
    mIsTurnToCamera = isTurnToCamera;
    mIsStartWaitAction = isStartWaitAction;
    mMoveParam = moveParam;
    initNerve(&sItemStateAppearPopUpAboveNrvFall, 0);
}

void ItemStateAppearPopUpAboveNrvFall::execute(al::NerveKeeper* a1)
{
    ItemStateAppearPopUpAbove* host = (ItemStateAppearPopUpAbove*)a1->mHost;
    if (al::isStep((al::IUseNerve*)host, 8)) al::validateHitSensors(host->mActor);
    if (host->mIsStartWaitAction && al::isActionEnd(host->mActor)) al::tryStartAction(host->mActor, "Wait");
    rp::addVelocityItemMove(host->mActor, host->mMoveParam);
    if (!al::isOnGround(host->mActor, 0)) return;
    al::validateHitSensors(host->mActor);
    al::tryStartActionIfExist(host->mActor, "Land");
    host->kill();
}

void ItemStateAppearPopUpAboveNrvStart::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector;
    sead::Vector3f popUpVelocity;
    ItemStateAppearPopUpAbove* host = (ItemStateAppearPopUpAbove*)a1->mHost;
    f32* transY = &al::getTransPtr(host->mActor)->y;
    s32 step = al::getNerveStep((al::IUseNerve*)host);
    *transY = data_003F1C2C[step] + *transY;
    if (al::isGreaterEqualStep((al::IUseNerve*)host, 2)) {
        popUpVelocity.setMul(al::getGravity(host->mActor), -24.0f);
        vector = popUpVelocity;
        al::setVelocity(host->mActor, vector);
        al::setNerve((al::LiveActor*)host, &sItemStateAppearPopUpAboveNrvFall);
    }
}
