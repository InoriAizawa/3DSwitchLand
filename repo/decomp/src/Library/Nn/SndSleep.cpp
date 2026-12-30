#include "Library/Nn/SndSleep.hpp"

#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nn/SndWaitForDspSync.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::snd::sleep()
{
    s32 isFailed;
    if ((sIsSndInitialized & ~sIsSndSleeping) != 0) {
        do {
            s32 v = ldrex((s32)&sSndWakeUpEvent);
            isFailed = strex(-2, (s32)&sSndWakeUpEvent);
        } while (isFailed != 0);
        sIsSndSleepRequested = true;
        sDspInterface.finalize(true);
        sIsSndSleeping = true;
    }
}
