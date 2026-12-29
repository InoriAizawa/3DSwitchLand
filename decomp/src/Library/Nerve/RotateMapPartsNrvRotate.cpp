#include "Library/Nerve/RotateMapPartsNrvRotate.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/RotateMapParts.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::rotateQuatLocalAxisDegree(al::LiveActor* actor, s32 axis, f32 degree)
{
    sead::Quatf* quat = al::getQuatPtr(actor);
    al::rotateQuatLocalAxisDegree(quat, *quat, axis, degree);
}

const char* RotateMapPartsNrvRotate::getActionName()
{
    return "Rotate";
}

void RotateMapPartsNrvRotate::execute(al::NerveKeeper* a1)
{
    RotateMapParts* host = (RotateMapParts*)a1->mHost;
    al::rotateQuatLocalAxisDegree(host, host->mRotateAxis, (f32)host->mRotateSpeed * 0.01f);
}
