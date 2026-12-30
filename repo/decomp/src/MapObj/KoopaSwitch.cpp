#include "MapObj/KoopaSwitchParts.hpp"

#include "Boss/KoopaCameras.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/Utsubo.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirectorPatapataWing.hpp"
#include "Item/ItemStockPatapataWing.hpp"
#include "Layout/ButtonGroupAddButton.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionObj.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaSwitchNrvPress.hpp"
#include "Library/Nerve/KoopaSwitchNrvPressHipDrop.hpp"
#include "Library/Nerve/KoopaSwitchNrvTurn.hpp"
#include "Library/Nerve/KoopaSwitchNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementObjectName.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/KoopaPillar.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerFireBall.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void KoopaSwitchNrvPress::execute(al::NerveKeeper* a1)
{
    ((KoopaSwitch*)a1->mHost)->exePress();
}

bool KoopaSwitch::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    sead::Vector3f vector;
    bool isReceived;
    if (rp::isMsgBindStart(msg)) {
        sead::Vector3f* vector3f = &rp::getPlayerPos();
        vector.setSub(*vector3f, al::getTrans(this));
        f32 diffX = vector.x;
        f32 z = vector.z;
        f32 y = vector.y;
        if (diffX * diffX + z * z < 15625.0f && y > 45.0f && y <= 80.0f && al::isNerve(this, &sKoopaSwitchNrvWait)) goto L49;
    }
    if (!rp::isMsgBindInit(msg)) {
        isReceived = rp::isMsgBindCancel(msg);
        if (!isReceived) return isReceived;
        al::tryOnSwitchDeadOn(&((al::IUseStageSwitch&)*this));
        rp::endBindAndPuppetNull(&mPuppet);
        rp::validateItemStockPatapataWing();
        return true;
    }
    rp::invalidateItemStockPatapataWing();
    rp::stopTimeLimit();
    mPuppet = rp::startPlayerPuppet(self, other);
    if (!rp::isPlayerHipDrop(other)) {
        al::setNerve(this, &sKoopaSwitchNrvPress);
    } else {
        al::tryStartAction(this, "PressHipDrop");
        al::CollisionObj* offCollision = mOffCollision;
        offCollision->makeActorDead();
        al::validateCollisionParts(this);
        al::setNerve(this, &sKoopaSwitchNrvPressHipDrop);
    }
L49:;
    isReceived = true;
    return isReceived;
}

void KoopaSwitch::breakPillars()
{
    for (s32 i = 0; mBreakPillarGroup->mActorNum > i; i++) {
        al::HitSensor* hitSensor = al::getHitSensor(this, "Collision");
        al::sendMsg53(al::getHitSensor(mBreakPillarGroup->mActors[i], "Collision"), hitSensor);
    }
    al::tryOnStageSwitchA(&((al::IUseStageSwitch&)*this));
}

void KoopaSwitch::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "KoopaSwitch", NULL);
    if (al::isObjectName(info, "KoopaSwitchLast")) mIsLast = true;
    void* offCollisionObj = operator new(0x60);
    void* p2 = offCollisionObj;
    if (p2) {
        new (p2) al::CollisionObj(info, "ObjectData/KoopaSwitch", "Offwait_NoAction", al::getJointMtxPtr(this, "Head"));
        offCollisionObj = p2;
    }
    mOffCollision = (al::CollisionObj*)offCollisionObj;
    al::initCreateActorNoPlacementInfo((al::LiveActor*)offCollisionObj, info);
    al::CollisionObj* offCollision = mOffCollision;
    offCollision->makeActorAppeared();
    s32 i = 0;
    s32 linkIndex = i;
    if (al::calcLinkChildNum(info) > 0) {
        do {
            if (al::isEqualString(al::getLinksActorObjectName(info, linkIndex), "KoopaPillar2x4x2M")) i++;
            linkIndex++;
        } while (al::calcLinkChildNum(info) > linkIndex);
    }
    mBreakPillarGroup = new al::LiveActorGroup("\211\363\202\352\203\111\203\165\203\127\203\106" /* 壊れオブジェ */, i);
    s32 j = 0;
    if (al::calcLinkChildNum(info) > 0) {
        do {
            if (al::isEqualString(al::getLinksActorObjectName(info, j), "KoopaPillar2x4x2M")) {
                KoopaPillar* pillar = new KoopaPillar("\203\116\203\142\203\160\211\363\202\352\222\214" /* クッパ壊れ柱 */);
                al::initLinksActor((al::LiveActor*)pillar, info, j);
                al::LiveActorGroup* breakPillarGroup = mBreakPillarGroup;
                breakPillarGroup->registerActor((al::LiveActor*)pillar);
            }
            j++;
        } while (al::calcLinkChildNum(info) > j);
    }
    al::initNerve(this, &sKoopaSwitchNrvWait, 0);
    makeActorAppeared();
    al::invalidateCollisionParts(this);
}

void KoopaSwitch::control()
{

}

void KoopaSwitchNrvTurn::execute(al::NerveKeeper* a1)
{
    ((KoopaSwitch*)a1->mHost)->exeTurn();
}

KoopaSwitch::KoopaSwitch(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mOffCollision = NULL;
    mPuppet = NULL;
    mIsLast = false;
    mBreakPillarGroup = NULL;
    mTurnSpeed = 0.0f;
}

void KoopaSwitchNrvPressHipDrop::execute(al::NerveKeeper* a1)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    KoopaSwitch* host = (KoopaSwitch*)a1->mHost;
    if (host->mPuppet) {
        vector.x = 0.0f;
        vector.y = -10.0f;
        vector.z = 0.0f;
        rp::setPuppetVelocity(host->mPuppet, vector);
        rp::movePuppetOnGround(host->mPuppet);
    }
    if (al::isActionEnd(host)) {
        vector2.x = 0.0f;
        vector2.y = 0.0f;
        vector2.z = 0.0f;
        rp::setPuppetVelocity(host->mPuppet, vector2);
        al::setNerve(host, &sKoopaSwitchNrvTurn);
    }
}

void KoopaSwitchNrvWait::execute(al::NerveKeeper* a1)
{
    KoopaSwitch* host = (KoopaSwitch*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}
