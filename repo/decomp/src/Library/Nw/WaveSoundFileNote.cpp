#include "Library/Nw/WaveSoundFileNote.hpp"

#include "Library/Nw/AdshrCurve.hpp"
#include "Library/Nw/WaveSoundNoteInfo.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::snd::internal::AdshrCurve* nw::snd::internal::WaveSoundFileNote::getAdshrCurve()
{
    u32 b10;
    if (!mOptions.getValue(&b10, 9)) return &sWaveSoundDefaultAdshrCurve;
    s32 v = (s32)((u8*)this + b10);
    return (nw::snd::internal::AdshrCurve*)(v + field<s32>(v, 0x4));
}

s32 nw::snd::internal::WaveSoundFileNote::getOriginalKey()
{
    u32 originalKey;
    s32 v;
    if (mOptions.getValue(&originalKey, 0)) {
        v = (u8)originalKey;
    } else {
        v = 64;
    }
    return v;
}

s32 nw::snd::internal::WaveSoundFileNote::getSurroundPan()
{
    u32 b8;
    s32 value = mOptions.getValue(&b8, 2);
    if (value != 0) value = b8 << 16 >> 0x18;
    return value;
}

s32 nw::snd::internal::WaveSoundFileNote::getPan()
{
    u32 pan;
    s32 v;
    if (mOptions.getValue(&pan, 2)) {
        v = (u8)pan;
    } else {
        v = 64;
    }
    return v;
}

f32 nw::snd::internal::WaveSoundFileNote::getPitch()
{
    f32 x0;
    s32 v = 0;
    u32 bits = mOptions.mBits;
    s32 v2 = v;
    s32 v3 = v;
    s32 i = 4;
    s32 v4 = 1;
    do {
        if ((s32)(bits & lsl(v4, v3)) != 0) {
            v2++;
            if (v3 == 3) v = 1;
        }
        i--;
        v3++;
    } while (i != 0);
    if (v == 0) v2 = 0;
    if (v2 != 0) {
        x0 = field<f32>(this, v2 * 4 + 0x4);
    } else {
        v4 = 0;
    }
    if (v4 == 0) x0 = 1.0f;
    return x0;
}

s32 nw::snd::internal::WaveSoundFileNote::getVolume()
{
    u32 volume;
    s32 v;
    if (mOptions.getValue(&volume, 1)) {
        v = (u8)volume;
    } else {
        v = 0x60;
    }
    return v;
}
