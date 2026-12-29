#include "Player/PlayerGravityAdd.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerConst.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerProperty.hpp"
#include "Types.hpp"

void rp::addPlayerGravity(PlayerProperty* property)
{
    sead::Vector3f gravityVec;
    PlayerConst* playerConst = rp::getPlayerConst();
    f32 gravity = -playerConst->getGravityAccel();
    gravityVec.x = 0.0f;
    gravityVec.y = gravity;
    gravityVec.z = 0.0f;
    property->mVelocity.setAdd(property->mVelocity, gravityVec);
}
