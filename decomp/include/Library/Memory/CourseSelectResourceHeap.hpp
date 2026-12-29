#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"

namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }
namespace al { class PartsModel; }

namespace rp { void createCourseSelectResourceHeap(); } // 001E26B4
namespace al { al::PartsModel* createPartsModel(al::LiveActor* parent, const al::ActorInitInfo& info, const char* name, const char* archiveName, const char* suffix, sead::Matrix34f* mtx); } // 001E2784
