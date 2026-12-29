#include "Library/Sead/GlobalRandomDisposer.hpp"

#include "Library/Effect/EffectDrawerParam.hpp"
#include "Types.hpp"

sead::GlobalRandomDisposer::~GlobalRandomDisposer()
{
    if (this == sGlobalRandomDisposer) {
        sGlobalRandomDisposer = NULL;
        sGlobalRandom = NULL;
    }
}
