#include "Item/ItemAppear.hpp"
#include "Library/Camera/PropellerCamera.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__PropellerCameraNrvEnd.hpp"
#include "Library/Nerve/al__PropellerCameraNrvWait.hpp"

void al::PropellerCamera::reset()
{
    al::setNerve((al::LiveActor*)this, &sPropellerCameraNrvWait);
}
