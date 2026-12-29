#include "Library/LiveActor/ActorParamInfo.hpp"

#include "Library/Action/ActorParamType.hpp"
#include "Library/LiveActor/AlActorParamInfo.hpp"
#include "Types.hpp"

al::ActorParamInfo::ActorParamInfo()
{
    mName = NULL;
    mType = (ActorParamType)-1;
    mValue = 0;
}
