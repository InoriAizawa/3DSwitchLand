#include "Library/Crt/MemoryClear.hpp"
#include "Library/Nn/CecPathType.hpp"
#include "Library/Nn/MessageBox.hpp"
#include "Library/Nn/MetaInfo.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nn::cec::MessageBox::readMetaInfo(nn::cec::MetaInfo* outInfo, s32 titleId)
{
    s32 b14;
    s32 readSize;
    if (titleId == 0) return (s32)(s32)0xE0E10BFD;
    readSize = 0;
    s32 result = openFile(titleId, cCecPathType_BoxInfo, 2, &b14);
    if ((s32)(s32)0xFDC00000 != result << 0x16) {
        if (b14 == 0) return (s32)(s32)0xC8810BEF;
        __aeabi_memclr(outInfo, 0x60);
        result = readFile(outInfo, 0x60, &readSize);
    }
    return result;
}
