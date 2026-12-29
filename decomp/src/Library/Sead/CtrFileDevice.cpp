#include "Library/Sead/CtrFileDevice.hpp"

#include "Library/Eft/EditorModelParts.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

sead::CtrFileDevice::CtrFileDevice(const sead::SafeString& driveName)
{
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mListData = this;
    mList = NULL;
    field<s32>(this, 0x20) = (s32)data_003D9CE4;
    mPermission = true;
    mDriveName.copy(driveName);
    mLastRawError = 0;
}

sead::CtrFileDevice::~CtrFileDevice()
{

}
