#include "Library/Message/LmsMessage.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Message/LmsBinary.hpp"
#include "Raw.hpp"
#include "System/GameSystem.hpp"
#include "Types.hpp"

const char* LMS_GetTextByLabel(LmsBinary* message, const char* label)
{
    s32 text;
    s32 index = LMS_GetTextIndexByLabel(message, label);
    if (index < 0) {
        text = 0;
    } else {
        s32 dataBlock = message->mDataBlock;
        text = 0;
        if (dataBlock != -1) {
            LmsBlockData* data = message->mBlocks[dataBlock].mData;
            if (data->mNum > index) text = (s32)((u8*)data + data[index + 1].mNum);
        }
    }
    return (const char*)text;
}

s32 LMS_GetTextNum(LmsBinary* message)
{
    s32 dataBlock = message->mDataBlock;
    return dataBlock != -1 ? message->mBlocks[dataBlock].mData->mNum : -1;
}

// In bytes; the tags count.
s32 LMS_GetTextSize(LmsBinary* message, s32 index)
{
    s32 start;
    s32 dataBlock = message->mDataBlock;
    if (dataBlock != -1) {
        LmsBlockData* data = message->mBlocks[dataBlock].mData;
        if (data->mNum > index) {
            s32 num = data[index + 1].mNum;
            s32 end = (s32)((u8*)data + num);
            if ((s32)((u8*)data + num) != 0) {
                u8 encoding = message->mEncoding;
                if (encoding == 0) {
                    start = end;
                    for (;;) {
                        u8 letter8 = field<u8>(end, 0x0);
                        if (letter8 == 0) break;
                        end = letter8 == 0xE ? field<u16>(end, 0x5) + end + 7 : (letter8 != 0xF ? end + 1 : end + 6);
                    }
                } else if (encoding == 1) {
                    start = end;
                    for (;;) {
                        u16 letter16 = field<u16>(end, 0x0);
                        if (letter16 == 0) break;
                        end = letter16 == 0xE ? field<u16>(end, 0x6) + end + 8 : (letter16 != 0xF ? end + 2 : end + 6);
                    }
                } else {
                    if (encoding != 2) return -1;
                    start = end;
                    for (;;) {
                        s32 letter32 = field<s32>(end, 0x0);
                        if (letter32 == 0) break;
                        end = letter32 == 0xE ? field<u16>(end, 0x8) + end + 0xA : (letter32 != 0xF ? end + 4 : end + 6);
                    }
                }
                return end - start;
            }
        }
    }
    return -1;
}

LmsBinary* LMS_InitMessage(void* data)
{
    void* message = LMSi_Malloc(32);
    field<s32>(message, 0x0) = (s32)data;
    LMSi_AnalyzeMessageBinary((LmsBinary*)message);
    field<s32>(message, 0x10) = LMSi_SearchBlockByName((LmsBinary*)message, "LBL1");
    field<s32>(message, 0x14) = LMSi_SearchBlockByName((LmsBinary*)message, "TXT2");
    field<s32>(message, 0x18) = LMSi_SearchBlockByName((LmsBinary*)message, "ATR1");
    field<s32>(message, 0x1C) = LMSi_SearchBlockByName((LmsBinary*)message, "TSY1");
    return (LmsBinary*)message;
}
