#include "Library/Nw/SoundArchiveInfo.hpp"

#include "Library/Nw/Sound3DActorSetup.hpp"
#include "Library/Nw/SoundArchiveInfoBlockFileTable.hpp"
#include "Library/Nw/SoundType.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The sound's data block begins with a tag for its type.
SoundType nw::snd::internal::SoundArchiveSoundEntry::getSoundType()
{
    s32 v = mDetailType - 0x2201;
    if (v == 0) return cSoundType_Stream;
    if (v == 1) return cSoundType_Wave;
    return (SoundType)(v == 2 ? 1 : 0);
}

nw::snd::internal::SoundArchiveSoundEntry* nw::snd::internal::SoundArchiveInfoBlock::getSoundInfo(u32 soundId)
{
    s32 v;
    if ((s32)(soundId >> 0x18) == 1) {
        s32 soundTableOffset = mSoundTableOffset;
        if ((u32)field<s32>(this, soundTableOffset) > (soundId & 0xFFFFFF)) {
            v = (s32)((u8*)this + soundTableOffset + field<s32>(this, soundTableOffset + (soundId & 0xFFFFFF) * 8 + 0x8));
            return (nw::snd::internal::SoundArchiveSoundEntry*)v;
        }
    }
    v = 0;
    return (nw::snd::internal::SoundArchiveSoundEntry*)v;
}

bool nw::snd::internal::OptionalParameters::getValue(u32* outValue, s32 bit)
{
    s32 remainingBits;
    s32 bitNo;
    u32 bits;
L0_0:;
    s32 isSet = 0;
    s32 valueIndex = isSet;
    if (bit == -1) goto L13;
L5:;
    bits = mBits;
    bitNo = 0;
    remainingBits = bit + 1;
    if ((s32)(bits & lsl(1, bitNo)) == 0) goto LE;
LB:;
    valueIndex++;
    if (bitNo == bit) goto LD_1;
    goto LE;
LD_1:;
    isSet = 1;
LE:;
    remainingBits--;
    bitNo++;
    if (remainingBits != 0) goto L9_E0;
    goto L11;
L9_E0:;
    if ((s32)(bits & lsl(1, bitNo)) == 0) goto LE;
    goto LB;
L11:;
    if (isSet != 0) goto L14;
L13:;
    valueIndex = 0;
L14:;
    if (valueIndex != 0) goto L19;
    goto L16;
L19:;
    *outValue = field<s32>(this, valueIndex * 4);
    return true;
L16:;
    return false;
}
