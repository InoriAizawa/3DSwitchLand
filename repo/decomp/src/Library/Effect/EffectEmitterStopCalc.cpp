#include "Library/Effect/EffectEmitterStopCalc.hpp"

#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Effect/EffectEmitEmitter.hpp"
#include "Library/Sead/Path.hpp"

void al::EffectEmitter::setStopCalc(bool isStopCalc)
{
    nw::eft::EmitterSet* emitterSet = mHandle->mEmitterSet;
    if (emitterSet->mIsFade == 0) emitterSet->mIsStopCalc = isStopCalc;
}
