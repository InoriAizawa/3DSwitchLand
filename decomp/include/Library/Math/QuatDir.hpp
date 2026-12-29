#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace al { class LayoutActor; }
namespace al { class LiveActor; }
namespace al { class Se; }

namespace al { void calcSideDirByQuat(sead::Vector3f* sideDir, al::LiveActor* actor); } // 00278924
namespace al { void calcSideDirByQuat(sead::Vector3f* sideDir, const sead::Quatf& quat); } // 00278944
namespace al { void calcUpDirByQuat(sead::Vector3f* upDir, al::LiveActor* actor); } // 002789A0
namespace al { void calcUpDirByQuat(sead::Vector3f* upDir, const sead::Quatf& quat); } // 002789C0
namespace al { void rotateVecByQuat(sead::Vector3f* out, const sead::Quatf& quat, const sead::Vector3f& vec); } // 00278A1C
namespace rp { bool tryKillByMsg(u32 msg, al::LiveActor* actor); } // 00278AB4
namespace rp { bool isMsgBlowDown(u32 msg); } // 00278AE8
namespace al { bool isMsgPlayerTrample(u32 msg); } // 00278B84
namespace al { void setSeParam(al::Se* sound, s32 index, s32 value); } // 00278B90
namespace al { void setPaneLocalScale(al::LayoutActor* actor, const sead::SafeString& paneName, const sead::Vector2f& scale); } // 00278BA4
