#include "Library/Nw/BinaryFileFormat.hpp"

#include "Library/Nw/Color8.hpp"
#include "Library/Nw/GroupFileReader.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::ut::BinaryBlockHeader* nw::ut::getNextBinaryBlock(nw::ut::BinaryFileHeader* file, nw::ut::BinaryBlockHeader* block)
{
    s32 nextBlock;
    if (file->mByteOrder - 0xFE00 != 0xFF) {
        if (block) {
            u32 size = block->mSize;
            nextBlock = (s32)((u8*)block + (size << 0x18 | size << 16 >> 0x18 << 16 | size << 8 >> 0x18 << 8 | size >> 0x18));
        } else {
            if (file->mBlockNum == 0) return NULL;
            u16 headerSize = file->mHeaderSize;
            nextBlock = (s32)((u8*)file + (headerSize >> 8 | (u8)headerSize << 8));
        }
        u32 fileSize = file->mFileSize;
        if ((s32)((u8*)file + (fileSize << 0x18 | fileSize << 16 >> 0x18 << 16 | fileSize << 8 >> 0x18 << 8 | fileSize >> 0x18)) <= (u32)nextBlock) return NULL;
    } else {
        if (block) {
            nextBlock = (s32)((u8*)block + block->mSize);
        } else {
            if (file->mBlockNum == 0) return NULL;
            nextBlock = (s32)((u8*)file + file->mHeaderSize);
        }
        if ((s32)((u8*)file + file->mFileSize) <= (u32)nextBlock) return NULL;
    }
    return (nw::ut::BinaryBlockHeader*)nextBlock;
}

nw::ut::Color8::Color8()
{
    field<s32>(this, 0x0) = -1;
}
