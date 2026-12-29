#pragma once

#include "Math/Vector.hpp"
#include "Player/IPlayerModelHolder.hpp"
#include "Player/IUsePlayerModelHide.hpp"
#include "Player/IUsePlayerSilhouetteHide.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerModelHolder_8.hpp"

class PlayerActorInitInfo;
class PlayerModel;
class PlayerSoundNameWithMaterial;
namespace al { class ActorInitInfo; }
namespace al { class JointLookAtController; }

// All seven models of the player, one for each figure; only the one of the present figure is alive, and a change of figure hands its pose and animation on.
// 0x50 bytes
class PlayerModelHolder : public IPlayerModelHolder, public IUsePlayerModelHide, public PlayerModelHolder_8, public IUsePlayerSilhouetteHide
{
public:
    PlayerModelHolder(const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, sead::Vector3f* tailOffset); // 00182C10
    virtual void changeFigure(const PlayerFigure& figure); // 00182704 v00
    virtual void showModel(); // 00182670 v04
    virtual void hideModel(); // 00182608 v08
    virtual bool isHideModel(); // 0032B6F8 v0C
    virtual void showSilhouette(); // v10
    virtual void hideSilhouette(); // 00182598 v14
    virtual bool isHideSilhouette(); // 0032B6F0 v18
    virtual void hideShadow(); // 00182504 v1C
    virtual void showShadow(); // 001825C8 v20
    void invalidateMovement(); // 001824B0
    void validateMovement(); // 00182544
    void kill(); // 00182638
    void appear(); // 001826A0

    PlayerModel* mModels[7]; // 10
    PlayerFigure mFigure; // 2C
    bool mIsAlive; // 30
    bool mIsHideModel; // 31
    bool mIsHideShadow; // 32
    bool mIsHideSilhouette; // 33
    al::JointLookAtController* mLookAtControllers[7]; // 34
};
