#include "Boss/BunbunStateBattleExeDown.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Enemy/BlockDragon.hpp"
#include "Enemy/BlockDragonBody.hpp"
#include "Layout/PaneMovementSound.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/NoteObj.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void BlockDragonBody::exeDown()
{
    sead::Vector3f sideVelocity;
    if (al::isFirstStep(this)) {
        al::setVelocityJump(this, 35.0f);
        f32 sideSpeed = al::getRandom(-3.0f, 3.0f);
        sideVelocity.x = 0.0f;
        sideVelocity.y = sideSpeed;
        sideVelocity.z = 0.0f;
        al::addVelocity(this, sideVelocity);
        al::onCollide(this);
        al::onDrawClipping(this);
    }
    al::isOnGround(this, 0);
    al::addVelocityToGravity(this, 3.5f);
    al::scaleVelocity(this, 0.98f);
    if (!al::isOnGround(this, 0)) {
        if (!al::isGreaterEqualStep(this, 0x14)) return;
        al::startHitReactionDeath(this);
        if (!mBlockDragon->isDown()) goto L49;
    } else {
        al::startHitReactionOnGround(this);
        al::startHitReactionDeath(this);
        if (!mBlockDragon->isDown()) goto L49;
    }
    mBlockDragon->appearCoin(this);
L49:;
    kill();
}
