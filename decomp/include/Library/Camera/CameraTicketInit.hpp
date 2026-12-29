#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class StageClearInfoNrvCountEnd;
namespace al { class CameraTicket; }

namespace al { al::CameraTicket* initCameraTicket(const char* name, s32 placementCameraId, s32 kind, sead::Vector3f* trans); } // 00251C0C
namespace rp { bool isCourseLuigiAppear(s32 serialIndex); } // 00251C44
namespace al { sead::Heap* getCourseSelectHeap(); } // 00251C68

extern StageClearInfoNrvCountEnd sStageClearInfoNrvCountEnd;
