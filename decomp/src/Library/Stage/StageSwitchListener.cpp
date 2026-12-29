#include "Library/Stage/StageSwitchListener.hpp"

#include "Library/Thread/FunctorBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::StageSwitchListener::onSwitchOn()
{
    al::FunctorBase* onFunctor = mOnFunctor;
    if (!onFunctor) return;
    vcall<void>(onFunctor, 0x0);
}

void al::StageSwitchListener::onSwitchOff()
{
    al::FunctorBase* offFunctor = mOffFunctor;
    if (!offFunctor) return;
    vcall<void>(offFunctor, 0x0);
}

al::StageSwitchListener::StageSwitchListener()
{
    mOnFunctor = NULL;
    mOffFunctor = NULL;
}
