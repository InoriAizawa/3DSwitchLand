#include "Enemy/PackunFlowerExeTurn.hpp"

#include "Enemy/PackunFlower.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorSight.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PackunFlowerNrvAttack.hpp"
#include "Library/Nerve/PackunFlowerNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Types.hpp"

void PackunFlower::exeTurn()
{
    sead::Vector3f frontDir;
    sead::Vector3f vector;
    sead::Vector3f sideDir;
    sead::Vector3f toPlayer;
    f32 turnSpeedRate;
    sead::Vector3f* vector3f = &rp::getPlayerTrans();
    vector.setSub(*vector3f, al::getTrans(this));
    toPlayer = vector;
    al::normalizeOrDirZ(&toPlayer);
    al::calcFrontDir(&frontDir, this);
    if (al::isFirstStep(this)) {
        if (!(frontDir.x * toPlayer.x + frontDir.y * toPlayer.y + frontDir.z * toPlayer.z < 0.0f)) {
            turnSpeedRate = 1.0f;
        } else {
            al::calcSideDir(&sideDir, this);
            f32 sideDot = sideDir.x * toPlayer.x + sideDir.y * toPlayer.y + sideDir.z * toPlayer.z;
            if (!(sideDot > 0.0f)) {
                if (sideDot < 0.0f) al::tryStartAction(this, "TurnRight");
            } else {
                al::tryStartAction(this, "TurnLeft");
            }
            turnSpeedRate = 1.2f;
        }
        mTurnSpeedRate = turnSpeedRate;
    }
    if (!rp::isPlayerStatueOnGround()) {
        al::turnQuatToDirection(this, toPlayer, mTurnSpeedRate * 8.0f);
        if (al::isInSightFan(this, rp::getPlayerTrans(), frontDir, 500.0f, 5.0f, 45.0f)) {
            al::setNerve(this, &sPackunFlowerNrvAttack);
            return;
        }
        if (al::isActionEnd(this)) al::tryStartAction(this, "Wait");
    } else {
        al::setNerve(this, &sPackunFlowerNrvWait);
    }
}
