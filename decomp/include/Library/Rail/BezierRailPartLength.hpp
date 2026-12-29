#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace al { class ActorInitInfo; }
namespace al { class ByamlIter; }

namespace al { bool tryGetQuat(sead::Quatf* out, const al::ActorInitInfo& info); } // 00250D20
namespace al { bool tryGetQuat(sead::Quatf* quat, const al::ByamlIter& iter); } // 00250D28
namespace al { bool tryGetArgF32(f32* arg, const al::ByamlIter& iter, const char* key); } // 00250DBC
namespace al { bool tryGetArgBool(bool* out, const al::ByamlIter& iter, const char* key); } // 00250E18
namespace al { bool isPadHoldUp(s32 port); } // 00250ED0
namespace al { bool isPadHold(s32 port, u32 mask); } // 00250ED8
