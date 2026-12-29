#include "Library/Layout/LayoutSoundInfo.hpp"

#include "Library/Nn/NngxCmdlist.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool al::tryGetLayoutSoundInfo(const al::ByamlIter& initInfo, const char**name, s32* maxSound)
{
    al::ByamlIter soundIter;
    bool isExist = ((al::ByamlIter&)initInfo).tryGetIterByKey(&soundIter, "Sound");
    if (isExist) {
        isExist = soundIter.tryGetStringByKey(name, "Name");
        if (isExist) {
            *maxSound = 4;
            soundIter.tryGetIntByKey(maxSound, "MaxSound");
            isExist = true;
        }
    }
    return isExist;
}
