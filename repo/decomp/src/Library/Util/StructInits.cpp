#include "Library/Util/StructInits.hpp"

#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Raw.hpp"
#include "Types.hpp"

al::EffectResourceInfo::EffectResourceInfo()
{
    mResourceId = -1;
    mResourceName = NULL;
    mMaterialType = "";
    mIsInfiniteEmission = false;
    mIsInfiniteLife = false;
}

void func_001D8D6C(s32* a0)
{
    *a0 = 0;
}

al::ActorMaterialCtrl::ActorMaterialCtrl()
{
    field<s32>(this, 0x0) = 0;
}
