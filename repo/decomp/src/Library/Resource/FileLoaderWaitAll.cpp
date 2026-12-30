#include "Library/Resource/FileLoaderWaitAll.hpp"

#include "Library/FileLoadState.hpp"
#include "Library/Resource/FileLoadEntry.hpp"
#include "Types.hpp"

// Waits until every file in the loader's list is there.
void al::waitLoadDoneAllEntry(S_001C4F04* entries)
{
    for (s32 i = 0; entries->unk8 > i; i++) {
        al::FileLoadEntry* fileLoadEntry = (u32)entries->unk0 > (u32)i ? (al::FileLoadEntry*)(entries->unk4 + (i * 0xF + (i << 5)) * 4) : NULL;
        if (fileLoadEntry->mState != cFileLoadState_Done) fileLoadEntry->waitLoadDone();
    }
}
