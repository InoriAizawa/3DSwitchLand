#include "Library/Sound/SoundActionInfo.hpp"
#include "Library/Sound/SoundUserInfo.hpp"
#include "Types.hpp"

al::SoundActionInfo* al::SoundUserInfo::getActionInfo(s32 index)
{
    return mActionInfos.unsafeAt(index);
}
