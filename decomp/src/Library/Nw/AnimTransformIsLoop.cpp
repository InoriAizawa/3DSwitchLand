#include "Library/Nw/AnimTransform.hpp"
#include "Library/Sead/CopyString.hpp"

bool nw::lyt::AnimTransform::isLoopData()
{
    bool isLoop = mResource->mIsLoop;
    if (isLoop) isLoop = true;
    return isLoop;
}
