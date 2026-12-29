#include "Library/Rail/RailKeeperInitCamera.hpp"
#include "Library/Sead/PtrArrayBinarySearch.hpp"
#include "Library/Sound/SoundDataBase.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

al::SoundDataBase::SoundDataBase()
{
    mProperties.mPtrNum = 0;
    mProperties.mPtrNumMax = 0;
    mProperties.ptrs() = NULL;
    mUserInfos.mPtrNum = 0;
    mUserInfos.mPtrNumMax = 0;
    mUserInfos.ptrs() = NULL;
    mBankLists = NULL;
    mObjectNum = 0;
    mObjectNames = NULL;
}

al::SoundDataBase::~SoundDataBase()
{

}

al::SoundProperty* al::SoundDataBase::findProperty(s32 soundId)
{
    s32 bc[1];
    field<s32>(bc, 0x0) = soundId;
    s32 v = al::binarySearchPtrArray((sead::PtrArrayImpl*)&mProperties, bc, (void*)&comparePointers);
    return v >= 0 ? mProperties.unsafeAt(v) : NULL;
}
