#include "Library/Nerve/NerveExecutorTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

al::NerveExecutor::~NerveExecutor()
{
    operator delete(mNerveKeeper);
}

al::NerveExecutor::NerveExecutor()
{
    mNerveKeeper = NULL;
}

void al::NerveExecutor::updateNerve()
{
    al::NerveKeeper* nerveKeeper = mNerveKeeper;
    if (!nerveKeeper) return;
    nerveKeeper->update();
}

void al::NerveExecutor::initNerve(al::Nerve* nerve, s32 maxStateNum)
{
    mNerveKeeper = new al::NerveKeeper(this, nerve, maxStateNum);
}

al::NerveKeeper* al::NerveExecutor::getNerveKeeper()
{
    return mNerveKeeper;
}
