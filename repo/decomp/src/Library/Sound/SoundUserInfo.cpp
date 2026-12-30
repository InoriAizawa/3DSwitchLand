#include "Library/Sound/SoundUserInfo.hpp"
#include "Types.hpp"

al::SoundUserInfo::SoundUserInfo()
{
    mName = NULL;
    mEmitterInfos.mPtrNum = 0;
    mEmitterInfos.mPtrNumMax = 0;
    mEmitterInfos.ptrs() = NULL;
    mActionInfos.mPtrNum = 0;
    mActionInfos.mPtrNumMax = 0;
    mActionInfos.ptrs() = NULL;
    mIsUseMapSoundCode = false;
    mMapSoundCodes = NULL;
}
