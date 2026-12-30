#include "Demo/StartEventFactory.hpp"

#include "Demo/StartEventCreatorEntry.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"
#include "Types.hpp"

extern rp::StartEventCreatorEntry sStartEventCreators[15];

void* rp::findStartEventCreator(const char* objectName)
{
    rp::StartEventCreatorEntry* entry;
    s32 i = 0;
    for (;;) {
        entry = &sStartEventCreators[i];
        if (al::isEqualString(objectName, entry->mObjectName)) break;
        i++;
        if (i >= 0xF) return NULL;
    }
    return entry->mCreator;
}

void TitleSceneStateStreetPass::killBackground()
{
    mBackground->kill();
}
