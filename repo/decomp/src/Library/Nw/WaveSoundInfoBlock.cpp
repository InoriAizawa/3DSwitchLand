#include "Library/Nw/WaveSoundInfoBlock.hpp"

#include "Library/Nw/SequenceSound.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nw::snd::internal::SequenceSound::getTick()
{
    return mIsPlayerAvailable ? (s32)mPlayer.mTickCounter : 0;
}

void* nw::snd::internal::getWaveSoundInfoBlock(void* waveSoundFile)
{
    s32 v4;
    u16 v = field<u16>(waveSoundFile, 0x10);
    s32 i = 0;
    s32 v2 = (s32)((u8*)waveSoundFile + 0x14);
    s32 v3 = i;
    if (v > 0) {
        while (field<u16>(v2, i * 12) != 0x6800) {
            i++;
            if (i >= v) goto L11;
        }
        v4 = v2 + i * 0xC;
        goto L12;
    }
L11:;
    v4 = v3;
L12:;
    s32 v5 = v4;
    s32 v6 = 0;
    if (v5 != v6) {
        v4 = field<s32>(v4, 0x4);
        v5 = v4;
        v6 = 0;
        if (v5 != v6) goto L16;
    }
    waveSoundFile = (void*)v3;
L16:;
    if (v5 != v6) waveSoundFile = (u8*)waveSoundFile + v4;
    return waveSoundFile;
}

void* nw::snd::internal::WaveSoundInfoBlock::getWaveIdTable()
{
    return (u8*)this + mWaveIdTableOffset;
}
