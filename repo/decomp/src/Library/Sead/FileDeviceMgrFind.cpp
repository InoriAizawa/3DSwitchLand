#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/FileDeviceMgr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

sead::FileDevice* sead::FileDeviceMgr::findDevice(const sead::SafeString& driveName)
{
    sead::ListNode* node = mDevices.mStartEnd.mNext;
    while ((s32)node != (s32)&mDevices) {
        if (((sead::SafeString*)(field<s32>(node, 0x8) + 32))->isEqual(driveName)) return (sead::FileDevice*)field<s32>(node, 0x8);
        node = node->mNext;
    }
    return NULL;
}
