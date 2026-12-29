#include "Boss/BunbunStateBattleBase.hpp"

#include "Boss/Bunbun.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"

BunbunStateBattleBase::BunbunStateBattleBase(const sead::SafeString& name, Bunbun* bunbun)
{
    name.cstr(); // for the parent's constructor, which doesn't look at it
    mBunbun = bunbun;
}
