CflResult cfl::copyFile(const char* to, const char* from, s32 size)
{
    s32 createPath[135];
    s32 widePath[135];
    s32 writtenSize;
    s32 readSize;
    nn::fs::FileOutputStream toStream;
    s32 fromSize[2];
    nn::fs::FileInputStream fromStream;
    fromStream.mFile.mFile = 0;
    fromStream.mFile.mPositionLow = 0;
    fromStream.mFile.mPositionHigh = 0;
    fromStream.mFile.mSizeLow = 0;
    fromStream.mFile.mSizeHigh = 0;
    S_003D7C0C* s_003D7C0C = data_003D7C0C;
    field<s32>(&fromStream, 0x0) = (s32)s_003D7C0C;
    field<s32>(&fromStream, field<s32>(s_003D7C0C, -0x30)) = data_003D7C18;
    s32 fromPathLength = mbstowcs(NULL, from, 0) + 1;
    if ((u32)fromPathLength > 0x106) fromPathLength = 0x106;
    mbstowcs((const char16*)widePath, from, fromPathLength);
    fromStream.mFile.mSizeLow = 0;
    fromStream.mFile.mSizeHigh = 0;
    fromStream.mFile.mPositionLow = 0;
    fromStream.mFile.mPositionHigh = 0;
    s32 fromOpenResult = fromStream.mFile.tryOpen((const char16*)widePath, 1) >> 0x1F;
    if (fromOpenResult + 1 != 0) {
        fromStream.mFile.tryGetSize((s64*)fromSize);
        s32 copySize = field<s32>(fromSize, 0x0);
        s32 v10 = copySize;
        if (v10 != 0) {
            toStream.mFile.mFile = 0;
            toStream.mFile.mPositionLow = 0;
            toStream.mFile.mPositionHigh = 0;
            toStream.mFile.mSizeLow = 0;
            toStream.mFile.mSizeHigh = 0;
            s32 v11 = data_003D7C7C;
            field<s32>(&toStream, 0x0) = v11;
            field<s32>(&toStream, field<s32>(v11, -0x30)) = data_003D7C88;
            s32 toPathLength = mbstowcs(NULL, to, 0) + 1;
            if ((u32)toPathLength > 0x106) toPathLength = 0x106;
            mbstowcs((const char16*)widePath, to, toPathLength);
            toStream.mFile.mSizeLow = 0;
            toStream.mFile.mSizeHigh = 0;
            toStream.mFile.mPositionLow = 0;
            toStream.mFile.mPositionHigh = 0;
            s32 toOpenResult = toStream.mFile.tryOpen((const char16*)widePath, 2);
            if ((s32)((u32)(toOpenResult & 0x3FC00) >> 0xA) == 0x11 && (toOpenResult & 0x3FF) >= 0x64 && (toOpenResult & 0x3FF) <= 0xB3) {
                s32 fromSizeLow = field<s32>(fromSize, 0x0);
                s32 fromSizeHigh = field<s32>(fromSize, 0x4);
                nn::fs::checkInitialized();
                mbstowcs((const char16*)createPath, to, 0x10E);
                s32 createResult = nn::fs::createFile((const char16*)createPath, 0, fromSizeLow, fromSizeHigh) >> 0x1F;
                if (createResult + 1 == 0) {
                    s32 v57 = toStream.mFile.mFile & ~1;
                    if (v57 != 0) {
                        nn::fs::closeFile((void*)(toStream.mFile.mFile & ~1));
                        toStream.mFile.mFile = 0;
                    }
                    if ((fromStream.mFile.mFile & ~1) != 0) goto L2C;
                    return cCflResult_FileError;
                }
                s32 toPathLength2 = mbstowcs(NULL, to, 0) + 1;
                if ((u32)toPathLength2 > 0x106) toPathLength2 = 0x106;
                mbstowcs((const char16*)widePath, to, toPathLength2);
                toStream.mFile.mSizeLow = 0;
                toStream.mFile.mSizeHigh = 0;
                toStream.mFile.mPositionLow = 0;
                toStream.mFile.mPositionHigh = 0;
                toOpenResult = toStream.mFile.tryOpen((const char16*)widePath, 2);
            }
            s32 v31 = toOpenResult >> 0x1F;
            if (v31 + 1 != 0) {
                if (size != -1 && size <= copySize) copySize = size;
                s32 copyResult = 0;
                void* buffer = cfl::allocate(0x20000, 32);
                s32 position = 0;
                if (copySize > 0) {
                    for (;;) {
                        s32 partSize = position + 0x20000 > copySize ? copySize - position : 0x20000;
                        readSize = partSize;
                        s32 readResult = fromStream.mFile.tryRead(&readSize, buffer, partSize);
                        s32 readSize2 = readSize;
                        if ((-((readResult >> 0x1F) + 1) & readSize2) == 0) break;
                        writtenSize = readSize2;
                        s32 writeResult = toStream.mFile.tryWrite(&writtenSize, buffer, readSize2, true);
                        if ((writeResult >> 0x1F) + 1 == 0) break;
                        position += 0x20000;
                        if (position >= copySize) goto LD0;
                    }
                    copyResult = 0xB;
                }
            LD0:;
                cfl::deallocate(buffer);
                s32 fromHandle = fromStream.mFile.mFile & ~1;
                if (fromHandle != 0) {
                    nn::fs::closeFile((void*)(fromStream.mFile.mFile & ~1));
                    fromStream.mFile.mFile = 0;
                }
                s32 toHandle = toStream.mFile.mFile & ~1;
                if (toHandle != 0) {
                    nn::fs::closeFile((void*)(toStream.mFile.mFile & ~1));
                    toStream.mFile.mFile = 0;
                }
                s32 v48 = ((0 != 0) != 0);
                s32 v49 = toStream.mFile.mFile & ~1;
                if (v49 != 0) {
                    nn::fs::closeFile((void*)(toStream.mFile.mFile & ~1));
                    toStream.mFile.mFile = 0;
                }
                if ((fromStream.mFile.mFile & ~1) != 0) {
                    nn::fs::closeFile((void*)(fromStream.mFile.mFile & ~1));
                    fromStream.mFile.mFile = 0;
                }
                return (CflResult)copyResult;
            }
            s32 v54 = toStream.mFile.mFile & ~1;
            if (v54 != 0) {
                nn::fs::closeFile((void*)(toStream.mFile.mFile & ~1));
                toStream.mFile.mFile = 0;
            }
            if ((fromStream.mFile.mFile & ~1) == 0) return cCflResult_FileError;
        } else if ((fromStream.mFile.mFile & ~1) == 0) {
            return cCflResult_FileError;
        }
    } else if ((fromStream.mFile.mFile & ~1) == 0) {
        return cCflResult_FileError;
    }
L2C:;
    nn::fs::closeFile((void*)(fromStream.mFile.mFile & ~1));
    fromStream.mFile.mFile = 0;
    return cCflResult_FileError;
}
