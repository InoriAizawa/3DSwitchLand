#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Raw.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Types.hpp"

bool GameDataCommon::isFlagOn(const char* name)
{
    return mFlags->isOn(name);
}

bool NamedFlags::isOn(const char* name)
{
    s32 i = 0;
    s32 compared = mNum;
    s32 index = 0;
    while (compared > index) {
        compared = al::isEqualString(mNames[i], name);
        index = 0;
        if (compared != index) goto L13;
        i++;
        compared = mNum;
        index = i;
    }
    i = 0x1F;
L13:;
    s32 flag = mFlags & lsl(1, i);
    if (flag != 0) flag = 1;
    return flag;
}
