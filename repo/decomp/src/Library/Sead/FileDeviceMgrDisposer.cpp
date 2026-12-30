#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Layout/WipeSimpleWait.hpp"
#include "Library/Nn/Startup.hpp"
#include "Library/Sead/FileDevice.hpp"
#include "Library/Sead/FileDeviceMgr.hpp"
#include "Library/Sead/FileDeviceMgrDisposerTypes.hpp"
#include "Types.hpp"

sead::FileDeviceMgrDisposer::~FileDeviceMgrDisposer()
{
    if ((s32)this == (s32)sFileDeviceMgrDisposer) {
        sFileDeviceMgrDisposer = NULL;
        sead::FileDeviceMgr* sFileDeviceMgr2 = sFileDeviceMgr;
        sead::FileDevice* mainDevice = sFileDeviceMgr2->mMainDevice;
        if (mainDevice) {
            delete mainDevice;
            sFileDeviceMgr2->mMainDevice = NULL;
        }
        nn::fs::Unmount("rom");
        deleteArray(sFileDeviceMgr2->unk24);
        sFileDeviceMgr = NULL;
    }
}
