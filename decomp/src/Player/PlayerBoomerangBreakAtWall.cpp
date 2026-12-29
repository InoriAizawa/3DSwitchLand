#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Collision/CollidedCeilingSensor.hpp"
#include "Library/Collision/CollidedWall.hpp"
#include "Library/Collision/CollidedWallUtil.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PlayerBoomerangNrvBreak.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerBoomerang.hpp"
#include "Player/PlayerBoomerangGravity.hpp"

bool PlayerBoomerang::breakAtWall()
{
    bool isCollided = al::isCollidedWall_001DB554(this);
    if (isCollided) {
        sead::Vector3f* wallNormal = al::getCollidedWallNormal(this);
        sead::Vector3f* velocity = &al::getVelocity(this);
        if (wallNormal->x * velocity->x + wallNormal->y * velocity->y + wallNormal->z * velocity->z > 0.0f) {
            isCollided = false;
        } else {
            al::HitSensor* collidedSensor = al::tryGetCollidedWallSensor(this);
            if (!collidedSensor) {
                collidedSensor = al::tryGetCollidedGroundSensor(this);
                if (!collidedSensor) {
                    collidedSensor = al::tryGetCollidedCeilingSensor(this);
                    if (!collidedSensor) goto L2A;
                }
            }
            al::sendMsg21(collidedSensor, al::getHitSensor(this, "Attack"));
        L2A:;
            al::setVelocityZero(this);
            al::startHitReaction(this, "\217\301\226\305[\225\307\203\161\203\142\203\147]" /* 消滅[壁ヒット] */);
            al::hideModel(this);
            al::tryStartAction(this, "Normal");
            al::setNerve(this, &sPlayerBoomerangNrvBreak);
            isCollided = true;
        }
    }
    return isCollided;
}
