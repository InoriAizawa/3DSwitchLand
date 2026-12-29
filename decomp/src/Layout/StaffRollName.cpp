#include "Layout/StaffRollName.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StaffRollNameNrvAppear.hpp"
#include "Library/Nerve/StaffRollNameNrvWait.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void StaffRollName::appear()
{
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sStaffRollNameNrvAppear);
}

StaffRollName::StaffRollName(const al::LayoutInitInfo& info)
    : al::LayoutActor("\203\130\203\136\203\142\203\164\203\215\201\133\203\213\201\167\226\274\221\117\201\170" /* スタッフロール『名前』 */)
{
    initNerve(&sStaffRollNameNrvWait, 0);
    al::initLayoutActor(this, info, "StaffRollName", NULL);
}

void StaffRollNameNrvAppear::execute(al::NerveKeeper* a1)
{

}
