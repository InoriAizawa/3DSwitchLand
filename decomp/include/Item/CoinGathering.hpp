#pragma once

#include "Item/ItemGathering.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class IUseItemGathering;
namespace al { class ActorInitInfo; }

// Coins that all have to be collected before one of them disappears.
// 0x6c bytes
class CoinGathering : public ItemGathering
{
public:
    CoinGathering(const char* name); // 0014097C
    virtual IUseItemGathering* createItem(const al::ActorInitInfo& info, s32 index); // 00140748 v60
    virtual void onComplete(); // 0014092C v64
    virtual void onGetItem(); // 00140974 v68
    virtual void onFail(); // 00140978 v6C

};
