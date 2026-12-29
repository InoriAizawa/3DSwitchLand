#include "Library/Sound/SePositionReset.hpp"

#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::AudioKeeper::resetEmitterPosition()
{
    mEmitterHolder->resetPosition();
}

void al::SeEmitterHolder::resetPosition()
{
    for (s32 i = 0; mEmitters.mPtrNum > i; i++) {
        s32 v = field<s32>(mEmitters.mPtrs[i], 0x0);
        vcall<void>(v, 0x14);
    }
}
