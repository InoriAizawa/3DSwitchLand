#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class IUseEnemyCounter;
namespace al { class ActorInitInfo; }

// Creates the enemies that are linked to it and counts the dead ones; the enemy that dies as number mItemMemberCount lets out the item.
// 0x70 bytes
class EnemyCounter : public al::MapObjActor
{
public:
    EnemyCounter(const sead::SafeString& name); // 00136F1C
    virtual void init(const al::ActorInitInfo& info); // 00136AD8 v04

    s32 mMemberNum; // 60
    IUseEnemyCounter** mMembers; // 64
    s32 mItemMemberCount; // 68
    bool mIsItemMemberNext; // 6C
    u8 unk6D[0x3];
};
