#include "Enemy/BombHeiTail.hpp"
#include "Enemy/BombHeiTailParts.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/ActorVelocityScale.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BombHeiTailNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void BombHeiTail::exeReaction()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 y;
    if (al::isFirstStep(this)) {
        al::invalidateClipping(this);
        al::tryStartAction(this, "Reaction");
    }
    updateVelocity();
    if (al::isOnGround(this, 0)) {
        if (!al::isSklAnimPlaying(this, "Land", 0)) {
            al::tryStartAction(this, "Land");
            al::setSklAnimFrame(this, 0, al::getSklAnimFrameMax(this, 0));
        }
        if (al::isOnGround(this, 0)) {
            if (al::isGreaterStep(this, 9) && al::isVelocitySlow(this, 4.0f)) {
                al::setVelocityZero(this);
                al::setNerve(this, &sBombHeiTailNrvWait);
                return;
            }
            sead::Vector3f* vector3f = &al::getVelocity(this);
            if (vector3f->y < 0.0f) {
                al::startHitReactionOnGround(this);
                sead::Vector3f* vector3f2 = &al::getVelocity(this);
                f32 x60 = vector3f2->x;
                y = vector3f2->y;
                vector3.z = vector3f2->z;
                vector3.x = x60;
                vector3.y = y;
                vector3.y = -y;
                vector.setMul(vector3, 0.8f);
                vector2 = vector;
                al::setVelocity(this, vector2);
                al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeEmBombHeiBound1");
            }
        }
    }
}
