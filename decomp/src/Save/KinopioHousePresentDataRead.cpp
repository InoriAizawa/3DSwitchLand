#include "Library/Cfl/StoreData.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Sead/RamReadStream.hpp"
#include "Raw.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Types.hpp"

void KinopioHousePresentData::read(sead::RamReadStream* stream)
{
    s32 time[3];
    s32 isEmpty[2];
    cfl::StoreData* mii = mMii;
    mIsEmpty = true;
    field<s32>(this, 0x8) = 0;
    field<s32>(this, 0xC) = 0;
    __aeabi_memclr(mii, 0x60);
    mMetCount = 0;
    mHasPresent = false;
    mIsRefilled = false;
    mMetMiiIndex = 0;
    mIsTaken = false;
    stream->readU8((u8*)isEmpty);
    mIsEmpty = field<u8>(isEmpty, 0x0) != 0 ? 1 : 0;
    stream->readU64((u64*)time);
    copy<2>(&mTime, time);
}
