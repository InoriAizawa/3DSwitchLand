#include "Library/Cfl/CflManager.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Library/Cfl/CflDatabaseLoad.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflMatrixTranslation.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/Manager.hpp"
#include "Types.hpp"

// The resource must already be in memory; waits for the console's database.
CflResult cfl::initialize(void* work, void* resource, s32 resourceSize, bool isLargeIcon)
{
    CflResult v;
    if (resource) {
        v = cCflResult_InvalidParam;
        if (!work) goto L29;
    } else {
        v = cCflResult_InvalidParam;
        if (!resource) goto L29;
    }
    cfl::isHighResolution();
    if (!cfl::isInitialized()) {
        cfl::initManager(work, cfl::getWorkSize(isLargeIcon));
        cfl::getManager()->mIsLargeIcon = isLargeIcon;
        cfl::ResourceInfo* resourceInfo = (cfl::ResourceInfo*)cfl::isInitialized();
        if (resourceInfo) resourceInfo = &cfl::getManager()->mResource;
        resourceInfo->mIsOnMemory = true;
        resourceInfo->mSize = resourceSize;
        resourceInfo->mData = (s32)resource;
        CflResult v6 = cfl::loadDatabaseAsync((s32)&cfl::onInitDatabaseLoaded);
        v = v6;
        if (v6 != cCflResult_NoDatabase && v != (CflResult)5 && v != cCflResult_FileError) {
            if (v == cCflResult_Success || v == cCflResult_Busy || v == cCflResult_Recreated) goto L29;
            cfl::finalize();
            goto L29;
        }
    }
    v = cCflResult_Success;
L29:;
    CflResult v10 = v;
    if (v != cCflResult_Busy) return v10;
    return cfl::waitAsync();
}
