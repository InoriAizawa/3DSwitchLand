#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class MetMiiList;
class WindowConfirmNrvCancel;
namespace al { class LiveActor; }

MetMiiList* getMetMiiList(); // 00264934
namespace rp { void startSaveDataSaveNoTime(const char* messageLabel); } // 00264CF4
namespace rp { bool isCollidedFloorCode3(al::LiveActor* actor); } // 00264E74
namespace rp { bool isCollidedFloorCode2(al::LiveActor* actor); } // 00264F54
namespace al { bool isMsg50(u32 msg); } // 00265034
namespace al { void calcQuatFaceToCamera(sead::Quatf* out, const sead::Vector3f& up); } // 00265044

extern WindowConfirmNrvCancel sWindowConfirmNrvCancel;
extern const char* sFileButtonPaneNames[3];
