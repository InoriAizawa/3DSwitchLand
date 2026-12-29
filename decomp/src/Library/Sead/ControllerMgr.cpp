#include "Library/Sead/ControllerMgr.hpp"

#include "Layout/ButtonTouchParts.hpp"
#include "Library/Sead/CalculateTaskTypes.hpp"
#include "Library/Sead/Controller.hpp"
#include "Library/Sead/ControllerAccelerometerAddonTypes.hpp"
#include "Library/Sead/ControllerMgrParameter.hpp"
#include "Library/Sead/CtrControllerTypes.hpp"
#include "Library/Sead/CtrDevice.hpp"
#include "Library/Sead/PtrArrayAllocate.hpp"
#include "Library/Sead/TaskParameter.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Application.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void sead::ControllerMgr::calc()
{
    sead::ListNode* next = mDeviceList.mNext;
    s32 deviceListOffset = mDeviceListOffset;
    for (;;) {
        s32 device = (s32)((u8*)next + -deviceListOffset);
        if (device == (s32)((u8*)this + -mDeviceListOffset + 0xC0)) break;
        vcall<void>(device, 0xC);
        next = (sead::ListNode*)field<s32>(device, deviceListOffset + 0x4);
    }
    sead::Controller** controllers = mControllers.ptrs();
    while (controllers != &mControllers.ptrs()[mControllers.mPtrNum]) {
        sead::Controller* controller = *controllers;
        controller->calc();
        controllers = &controllers[1];
    }
}

void sead::ControllerMgr::prepare()
{
    void* controller;
    sead::TaskParameter* parameter = mParameter;
    sead::ControllerMgrParameter* controllerMgrParameter = sead::DynamicCast<sead::ControllerMgrParameter>(parameter);
    if (!controllerMgrParameter) {
        sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mControllers, 1, NULL, 4);
        void* device = newFromHeap(0x1630, NULL, 4);
        if (device) new (device) sead::CtrDevice(this);
        mDeviceList.insertFront((sead::ListNode*)((u8*)device + mDeviceListOffset));
        mDeviceNum++;
        void* newController = newFromHeap(0x15C, NULL, 4);
        if (!newController) {
            controller = NULL;
        } else {
            new (newController) sead::CtrController(this);
            controller = newController;
        }
        mControllers.pushBack((sead::Controller*)controller);
        sead::ListNode* listNode = (sead::ListNode*)((u8*)controller + 0x13C);
        void* addon = newFromHeap(0x2C, NULL, 4);
        if (addon) new (addon) sead::ControllerAccelerometerAddon((sead::Controller*)controller);
        listNode->insertFront((sead::ListNode*)((u8*)addon + field<s32>(listNode, 0xC)));
        field<s32>(listNode, 0x8)++;
    } else {
        sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mControllers, controllerMgrParameter->mControllerNum, NULL, 4);
        s32 creator = field<s32>(controllerMgrParameter, 0x8);
        if (creator != 0) vcall<void>(creator, 0x0, (s32)this);
    }
}

sead::ControllerMgr::ControllerMgr(sead::TaskConstructArg* arg)
    : sead::CalculateTask(*arg, "sead::ControllerMgr")
{
    mIsInstance = false;
    mDeviceList.mNext = &mDeviceList;
    mDeviceNum = 0;
    mDeviceListOffset = -1;
    mDeviceList.mPrev = &mDeviceList;
    mControllers.mPtrNum = 0;
    mControllers.mPtrNumMax = 0;
    mDeviceListOffset = 4;
    mControllers.ptrs() = NULL;
}

sead::ControllerMgr::~ControllerMgr()
{
    if (mIsInstance) sControllerMgr = NULL;
}
