#include "Library/Effect/EffectDrawerParam.hpp"
#include "Library/Effect/EffectEmitEmitter.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Util/StructInits.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::EffectEmitter::EffectEmitter(al::EffectSystem* effectSystem, al::EffectResourceInfo* resourceInfo)
{
    mResourceInfo = resourceInfo;
    mEffectSystem = effectSystem;
    mHandle = NULL;
    void* p = operator new(8);
    if (p) field<s32>(p, 0x0) = 0;
    mHandle = (nw::eft::Handle*)p;
    al::EffectResourceInfo* resourceInfo2 = mResourceInfo;
    if (resourceInfo2->mResourceName && resourceInfo2->mResourceId < 0) mEffectSystem->initResourceInfo(resourceInfo2);
}
