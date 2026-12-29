#include "Library/Sead/NullFaderTask.hpp"

#include "Library/Sead/FaderTaskBase.hpp"
#include "Library/Sead/PauseFlagCallback.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

void sead::NullFaderTask::attachDrawImpl()
{

}

void sead::NullFaderTask::detachDrawImpl()
{

}

sead::MethodTreeNode* sead::NullFaderTask::getMethodTreeNode(s32 methodType)
{
    return NULL;
}

void sead::NullFaderTask::pauseDraw(bool isPaused)
{

}

sead::NullFaderTask::NullFaderTask(sead::TaskConstructArg* arg)
    : sead::FaderTaskBase(arg, "NullFaderTask")
{
    mFadeOutEndFrame = 0;
    mWaitEndFrame = 0;
    mFadeInEndFrame = 0;
}

sead::NullFaderTask::~NullFaderTask()
{

}
