#include "Library/Execute/ExecutorListBase.hpp"
#include "Library/Execute/ExecutorListFunctor.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

al::ExecutorListFunctor::ExecutorListFunctor(const char* name)
    : al::ExecutorListBase(name)
{
    mFunctor = NULL;
}

void al::ExecutorListFunctor::executeList()
{
    al::FunctorBase* functor = mFunctor;
    vcall<void>(functor, 0x0);
}

bool al::ExecutorListFunctor::isActive()
{
    s32 functor = (s32)mFunctor;
    if (functor != 0) functor = 1;
    return functor;
}
