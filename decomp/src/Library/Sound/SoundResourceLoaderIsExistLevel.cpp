#include "Library/Sound/SoundResourceLoaderIsExistLevel.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nw/GfxCommandUniform.hpp"
#include "Library/Resource/SoundHeapLevel.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SoundResourceLoader.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool al::isExistSoundResourceLevel(const sead::SafeString& levelName)
{
    return al::getSoundResourceLoader()->isExistLevel(levelName);
}

bool al::SoundResourceLoader::isExistLevel(const sead::SafeString& levelName)
{
    s32 i = 0;
    if (mLevel + 1 > 0) {
        while (!al::isEqualString(sead::SafeString(mLevels.unsafeAt(i)->mName.cstr()), levelName)) {
            i++;
            if (mLevel + 1 <= i) return false;
        }
        return true;
    }
    return false;
}
