nw::font::DispStringBuffer::DispStringBuffer(s32 charNum)
{
    mMaxCharNum = charNum;
    mCharNum = 0;
    mCommandNum = 0;
    mColorCommandIndex = 0;
    mVisibleCharNum = -1;
    mIsCommandBuilt = false;
    nw::font::CharAttribute* charAttribute = &((nw::font::CharAttribute*)mCharData)[charNum];
    mDrawnFlags = (u8*)charAttribute;
    mCommands = (u32*)((u8*)charAttribute + ((s32)((u32)(charNum + 7) >> 3) + 3 & ~3));
    mMaxCommandNum = nw::font::DispStringBuffer::getCommandNum(charNum);
}
