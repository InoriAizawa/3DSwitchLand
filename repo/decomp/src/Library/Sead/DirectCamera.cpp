#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/DirectCamera.hpp"
#include "Math/Vector.hpp"

void sead::DirectCamera::doUpdateMatrix(sead::Matrix34f* out)
{
    copyMatrix(out, &mDirectMatrix);
}
