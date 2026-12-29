#include "Library/Switch/StageSwitchListenerOn.hpp"

#include "Library/Stage/StageSwitchListener.hpp"
#include "Library/Thread/FunctorBase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::StageSwitchListener::setOnFunctor(const al::FunctorBase& functor)
{
    mOnFunctor = (al::FunctorBase*)vcall<s32>(&functor, 0x4);
}
