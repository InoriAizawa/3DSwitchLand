#include "Library/Sound/SoundActionInfo.hpp"
#include "Types.hpp"

al::SoundActionInfo::SoundActionInfo()
{
    mActionName = NULL;
    mActionGroupName = NULL;
    mPlayInfos.mPtrNum = 0;
    mPlayInfos.mPtrNumMax = 0;
    mPlayInfos.ptrs() = NULL;
}
