#include "Library/Nn/SndSendParameter.hpp"

#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nn/SndWaitForDspSync.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 sSndHeadphoneCheckCounter;

// Every 32nd time it also asks whether headphones are plugged in.
void nn::snd::sendParameterToDsp()
{
    if ((sIsSndSleeping | sIsSndWaitingForFinalize) == 0) {
        if (sIsSndParameterSent) nn::snd::waitForDspSync();
        sDspInterface.sendParameter();
        sIsSndParameterSent = true;
        s32 counter = sSndHeadphoneCheckCounter + 1 & 0x1F;
        sSndHeadphoneCheckCounter = counter;
        if (counter == 0) {
            if ((nn::dsp::getHeadphoneStatus(&sIsSndHeadphoneConnected) & (s32)0x80000000) < 0) sIsSndHeadphoneConnected = false;
            sMasterSettings.setHeadphoneConnected(sIsSndHeadphoneConnected);
        }
    }
}

void nn::snd::SoundThread::auxThreadFunction()
{
    nn::snd::SoundThread* instance = nn::snd::SoundThread::getInstance();
    instance->mIsAuxRunning = true;
    do {
        instance->mAuxStartEvent.wait();
        s32 userCallback = instance->mUserCallback;
        if (userCallback != 0) ((void (*)(s32))userCallback)(instance->mUserCallbackArg);
        sMasterSettings.callAuxCallback(0, sDspInterface.mMixBuffers[sDspInterface.mReadSide * 2]);
        sMasterSettings.callAuxCallback(1, sDspInterface.mMixBuffers[sDspInterface.mReadSide * 2 + 1]);
        set_cp15<7, 10, 0, 4>(0);
        instance->mAuxDoneEvent.signal();
    } while (instance->mIsAuxRunning);
}

void nn::snd::orderToWaitForFinalize()
{
    if ((sIsSndInitialized & sIsSndSleeping) == 0) return;
    sIsSndWaitingForFinalize = true;
    sIsSndSleeping = false;
    sIsSndSleepRequested = false;
    set_cp15<7, 10, 0, 4>(0);
    sSndWakeUpEvent.signal();
}
