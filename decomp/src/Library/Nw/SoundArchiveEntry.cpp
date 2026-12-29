#include "Library/Nw/SoundArchiveEntry.hpp"

#include "Library/Nw/Sound3DActorSetup.hpp"
#include "Library/Nw/SoundArchiveFileLocation.hpp"
#include "Library/Nw/SoundArchiveInternalFileInfo.hpp"
#include "Types.hpp"

const char* nw::snd::internal::SoundArchiveFileEntry::getExternalFilePath()
{
    u16 locationType = mLocationType;
    return locationType != 0 && locationType - 0x2000 != 0x20C && locationType - 0x220C == 1 ? (const char*)((u8*)this + mLocationOffset) : NULL;
}

SoundArchiveFileLocation nw::snd::internal::SoundArchiveFileEntry::getLocation()
{
    s32 v;
    u16 locationType = mLocationType;
    if (locationType != 0) {
        v = locationType - 0x220C;
        if (v == 0 || v == 1) return (SoundArchiveFileLocation)v;
    }
    v = 2;
    return (SoundArchiveFileLocation)v;
}

nw::snd::internal::SoundArchiveInternalFileInfo* nw::snd::internal::SoundArchiveFileEntry::getInternalFileInfo()
{
    u16 locationType = mLocationType;
    return locationType != 0 && locationType - 0x2000 == 0x20C ? (nw::snd::internal::SoundArchiveInternalFileInfo*)((u8*)this + mLocationOffset) : NULL;
}

s32 nw::snd::internal::SoundArchiveSoundEntry::getPanMode()
{
    u32 b8;
    s32 value = mOptions.getValue(&b8, 1);
    if (value != 0) value = (u8)b8;
    return value;
}

s32 nw::snd::internal::SoundArchiveSoundEntry::getPanCurve()
{
    u32 b8;
    s32 value = mOptions.getValue(&b8, 1);
    if (value != 0) value = b8 << 16 >> 0x18;
    return value;
}

s32 nw::snd::internal::SoundArchiveSoundEntry::getUserParam()
{
    u32 userParam;
    s32 userParam2;
    if (mOptions.getValue(&userParam, 0x1F)) {
        userParam2 = userParam;
    } else {
        userParam2 = -1;
    }
    return userParam2;
}

bool nw::snd::internal::SoundArchiveSoundEntry::isFrontBypass()
{
    u32 b8;
    s32 value = mOptions.getValue(&b8, 0x11);
    if (value != 0) value = b8 & 1;
    return value;
}
