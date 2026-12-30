#include "System/PhotoCreateDirectories.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Crt/WideTokenizer.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Raw.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoError.hpp"
#include "System/PhotoFileUtil.hpp"
#include "System/PhotoPath.hpp"
#include "Types.hpp"

PhotoError rp::createPhotoDirectories(s32 archiveType, const char16* path, PhotoAllocator* allocator)
{
    const char16* tokenState;
    bool isExist;
    s32 createResult;
    PhotoAllocator* photoAllocator = allocator;
    s32 error = 0;
    if (!photoAllocator) photoAllocator = rp::getPhotoAllocator();
    s32 pathSize = al::getStringLength(path) << 1;
    nn::fnd::IAllocator* allocator2 = photoAllocator->mAllocator;
    const char16* tokens = (const char16*)vcall<s32>(allocator2, 0x0, pathSize + 2, 32);
    nn::fnd::IAllocator* allocator3 = photoAllocator->mAllocator;
    const char16* currentPath = (const char16*)vcall<s32>(allocator3, 0x0, pathSize + 2, 32);
    wcscpy(tokens, path);
    *((char16*)currentPath) = 0;
    tokenState = NULL;
    const char16* token = wcstok(tokens, L"/", &tokenState);
    if (token) {
        for (;;) {
            if (tokens != token) {
                wcscat(currentPath, L"/");
                wcscat(currentPath, token);
            } else {
                wcscpy(currentPath, token);
                s32 currentLength = al::getStringLength(currentPath);
                if (currentPath[currentLength - 1] == 0x3A) goto L90;
            }
            isExist = rp::isExistPhotoDirectory(archiveType, currentPath);
            if (!isExist) {
                nn::fs::checkInitialized();
                nn::fs::deleteDirectory(currentPath);
                nn::fs::checkInitialized();
                createResult = nn::fs::createDirectory(currentPath);
                if ((createResult & (s32)0x80000000) < 0) break;
            }
        L90:;
            token = wcstok(NULL, L"/", &tokenState);
            if (!token) goto L97;
        }
        if (archiveType == 0) {
            s32 resultModule = (u32)(createResult & 0x3FC00) >> 0xA;
            if ((resultModule != 0x11 || (createResult & 0x3FF) < 0x64 || (createResult & 0x3FF) > 0xB3) && (resultModule != 0x11 || (createResult & 0x3FF) < 0xB4 || (createResult & 0x3FF) > 0xC7) && (resultModule != 0x11 || (createResult & 0x3FF) < 0xC8 || (createResult & 0x3FF) > 0xDB)) nn::applet::handleFailedResult(createResult);
        }
        s32 resultModule2 = (u32)(createResult & 0x3FC00) >> 0xA;
        if (resultModule2 == 0x11 && (createResult & 0x3FF) >= 0x104 && (createResult & 0x3FF) < 0x118) {
            error = 9;
        } else {
            error = resultModule2 == 0x11 && (createResult & 0x3FF) >= 0x82 && (createResult & 0x3FF) <= 0xB3 ? 8 : (resultModule2 == 0x11 && (createResult & 0x3FF) >= 0xC8 && (createResult & 0x3FF) <= 0xDB ? 0xA : 5);
        }
    }
L97:;
    nn::fnd::IAllocator* allocator4 = photoAllocator->mAllocator;
    vcall<void>(allocator4, 0x4, (s32)tokens);
    nn::fnd::IAllocator* allocator5 = photoAllocator->mAllocator;
    vcall<void>(allocator5, 0x4, (s32)currentPath);
    return (PhotoError)error;
}
