#include "Library/Nerve/al__BgmDirectorNrvStop.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Resource/FileLoadEntry.hpp"
#include "Library/Sead/Thread.hpp"
#include "Types.hpp"

void al::FileLoaderThread::threadFunc(sead::Thread* thread, al::FileLoadEntry* entry)
{
    entry->load();
}

void al::BgmDirectorNrvStop::execute(al::NerveKeeper* a1)
{

}

void al::BgmDirectorNrvStop::func_00377D9C()
{
    func_00377FB8(0);
}

s32 func_00377FB8(s32 a0)
{
    return 0xC;
}
