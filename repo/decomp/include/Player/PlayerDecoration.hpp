#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class PlayerDecorationCtrlHolder;
class PlayerModel;
namespace al { class ActorInitInfo; }

// A model on a joint of the player's model, such as the hands and the raccoon tail.
// 0x78 bytes
class PlayerDecoration : public al::LiveActor
{
public:
    PlayerDecoration(const char* name, const char* archiveName, const char* animArchiveName, const al::ActorInitInfo& info, al::LiveActor* parentModel, const char* jointName, bool isUseShadow, bool* isHide); // 001757D4
    virtual void makeActorAppeared(); // 0027EA14 v10
    virtual void movement(); // 001757A4 v1C
    virtual void control(); // 001755CC v4C
    void initExecutor(const al::ActorInitInfo& info); // 001E77DC
    void initJointController(PlayerDecorationCtrlHolder* jointController); // 001757C0
    void setLightTransByModel(PlayerModel* model); // 0025E01C

    al::LiveActor* mParentModel; // 60
    sead::Matrix34f* mJointMtx; // 64
    bool mIsUpdateMovement; // 68
    u8 unk69[0x3];
    PlayerDecorationCtrlHolder* mJointController; // 6C
    bool* mIsHide; // 70
    sead::Vector3f* mOffset; // 74
};
