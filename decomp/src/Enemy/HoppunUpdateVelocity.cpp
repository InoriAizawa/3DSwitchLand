#include "Enemy/Hoppun.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/HoppunNrvAttack.hpp"
#include "Library/Nerve/HoppunNrvFall.hpp"
#include "Library/Nerve/HoppunNrvFloorTouch.hpp"
#include "Library/Nerve/HoppunNrvJumpFall.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/NoteObj.hpp"

void Hoppun::updateVelocity()
{
    if (al::isOnGround(this, 0)) {
        al::addVelocityToGravity(this, 0.5f);
        al::scaleVelocity(this, 0.4f);
        return;
    }
    if (!al::isNerve(this, &sHoppunNrvJumpFall)) {
        if (!al::isNerve(this, &sHoppunNrvAttack)) {
            if (!al::isNerve(this, &sHoppunNrvFloorTouch)) {
                if (!al::isNerve(this, &sHoppunNrvFall)) {
                    al::addVelocityToGravity(this, 8.0f);
                } else {
                    al::addVelocityToGravity(this, 9.0f);
                }
            } else {
                al::addVelocityToGravity(this, 10.0f);
            }
        } else {
            al::addVelocityToGravity(this, 7.0f);
        }
    } else {
        al::addVelocityToGravity(this, 0.7f);
    }
    al::scaleVelocity(this, 0.98f);
}
