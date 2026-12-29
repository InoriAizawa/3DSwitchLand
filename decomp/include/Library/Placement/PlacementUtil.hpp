#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class DemoSceneObjHolder;
class ItemStockDirectorNrvConfirm;
class ItemStockDirectorNrvIntroduce;
namespace al { class ActorInitInfo; }
namespace al { class ByamlIter; }
namespace al { class LiveActorKit; }
namespace al { class Resource; }

namespace al { bool isPlaced(const al::ActorInitInfo& info); } // 00276A90
namespace al { bool tryGetRotate(sead::Vector3f* rotate, const al::ActorInitInfo& info); } // 00276AA8
namespace al { bool tryGetRotate(sead::Vector3f* rotate, const al::ByamlIter& iter); } // 00276AB0
namespace al { bool tryGetTrans(sead::Vector3f* trans, const al::ByamlIter& iter); } // 00276B4C
namespace al { bool tryGetObjectName(const char**objectName, const al::ByamlIter& iter); } // 00276BE8
namespace al { void initActorInitInfo(al::ActorInitInfo* info, al::ByamlIter* placementInfo, const al::ActorInitInfo& baseInfo); } // 00276C00
namespace al { bool tryGetPlacementInfo(al::ByamlIter* placementInfo, al::Resource* resource, const char* listName); } // 00276C58
namespace al { void drawKit(al::LiveActorKit* kit, const char* tableName); } // 00276CE8
namespace rp { void endDemo(DemoSceneObjHolder* holder); } // 00276CFC
namespace rp { void validateSceneInput(); } // 00276D90
namespace al { void holdSePause(s32 pauseFadeFrames, s32 resumeFadeFrames); } // 00276E0C
namespace rp { bool isPatapataWingWarping(); } // 00276E2C

extern ItemStockDirectorNrvIntroduce sItemStockDirectorNrvIntroduce;
extern ItemStockDirectorNrvConfirm sItemStockDirectorNrvConfirm;
