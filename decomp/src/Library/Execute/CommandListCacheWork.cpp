#include "Library/Execute/CommandListCacheWorkUse.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Types.hpp"

void al::CommandListCacheWork::setCommandList(s32 commandList)
{
    mCommandList = commandList;
    nngxGetCmdlistParameteri(0x206, &mBufferTop);
}
