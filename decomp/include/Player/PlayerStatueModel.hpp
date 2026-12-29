#pragma once

#include "Library/LiveActor/LiveActor.hpp"

namespace al { class ActorInitInfo; }

// The statue's model, which follows the player.
// 0x64 bytes
class PlayerStatueModel : public al::LiveActor
{
public:
    PlayerStatueModel(al::LiveActor* player, const al::ActorInitInfo& info, const char* archiveName); // 001A4E70
    virtual void appear(); // 001A4E34 v0C
    virtual void control(); // 0026ED68 v4C

    al::LiveActor* mPlayer; // 60
};
