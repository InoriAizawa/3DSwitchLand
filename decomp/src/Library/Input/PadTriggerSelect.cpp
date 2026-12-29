#include "Library/Input/PadTriggerSelect.hpp"

#include "Library/Area/AreaObjFind.hpp"
#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Types.hpp"

bool al::isPadTriggerSelect(s32 port)
{
    return al::isPadTrigger(port, 0x1000);
}

void al::setRailCoordAndTrans(al::LiveActor* actor, f32 coord)
{
    actor->mRailKeeper->mRailRider->setCoord(coord);
    al::setTrans(actor, actor->mRailKeeper->mRailRider->mPosition);
}
