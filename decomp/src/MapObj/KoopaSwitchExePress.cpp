#include "Item/ItemAppear.hpp"
#include "Library/Collision/CollisionObj.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/VectorCalc.hpp"
#include "Library/Nerve/KoopaSwitchNrvTurn.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/PatapataWingWarperNrvEnd.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "MapObj/KoopaSwitchParts.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "System/SafeString.hpp"

void KoopaSwitch::exePress()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (!al::isFirstStep(this)) {
        if (al::isStep(this, 1)) al::tryStartAction(this, "Press");
        if (al::isStep(this, 0x16)) {
            al::CollisionObj* offCollision = mOffCollision;
            offCollision->makeActorDead();
            al::validateCollisionParts(this);
        }
        if (mPuppet) {
            vector.x = 0.0f;
            vector.y = -10.0f;
            vector.z = 0.0f;
            rp::setPuppetVelocity(mPuppet, vector);
            rp::movePuppetOnGround(mPuppet);
        }
        if (al::isActionEnd(this)) {
            PlayerBindPuppet* puppet = mPuppet;
            if (puppet) {
                if (!rp::isPuppetActionEnd(puppet)) return;
                if (mPuppet) {
                    vector2.x = 0.0f;
                    vector2.y = 0.0f;
                    vector2.z = 0.0f;
                    rp::setPuppetVelocity(mPuppet, vector2);
                }
            }
            al::setNerve(this, &sKoopaSwitchNrvTurn);
        }
    } else if (mPuppet) {
        rp::startPuppetAction(mPuppet, sead::SafeString("PressSwitch"));
    }
}
