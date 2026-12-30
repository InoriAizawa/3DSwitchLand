#pragma once

#include "Math/Vector.hpp"

namespace al { class Camera; }
namespace al { class CameraParamVision; }
namespace sead { class LookAtCamera; }

namespace al { al::CameraParamVision* getCameraParamVision(al::Camera* camera); } // 00265C24
namespace al { bool correctCameraUp(sead::Vector3f* up, sead::Vector3f* pos, sead::Vector3f* at); } // 00265C48
namespace al { void calcLookAtCamera(al::Camera* camera, sead::LookAtCamera* lookAtCamera); } // 00265D3C
