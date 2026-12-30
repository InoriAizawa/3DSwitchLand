#pragma once


class IUsePlayerModelHide;
class PlayerActor;
class PlayerStatueModel;
namespace al { class ActorInitInfo; }

// The statue that stands in for the player's model.
// 0xc bytes, as far as is known
class PlayerStatue
{
public:
    PlayerStatue(PlayerActor* player, const al::ActorInitInfo& info, const char* archiveName, IUsePlayerModelHide* modelHolder); // 001B4CC4
    virtual void appear(); // 001B4C98 v00
    virtual void kill(); // 001B4C6C v04
    virtual void startAction(const char* actionName); // 0027F234 v08
    virtual void emitEffect(const char* effectName); // 001B4C58 v0C
    virtual bool isDead(); // 0032E768 v10

    IUsePlayerModelHide* mModelHolder; // 4
    PlayerStatueModel* mModel; // 8
};
