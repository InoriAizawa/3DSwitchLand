#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class IUseNerve; }
namespace al { class LayoutActor; }

namespace sead { void assignString(sead::FixedSafeString<64>* string, const char* text); } // 00255AB4
namespace al { f32 calcNerveEaseInRate(al::IUseNerve* user, s32 stepNum); } // 00255BFC
namespace al { f32 easeIn(f32 rate); } // 00255C0C
namespace rp { sead::Vector3f* getPlayerUp(); } // 00255C2C
namespace rp { bool isPlayerBoomerang(); } // 00255C40
namespace rp { bool isPlayerFire(); } // 00255C58
namespace al { void setPaneLocalTrans(al::LayoutActor* actor, const sead::SafeString& paneName, const sead::Vector2f& trans); } // 00255D5C
