#include "Boss/BunbunMysteryBox.hpp"
#include "Boss/BunbunStateSpinAttack.hpp"
#include "Library/LiveActor/ActorFaceToTarget.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Movement/TurnMoveToPlayer.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Math/Vector.hpp"

void BunbunMysteryBox::exeDown()
{
    if (al::isFirstStep(this)) {
        BunbunStateSpinAttack* stateSpinAttack = mStateSpinAttack;
        if (!stateSpinAttack->mIsDead) stateSpinAttack->kill();
        sead::Vector3f* vector3f = al::getVelocityPtr(this);
        vector3f->x = 0.0f;
        vector3f->y = 0.0f;
        vector3f->z = 0.0f;
    }
    BunbunMysteryBoxMoveParam* moveParam = mMoveParam;
    rp::walkAndTurnToPlayer(this, false, moveParam->mMoveAccel, moveParam->mGravity, moveParam->mMoveFriction, moveParam->mTurnSpeed);
    if (!al::isActionEnd(this)) return;
    al::startHitReactionDeath(this);
    kill();
}
