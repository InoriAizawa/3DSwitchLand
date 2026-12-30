#include "Library/Cfl/StoreData.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Raw.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Types.hpp"

void KinopioHousePresentData::refill()
{
    if (!mIsEmpty) {
        if (mIsRefilled) {
            mIsRefilled = false;
            field<s32>(this, 0x8) = 0;
            field<s32>(this, 0xC) = 0;
        }
    } else {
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
        mIsEmpty = false;
    }
}
