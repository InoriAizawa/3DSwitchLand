#include "Library/LiveActor/ActorInitArchiveSuffix.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "System/SafeString.hpp"

void al::initActorWithArchiveAndSuffix(al::LiveActor* actor, const al::ActorInitInfo& info, const sead::SafeString& archiveName, const char* suffix)
{
    sead::FormatFixedSafeString<256> string("ObjectData/%s", archiveName.cstr());
    al::initActorByInitActorFile(actor, info, archiveName.cstr(), string, suffix);
}
