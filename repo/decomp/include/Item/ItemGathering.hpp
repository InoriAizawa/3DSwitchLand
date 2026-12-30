#pragma once

#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class IUseItemGathering;
namespace al { class ActorInitInfo; }

// A group of items linked to it; it is complete when all of them are taken in time.
// 0x6c bytes, as far as is known
class ItemGathering : public al::MapObjActor
{
public:
    ItemGathering(const char* name); // 00141220
    virtual void init(const al::ActorInitInfo& info); // 00141168 v04
    virtual IUseItemGathering* createItem(const al::ActorInitInfo& info, s32 index) = 0; // v60
    virtual void onComplete(); // 00141088 v64
    virtual void onGetItem(); // 0014108C v68
    virtual void onFail(); // 0014121C v6C
    void tryAppear(); // 0014102C
    void checkFail(); // 00141090
    void checkComplete(); // 001410F4

    sead::PtrArrayImpl mItems; // 60
};
