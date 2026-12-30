#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Enemy/BlockDragon.hpp"
#include "Enemy/BlockDragonTail.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void BlockDragonTail::exeDown()
{
    sead::Vector3f sideVelocity;
    if (al::isFirstStep(this)) {
        al::tryStartAction(this, "Down");
        al::setVelocityJump(this, 35.0f);
        f32 sideSpeed = al::getRandom(-3.0f, 3.0f);
        sideVelocity.x = 0.0f;
        sideVelocity.y = sideSpeed;
        sideVelocity.z = 0.0f;
        al::addVelocity(this, sideVelocity);
        al::onCollide(this);
        al::startHitReaction(this, "\227\216\211\272" /* 落下 */);
    }
    if (al::isStep(this, 3)) al::setVelocityJump(this, 35.0f);
    if (al::isGreaterEqualStep(this, 3)) {
        al::isOnGround(this, 0);
        al::addVelocityToGravity(this, 3.5f);
        al::scaleVelocity(this, 0.98f);
    }
    if (!al::isOnGround(this, 0)) {
        if (!al::isGreaterEqualStep(this, 0x28)) return;
    } else {
        al::startHitReactionOnGround(this);
    }
    al::startHitReactionDeath(this);
    mBlockDragon->appearCoin(this);
    kill();
}
