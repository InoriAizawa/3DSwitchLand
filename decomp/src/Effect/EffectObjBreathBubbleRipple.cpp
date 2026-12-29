#include "Effect/EffectObjBreathBubble.hpp"
#include "Effect/EffectObjBreathBubbleBubble.hpp"
#include "Library/Camera/PropellerCameraLookAt.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/LiveActor/ActorTransXYZ.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterStep.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Types.hpp"

void EffectObjBreathBubble::exeRipple()
{
    sead::Vector3f vector2;
    sead::Vector3f checkOffset;
    sead::Vector3f checkStart;
    sead::Vector3f checkEnd;
    sead::Vector3f surfacePos;
    sead::Vector3f vector;
    if (al::isFirstStep(this) && mWaterArea) {
        vector.setAdd(al::getTrans(this), sBreathBubbleTopOffset);
        checkStart = vector;
        checkOffset.x = 0.0f;
        checkOffset.y = 100.0f;
        checkOffset.z = 0.0f;
        vector2.setSub(checkStart, checkOffset);
        checkEnd = vector2;
        if (al::checkAreaObjArrowCollision(&surfacePos, mWaterArea, checkEnd, checkStart)) {
            al::setTrans(this, surfacePos);
            al::tryEmitEffect(&((al::IUseEffectKeeper&)*this), "Ripple", NULL);
        }
    }
    if (al::isStep(this, 5)) al::tryDeleteEffect(&((al::IUseEffectKeeper&)*this), "Ripple");
    if (!al::isGreaterStep(this, 0x3C)) return;
    al::tryDeleteEffect(&((al::IUseEffectKeeper&)*this), "Ripple");
    kill();
}
