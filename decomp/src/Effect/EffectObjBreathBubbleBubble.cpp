#include "Effect/EffectObjBreathBubbleBubble.hpp"

#include "Effect/EffectObjBreathBubble.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/HitSensor/HitCylinderSensor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/EffectObjBreathBubbleNrvRipple.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void EffectObjBreathBubble::exeBubble()
{
    s32 b40[10];
    ((sead::Vector3f*)b40)->setAdd(al::getTrans(this), sBreathBubbleTopOffset);
    copy<3>((void*)((s32)b40 + 0x18), b40);
    al::AreaObj* areaObj = al::findAreaObj("WaterArea", *(sead::Vector3f*)((s32)b40 + 0x18));
    if (!al::isFirstStep(this)) {
        if (!areaObj) {
            al::tryDeleteEffect(&((al::IUseEffectKeeper&)*this), "Bubble");
            sead::Vector3f* vector3f = al::getVelocityPtr(this);
            vector3f->x = 0.0f;
            vector3f->y = 0.0f;
            vector3f->z = 0.0f;
            al::setNerve(this, &sEffectObjBreathBubbleNrvRipple);
            return;
        }
    } else {
        if (!areaObj) {
            makeActorDead();
            return;
        }
        al::tryEmitEffect(&((al::IUseEffectKeeper&)*this), "Bubble", NULL);
        sead::Vector3f* trans = &al::getTrans(this);
        f32 effectX = trans->x;
        f32 effectY = trans->y;
        mEffectPos.z = trans->z;
        mEffectPos.x = effectX;
        mEffectPos.y = effectY;
        sead::Vector3f* velocity = al::getVelocityPtr(this);
        field<f32>(b40, 0xC) = 0.0f;
        field<f32>(b40, 0x10) = 1.0f;
        field<f32>(b40, 0x14) = 0.0f;
        al::verticalizeVec(velocity, *(sead::Vector3f*)((s32)b40 + 0xC), *velocity);
        mWaterArea = areaObj;
    }
    f32* velocityY = &al::getVelocityPtr(this)->y;
    sead::Vector3f* curVelocity = &al::getVelocity(this);
    *velocityY = *velocityY + (10.0f - curVelocity->y) * 0.5f;
    sead::Vector3f* velocityX = al::getVelocityPtr(this);
    velocityX->x *= 0.95f;
    f32* velocityZ = &al::getVelocityPtr(this)->z;
    *velocityZ *= 0.95f;
    mWaterArea = areaObj;
    ((sead::Vector3f*)((s32)b40 + 4))->setAdd(al::getTrans(this), sBreathBubbleTopOffset);
    copy<3>(&mEffectPos, (void*)((s32)b40 + 4));
}
