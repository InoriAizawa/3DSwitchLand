#include "Library/Placement/LinksActorInfo.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Raw.hpp"
#include "Types.hpp"

const char* al::getLinksActorObjectName(const al::ActorInitInfo& info, s32 index)
{
    s32 objectName[2];
    al::ByamlIter childIter;
    al::ByamlIter childrenIter;
    if (info.mPlacementInfo->tryGetIterByKey(&childrenIter, "GenerateChildren")) childrenIter.tryGetIterByIndex(&childIter, index);
    field<s32>(objectName, 0x0) = 0;
    childIter.tryGetStringByKey((const char**)objectName, "name");
    return (const char*)field<s32>(objectName, 0x0);
}

s32 al::calcLinkChildNum(const al::ActorInitInfo& info)
{
    al::ByamlIter childrenIter;
    s32 childNum = info.mPlacementInfo->tryGetIterByKey(&childrenIter, "GenerateChildren");
    if (childNum != 0) childNum = childrenIter.getSize();
    return childNum;
}
