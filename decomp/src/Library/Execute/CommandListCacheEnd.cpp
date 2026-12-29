#include "Library/Execute/CommandListCacheUse.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"

al::CommandListCache::~CommandListCache()
{
    sGraphics->lockDrawContext();
    nngxDeleteCmdlists(1, &mCommandList);
    sGraphics->unlockDrawContext();
    operator delete(mWork);
    operator delete(mBuffer);
}
