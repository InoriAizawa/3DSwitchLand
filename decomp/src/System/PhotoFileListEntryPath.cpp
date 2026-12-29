#include "System/PhotoFileListEntryPath.hpp"

#include "System/PhotoDatabase.hpp"
#include "System/PhotoEncoderSet.hpp"
#include "System/PhotoPath.hpp"
#include "System/PhotoWriteParam.hpp"
#include "Types.hpp"

s32 PhotoFileListEntry::makePath(const char16* outPath, s32 maxLength, s32 archiveType, bool isTwl)
{
    s32 length = rp::makePhotoRootPath(outPath, maxLength, archiveType, isTwl);
    wcscpy(&outPath[length], L"/");
    const char16* directoryPath = &outPath[length + 1];
    s32 i = 0;
    do {
        s32 directoryName = (s8)mDirectoryName[i];
        if (directoryName == 0) break;
        if ((u32)(directoryName - 0x61) <= 0x19) directoryName -= 32;
        const char16* outDirectoryChar = &directoryPath[i];
        i++;
        *((char16*)outDirectoryChar) = (s8)directoryName;
    } while (i < 8);
    s32 length2 = i + length + 1;
    ((char16*)directoryPath)[i] = 0;
    wcscpy(&outPath[length2], L"/");
    const char16* filePath = &outPath[length2 + 1];
    s32 j = 0;
    do {
        s32 fileName = (s8)mFileName[j];
        if (fileName == 0) break;
        if ((u32)(fileName - 0x61) <= 0x19) fileName -= 32;
        const char16* outFileChar = &filePath[j];
        j++;
        *((char16*)outFileChar) = (s8)fileName;
    } while (j < 8);
    s32 length3 = j + length2 + 1;
    ((char16*)filePath)[j] = 0;
    wcscpy(&outPath[length3], L".");
    const char16* extensionPath = &outPath[length3 + 1];
    s32 k = 0;
    do {
        s32 extension = (s8)mExtension[k];
        if (extension == 0) break;
        if ((u32)(extension - 0x61) <= 0x19) extension -= 32;
        const char16* outExtensionChar = &extensionPath[k];
        k++;
        *((char16*)outExtensionChar) = (s8)extension;
    } while (k < 4);
    ((char16*)extensionPath)[k] = 0;
    return k + length3 + 1;
}

s32 PhotoFileListEntry::makePathForType(const char16* outPath, s32 maxLength, s32 archiveType, s32 fileType, bool isTwl)
{
    s32 length = rp::makePhotoRootPath(outPath, maxLength, archiveType, isTwl);
    wcscpy(&outPath[length], L"/");
    const char16* directoryPath = &outPath[length + 1];
    s32 i = 0;
    do {
        s32 directoryName = (s8)mDirectoryName[i];
        if (directoryName == 0) break;
        if ((u32)(directoryName - 0x61) <= 0x19) directoryName -= 32;
        const char16* outDirectoryChar = &directoryPath[i];
        i++;
        *((char16*)outDirectoryChar) = (s8)directoryName;
    } while (i < 8);
    s32 length2 = i + length + 1;
    ((char16*)directoryPath)[i] = 0;
    wcscpy(&outPath[length2], L"/");
    const char16* filePath = &outPath[length2 + 1];
    s32 j = 0;
    do {
        s32 fileName = (s8)mFileName[j];
        if (fileName == 0) break;
        if ((u32)(fileName - 0x61) <= 0x19) fileName -= 32;
        const char16* outFileChar = &filePath[j];
        j++;
        *((char16*)outFileChar) = (s8)fileName;
    } while (j < 8);
    ((char16*)filePath)[j] = 0;
    s32 length3 = j + length2 + 1;
    s32 extensionLength = cPhotoExtensionLengths[fileType];
    wcscpy(&outPath[length3], sPhotoExtensions[fileType]);
    return length3 + extensionLength;
}

s32 PhotoWriteParam::check()
{
    s32 smallHeight;
    s32 smallWidth;
    if (mImageLeft && mImageRight) {
        smallWidth = mWidth;
        smallHeight = mHeight;
        s32 shrinkShift = rp::calcPhotoShrinkShift(&smallWidth, &smallHeight, 0x400, 0x300);
        s32 smallWidth2 = smallWidth;
        if (smallWidth2 >= 0xA0) {
            s32 smallHeight2 = smallHeight;
            if (smallHeight2 >= 0x78 && smallWidth2 <= 0x400 && smallHeight2 <= 0x300 && shrinkShift <= 2) {
                s32 width = mWidth;
                if ((width & 7) == 0) {
                    s32 height = mHeight;
                    if ((height & 7) == 0) {
                        PhotoMakerNote* makerNote = mMakerNote;
                        if ((makerNote->mFlags & 16) == 0 || (width >= 0x190 && height >= 0xF0 && width <= 0x400 && height <= 0x300)) {
                            s32 quality = mQuality;
                            if (quality >= 1 && quality <= 0x64 && (makerNote->mParamMask & 1) != 0 && mIsUniqueIdSet) return 0;
                        }
                    }
                }
            }
        }
    }
    return 2;
}
