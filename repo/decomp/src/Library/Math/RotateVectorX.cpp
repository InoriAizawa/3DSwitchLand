#include "Library/Math/RotateVectorX.hpp"

#include "Library/Fog/FogDirector.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void al::rotateVectorDegreeX(sead::Vector3f* vec, f32 degree)
{
    sead::Vector3f vector;
    vector.x = 1.0f;
    vector.y = 0.0f;
    vector.z = 0.0f;
    al::rotateVectorDegree(vec, vector, degree);
}

void al::invalidateFog()
{
    al::getLiveActorKit()->mFogDirector->mIsInvalid = true;
}
