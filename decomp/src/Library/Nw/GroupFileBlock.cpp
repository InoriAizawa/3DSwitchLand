#include "Library/Nw/GroupFileBlock.hpp"

#include "Library/Nw/GroupFileReader.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void* nw::snd::internal::getGroupFileBlock(nw::ut::BinaryFileHeader* groupFile)
{
    s32 v3;
    u16 blockNum = groupFile->mBlockNum;
    s32 i = 0;
    s32 v = (s32)((u8*)groupFile + 0x14);
    s32 v2 = i;
    if (blockNum > 0) {
        while (field<u16>(v, i * 12) != 0x7801) {
            i++;
            if (i >= blockNum) goto L12;
        }
        v3 = v + i * 0xC;
        goto L13;
    }
L12:;
    v3 = v2;
L13:;
    s32 v4 = v3;
    s32 v5 = 0;
    if (v4 != v5) {
        v3 = field<s32>(v3, 0x4);
        v4 = v3;
        v5 = 0;
        if (v4 != v5) goto L17;
    }
    groupFile = (nw::ut::BinaryFileHeader*)v2;
L17:;
    if (v4 != v5) groupFile = (nw::ut::BinaryFileHeader*)((u8*)groupFile + v3);
    return groupFile;
}

void* nw::snd::internal::getGroupInfoBlock(nw::ut::BinaryFileHeader* groupFile)
{
    s32 v3;
    u16 blockNum = groupFile->mBlockNum;
    s32 i = 0;
    s32 v = (s32)((u8*)groupFile + 0x14);
    s32 v2 = i;
    if (blockNum > 0) {
        while (field<u16>(v, i * 12) != 0x7800) {
            i++;
            if (i >= blockNum) goto L11;
        }
        v3 = v + i * 0xC;
        goto L12;
    }
L11:;
    v3 = v2;
L12:;
    s32 v4 = v3;
    s32 v5 = 0;
    if (v4 != v5) {
        v3 = field<s32>(v3, 0x4);
        v4 = v3;
        v5 = 0;
        if (v4 != v5) goto L16;
    }
    groupFile = (nw::ut::BinaryFileHeader*)v2;
L16:;
    if (v4 != v5) groupFile = (nw::ut::BinaryFileHeader*)((u8*)groupFile + v3);
    return groupFile;
}

void* nw::snd::internal::getGroupExtraInfoBlock(nw::ut::BinaryFileHeader* groupFile)
{
    s32 v3;
    u16 blockNum = groupFile->mBlockNum;
    s32 i = 0;
    s32 v = (s32)((u8*)groupFile + 0x14);
    s32 v2 = i;
    if (blockNum > 0) {
        while (field<u16>(v, i * 12) != 0x7802) {
            i++;
            if (i >= blockNum) goto L12;
        }
        v3 = v + i * 0xC;
        goto L13;
    }
L12:;
    v3 = v2;
L13:;
    s32 v4 = v3;
    s32 v5 = 0;
    if (v4 != v5) {
        v3 = field<s32>(v3, 0x4);
        v4 = v3;
        v5 = 0;
        if (v4 != v5) goto L17;
    }
    groupFile = (nw::ut::BinaryFileHeader*)v2;
L17:;
    if (v4 != v5) groupFile = (nw::ut::BinaryFileHeader*)((u8*)groupFile + v3);
    return groupFile;
}
