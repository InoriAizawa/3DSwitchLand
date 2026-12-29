#include "Library/Nerve/NerveKeeperSetNerve.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void alNerveFunction::setNerveAction(al::IUseNerve* a1, const char* a2)
{
    al::NerveKeeper* nerveKeeper = a1->getNerveKeeper();
    nerveKeeper->setNerve(nerveKeeper->mActionCtrl->findNerve(a2));
}

void al::NerveKeeper::setNerve(al::Nerve* nerve)
{
    if (mStep >= 0) {
        al::Nerve* nerve2 = mNerve;
        if (nerve2) nerve2->executeOnEnd(this);
    }
    mNextNerve = nerve;
    mStep = -1;
}
