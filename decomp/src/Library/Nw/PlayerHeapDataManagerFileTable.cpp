#include "Library/Nw/PlayerHeapDataManager.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void* nw::snd::internal::PlayerHeapDataManager::setFileAddress(u32 fileId, void* address)
{
    s32 v2;
    s32 i = 0;
    for (;;) {
        if (mFiles[i].mFileId != (s32)fileId) {
            i++;
            if (i < 9) continue;
            break;
        }
        s32 v = (s32)((u8*)this + i * 8);
        v2 = field<s32>(v, 0x21C);
        field<s32>(v, 0x21C) = (s32)address;
        return (void*)v2;
    }
    s32 j = 0;
    v2 = j;
    while (mFiles[j].mFileId != -1) {
        j++;
        if (j >= 9) return (void*)v2;
    }
    s32 file = (s32)((u8*)this + j * 8);
    field<s32>(file, 0x218) = fileId;
    field<s32>(file, 0x21C) = (s32)address;
    return (void*)v2;
}
