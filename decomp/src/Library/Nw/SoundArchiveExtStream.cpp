#include "Library/Crt/String.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nw/RomFileStreamPart.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// A path that does not begin with a slash is looked for in the folder of the external files.
nw::snd::internal::RomFileStream* nw::snd::SoundArchive::openExtStreamImpl(void* buffer, u32 bufferSize, const char* path, s32 startOffset, u32 length)
{
    s32 fullPath[64];
    s32 v8;
    const char* p = path;
    if (*path != 0x2F) {
        u32 pathLength = strlen(p);
        u32 rootLength = strlen(&mExtFileRoot[0]);
        if (pathLength + rootLength >= 0x100) return NULL;
        s32 i = 0;
        s32 v5 = (s32)rootLength + 1 >= 0xFF ? 0xFF : (s32)((s32)rootLength + 1);
        const char* p2 = &mExtFileRoot[0];
        s32 v6 = (s32)fullPath;
        if ((u32)v5 > (u32)i) {
            do {
                s32 v7 = v6;
                v6++;
                field<u8>(v7, 0x0) = *p2;
                char p22 = p2[1];
                p2 = &p2[1];
                i++;
                if (p22 == 0) break;
                v8 = (s32)rootLength + 1 >= 0xFF ? 0xFF : (s32)((s32)rootLength + 1);
            } while ((u32)v8 > (u32)i);
        }
        field<u8>(v6, 0x0) = 0;
        s32 v9 = (s32)pathLength + 1;
        u32 v10 = strlen((const char*)fullPath);
        if (v10 + v9 >= 0x100) v9 = 0xFF - v10;
        strncat((const char*)fullPath, p, v9);
        p = (const char*)fullPath;
        field<u8>(fullPath, 0xFF) = 0;
    }
    return openExtStream(buffer, bufferSize, p, startOffset, length);
}
