#pragma once

#include "Types.hpp"

namespace al { class Camera; }
namespace al { class CameraTicket; }
namespace al { class LiveActor; }

namespace al { al::Camera* createCamera(al::CameraTicket* ticket, const char* className, s32 interpoleFrame); } // 00265E04
namespace al { al::Camera* getCurrentCamera(); } // 00265E78
namespace al { f32 getColliderOffsetY(al::LiveActor* actor); } // 00265EAC
