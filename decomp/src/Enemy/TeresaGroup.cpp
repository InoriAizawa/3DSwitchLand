#include "Enemy/TeresaGroup.hpp"

#include "Enemy/Teresa.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/LiveActor/LiveActorGroup.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Nerve/TeresaGroupNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Placement/LinksActorInfo.hpp"
#include "Library/Placement/LinksActorInit.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003D66B8[];

void TeresaGroup::init(const al::ActorInitInfo& info)
{
    al::initExecutorEnemyMovement(this, info);
    al::initNerve(this, &sTeresaGroupNrvWait, 0);
    s32 teresaNum = al::calcLinkChildNum(info);
    mAreaGroup = al::createLinkAreaGroup(this, info, NULL, "\216\161\213\237\203\107\203\212\203\101\203\117\203\213\201\133\203\166" /* 子供エリアグループ */, "\216\161\213\237\203\107\203\212\203\101" /* 子供エリア */);
    void* newTeresaGroup = operator new(0x14);
    if (newTeresaGroup) {
        new (newTeresaGroup) al::LiveActorGroup("TeresaGroup", teresaNum);
        field<s32>(newTeresaGroup, 0x0) = (s32)data_003D66B8;
    }
    mTeresaGroup = (al::LiveActorGroup*)newTeresaGroup;
    for (s32 i = 0; i < teresaNum; i++) {
        void* newTeresa = operator new(0xB4);
        void* teresa_ = newTeresa;
        if (teresa_) {
            new (teresa_) Teresa(al::getLinksActorObjectName(info, i));
            newTeresa = teresa_;
            teresa_ = newTeresa;
        }
        ((Teresa*)newTeresa)->setAreaGroup(mAreaGroup);
        al::initLinksActor((al::LiveActor*)teresa_, info, i);
        al::LiveActorGroup* teresaGroup = mTeresaGroup;
        teresaGroup->registerActor((al::LiveActor*)teresa_);
    }
    makeActorDead();
}

TeresaGroup::TeresaGroup(const sead::SafeString& name)
    : al::MapObjActor(name)
{
    mTeresaGroup = NULL;
    mAreaGroup = NULL;
}

void Teresa::setAreaGroup(al::AreaObjGroup* areaGroup)
{
    mAreaGroup = areaGroup;
    mArea = areaGroup->getAreaObj(0);
}

void TeresaGroupNrvWait::execute(al::NerveKeeper* a1)
{

}
