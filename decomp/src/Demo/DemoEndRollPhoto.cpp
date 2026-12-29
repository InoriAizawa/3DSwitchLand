#include "Demo/DemoEndRollPhoto.hpp"

#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Types.hpp"

// Which of the twelve photos has this name; -1 if none.
s32 rp::findPhotoIndex(const char* photoName)
{
    for (s32 i = 0; i < 0xC; i++) {
        if (al::isEqualString(photoName, sPhotoLayoutNames[i])) return i;
    }
    return -1;
}

bool rp::isSpecialWorld(s32 worldNo)
{
    return worldNo >= 9 ? 1 : 0;
}
