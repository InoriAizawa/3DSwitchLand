#include "MapObj/BlockTransparent.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearPopUpAbove.hpp"
#include "Item/ItemType.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/BlockStateItemNrvEnd.hpp"
#include "Library/Nerve/BlockStateItemNrvWait.hpp"
#include "Library/Nerve/BlockTransparentNrvBlockItem.hpp"
#include "Library/Nerve/BlockTransparentNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveStateBaseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/BlockStateItem.hpp"
#include "MapObj/BlockStateItemReceiveMsg.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerVelocityGet.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool BlockStateItem::tryHit(bool isHipDrop)
{
    const char* p;
    al::LiveActor* actor;
    bool v = al::isNerve((al::LiveActor*)this, &sBlockStateItemNrvWait);
    if (v) {
        if (isHipDrop && al::isExistAction(mActor, "ReactionHipDrop")) {
            p = "ReactionHipDrop";
            actor = mActor;
        } else {
            p = "Reaction";
            actor = mActor;
        }
        al::tryStartAction(actor, p);
        if (mItemType == cItemType_Propeller && isHipDrop) mPropellerBlock->mIsAppearHipDrop = true;
        appearItem(isHipDrop);
        al::IUseStageSwitch* actor2 = (al::IUseStageSwitch*)(void*)mActor;
        if (actor2) actor2 = (al::IUseStageSwitch*)((u8*)actor2 + 0xC);
        al::tryOnStageSwitchA(actor2);
        al::setNerve((al::LiveActor*)this, &sBlockStateItemNrvEnd);
        v = true;
    }
    return v;
}

bool BlockTransparent::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (al::isNerve(this, &sBlockTransparentNrvWait) && al::isMsg3(msg)) {
        sead::Vector3f* vector3f = rp::getPlayerVelocity();
        if (vector3f->y > 0.0f) {
            mStateBlockItem->tryHit(false);
            al::setNerve(this, &sBlockTransparentNrvBlockItem);
            return true;
        }
    }
    return false;
}

void BlockTransparent::init(const al::ActorInitInfo& info)
{
    al::initActorWithArchiveName(this, info, "BlockEmpty", NULL);
    al::initNerve(this, &sBlockTransparentNrvWait, 1);
    BlockStateItem* p = new BlockStateItem(this, info, "BlockTransparent", true, false);
    mStateBlockItem = p;
    al::initNerveState(this, (al::NerveStateBase*)p, &sBlockTransparentNrvBlockItem, "BlockItem");
    makeActorAppeared();
}

BlockTransparent::BlockTransparent(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mStateBlockItem = NULL;
}

void BlockTransparentNrvWait::execute(al::NerveKeeper* a1)
{
    BlockTransparent* host = (BlockTransparent*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::hideModel(host);
    al::hideShadow(host);
    al::invalidateCollisionParts(host);
}

void BlockTransparentNrvBlockItem::execute(al::NerveKeeper* a1)
{
    BlockTransparent* host = (BlockTransparent*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::showModel(host);
        al::showShadow(host);
        al::validateCollisionParts(host);
    }
    if (!al::updateNerveState(host)) return;
    host->kill();
}
