#pragma once

#include "System/SafeString.hpp"

namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

namespace al { void initActorWithArchiveAndSuffix(al::LiveActor* actor, const al::ActorInitInfo& info, const sead::SafeString& archiveName, const char* suffix); } // 0025A980
