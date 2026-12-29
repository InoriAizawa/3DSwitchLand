#include "Library/Nw/SoundThreadInstance.hpp"

#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Types.hpp"

extern u32 sRandomSeed;

nw::snd::internal::driver::SoundThread* nw::snd::internal::driver::SoundThread::getInstance()
{
    if ((sSoundThreadGuard & 1) == 0 && __cxa_guard_acquire(&sSoundThreadGuard)) sSoundThread.construct();
    return &sSoundThread;
}

s32 nw::snd::internal::Util::calcRandom()
{
    s32 nextSeed = (s32)(sRandomSeed * 0x19660D) + 0x3C6EF35F;
    sRandomSeed = nextSeed;
    return (u32)nextSeed >> 16;
}
