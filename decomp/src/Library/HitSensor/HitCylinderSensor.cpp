#include "Library/HitSensor/HitCylinderSensor.hpp"

#include "Enemy/EnemyAttackCylinder.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/Effect/EffectKeeperFind.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/PuppetControl.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::tryDeleteEffect(al::IUseEffectKeeper* user, const char* effectName)
{
    user->getEffectKeeper()->tryDeleteEffect(effectName);
}

bool al::sendMsg50(al::HitSensor* receiver, al::HitSensor* sender)
{
    al::LiveActor* parentActor = receiver->mParentActor;
    return parentActor->receiveMsg(0x32, sender, receiver);
}

bool al::isHitCylinderSensor(al::HitSensor* other, al::HitSensor* self, const sead::Vector3f& axis, f32 radius)
{
    s32 b38[9];
    ((sead::Vector3f*)((s32)b38 + 0x18))->setSub(self->mPosition, other->mPosition);
    copy<3>((void*)((s32)b38 + 0xC), (void*)((s32)b38 + 0x18));
    al::verticalizeVec((sead::Vector3f*)b38, axis, *(sead::Vector3f*)((s32)b38 + 0xC));
    f32 distX = field<f32>(b38, 0x0);
    f32 distY = field<f32>(b38, 0x4);
    f32 distZ = field<f32>(b38, 0x8);
    return __builtin_sqrtf(distX * distX + distY * distY + distZ * distZ) <= other->mRadius + radius ? 1 : 0;
}
