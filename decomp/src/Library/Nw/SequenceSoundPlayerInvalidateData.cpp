#include "Library/Nw/SequenceSoundPlayerControl.hpp"
#include "Library/Nw/SequenceTrack.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::SequenceSoundPlayer::invalidateData(void* start, void* end)
{
    if (mIsActive) {
        for (s32 i = 0; i < 16; i++) {
            nw::snd::internal::driver::SequenceTrack* sequenceTrack = i <= 0xF ? mTracks[i] : NULL;
            if (sequenceTrack) {
                u8* baseAddress = sequenceTrack->mBaseAddress;
                if ((u32)start <= (u32)baseAddress && (u32)baseAddress <= (u32)end) {
                    finalize();
                    break;
                }
            }
        }
        void* bankFiles = mBankFiles[0];
        if (start <= bankFiles && bankFiles <= end) mBankFiles[0] = NULL;
        void* bankFiles2 = mBankFiles[1];
        if (start <= bankFiles2 && bankFiles2 <= end) mBankFiles[1] = NULL;
        void* bankFiles3 = mBankFiles[2];
        if (start <= bankFiles3 && bankFiles3 <= end) mBankFiles[2] = NULL;
        void* bankFiles4 = mBankFiles[3];
        if (start <= bankFiles4 && bankFiles4 <= end) mBankFiles[3] = NULL;
    }
}
