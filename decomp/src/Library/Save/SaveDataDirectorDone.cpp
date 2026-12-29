#include "Library/Math/RumbleCalculator.hpp"
#include "Library/Thread/AsyncFunctorThread.hpp"
#include "Types.hpp"

bool al::SaveDataDirector::isDone()
{
    bool isDone;
    if (mIsInvalid) {
        isDone = true;
    } else {
        isDone = mThread->mIsDone;
        if (isDone) mSequence = NULL;
    }
    return isDone;
}
