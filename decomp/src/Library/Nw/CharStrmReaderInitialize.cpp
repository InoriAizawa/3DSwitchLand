#include "Library/Nw/CharStrmReaderInitialize.hpp"

#include "Library/Nw/CharStrmReader.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 sReadNextCharUtf16;
extern s32 sReadNextCharUtf16Adjust;

void nw::font::CharStrmReader::initialize(nw::font::Font* font)
{
    s32 v = 0;
    s32 v2 = 0;
    if (vcall<s32>(font, 0x48, 0) == 1) {
        v = sReadNextCharUtf16;
        v2 = sReadNextCharUtf16Adjust;
    }
    mReadFunc = v;
    mReadFuncAdjust = v2;
    mCharStrm = NULL;
}
