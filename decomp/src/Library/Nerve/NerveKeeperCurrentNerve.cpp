#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Types.hpp"

s32 al::NerveKeeper::getCurrentNerve()
{
    al::Nerve* nextNerve = mNextNerve;
    return (s32)(!nextNerve ? mNerve : nextNerve);
}
