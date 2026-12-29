#include "Area/CameraArea.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Camera/CameraTargetPos.hpp"
#include "Library/Camera/CameraTicketInit.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void CameraArea::init(const al::ByamlIter& placementInfo)
{
    s32 cameraId;
    al::AreaObj::init(placementInfo);
    cameraId = 0;
    ((al::ByamlIter&)placementInfo).tryGetIntByKey(&cameraId, "CameraId");
    mTrans.x = mBaseMtx.m[0][3];
    mTrans.y = mBaseMtx.m[1][3];
    mTrans.z = mBaseMtx.m[2][3];
    mCameraTicket = al::initCameraAreaTicket("CameraArea", cameraId, &mTrans);
}

CameraArea::CameraArea(const char* a1)
    : al::AreaObj(a1)
{
    mCameraTicket = NULL;
    mTrans = *&sead::Vector3f::zero;
}

al::CameraTicket* al::initCameraAreaTicket(const char* name, s32 placementCameraId, sead::Vector3f* trans)
{
    return al::initCameraTicket(name, placementCameraId, 1, trans);
}
