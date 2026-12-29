#pragma once

#include "Math/Vector.hpp"
#include "Player/PlayerFigure.hpp"

class PlayerActorInitInfo;
class PlayerSoundNameWithMaterial;
namespace al { class ActorInitInfo; }
namespace al { class LiveActor; }

namespace rp { al::LiveActor* createPlayerModel(PlayerFigure figure, const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, bool* isHideParts); } // 00161C2C
