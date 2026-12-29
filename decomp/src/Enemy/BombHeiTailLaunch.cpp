#include "Enemy/BombHeiTailLaunch.hpp"

#include "Enemy/BombHeiTail.hpp"
#include "Enemy/BombHeiTailGenerator.hpp"
#include "Enemy/BombHeiTailParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorResetPosition.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BombHeiTailNrvLaunchFall.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Types.hpp"

bool BombHeiTail::launch(f32 targetX, f32 targetY, f32 targetZ)
{
    al::setNerve(this, &sBombHeiTailNrvLaunchFall);
    al::setTrans(this, al::getTrans(mGenerator));
    al::resetPosition(this);
    mLaunchTarget.x = targetX;
    mLaunchTarget.y = targetY;
    mLaunchTarget.z = targetZ;
    appear();
    return true;
}
