#include "Library/Execute/ExecutorListFunctor.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::ExecutorListFunctor::registerFunctor(const al::FunctorBase& functor)
{
    mFunctor = (al::FunctorBase*)vcall<s32>(&functor, 0x4);
}
