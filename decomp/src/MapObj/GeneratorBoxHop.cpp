#include "MapObj/GeneratorBoxHop.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/HitSensor.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/PaneWorldCourseText.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Collision/CollisionPartsInvalidate.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/GeneratorBoxHopChildNrvAppear.hpp"
#include "Library/Nerve/GeneratorBoxHopChildNrvDisappear.hpp"
#include "Library/Nerve/GeneratorBoxHopNrvEmpty.hpp"
#include "Library/Nerve/GeneratorBoxHopNrvReaction.hpp"
#include "Library/Nerve/GeneratorBoxHopNrvRecover.hpp"
#include "Library/Nerve/GeneratorBoxHopNrvTimeUp.hpp"
#include "Library/Nerve/GeneratorBoxHopNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/CommandListCallback.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Placement/PlacementUtil.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/BalanceTruckTilt.hpp"
#include "MapObj/GeneratorBoxHopChild.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAttackMsg.hpp"
#include "Raw.hpp"
#include "Sound/TimerSe.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersCecBox.hpp"
#include "Types.hpp"

extern u8 data_003D667C[];

bool GeneratorBoxHop::receiveMsg(u32 msg, al::HitSensor* other, al::HitSensor* self)
{
    if (al::isNerve(this, &sGeneratorBoxHopNrvEmpty) || al::isNerve(this, &sGeneratorBoxHopNrvRecover) || ((!al::isMsgUpperPunch(msg) || mChildNum <= mAppearNum || (!al::isNerve(this, &sGeneratorBoxHopNrvWait) && (!al::isNerve(this, &sGeneratorBoxHopNrvReaction) || !al::isGreaterStep(this, 3)) && !al::isNerve(this, &sGeneratorBoxHopNrvTimeUp))) && (!al::isMsgPlayerRollingAttack(msg) || mChildNum <= mAppearNum || (!al::isNerve(this, &sGeneratorBoxHopNrvWait) && (!al::isNerve(this, &sGeneratorBoxHopNrvReaction) || !al::isGreaterStep(this, 3)) && !al::isNerve(this, &sGeneratorBoxHopNrvTimeUp))) && (mAppearNum >= mChildNum || (!al::isNerve(this, &sGeneratorBoxHopNrvWait) && (!al::isNerve(this, &sGeneratorBoxHopNrvReaction) || !al::isGreaterStep(this, 8)) && !al::isNerve(this, &sGeneratorBoxHopNrvTimeUp)) || ((unk74 != 0 || !rp::isMsgPlayerTailAttackBelow(msg, other, self, 0.0f)) && (unk74 != 1 || !rp::isMsgTailAttackInHeight(msg, other, self)))))) return false;
    al::setNerve(this, &sGeneratorBoxHopNrvReaction);
    s32 appearNum = mAppearNum;
    if (mChildNum > appearNum) {
        if (appearNum == 0) {
            mTimer = mLimitTime;
            al::invalidateClipping(this);
        }
        sead::Vector3f* vector3f = &al::getTrans(this);
        ((GeneratorBoxHopChild*)mChildGroup->mActors[mAppearNum])->startAppear(*vector3f);
        if (al::isMclAnimPlaying(*mChildGroup->mActors, "TimeUp")) {
            f32 x72 = al::getMclAnimFrame(*mChildGroup->mActors);
            al::setMclAnimFrame(mChildGroup->mActors[mAppearNum], x72 + 1.0f);
        }
        mAppearNum++;
    }
    return true;
}

void GeneratorBoxHop::init(const al::ActorInitInfo& info)
{
    sead::Vector3f shadowSize;
    s32 shadowLength;
    const char* objectName;
    al::tryGetObjectName(&objectName, info);
    if (!al::isEqualString(objectName, "GeneratorBoxHopSmall")) {
        if (al::isEqualString(objectName, "GeneratorBoxHop")) {
            al::initActorWithArchiveName(this, info, "GeneratorBox", NULL);
            unk74 = 1;
        }
    } else {
        al::initActorWithArchiveName(this, info, "GeneratorBoxSmall", NULL);
        unk74 = 0;
    }
    al::initNerve(this, &sGeneratorBoxHopNrvWait, 0);
    al::tryGetArg0(&mLimitTime, info);
    shadowLength = -1;
    if (al::tryGetArg1(&shadowLength, info)) {
        sead::Vector3f* modelShadowSize = al::getShadowSize(this, 0);
        f32 x13 = modelShadowSize->x;
        f32 y = modelShadowSize->y;
        shadowSize.z = modelShadowSize->z;
        shadowSize.x = x13;
        shadowSize.y = y;
        shadowSize.y = (f32)shadowLength;
        al::setShadowSize(this, shadowSize, 0);
        sead::Vector3f* trans = &al::getTrans(this);
        mClippingCenter.x = trans->x;
        mClippingCenter.y = trans->y;
        mClippingCenter.z = trans->z;
        mClippingCenter.y = mClippingCenter.y - shadowSize.y * 0.5f;
        al::setClippingInfo(this, &mClippingCenter, 300.0f + shadowSize.y * 0.5f);
    }
    mChildNum = al::calcLinkChildNum(info);
    void* group = operator new(0x14);
    if (group) {
        new (group) al::LiveActorGroup("GeneratorBoxHopChildGroup", mChildNum);
        field<s32>(group, 0x0) = (s32)data_003D667C;
    }
    mChildGroup = (al::LiveActorGroup*)group;
    s32 childNum = mChildNum;
    for (s32 i = 0; childNum > i; i++) {
        for (s32 j = 0; childNum > j; j++) {
            if (rp::getGenerateChildArg0(info, j) == i) {
                GeneratorBoxHopChild* child = new GeneratorBoxHopChild("GeneratorBoxChild");
                al::initLinksActor((al::LiveActor*)child, info, j);
                al::LiveActorGroup* childGroup = mChildGroup;
                childGroup->registerActor((al::LiveActor*)child);
            }
            childNum = mChildNum;
        }
    }
    makeActorAppeared();
}

