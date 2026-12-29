void nw::lyt::Drawer::buildTextCommand(nw::font::WideTextWriter* writer)
{
    s32 textColors[5];
    s32 scanByte2;
    s32 commandPos2;
    u32 commandNum;
    s32 v28;
    s32 commandPos;
    nw::font::Font* font;
    s32 visibleNum2;
    u8 colorCount2;
    nw::font::DispStringBuffer* displayString = writer->mDisplayString;
    displayString->mCommandNum = 0;
    displayString->mColorCommandIndex = 0;
    displayString->mIsCommandBuilt = true;
    s32 charNum = displayString->mCharNum;
    u16 visibleCharNum = displayString->mVisibleCharNum;
    if ((u32)charNum > visibleCharNum) charNum = visibleCharNum;
    field<s32>(textColors, 0x8) = charNum;
    if (charNum != 0) {
        mIndices.mMtxIndex = 0.0f;
        mIsColorSet = false;
        unk244.unk34 = -4.9e-44f;
        (s32&)unk244.unk38 = 0xF02C0;
        memcpy(&displayString->mCommands[displayString->mCommandNum], (void*)data_003AED48, 0x60);
        displayString->mCommandNum += 0x18;
        field<u8>(textColors, 0x0) = writer->mTextColors[0].mR;
        field<u8>(textColors, 0x1) = writer->mTextColors[0].mG;
        field<u8>(textColors, 0x2) = writer->mTextColors[0].mB;
        field<u8>(textColors, 0x3) = writer->mTextColors[0].mA;
        field<u8>(textColors, 0x4) = writer->mTextColors[1].mR;
        field<u8>(textColors, 0x5) = writer->mTextColors[1].mG;
        field<u8>(textColors, 0x6) = writer->mTextColors[1].mB;
        field<u8>(textColors, 0x7) = writer->mTextColors[1].mA;
        nw::font::calcVertexColors(&mVertexColors[mColorCount * 4], (nw::ut::Color8*)textColors, writer->mGradationMode);
        u8 colorCount = mColorCount;
        mIndices.mColorIndex = (f32)(u32)(colorCount + 3);
        mColorCount = colorCount + 4;
        mIsColorSet = true;
        u8* drawnFlags = displayString->mDrawnFlags;
        s32 flagByteNum = (u32)(field<s32>(textColors, 0x8) + 7 & ~0x10000) >> 3;
        if (flagByteNum > 0) {
            u8* flagPointer = &drawnFlags[flagByteNum];
            if ((flagByteNum & 1) != 0) {
                commandNum = 0;
                flagPointer[-1] = commandNum;
                flagPointer = &flagPointer[-1];
            }
            s32 flagPairNum = flagByteNum >> 1;
            if (flagPairNum != 0) {
                commandNum = 0;
                do {
                    flagPointer[-1] = commandNum;
                    flagPairNum--;
                    flagPointer[-2] = commandNum;
                    flagPointer = &flagPointer[-2];
                } while (flagPairNum != 0);
            }
        }
        u32 textureAddress = 0;
        s32 lastTextureSize = 0;
        s32 lastFormat = -1;
        s32 lastWrapFilter = -1;
        s32 nextStart = 0;
        s32 drawnNum = 0;
        if (field<s32>(textColors, 0x8) != 0) {
            field<s32>(textColors, 0x10) = (s32)&mIndices;
            do {
                s32 charIndex = nextStart;
                s32 scanByte2 = charIndex + ((u32)(charIndex >> 0x1F) >> 0x1D);
                if ((lsr(drawnFlags[(scanByte2 >> 3)], charIndex - (scanByte2 & ~7)) & 1) != 0) {
                    do {
                        charIndex++;
                        scanByte2 = charIndex + ((u32)(charIndex >> 0x1F) >> 0x1D);
                    } while ((lsr(drawnFlags[(scanByte2 >> 3)], charIndex - (scanByte2 & ~7)) & 1) != 0);
                }
                nextStart = charIndex + 1;
                nw::font::CharAttribute* charAttribute = &((nw::font::CharAttribute*)displayString->mCharData)[charIndex];
                u32 physicalAddress = charAttribute->mTextureObject->mPhysicalAddress;
                if ((s32)textureAddress != (s32)physicalAddress) {
                    textureAddress = physicalAddress;
                    if (drawnNum != 0 && mQuadCount != 0) flushText(displayString, commandNum, v28);
                    u8 format = charAttribute->mTextureObject->mFormat;
                    if (lastFormat == format) {
                        copy<4>(&displayString->mCommands[displayString->mCommandNum], (void*)data_003AED38);
                        commandPos = displayString->mCommandNum + 4;
                    } else {
                        s32 previousFormat = lastFormat;
                        s32 isAlphaFormat = format == 0xB || format == 8 ? 1 : 0;
                        if (previousFormat != -1) {
                            s32 isPreviousAlphaFormat = previousFormat == 0xB || previousFormat == 8 ? 1 : 0;
                            if (isPreviousAlphaFormat != isAlphaFormat) {
                                memcpy(&displayString->mCommands[displayString->mCommandNum], isAlphaFormat == 0 ? (void*)data_003AEDA8 : (void*)data_003AEDB8, 16);
                                displayString->mCommandNum += 4;
                            }
                            copy<4>(&displayString->mCommands[displayString->mCommandNum], (void*)data_003AED38);
                            commandPos2 = displayString->mCommandNum + 4;
                        } else {
                            memcpy(&displayString->mCommands[displayString->mCommandNum], isAlphaFormat == 0 ? (void*)data_003AEDC8 : (void*)data_003AEDF8, 0x30);
                            commandPos2 = displayString->mCommandNum + 0xC;
                        }
                        displayString->mCommandNum = commandPos2;
                        lastFormat = format;
                        displayString->mCommands[displayString->mCommandNum] = format;
                        displayString->mCommands[displayString->mCommandNum + 1] = 0xF008E;
                        commandPos = displayString->mCommandNum + 2;
                    }
                    displayString->mCommandNum = commandPos;
                    displayString->mCommands[commandPos] = 0x11001;
                    displayString->mCommands[displayString->mCommandNum + 1] = 0x40080;
                    s32 addressCommandPos = displayString->mCommandNum + 2;
                    displayString->mCommandNum = addressCommandPos;
                    displayString->mCommands[addressCommandPos] = textureAddress;
                    displayString->mCommands[displayString->mCommandNum + 1] = 0xF0085;
                    s32 textureSize = field<s32>(charAttribute->mTextureObject, 0xC);
                    s32 sizeCommandPos = displayString->mCommandNum + 2;
                    displayString->mCommandNum = sizeCommandPos;
                    if (textureSize != lastTextureSize) {
                        lastTextureSize = textureSize;
                        displayString->mCommands[sizeCommandPos] = textureSize;
                        displayString->mCommands[displayString->mCommandNum + 1] = 0xF0082;
                        displayString->mCommandNum += 2;
                    }
                    font = charAttribute->mTextureObject->mFont;
                    s32 wrapFilter = vcall<s32>(font, 0x64);
                    if (lastWrapFilter != wrapFilter) {
                        lastWrapFilter = wrapFilter;
                        commandNum = displayString->mCommandNum;
                        v28 = 0xF0083;
                        displayString->mCommands[commandNum] = wrapFilter;
                        displayString->mCommands[displayString->mCommandNum + 1] = v28;
                        displayString->mCommandNum += 2;
                    }
                }
                visibleNum2 = field<s32>(textColors, 0x8);
                while ((u32)charIndex < (u32)visibleNum2) {
                    s32 v30 = charIndex + ((u32)(charIndex >> 0x1F) >> 0x1D);
                    u8* drawnFlag = &drawnFlags[(v30 >> 3)];
                    field<s32>(textColors, 0xC) = (s32)drawnFlag;
                    s32 flagBit = charIndex - (v30 & ~7);
                    if ((lsr(*drawnFlag, flagBit) & 1) == 0) {
                        s32 charOffset = charIndex * 0xB;
                        commandNum = textureAddress;
                        if (field<s32>(field<s32>(displayString, charOffset * 4 + 0x48), 0x8) == (s32)commandNum) {
                            s32 drawnChar = (s32)((u8*)displayString + charOffset * 4 + 0x20);
                            s32 lastTopColor = field<s32>(textColors, 0x0);
                            s32 topColor = field<s32>(drawnChar, 0x10);
                            if ((s32)(lastTopColor << 0x18 | (u32)(lastTopColor << 16) >> 0x18 << 16 | (u32)(lastTopColor << 8) >> 0x18 << 8 | (u32)lastTopColor >> 0x18) == (s32)(topColor << 0x18 | (u32)(topColor << 16) >> 0x18 << 16 | (u32)(topColor << 8) >> 0x18 << 8 | (u32)topColor >> 0x18)) {
                                s32 lastBottomColor = field<s32>(textColors, 0x4);
                                s32 bottomColor = field<s32>(drawnChar, 0x14);
                                if ((s32)(lastBottomColor << 0x18 | (u32)(lastBottomColor << 16) >> 0x18 << 16 | (u32)(lastBottomColor << 8) >> 0x18 << 8 | (u32)lastBottomColor >> 0x18) == (s32)(bottomColor << 0x18 | (u32)(bottomColor << 16) >> 0x18 << 16 | (u32)(bottomColor << 8) >> 0x18 << 8 | (u32)bottomColor >> 0x18)) goto L164;
                            }
                            field<s32>(textColors, 0x0) = topColor;
                            field<s32>(textColors, 0x4) = field<s32>(drawnChar, 0x14);
                            nw::font::calcVertexColors(&mVertexColors[mColorCount * 4], (nw::ut::Color8*)textColors, writer->mGradationMode);
                            colorCount2 = mColorCount;
                            mIndices.mColorIndex = (f32)(u32)(colorCount2 + 3);
                            mColorCount = colorCount2 + 4;
                            mIsColorSet = true;
                        L164:;
                            u8 rectTexCoordCount = mRectTexCoordCount;
                            drawnNum++;
                            mIndices.mTexCoordIndex = (f32)(u32)rectTexCoordCount;
                            copy<4>(&mRectTexCoords[rectTexCoordCount], (void*)(drawnChar + 0x18));
                            s32 rectCount = (u8)(mRectTexCoordCount + 1);
                            mRectTexCoordCount = rectCount;
                            mIndices.mRectIndex = (f32)(u32)rectCount;
                            copy<4>(&mRectTexCoords[rectCount], (void*)drawnChar);
                            mRectTexCoordCount++;
                            s32 v41 = field<s32>(textColors, 0xC);
                            field<u8>(v41, 0x0) = lsl(1, flagBit) | field<u8>(v41, 0x0) & ~lsl(1, flagBit);
                            s32 v42 = field<s32>(textColors, 0x10);
                            nw::lyt::QuadIndices* quadIndices = &mQuadIndices[mQuadCount];
                            commandNum = field<s32>(v42, 0x0);
                            v28 = field<s32>(v42, 0x4);
                            f32 x15 = field<f32>(v42, 0x8);
                            f32 x14 = field<f32>(v42, 0xC);
                            quadIndices->mMtxIndex = flt(commandNum);
                            quadIndices->mRectIndex = flt(v28);
                            quadIndices->mTexCoordIndex = x15;
                            quadIndices->mColorIndex = x14;
                            s32 newQuadCount = (u8)(mQuadCount + 1);
                            mQuadCount = newQuadCount;
                            if ((u32)newQuadCount > 0x19 || mRectTexCoordCount > 0x1E || mColorCount > 0x18) flushText(displayString, commandNum, v28);
                        }
                    }
                    visibleNum2 = field<s32>(textColors, 0x8);
                    charIndex++;
                }
            } while ((u32)drawnNum < (u32)visibleNum2);
        }
        if (mQuadCount != 0) flushText(displayString, commandNum, v28);
        mColorCount = 0;
    }
}
