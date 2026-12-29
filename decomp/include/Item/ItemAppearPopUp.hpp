#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_002657BC;
struct S_002657D4;
namespace al { class Camera; }
namespace al { class CameraParamVision; }
namespace al { class LiveActor; }

// 0x8 bytes, as far as is known
struct S_002657BC
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002657D4
{
    al::CameraParamVision* unk0; // 0
};

namespace rp { void appearItemBoomerangFlowerPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 00265890
namespace rp { void appearItemFireFlowerPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 002658D0
namespace rp { void appearItemSuperLeafPopUp(al::LiveActor* actor, const sead::Vector3f& trans, const sead::Quatf& quat); } // 00265910
namespace al { void setCameraInterpoleFrame(al::Camera* camera, s32 frame); } // 0026598C
namespace al { void* findCameraCreator(const char* className); } // 0026599C
namespace al { void makeMtxFrontUp(sead::Matrix34f* mtx, const sead::Vector3f& front, const sead::Vector3f& up); } // 002659E8
