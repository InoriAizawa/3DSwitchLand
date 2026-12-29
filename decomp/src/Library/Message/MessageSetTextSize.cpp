#include "Library/Message/MessageSetTextSize.hpp"

#include "Library/Message/LmsMessage.hpp"
#include "Types.hpp"

s32 al::MessageSet::getTextSize(s32 index)
{
    if ((u32)mTextNum <= (u32)index) return 0;
    return LMS_GetTextSize(mBinary, index);
}
