#include "Library/Sead/ResourceMgrDisposer.hpp"

#include "Library/Sead/ResourceFactory.hpp"
#include "Library/Sead/ResourceLoadArg.hpp"
#include "Library/Sead/ResourceMgr.hpp"
#include "Types.hpp"

sead::ResourceMgrDisposer::~ResourceMgrDisposer()
{
    if (this == sResourceMgrDisposer) {
        sResourceMgrDisposer = NULL;
        sead::ResourceMgr* sResourceMgr2 = sResourceMgr;
        sead::ResourceFactory* defaultFactory = sResourceMgr2->mDefaultFactory;
        if (defaultFactory) {
            delete defaultFactory;
            sResourceMgr2->mDefaultFactory = NULL;
        }
        sResourceMgr = NULL;
    }
}
