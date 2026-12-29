#include "Library/Nn/SndSoundThreadTick.hpp"
#include "Library/Nw/MultiVoiceManagerDestroy.hpp"
#include "Library/Nw/SoundThreadLoadRecord.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::SoundThread::recordProfile(nn::os::Tick* ticks)
{
    if (mIsProfiling == 1) {
        s32 v = field<s32>(ticks, 0x0);
        s32 v2 = field<s32>(this, 0x0);
        s32 v3 = field<s32>(this, 0x4) + field<s32>(ticks, 0x4) + ((u32)(v2 + v) < (u32)v);
        field<s32>(this, 0x0) = v2 + v;
        field<s32>(this, 0x4) = v3;
        mProfiledFrameCount++;
        s32 v4 = nn::snd::getDspCycles();
        mTotalDspCycles = v4 + mTotalDspCycles;
        if (mIsLoadMeasured == 1) {
            s32 v5 = field<s32>(ticks, 0x0);
            s32 v6 = field<s32>(ticks, 0x4);
            s32 v7 = (s32)(((s64)((u64)(u32)v5 * (u32)(s32)(s32)0xBAD34AEE)) >> 32);
            s32 v8 = (s32)((s64)((u64)(u32)3 * (u32)v5));
            s32 v9 = (s32)((s64)((u64)(u32)v6 * (u32)(s32)(s32)0xBAD34AEE));
            s32 v10 = v9 + v8 + v7;
            s32 v11 = v6 * 0 + ((v6 >> 0x1F) * (s32)0xBAD34AEE + (s32)(((s64)((u64)(u32)v6 * (u32)(s32)(s32)0xBAD34AEE)) >> 32)) + ((s16)3 * (s16)0 + (v5 * 0 + (s32)(((s64)((u64)(u32)3 * (u32)v5)) >> 32))) + ((u32)(v9 + v8) < (u32)v8) + (s32)((s64)v6 * 3) + ((u32)(v9 + v8) < (u32)0) + ((u32)(v9 + v8 + v7) < (u32)v7);
            f32 x = flt(__aeabi_l2f(join((s32)(join(v10, v11) / join(0x3E8, 0)), (s32)((join(v10, v11) / join(0x3E8, 0)) >> 32)))) * 0.02045408f;
            if (x < 0.0f || x > 100.0f) mInvalidLoadCount++;
            f32 maxLoad = mMaxLoad;
            if (maxLoad < x) maxLoad = x;
            mMaxLoad = maxLoad;
            if (toInt(x) < 0x65) {
                s32 v12 = (s32)((u8*)this + toInt(x) * 4 + 0x10);
                field<s32>(v12, 0x8)++;
            }
            s32 loadRecordCount = mLoadSampleCount + 1;
            mLoadSampleCount = loadRecordCount;
            mTotalLoad += x;
            nw::snd::internal::driver::SoundThreadLoadRecord* loadRecords = mLoadRecords;
            nw::snd::internal::driver::SoundThreadLoadRecord* soundThreadLoadRecord = loadRecords;
            s32 v13 = 0;
            if ((u32)(s32)soundThreadLoadRecord != (u32)v13) {
                loadRecordCount = mLoadRecordCount;
                soundThreadLoadRecord = (nw::snd::internal::driver::SoundThreadLoadRecord*)loadRecordCount;
                v13 = mLoadRecordCapacity;
            }
            if ((s32)soundThreadLoadRecord < v13) {
                nw::snd::internal::driver::SoundThreadLoadRecord* soundThreadLoadRecord2 = &loadRecords[loadRecordCount];
                soundThreadLoadRecord2->mVoiceCount = nw::snd::internal::driver::MultiVoiceManager::getInstance()->getVoiceNum();
                field<u8>(soundThreadLoadRecord2, 0x5) = mLoadRecordMark;
                soundThreadLoadRecord2->mLoad = x;
                mLoadRecordCount++;
            }
            mLoadRecordMark = 0;
        }
    }
}
