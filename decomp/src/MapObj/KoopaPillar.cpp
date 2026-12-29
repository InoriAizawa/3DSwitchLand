#include "MapObj/KoopaPillar.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Enemy/Utsubo.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionObj.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/KoopaPillarNrvBreak.hpp"
#include "Library/Nerve/KoopaPillarNrvEnd.hpp"
#include "Library/Nerve/KoopaPillarNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/KoopaPillarBreakModel.hpp"
#include "MapObj/KoopaPillarItem.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

bool KoopaPillar::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (!al::isNerve(this, &sKoopaPillarNrvWait) || !al::isMsg53(msg)) return false;
    al::startHitReactionBreak(this);
    al::invalidateCollisionParts(this);
    al::setNerve(this, &sKoopaPillarNrvBreak);
    return true;
}

void KoopaPillar::init(const al::ActorInitInfo& info)
{
    s32 objectName[2];
    al::initActor(this, info);
    al::initNerve(this, &sKoopaPillarNrvWait, 0);
    al::tryGetObjectName((const char**)objectName, info);
    if (al::isEqualString((const char*)field<s32>(objectName, 0x0), "KoopaPillar")) {
        mBreakType = 0;
    } else if (al::isEqualString((const char*)field<s32>(objectName, 0x0), "KoopaLavaBreakPillar")) {
        mBreakType = 1;
        al::CollisionObj* baseCollisionObj = new al::CollisionObj(this, info, "KoopaLavaBreakPillarBase", NULL);
        mBaseCollision = (al::LiveActor*)baseCollisionObj;
        vcall<void>(baseCollisionObj, 0x18);
    }
    sead::FormatFixedSafeString<128> breakArchiveName("%sBreak", field<s32>(objectName, 0x0));
    void* breakModel = operator new(0x68);
    void* p5 = breakModel;
    if (p5) {
        new (p5) KoopaPillarBreakModel(this, "\203\116\203\142\203\160\211\363\202\352\222\214\211\363\202\352\203\202\203\146\203\213" /* クッパ壊れ柱壊れモデル */, breakArchiveName.cstr());
        breakModel = p5;
    }
    mBreakModel = (KoopaPillarBreakModel*)breakModel;
    vcall<void>(breakModel, 0x4, (s32)&info);
    al::tryGetArg0((s32*)&mItem, info);
    KoopaPillarItem item = mItem;
    if (item != cKoopaPillarItem_None) {
        if (item != cKoopaPillarItem_PopCoin) {
            if (item == cKoopaPillarItem_OneUp) {
                rp::initItemOneUp(this, info, 1);
                goto L5C;
            }
            if (item == cKoopaPillarItem_KinokoSuper) {
                rp::initItemKinokoSuper(this, info);
                goto L5C;
            }
        }
        rp::initItemPopCoin(this, info, 1);
    }
L5C:;
    al::tryGetArg1(&mIsStayAfterBreak, info);
    al::initSwitchDeadOn(&((al::IUseStageSwitch&)*this), info);
    makeActorAppeared();
}

void KoopaPillarNrvBreak::execute(al::NerveKeeper* a1)
{
    ((KoopaPillar*)a1->mHost)->exeBreak();
}

KoopaPillar::KoopaPillar(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mBaseCollision = NULL;
    unk64 = 0;
    mBreakModel = NULL;
    mItem = cKoopaPillarItem_PopCoin;
    mBreakType = 0;
    mIsStayAfterBreak = true;
}

void KoopaPillarNrvWait::execute(al::NerveKeeper* a1)
{
    KoopaPillar* host = (KoopaPillar*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}

void KoopaPillarNrvEnd::execute(al::NerveKeeper* a1)
{

}
