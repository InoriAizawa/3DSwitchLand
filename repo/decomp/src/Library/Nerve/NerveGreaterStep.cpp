#include "Library/Nerve/NerveGreaterStep.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Library/LiveActor/ActorHitReactionStart.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MakeQuat.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PuppetMoveInAir.hpp"
#include "Types.hpp"

bool al::isGreaterStep(al::IUseNerve* user, s32 step)
{
    al::NerveKeeper* nerveKeeper = user->getNerveKeeper();
    return nerveKeeper->mStep > step ? 1 : 0;
}

void al::rotateQuatRadian(sead::Quatf* outQuat, const sead::Quatf& quat, const sead::Vector3f& axis, f32 radian)
{
    sead::Quatf rotation;
    makeQuat(&rotation, (sead::Vector3f*)&axis, radian);
    multiplyQuat(outQuat, &rotation, (sead::Quatf*)&quat);
    sead::normalizeQuat(outQuat);
}