void GeneratorBoxHop::control()
{
    s32 v = mTimer - 1;
    mTimer = v;
    if (v == 0x64) al::setNerve(this, &sGeneratorBoxHopNrvTimeUp);
    if (mTimer == 0) {
        al::setNerve(this, &sGeneratorBoxHopNrvRecover);
        al::tryStartAction(this, "Wait");
    }
    s32 timer = mTimer;
    if (timer <= 0) return;
    if (timer <= 0x5A) {
        rp::holdTimerSe(true);
        return;
    }
    rp::holdTimerSe(false);
}

GeneratorBoxHop::GeneratorBoxHop(const sead::SafeString& a1)
    : al::MapObjActor(a1)
{
    mChildGroup = NULL;
    mChildNum = 0;
    mAppearNum = 0;
    mLimitTime = 0x12C;
    mTimer = 0;
    unk74 = 0;
    mClippingCenter = *&sead::Vector3f::zero;
}

void GeneratorBoxHopChild::startTimeUp()
{
    al::tryStartAction(this, "TimeUp");
}

void GeneratorBoxHopChild::startDisappear()
{
    al::setNerve(this, &sGeneratorBoxHopChildNrvDisappear);
}

void GeneratorBoxHopChild::startAppear(const sead::Vector3f& startTrans)
{
    appear();
    al::setTrans(this, startTrans);
    al::setNerve(this, &sGeneratorBoxHopChildNrvAppear);
    al::invalidateClipping(this);
    al::invalidateCollisionParts(this);
}

s32 rp::getGenerateChildArg0(const al::ActorInitInfo& info, s32 index)
{
    al::ByamlIter byamlIter2;
    al::ByamlIter byamlIter;
    if (info.mPlacementInfo->tryGetIterByKey(&byamlIter, "GenerateChildren")) byamlIter.tryGetIterByIndex(&byamlIter2, index);
    al::ByamlHeader* byamlHeader = (al::ByamlHeader*)-1;
    if (byamlIter2.isValid() && byamlIter2.tryGetIntByKey((s32*)&byamlIter, "Arg0")) {
        al::ByamlHeader* header = byamlIter.mHeader;
        if ((s32)header != -1) byamlHeader = header;
    }
    return (s32)byamlHeader;
}

void GeneratorBoxHopNrvWait::execute(al::NerveKeeper* a1)
{
    GeneratorBoxHop* host = (GeneratorBoxHop*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Wait");
}

void GeneratorBoxHopNrvTimeUp::execute(al::NerveKeeper* a1)
{
    GeneratorBoxHop* host = (GeneratorBoxHop*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    for (s32 i = 0; host->mChildNum > i; i++) {
        ((GeneratorBoxHopChild*)host->mChildGroup->mActors[i])->startTimeUp();
    }
    al::startMclAnim(host, "TimeUp");
}

void GeneratorBoxHopNrvEmpty::execute(al::NerveKeeper* a1)
{
    GeneratorBoxHop* host = (GeneratorBoxHop*)a1->mHost;
    if (!al::isFirstStep(host)) return;
    al::tryStartAction(host, "Empty");
}

void GeneratorBoxHopNrvReaction::execute(al::NerveKeeper* a1)
{
    GeneratorBoxHop* host = (GeneratorBoxHop*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartAction(host, "Reaction");
        al::startSe(&((al::IUseAudioKeeper&)*host), "Reaction");
    }
    if (!al::isActionEnd(host)) return;
    if (host->mAppearNum != host->mChildNum) {
        al::setNerve(host, &sGeneratorBoxHopNrvWait);
        return;
    }
    al::setNerve(host, &sGeneratorBoxHopNrvEmpty);
}

void GeneratorBoxHopNrvRecover::execute(al::NerveKeeper* a1)
{
    GeneratorBoxHop* host = (GeneratorBoxHop*)a1->mHost;
    if (al::isFirstStep(host)) {
        for (s32 i = 0; host->mChildGroup->mActorNum > i; i++) {
            ((GeneratorBoxHopChild*)host->mChildGroup->mActors[i])->startDisappear();
        }
        host->mAppearNum = 0;
        rp::startTimeUpSe();
        al::tryStartAction(host, "Recover");
        al::validateClipping(host);
    }
    if (!al::isActionEnd(host)) return;
    al::setNerve(host, &sGeneratorBoxHopNrvWait);
}
