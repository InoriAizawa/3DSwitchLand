#pragma once

#include "Library/Area/AreaObj.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class CameraArea;
namespace al { class ByamlIter; }
namespace al { class CameraTicket; }

// An area with a camera of its own.
// 0x5c bytes
class CameraArea : public al::AreaObj
{
public:
    CameraArea(const char* a1); // 001187B8
    virtual void init(const al::ByamlIter& placementInfo); // 00118748 v08

    al::CameraTicket* mCameraTicket; // 4C
    sead::Vector3f mTrans; // 50
};

namespace al { al::CameraTicket* initCameraAreaTicket(const char* name, s32 placementCameraId, sead::Vector3f* trans); } // 00251C00
