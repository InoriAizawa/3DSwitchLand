#include "Library/Nerve/CollapseMapPartsNrvFall.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/PaneTextBuffer.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CollapseMapPartsNrvBreak.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Switch/StageSwitchA.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

const char* CollapseMapPartsNrvFall::getActionName()
{
    return "Fall";
}

void CollapseMapPartsNrvFall::execute(al::NerveKeeper* a1)
{
    CollapseMapParts* host = (CollapseMapParts*)a1->mHost;
    if (al::isFirstStep(host)) {
        al::tryStartActionIfExist(host, "Fall");
        al::startSeByAction(&((al::IUseAudioKeeper&)*host), "FallStart");
        al::setTrans(host, host->mInitTrans);
    }
    al::addVelocityToGravity(host, 1.0f);
    al::scaleVelocity(host, 0.9f);
    if (!al::isGreaterStep(host, host->mFallTime) || al::isNerve(host, &sCollapseMapPartsNrvBreak)) return;
    sead::Vector3f* vector3f = &al::getTrans(host);
    f32 x29 = vector3f->x;
    f32 y = vector3f->y;
    host->mInitTrans.z = vector3f->z;
    host->mInitTrans.x = x29;
    host->mInitTrans.y = y;
    al::startNerveAction(host, "Break");
    al::invalidateClipping(host);
}
