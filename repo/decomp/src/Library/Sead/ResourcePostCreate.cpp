#include "Library/Sead/ResourcePostCreate.hpp"

#include "Library/Sead/Resource.hpp"
#include "Library/Sead/ResourceLoadArg.hpp"
#include "Library/Sead/ResourceMgr.hpp"

void sead::postCreateResource(sead::Resource* resource)
{
    resource->doPostCreate_();
    sead::ResourceMgr* resourceMgr = sResourceMgr;
    if (!resourceMgr) return;
    resourceMgr->removePostCreateResource_(resource);
    resourceMgr->addResource_(resource);
}
