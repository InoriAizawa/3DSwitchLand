#include "Library/Nw/SoundArchiveInfo.hpp"
#include "Library/Nw/SoundArchiveInfoBlockFileTable.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nw::snd::internal::SoundArchiveInfoBlock::getItemStringId(u32 itemId)
{
    u32 stringId;
    s32 stringId2 = -1;
    s32 v = stringId2;
    s32 info = 0;
    switch (itemId >> 0x18) {
    case 1:
        if ((s32)(itemId >> 0x18) == 1) {
            s32 soundTableOffset = mSoundTableOffset;
            if ((u32)field<s32>(this, soundTableOffset) > (itemId & 0xFFFFFF)) info = (s32)((u8*)this + soundTableOffset + field<s32>(this, soundTableOffset + (itemId & 0xFFFFFF) * 8 + 0x8));
        }
        if (info == 0) return stringId2;
        if (!((nw::snd::internal::OptionalParameters*)(info + 0x14))->getValue(&stringId, 0)) goto L80;
        break;
    case 2:
        if ((s32)(itemId >> 0x18) == 2) {
            s32 soundGroupTableOffset = mSoundGroupTableOffset;
            if ((u32)field<s32>(this, soundGroupTableOffset) > (itemId & 0xFFFFFF)) info = (s32)((u8*)this + soundGroupTableOffset + field<s32>(this, soundGroupTableOffset + (itemId & 0xFFFFFF) * 8 + 0x8));
        }
        if (info == 0) return stringId2;
        if (!((nw::snd::internal::OptionalParameters*)(info + 0x18))->getValue(&stringId, 0)) goto L80;
        break;
    case 3:
        if ((s32)(itemId >> 0x18) == 3) {
            s32 bankTableOffset = mBankTableOffset;
            if ((u32)field<s32>(this, bankTableOffset) > (itemId & 0xFFFFFF)) info = (s32)((u8*)this + bankTableOffset + field<s32>(this, bankTableOffset + (itemId & 0xFFFFFF) * 8 + 0x8));
        }
        if (info == 0) return stringId2;
        if (!((nw::snd::internal::OptionalParameters*)(info + 0xC))->getValue(&stringId, 0)) goto L80;
        break;
    case 4:
        if ((s32)(itemId >> 0x18) == 4) {
            s32 playerTableOffset = mPlayerTableOffset;
            if ((u32)field<s32>(this, playerTableOffset) > (itemId & 0xFFFFFF)) info = (s32)((u8*)this + playerTableOffset + field<s32>(this, playerTableOffset + (itemId & 0xFFFFFF) * 8 + 0x8));
        }
        if (info == 0) return stringId2;
        if (!((nw::snd::internal::OptionalParameters*)(info + 4))->getValue(&stringId, 0)) goto L80;
        break;
    case 5:
        if ((s32)(itemId >> 0x18) == 5) {
            s32 waveArchiveTableOffset = mWaveArchiveTableOffset;
            if ((u32)field<s32>(this, waveArchiveTableOffset) > (itemId & 0xFFFFFF)) info = (s32)((u8*)this + waveArchiveTableOffset + field<s32>(this, waveArchiveTableOffset + (itemId & 0xFFFFFF) * 8 + 0x8));
        }
        if (info == 0) return stringId2;
        if (!((nw::snd::internal::OptionalParameters*)(info + 8))->getValue(&stringId, 0)) goto L80;
        break;
    case 6:
        if ((s32)(itemId >> 0x18) == 6) {
            s32 groupTableOffset = mGroupTableOffset;
            if ((u32)field<s32>(this, groupTableOffset) > (itemId & 0xFFFFFF)) info = (s32)((u8*)this + groupTableOffset + field<s32>(this, groupTableOffset + (itemId & 0xFFFFFF) * 8 + 0x8));
        }
        if (info == 0) return stringId2;
        if (!((nw::snd::internal::OptionalParameters*)(info + 4))->getValue(&stringId, 0)) goto L80;
        break;
    case 0: default:
        return stringId2;
    }
    stringId2 = stringId;
    return stringId2;
L80:;
    stringId2 = v;
    return stringId2;
}
