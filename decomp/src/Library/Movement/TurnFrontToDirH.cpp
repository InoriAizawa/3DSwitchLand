#include "Library/Movement/TurnFrontToDirH.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/TurnVecOnPlane.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool al::turnFrontToDirDegreeH(al::LiveActor* actor, sead::Vector3f* front, const sead::Vector3f& dir, f32 degree)
{
    f32 cosDegree = cosF(degree * 0.017453292f);
    return al::turnVecToVecCosOnPlane(front, dir, al::getGravity(actor), cosDegree);
}
