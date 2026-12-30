#pragma once

#include "Library/LiveActor/LiveActor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class PlayerSoundNameWithMaterial;
namespace al { class ActorInitInfo; }

// 0x70 bytes
class PlayerModel : public al::LiveActor
{
public:
    PlayerModel(const char* name, const char* archiveName, const char* silhouetteArchiveName, const char* animArchiveName, const char* effectName, const char* seName, const al::ActorInitInfo& info, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, s32 subActorNumMax); // 0025E244
    virtual void makeActorAppeared(); // 00133E1C v10
    virtual void makeActorDead(); // 00133DD8 v18
    virtual void movement(); // 00133E60 v1C
    void initExecutor(const al::ActorInitInfo& info); // 001E4A28
    void appendSubActor(al::LiveActor* subActor); // 0025E004
    al::LiveActor* getSubActor(s32 index); // 0025777C

    s32 mSubActorNumMax; // 60
    s32 mSubActorNum; // 64
    al::LiveActor** mSubActors; // 68
    bool mIsValidMovement; // 6C
    u8 unk6D[0x3];
};
