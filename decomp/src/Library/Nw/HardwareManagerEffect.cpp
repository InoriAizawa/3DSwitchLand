#include "Library/Nw/HardwareManagerEffect.hpp"

#include "Library/Nn/SndAux.hpp"
#include "Library/Nn/SndOutputMode.hpp"
#include "Library/Nn/SndSoftwareReverb.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/Channel.hpp"
#include "Library/Nw/HardwareManager.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sound/AudioEffect.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_00431040[];

// fadeTime in milliseconds; 0 ends the effects at once.
void nw::snd::internal::driver::HardwareManager::clearEffects(s32 bus, s32 fadeTime)
{
    s32 busBase = (s32)((u8*)this + bus * 16);
    if (fadeTime != 0) {
        ((nw::snd::internal::MoveValue*)(busBase + 0x24))->setTarget((u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xCCCCCCCD * (u32)(fadeTime + 4))) >> 32) >> 2, 0.0f);
        return;
    }
    finalizeEffects(bus);
    nw::snd::internal::MoveValue* moveValue = (nw::snd::internal::MoveValue*)field<s32>(busBase, 0x2C);
    if (field<s32>(busBase, 0x30) >= (s32)moveValue) {
        moveValue = (nw::snd::internal::MoveValue*)(busBase + 0x24);
        moveValue->setTarget(0, 0.0f);
    }
}

void nw::snd::internal::driver::HardwareManager::setDelay(s32 bus, nn::snd::SoftwareDelay* delay)
{
    s32 busBase = (s32)((u8*)this + bus * 16);
    if (field<s32>(busBase, 0x30) < field<s32>(busBase, 0x2C)) finalizeEffects(bus);
    ((nw::snd::internal::MoveValue*)(busBase + 0x24))->setTarget(0, 1.0f);
    nn::snd::setAuxReturnVolume((s8)bus, 1.0f);
    nn::snd::setAuxDelay((s8)bus, delay);
}

void nw::snd::internal::driver::HardwareManager::setReverb(s32 bus, nn::snd::SoftwareReverb* reverb)
{
    s32 busBase = (s32)((u8*)this + bus * 16);
    if (field<s32>(busBase, 0x30) < field<s32>(busBase, 0x2C)) finalizeEffects(bus);
    ((nw::snd::internal::MoveValue*)(busBase + 0x24))->setTarget(0, 1.0f);
    nn::snd::setAuxReturnVolume((s8)bus, 1.0f);
    nn::snd::setAuxReverb((s8)bus, reverb);
}

bool nw::snd::internal::driver::HardwareManager::appendEffect(s32 bus, nw::snd::FxBase* effect)
{
    s32 busBase = (s32)((u8*)this + bus * 16);
    if (field<s32>(busBase, 0x30) < field<s32>(busBase, 0x2C)) finalizeEffects(bus);
    ((nw::snd::internal::MoveValue*)(busBase + 0x24))->setTarget(0, 1.0f);
    nn::snd::setAuxReturnVolume((s8)bus, 1.0f);
    s32 busEffects = (s32)((u8*)this + bus * 12);
    if (field<s32>(busEffects, 0x64) == 0) nn::snd::registerAuxCallback((s8)bus, (s32)&nw::snd::internal::driver::HardwareManager::auxCallback, bus);
    ((nw::ut::internal::LinkListImpl*)(busEffects + 0x64))->insert((nw::ut::internal::LinkListNode*)(busEffects + 0x68), &effect->mLink);
    return true;
}

// Runs the bus's effects over a sound frame and measures how long that takes.
void nw::snd::internal::driver::HardwareManager::auxCallback(nn::snd::AuxBusData* data, s32 sampleNum, s32 bus)
{
    s32 startTickHigh;
    s32 isEnd;
    s32 endTickHigh;
    s32 busBase3;
    s32 effectList;
    s32 effectNode;
    bool isAcquired2;
    s32 startTick = svc<0x28, 0x0>(startTickHigh);
    if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
    SndOutputMode outputMode = sHardwareManager.mOutputMode;
    s32 sHardwareManagerGuard2 = sHardwareManagerGuard;
    if ((sHardwareManagerGuard2 & 1) != 0) {
        busBase3 = (u8)bus * 0xC + (s32)&sHardwareManager;
        effectList = busBase3 + 0x64;
        effectNode = field<s32>(busBase3, 0x68);
        if ((sHardwareManagerGuard & 1) != 0) goto L41;
    } else {
        bool isAcquired = __cxa_guard_acquire(&sHardwareManagerGuard);
        if (!isAcquired) {
            busBase3 = (u8)bus * 0xC + (s32)&sHardwareManager;
            effectList = busBase3 + 0x64;
            effectNode = field<s32>(busBase3, 0x68);
            if ((sHardwareManagerGuard & 1) != 0) goto L41;
        } else {
            new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
            busBase3 = (u8)bus * 0xC + (s32)&sHardwareManager;
            effectList = busBase3 + 0x64;
            effectNode = field<s32>(busBase3, 0x68);
            if ((sHardwareManagerGuard & 1) != 0) goto L41;
        }
    }
    isAcquired2 = __cxa_guard_acquire(&sHardwareManagerGuard);
    if (isAcquired2) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
L41:;
    s32 isEmpty = effectNode != effectList + 4 ? 0 : 1;
    if ((isEmpty ^ 1) != 0) {
        do {
            vcall<void>((effectNode - 4), 0x10, outputMode == cSndOutputMode_Surround ? 4 : 2, (s32)data, sampleNum, 32728.0f, 2, outputMode);
            effectNode = field<s32>(effectNode, 0x0);
            s32 nextNode = effectNode;
            if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
            isEnd = nextNode != effectList + 4 ? 0 : 1;
        } while ((isEnd ^ 1) != 0);
    }
    if ((sHardwareManagerGuard & 1) == 0 && __cxa_guard_acquire(&sHardwareManagerGuard)) new ((void*)&sHardwareManager) nw::snd::internal::driver::HardwareManager();
    s32 busTick = ((u8)bus << 3) + (s32)data_00431040;
    s32 endTick = svc<0x28, 0x0>(endTickHigh);
    field<s32>(busTick, 0x0) = endTick - startTick;
    field<s32>(busTick, 0x4) = endTickHigh - startTickHigh - (((u32)endTick >= (u32)startTick) ^ 1);
}
