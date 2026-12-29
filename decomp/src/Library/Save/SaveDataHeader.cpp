#include "Library/Save/SaveDataHeader.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "Types.hpp"

u32 al::SaveDataHeader::calcChecksum()
{
    s32 byteNum = (s32)mSize - 4;
    if (!sIsCrc32TableInitialized) {
        for (s32 i = 0; (u32)i < 0x100; i++) {
            s32 tableValue = i;
            for (s32 j = 4; j != 0; j--) {
                s32 halfValue = (tableValue & 1) != 0 ? (s32)((s32)0xEDB88320 ^ (u32)tableValue >> 1) : (s32)((u32)tableValue >> 1);
                tableValue = (halfValue & 1) != 0 ? (s32)((s32)0xEDB88320 ^ (u32)halfValue >> 1) : (s32)((u32)halfValue >> 1);
            }
            sCrc32Table[i] = tableValue;
        }
        sIsCrc32TableInitialized = true;
    }
    s32 crc = -1;
    if (byteNum != 0) {
        s32 bytes = (s32)((u8*)this + 0x3);
        if ((byteNum & 1) != 0) {
            u8 firstByte = field<u8>(bytes, 0x1);
            bytes++;
            crc = sCrc32Table[(u8)(firstByte ^ crc)] ^ (u32)crc >> 8;
        }
        s32 pairNum = (u32)byteNum >> 1;
        if (pairNum != 0) {
            do {
                pairNum--;
                s32 tableIndex = (u8)(field<u8>(bytes, 0x1) ^ crc);
                u8 secondByte = field<u8>(bytes, 0x2);
                bytes += 2;
                s32 firstCrc = sCrc32Table[tableIndex] ^ (u32)crc >> 8;
                crc = sCrc32Table[(u8)(secondByte ^ firstCrc)] ^ (u32)firstCrc >> 8;
            } while (pairNum != 0);
        }
    }
    return ~crc;
}
