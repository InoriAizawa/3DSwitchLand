#include "Library/Execute/ExecutorListIUseExecutorBase.hpp"

bool al::ExecutorListIUseExecutorBase::isActive()
{
    return mMaxUserNum > 0 ? 1 : 0;
}
