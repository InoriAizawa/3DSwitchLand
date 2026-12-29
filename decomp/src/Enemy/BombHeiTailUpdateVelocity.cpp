#include "Enemy/BombHeiTailUpdateVelocity.hpp"

#include "Enemy/BombHeiTail.hpp"
#include "Enemy/BombHeiTailParts.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BombHeiTailNrvLand.hpp"
#include "Library/Nerve/BombHeiTailNrvReaction.hpp"
#include "Library/Nerve/BombHeiTailNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/NoteObj.hpp"
#include "Types.hpp"

void BombHeiTail::updateVelocity()
{
    f32 friction;
    f32 gravityAccel;
    if (al::isOnGround(this, 0)) {
        gravityAccel = 0.5f;
    } else if (al::isNerve(this, &sBombHeiTailNrvWait)) {
        gravityAccel = 6.4f;
    } else if (al::isNerve(this, &sBombHeiTailNrvReaction)) {
        gravityAccel = 6.0f;
    } else {
        gravityAccel = 3.5f;
    }
    if (al::isOnGround(this, 0) && al::isNerve(this, &sBombHeiTailNrvLand)) {
        friction = 0.9f;
    } else if (al::isOnGround(this, 0)) {
        friction = 0.4f;
    } else {
        friction = 0.998f;
        if (!al::isNerve(this, &sBombHeiTailNrvReaction) && !al::isNerve(this, &sBombHeiTailNrvWait)) friction = 0.93f;
    }
    al::addVelocityToGravity(this, gravityAccel);
    al::scaleVelocity(this, friction);
}
