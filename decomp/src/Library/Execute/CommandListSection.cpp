#include "Library/Execute/CommandListSection.hpp"

#include "Library/Execute/ExecutorActorExecuteBaseActors.hpp"
#include "Library/Execute/ExecutorListActorExecuteBase.hpp"
#include "Library/Nn/Applet.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Types.hpp"

void al::CommandListSection::begin(s32 commandList)
{
    mCommandList = commandList;
    nngxGetCmdlistParameteri(0x202, &mBufferStart);
    nngxGetCmdlistParameteri(0x203, &mRequestStart);
    nngxGetCmdlistParameteri(0x206, &mBufferTop);
}

void al::ExecutorListActorExecuteBase::createExecutorTable()
{
    for (s32 i = 0; mExecutorNum > i; i++) {
        mExecutors[i]->createActorTable();
    }
}
