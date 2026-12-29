#pragma once

#include "Raw.hpp"
#include "Types.hpp"

class GororiGeneratorNrvLoad;
class GororiGeneratorNrvReload;
class GororiGeneratorNrvSearch;
class GororiGeneratorNrvStop;
class GororiGeneratorNrvWait;
class GororiHolder;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

namespace rp { void registerPopCoin_002CCB0C(al::LiveActor* actor, const char* name, const al::ActorInitInfo& info, s32 num); } // 002CCB0C
namespace rp { GororiHolder* createGororiHolder(const al::ActorInitInfo& info); } // 002CD2CC
namespace rp { void registerCountUpCoin(al::LiveActor* actor, const char* name, const al::ActorInitInfo& info, s32 num); } // 002CD330
namespace rp { GororiHolder* createGororiBigHolder(const al::ActorInitInfo& info); } // 002CE8B0

extern GororiGeneratorNrvStop sGororiGeneratorNrvStop;
extern GororiGeneratorNrvReload sGororiGeneratorNrvReload;
extern GororiGeneratorNrvWait sGororiGeneratorNrvWait;
extern GororiGeneratorNrvLoad sGororiGeneratorNrvLoad;
extern GororiGeneratorNrvSearch sGororiGeneratorNrvSearch;
