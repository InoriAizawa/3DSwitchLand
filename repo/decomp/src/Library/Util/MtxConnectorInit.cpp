#include "Item/ItemStateOnGround.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MatrixCalc.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::MtxConnector::init(sead::Matrix34f* parentMtx)
{
    if (!parentMtx) {
        copyMatrix(&mBaseMtx, &sIdentityMatrix34);
        mParentMtx = NULL;
        return;
    }
    invertMatrix(&mBaseMtx, parentMtx);
    mParentMtx = parentMtx;
}
