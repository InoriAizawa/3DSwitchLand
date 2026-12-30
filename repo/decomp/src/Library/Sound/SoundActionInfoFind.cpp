#include "Library/Sound/SoundActionInfoFind.hpp"

#include "Library/Crt/StringCompare.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/PtrArrayBinarySearch.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/SoundActionInfo.hpp"
#include "Library/Sound/SoundDataBase.hpp"
#include "Library/Sound/SoundNameCompare.hpp"
#include "Library/Sound/SoundUserInfo.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/GameSystem.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

al::SoundPlayInfo* al::SoundActionInfo::tryFindPlayInfo(s32 soundId)
{
    al::SoundPlayInfo* p2;
    s32 ptrNum = mPlayInfos.mPtrNum;
    s32 i = 0;
    if (ptrNum > 0) {
        al::SoundPlayInfo** p = mPlayInfos.ptrs();
        do {
            p2 = p[i];
            if (p2->mSoundId == soundId) return p2;
            i++;
        } while (ptrNum > i);
    }
    p2 = NULL;
    return p2;
}

bool al::SoundActionInfo::isInGroup(const char* groupName)
{
    s32 v;
    const char* actionGroupName = mActionGroupName;
    if (!actionGroupName) {
        v = 1;
    } else {
        if (groupName) return al::isEqualString(actionGroupName, groupName);
        v = 0;
    }
    return v;
}

al::SoundUserInfo* al::SoundDataBaseHolder::findUserInfo(const sead::SafeString& name)
{
    al::SoundDataBase* dataBase = mDataBase;
    s32 v = al::binarySearchPtrArray((sead::PtrArrayImpl*)&dataBase->mUserInfos, (void*)name.cstr(), (void*)(s32 (*)(al::SoundUserInfo*, const char*))&al::compareSoundUserInfoName);
    return v >= 0 ? dataBase->mUserInfos.unsafeAt(v) : NULL;
}
