#include "Library/Cfl/CflResource.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/Manager.hpp"
#include "Types.hpp"

CflResult cfl::unloadResource()
{
    s32 v = 1;
    if (cfl::isInitialized() && !cfl::isBusy()) {
        cfl::ResourceInfo* resourceInfo = (cfl::ResourceInfo*)cfl::isInitialized();
        if (resourceInfo) resourceInfo = &cfl::getManager()->mResource;
        if (resourceInfo) {
            resourceInfo->mIsOnMemory = false;
            resourceInfo->mData = 0;
            v = 0;
            resourceInfo->mSize = 0;
        }
    }
    return (CflResult)v;
}
