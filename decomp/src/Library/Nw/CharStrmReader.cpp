#include "Library/Nw/CharStrmReader.hpp"

#include "Raw.hpp"
#include "Types.hpp"

u16 nw::font::CharStrmReader::readNextCharSjis()
{
    u16* nextChar;
    u16* charStrm = mCharStrm;
    s32 code = field<u8>(charStrm, 0x0);
    if ((u32)(code - 0x81) >= 0x1F && (u32)code < 0xE0) {
        nextChar = (u16*)((u8*)charStrm + 0x1);
    } else {
        nextChar = &charStrm[1];
        code = field<u8>(charStrm, 0x1) | code << 8;
    }
    mCharStrm = nextChar;
    return code;
}

u16 nw::font::CharStrmReader::readNextCharUtf8()
{
    u16* nextChar;
    u16* charStrm = mCharStrm;
    s32 code = field<u8>(charStrm, 0x0);
    if ((code & 128) == 0) {
        mCharStrm = (u16*)((u8*)charStrm + 0x1);
    } else {
        if ((code & 0xE0) != 0xC0) {
            nextChar = (u16*)((u8*)charStrm + 0x3);
            code = (u16)(field<u8>(charStrm, 0x2) & 0x3F | (code << 0xC | (field<u8>(charStrm, 0x1) & 0x3F) << 6));
        } else {
            nextChar = &charStrm[1];
            code = field<u8>(charStrm, 0x1) & 0x3F | (code & 0x1F) << 6;
        }
        mCharStrm = nextChar;
    }
    return code;
}

u16 nw::font::CharStrmReader::readNextCharUtf16()
{
    u16* charStrm = mCharStrm;
    u16 code = *charStrm;
    mCharStrm = &charStrm[1];
    return code;
}

u16 nw::font::CharStrmReader::readNextCharCp1252()
{
    u16* charStrm = mCharStrm;
    u8 code = field<u8>(charStrm, 0x0);
    mCharStrm = (u16*)((u8*)charStrm + 0x1);
    return code;
}
