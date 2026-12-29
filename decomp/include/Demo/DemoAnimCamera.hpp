#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace al { class CameraTicket; }

namespace rp { al::CameraTicket* initDemoAnimCamera(const char* name, const char* archiveName, const char* animName, sead::Matrix34f* baseMtx, f32 stereovisionDistance, f32 stereovisionDepth, f32 nearClipDistance, f32 farClipDistance); } // 002CD89C
