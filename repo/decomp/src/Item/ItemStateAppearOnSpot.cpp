#include "Item/ItemStateAppearOnSpot.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/ItemStateAppearOnSpotNrvAppear.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/NoteObj.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

extern f32 sItemAppearHeights[6];

void ItemStateAppearOnSpot::appear()
{
    al::setNerve((al::LiveActor*)this, &sItemStateAppearOnSpotNrvAppear);
    al::startActionWithoutInteraction(mActor, "Appear");
    mIsDead = false;
}

ItemStateAppearOnSpot::ItemStateAppearOnSpot(al::MapObjActor* a1)
{
    mActor = a1;
    initNerve(&sItemStateAppearOnSpotNrvAppear, 0);
}

void ItemStateAppearOnSpotNrvAppear::execute(al::NerveKeeper* a1)
{
    ItemStateAppearOnSpot* host = (ItemStateAppearOnSpot*)a1->mHost;
    bool isRising = al::isLessStep((al::IUseNerve*)host, 6);
    al::LiveActor* actor = host->mActor;
    if (!isRising) {
        al::addVelocityToGravity(actor, 1.0f);
    } else {
        f32* transY = &al::getTransPtr(actor)->y;
        s32 step = al::getNerveStep((al::IUseNerve*)host);
        *transY = sItemAppearHeights[step] + *transY;
    }
    if (!al::isActionEnd(host->mActor)) return;
    al::validateHitSensors(host->mActor);
    host->kill();
}
