#include "Library/Effect/EffectEmitAtPos.hpp"

#include "Library/Effect/EffectKeeperFind.hpp"
#include "Math/Vector.hpp"
#include "Player/IUseEffectKeeper.hpp"

void al::emitEffect(al::IUseEffectKeeper* user, const char* effectName, sead::Vector3f* pos)
{
    user->getEffectKeeper()->emitEffect(effectName, pos);
}
