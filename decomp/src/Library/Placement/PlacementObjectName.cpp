#include "Library/Placement/PlacementObjectName.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::isObjectName(const al::ActorInitInfo& info, const char* objectName)
{
    const char* name;
    bool isEqual;
    al::ByamlIter* placementInfo = info.mPlacementInfo;
    name = NULL;
    if (!placementInfo->tryGetStringByKey(&name, "name")) {
        isEqual = false;
    } else {
        isEqual = al::isEqualString(name, objectName);
    }
    return isEqual;
}
