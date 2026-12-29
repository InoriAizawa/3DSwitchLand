#include "Sequence/ProductStateMysteryBoxParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ProductStateMysteryBoxNrvLoad.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateMysteryBox.hpp"
#include "Types.hpp"

void ProductStateMysteryBoxNrvLoad::execute(al::NerveKeeper* a1)
{
    ((ProductStateMysteryBox*)a1->mHost)->exeLoad();
}

void ProductStateMysteryBox::init()
{
    mAudioKeeper = al::createAudioKeeper("MysteryBoxState", 4);
    initNerve(&sProductStateMysteryBoxNrvLoad, 0);
}

void ProductStateMysteryBox::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sProductStateMysteryBoxNrvLoad);
}

void ProductStateMysteryBox::forceKill()
{
    kill();
}

ProductStateMysteryBox::ProductStateMysteryBox(ProductSequence* sequence, ProductStageStartParam* startParam)
{
    mScene = NULL;
    mInitThread = NULL;
    mResult = NULL;
    mAudioKeeper = NULL;
    mProductSequence = sequence;
    mStartParam = startParam;
}
