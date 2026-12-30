#include "Library/Model/AnimResourceFind.hpp"

#include "Library/Anim/AnimResourceInit.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

al::AnimResource* al::AnimResourceTable::find(const char* name)
{
    al::AnimResource* animResource;
    for (s32 i = 0; mResourceNum > i; i++) {
        animResource = &mResources[i];
        if (al::isEqualString(animResource->mName, name)) return animResource;
    }
    animResource = NULL;
    return animResource;
}

s32 alPlacementFunction::getClippingViewId(const al::ByamlIter& placementInfo)
{
    s32 viewId;
    s32 result;
    viewId = -1;
    if (((al::ByamlIter&)placementInfo).tryGetIntByKey(&viewId, "ViewId")) {
        result = viewId;
    } else {
        result = -1;
    }
    return result;
}
