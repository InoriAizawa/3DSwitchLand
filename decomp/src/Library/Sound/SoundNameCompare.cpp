#include "Library/Sound/SoundNameCompare.hpp"

#include "Library/Crt/StringCompare.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sound/MapSoundCode.hpp"
#include "Library/Sound/MapSoundCodeItem.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Library/Sound/SoundUserInfo.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_003E2E24;

s32 al::compareSoundUserInfoName(al::SoundUserInfo* a, al::SoundUserInfo* b)
{
    return strcmp(a->mName, b->mName);
}

void al::SoundUserInfo::addMapSoundCode(s32 soundId)
{
    s32 be0[2];
    sead::PtrArray<al::MapSoundCode>* mapSoundCodes;
    al::MapSoundCode* foundCode;
    s32 isSameName;
    al::MapSoundCode* mapSoundCode;
    const char* soundName = al::getSoundName(soundId);
    field<s32>(be0, 0x4) = (s32)soundName;
    s32 codeSeparator = data_003E2E24;
    s32 nameLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(soundName))->calcLength();
    s32 separatorLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)codeSeparator))->calcLength();
    s32 separatorPos = nameLength - separatorLength;
    if (separatorPos < 0) {
        separatorPos = -1;
    } else {
        do {
            bool v6 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)(field<s32>(be0, 0x4) + separatorPos)))->isEqual((const char*)codeSeparator, separatorLength);
            s32 v7 = v6 ? 1 : 0;
            if (v7 != 0) break;
            separatorPos--;
        } while (separatorPos >= 0);
    }
    if (separatorPos >= 0) {
        s32 codePos = separatorPos + 3;
        s32 v9 = field<s32>(be0, 0x4);
        s32 v10 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(soundName))->calcLength();
        s32 v11 = codePos;
        s32 v12 = 0;
        if (v11 >= v12) {
            v11 = v10;
            v12 = codePos;
        }
        u8* codeName = v11 < v12 ? data_003F3620 : (u8*)(v9 + codePos);
        s32 i = 0;
        for (;;) {
            mapSoundCodes = mMapSoundCodes;
            if (mapSoundCodes->mPtrNum <= i) break;
            foundCode = mapSoundCodes->unsafeAt(i);
            isSameName = al::isEqualString(sead::SafeString(foundCode->mName), sead::SafeString((const char*)codeName));
            if (isSameName == 0) {
                i++;
                continue;
            }
            mapSoundCode = foundCode;
            if (!mapSoundCode) break;
        LB0:;
            sead::FormatFixedSafeString<128> baseName;
            if ((u32)(s32)&baseName != (u32)(s32)be0) baseName.copyAt(0, soundName, separatorPos);
            s32 baseSoundId = al::getSoundId(baseName);
            void* newItem = operator new(8);
            sead::PtrArray<al::MapSoundCodeItem>* items = &mapSoundCode->mItems;
            if (newItem) {
                field<s32>(newItem, 0x0) = baseSoundId;
                field<s32>(newItem, 0x4) = soundId;
            }
            s32 ptrNum2 = items->mPtrNum;
            if (ptrNum2 >= items->mPtrNumMax) return;
            mapSoundCode->mItems.ptrs()[ptrNum2] = (al::MapSoundCodeItem*)newItem;
            mapSoundCode->mItems.mPtrNum++;
            return;
        }
        void* newCode = operator new(16);
        if (newCode) {
            field<s32>(newCode, 0x0) = (s32)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)codeName))->cstr();
            field<s32>(newCode, 0x4) = 0;
            field<s32>(newCode, 0x8) = 0;
            field<s32>(newCode, 0xC) = 0;
            sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)((u8*)newCode + 0x4), 4, NULL, 4);
        }
        sead::PtrArray<al::MapSoundCode>* mapSoundCodes2 = mMapSoundCodes;
        mapSoundCode = (al::MapSoundCode*)newCode;
        s32 ptrNum = mapSoundCodes2->mPtrNum;
        if (ptrNum >= mapSoundCodes2->mPtrNumMax) goto LB0;
        mapSoundCodes2->ptrs()[ptrNum] = mapSoundCode;
        mapSoundCodes2->mPtrNum++;
        goto LB0;
    }
}
