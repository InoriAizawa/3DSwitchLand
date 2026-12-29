#include "Library/Nn/SndWaitForDspSync.hpp"

#include "Library/Nn/Dsp.hpp"
#include "Library/Nn/SndDspInterfaceVoice.hpp"
#include "Library/Nn/SndSoundThreadTick.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::snd::waitForDspSync(nn::os::Tick* outTick)
{
    s32 startTickHigh;
    s32 endTickHigh;
    if (sIsSndSleepRequested) {
        if (sDspInterface.waitForSync(0, (s32)((s64)((u64)(u32)0x3E8 * (u32)0x2630)), (s16)0x3E8 * (s16)0 + (s32)(((s64)((u64)(u32)0x3E8 * (u32)0x2630)) >> 32))) goto LF;
        sIsSndSleeping = true;
    }
    if (sIsSndSleeping) {
        sSndWakeUpEvent.wait();
        sSndWakeUpEvent.clearSignal();
    }
    if (sIsSndWaitingForFinalize) {
        nn::os::sleep((s32)((s64)((u64)(u32)0x3E8 * (u32)0x1318)), (s16)0x3E8 * (s16)0 + (s32)(((s64)((u64)(u32)0x3E8 * (u32)0x1318)) >> 32));
        return;
    }
    sDspInterface.waitForSync();
LF:;
    s32 startTickLow = ::svc<0x28, 0x0>(startTickHigh);
    sDspInterface.updateStatus();
    sIsSndParameterSent = false;
    s32 endTickLow = ::svc<0x28, 0x0>(endTickHigh);
    field<s32>(outTick, 0x0) = endTickLow - startTickLow;
    field<s32>(outTick, 0x4) = endTickHigh - startTickHigh - (((u32)endTickLow >= (u32)startTickLow) ^ 1);
}

void nn::snd::waitForDspSync()
{
    if (sIsSndSleepRequested) {
        if (sDspInterface.waitForSync(0, (s32)((s64)((u64)(u32)0x3E8 * (u32)0x2630)), (s16)0x3E8 * (s16)0 + (s32)(((s64)((u64)(u32)0x3E8 * (u32)0x2630)) >> 32))) goto LE;
        sIsSndSleeping = true;
    }
    if (sIsSndSleeping) {
        sSndWakeUpEvent.wait();
        sSndWakeUpEvent.clearSignal();
    }
    if (sIsSndWaitingForFinalize) {
        nn::os::sleep((s32)((s64)((u64)(u32)0x3E8 * (u32)0x1318)), (s16)0x3E8 * (s16)0 + (s32)(((s64)((u64)(u32)0x3E8 * (u32)0x1318)) >> 32));
        return;
    }
    sDspInterface.waitForSync();
LE:;
    sDspInterface.updateStatus();
    sIsSndParameterSent = false;
}

void nn::snd::decodeAdpcm(u8* data, s16* outSamples, s16* coefs, nn::snd::AdpcmContext* context, s32 sampleNum)
{
    s32 nibbles[8];
    u8* input = data;
    s16* output = outSamples;
    s32 restNum = sampleNum;
    s32 previousSample = context->mPreviousSample;
    s32 secondPreviousSample = context->mSecondPreviousSample;
    while (restNum > 0) {
        s32 i = 7;
        u8 header = *input;
        u8* frame = &input[1];
        field<s32>(nibbles, 0x1C) = header;
        s16* coefPair = &coefs[(header >> 4) * 2];
        u8* byte = frame;
        s16 coef1 = *coefPair;
        s16 coef2 = coefPair[1];
        s32 nibble = (s32)nibbles;
        do {
            u8 pair = *byte;
            byte = &byte[1];
            i--;
            field<u16>(nibble, 0x0) = pair >> 4;
            field<u16>(nibble, 0x2) = pair & 0xF;
            nibble += 4;
        } while (i != 0);
        s32 frameNum = restNum < 0xE ? restNum : 0xE;
        restNum -= frameNum;
        input = &frame[7];
        if (frameNum > 0) {
            s16* out = output;
            s32 nibble2 = (s32)nibbles;
            s32 loopNum = frameNum;
            do {
                u16 v6 = field<u16>(nibble2, 0x0);
                nibble2 += 2;
                s32 sample = secondPreviousSample * coef2 + (s16)previousSample * (s16)coef1 + asr(v6 << 0x1C, 0x11 - (header & 0xF)) + 0x400 >> 0xB;
                if (sample < -0x8000) {
                    sample = -0x8000;
                } else if (sample >= 0x8000) {
                    sample = (u32)-0x8000 >> 0x11;
                }
                secondPreviousSample = previousSample;
                previousSample = (s16)sample;
                loopNum--;
                *out = sample;
                out = &out[1];
            } while (loopNum != 0);
            output = &output[frameNum];
        }
    }
    context->mPredictorScale = field<s32>(nibbles, 0x1C);
    context->mPreviousSample = previousSample;
    context->mSecondPreviousSample = secondPreviousSample;
}
