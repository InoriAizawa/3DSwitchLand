#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SoundBankList.hpp"
#include "Raw.hpp"
#include "System/GameSystem.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

al::SoundBankList* al::SoundBankListTable::find(const sead::SafeString& name)
{
    al::SoundBankList* soundBankList;
    s32 i = 0;
    if (mNum > 0) {
        for (;;) {
            soundBankList = &mLists[i];
            if (al::isEqualString(sead::SafeString(soundBankList->mName), name)) break;
            i++;
            if (mNum <= i) return NULL;
        }
        return soundBankList;
    }
    return NULL;
}
