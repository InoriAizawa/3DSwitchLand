#include "Library/Nw/ArcHandle.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Crt/StringCompare.hpp"
#include "Library/Nw/ArcResourceAccessor.hpp"
#include "Library/Nw/AutoStopwatch.hpp"
#include "Library/Nw/GraphicsResource.hpp"
#include "Library/Nw/LinkListImpl.hpp"
#include "Library/Nw/LinkListNode.hpp"
#include "Library/Nw/ResFont.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/TextureLoader.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 nw::lyt::compareNoCase(const char16* a, const char16* b)
{
    s32 letterA;
    s32 letterB;
    s32 i = 0;
    for (;;) {
        const char16* letterPtrA = &a[i];
        letterA = towlower(*letterPtrA);
        letterB = towlower(b[i]);
        if (letterA != letterB || *letterPtrA == 0) break;
        i++;
    }
    return letterA - letterB;
}

bool nw::lyt::ArcReadDir(nw::lyt::ArcDir* dir, nw::lyt::ArcDirEntry* entry)
{
    nw::lyt::ArcHandle* handle = dir->mHandle;
    s32 position = dir->mPosition;
    nw::lyt::ArcEntry* entries = handle->mEntries;
    while ((u32)dir->mEntryIndex < (u32)position && (u32)dir->mEndIndex > (u32)position) {
        s32 v = position * 3;
        entry->mEntryIndex = position;
        entry->mHandle = handle;
        s32 isDir = field<s32>(entries, v * 4) & (s32)0xFF000000;
        if (isDir != 0) isDir = 1;
        entry->mIsDir = isDir;
        s32 entryName = (s32)((u8*)handle->mNames + (field<s32>(entries, v * 4) & 0xFFFFFF));
        entry->mName = (const char16*)entryName;
        if (field<u16>(entryName, 0x0) != 0x2E || field<u16>(entryName, 0x2) != 0) {
            dir->mPosition = (s32)(entries[position].mTypeAndName & (s32)0xFF000000) != 0 ? field<s32>(entries, v * 4 + 0x8) : position + 1;
            return true;
        }
        position++;
    }
    return false;
}

bool nw::lyt::ArcChangeDir(nw::lyt::ArcHandle* handle, const char16* path)
{
    s32 isChanged;
    s32 entryIndex = nw::lyt::ArcConvertPathToEntryNum(handle, path);
    nw::lyt::ArcEntry* entries = handle->mEntries;
    if (entryIndex >= 0 && (s32)(entries[entryIndex].mTypeAndName & (s32)0xFF000000) != 0) {
        handle->mCurrentDir = entryIndex;
        isChanged = 1;
    } else {
        isChanged = 0;
    }
    return isChanged;
}

s32 nw::lyt::ArcConvertPathToEntryNum(nw::lyt::ArcHandle* handle, const char16* path)
{
    char16 endLetter;
    s32 isDir;
    char16 lastLetter;
    const char16* letters = path;
    s32 currentDir = handle->mCurrentDir;
    nw::lyt::ArcEntry* entries = handle->mEntries;
L7:;
    for (;;) {
        char16 letter = *letters;
        if (letter == 0) break;
        if (letter != 0x2F) {
            if (letter == 0x2E) {
                char16 secondLetter = letters[1];
                if (secondLetter != 0x2E) {
                    if (secondLetter == 0x2F) {
                        letters = &letters[2];
                        continue;
                    }
                    if (secondLetter == 0) break;
                } else {
                    char16 thirdLetter = letters[2];
                    if (thirdLetter == 0x2F) {
                        letters = &letters[3];
                        currentDir = entries[currentDir].mOffset;
                        continue;
                    }
                    if (thirdLetter == 0) {
                        currentDir = entries[currentDir].mOffset;
                        break;
                    }
                }
            }
            const char16* nameEnd = letters;
            for (;;) {
                endLetter = *nameEnd;
                if (endLetter != 0) {
                    if (endLetter == 0x2F) break;
                    nameEnd = &nameEnd[1];
                    continue;
                }
                isDir = 0;
            L30:;
                s32 entryIndex = currentDir + 1;
                nw::lyt::ArcEntry* arcEntry = &entries[currentDir];
                s32 nameLength = (s32)((u8*)nameEnd + -(s32)letters) >> 1;
                if ((u32)arcEntry->mSize > (u32)entryIndex) {
                    for (;;) {
                        s32 v4 = entryIndex * 3;
                        s32 typeAndName = field<s32>(entries, v4 * 4);
                        if ((typeAndName & (s32)0xFF000000) != 0 || isDir == 0) {
                            s32 entryLetters = (s32)((u8*)handle->mNames + (typeAndName & 0xFFFFFF));
                            u16 v7 = field<u16>(entryLetters, 0x0);
                            if (v7 == 0x2E && field<u16>(entryLetters, 0x2) == 0) {
                                entryIndex++;
                                continue;
                            }
                            const char16* nameLetters = letters;
                            if (v7 != 0) {
                                do {
                                    char16 nameLetter = *nameLetters;
                                    nameLetters = &nameLetters[1];
                                    s32 v8 = tolower(nameLetter);
                                    u16 v9 = field<u16>(entryLetters, 0x0);
                                    entryLetters += 2;
                                    if (v8 != tolower(v9)) goto L64;
                                } while (field<u16>(entryLetters, 0x0) != 0);
                            }
                            lastLetter = *nameLetters;
                            if (lastLetter == 0x2F || lastLetter == 0) break;
                        L64:;
                            if ((field<s32>(entries, v4 * 4) & (s32)0xFF000000) != 0) {
                                entryIndex = field<s32>(entries, v4 * 4 + 0x8);
                                goto L6A;
                            }
                        }
                        entryIndex++;
                    L6A:;
                        if ((u32)arcEntry->mSize <= (u32)entryIndex) return -1;
                    }
                    currentDir = entryIndex;
                    if (isDir == 0) return currentDir;
                    letters = &letters[nameLength + 1];
                    goto L7;
                }
                return -1;
            }
            isDir = 1;
            goto L30;
        }
        currentDir = 0;
        letters = &letters[1];
    }
    return currentDir;
}

s32 towlower(s32 letter)
{
    if ((u32)letter > 0x7F) return letter;
    return tolower(letter);
}

bool nw::lyt::ArcOpenDir(nw::lyt::ArcHandle* handle, const char16* path, nw::lyt::ArcDir* dir)
{
    s32 entryIndex = nw::lyt::ArcConvertPathToEntryNum(handle, path);
    nw::lyt::ArcEntry* entries = handle->mEntries;
    if (entryIndex >= 0) {
        s32 v3 = entryIndex * 3;
        if ((field<s32>(entries, v3 * 4) & (s32)0xFF000000) != 0) {
            dir->mEntryIndex = entryIndex;
            dir->mPosition = entryIndex + 1;
            dir->mHandle = handle;
            dir->mEndIndex = field<s32>(entries, v3 * 4 + 0x8);
            return true;
        }
    }
    return false;
}

bool nw::lyt::ArcFastOpen(nw::lyt::ArcHandle* handle, s32 entryIndex, nw::lyt::ArcFileInfo* file)
{
    nw::lyt::ArcEntry* entries = handle->mEntries;
    if (entryIndex >= 0 && handle->mEntryNum > entryIndex) {
        s32 v = entryIndex * 3;
        if ((field<s32>(entries, v * 4) & (s32)0xFF000000) == 0) {
            file->mHandle = handle;
            s32 entry = (s32)((u8*)entries + v * 4);
            file->mOffset = field<s32>(entry, 0x4);
            file->mSize = field<s32>(entry, 0x8);
            return true;
        }
    }
    return false;
}

nw::lyt::TextureLink* nw::lyt::registerTexture(nw::ut::internal::LinkListImpl* list, const char* name, nw::lyt::TextureInfo* texture)
{
    s32 v4;
    const char* nameLetters = name;
    void* buffer = nw::lyt::allocMemory(0x9C, 4);
    void* p3 = buffer;
    if (p3) {
        field<s32>(buffer, 0x0) = 0;
        field<s32>(buffer, 0x4) = 0;
        field<s32>(buffer, 0x88) = 0;
        field<s32>(buffer, 0x8C) = 0;
        field<u16>(buffer, 0x90) = 0;
        field<u16>(buffer, 0x92) = 0;
        field<u16>(buffer, 0x94) = 0;
        field<u16>(buffer, 0x96) = 0;
        field<u8>(buffer, 0x8) = 0;
    }
    void* link = buffer;
    if (link) {
        s32 nameBuffer = (s32)((u8*)link + 0x8);
        s32 i = 0;
        do {
            s32 v3 = nameBuffer;
            nameBuffer++;
            field<u8>(v3, 0x0) = *nameLetters;
            char p5 = nameLetters[1];
            nameLetters = &nameLetters[1];
            i++;
            if (p5 == 0) break;
            v4 = 0x7F >= 0x7F ? 0x7F : 0x7F;
        } while ((u32)v4 > (u32)i);
        field<u8>(nameBuffer, 0x0) = 0;
        memcpy((u8*)link + 0x88, texture, 0x11);
        list->insert(&list->mNode, (nw::ut::internal::LinkListNode*)link);
        buffer = link;
    }
    return (nw::lyt::TextureLink*)buffer;
}

void nw::lyt::findTexture(nw::lyt::TextureInfo* texture, nw::ut::internal::LinkListImpl* list, const char* name)
{
    nw::ut::internal::LinkListNode* next = list->mNode.mNext;
    s32 isEnd = next != &list->mNode ? 0 : 1;
    if ((isEnd ^ 1) != 0) {
        for (;;) {
            s32 difference = strcmp(name, (const char*)((u8*)next + 0x8));
            if (difference == 0) break;
            next = next->mNext;
            s32 v4 = next != &list->mNode ? 0 : 1;
            if ((v4 ^ 1) == 0) goto L22;
        }
        texture->mWidth = 0;
        texture->mHeight = 0;
        texture->mBufferWidth = 0;
        texture->mBufferHeight = 0;
        memcpy(texture, (u8*)next + 0x88, 0x11);
        return;
    }
L22:;
    texture->mTexture = 0;
    texture->mAddress = NULL;
    texture->mWidth = 0;
    texture->mHeight = 0;
    texture->mBufferWidth = 0;
    texture->mBufferHeight = 0;
}

nw::lyt::TextureInfo nw::lyt::ArcResourceAccessor::getTexture(const char* name)
{
    nw::lyt::TextureInfo result;
    nw::lyt::TextureInfo textureInfo;
    nw::lyt::findTexture(&result, &mTextures, name);
    if (!result.mAddress) {
        ((void (*)(s32, s32, s32))field<s32>(field<s32>(this, 0x0), 0x14))((s32)&textureInfo, (s32)this, (s32)name);
        memcpy(&result, &textureInfo, 0x11);
        if (result.mAddress) nw::lyt::registerTexture(&mTextures, name, &result);
    }
    return result;
}

void* nw::lyt::ArcResourceAccessor::getResource(u32 type, const char* name, u32* size)
{
    const char16* buffer = &mNameBuffer[0];
    s32 i = 0;
    do {
        s32 letter = (s8)*name;
        if (letter == 0) break;
        i++;
        name = &name[1];
        *((char16*)buffer) = letter;
        buffer = &buffer[1];
    } while ((u32)i < 0x3F);
    *((char16*)buffer) = 0;
    return nw::lyt::getResourceSub(&mHandle, &mRootDir[0], type, &mNameBuffer[0], size);
}

nw::font::ResFont* nw::lyt::ArcResourceAccessor::getFont(const char* name)
{
    nw::font::ResFont* resFont = nw::lyt::findFont(&mFonts, name);
    if (!resFont) {
        resFont = loadFont(name);
        if (resFont) nw::lyt::registerFont(&mFonts, name, resFont, true);
    }
    return resFont;
}

nw::lyt::ArcResourceAccessor::ArcResourceAccessor()
{
    unk20 = 0;
    mFonts.mCount = 0;
    mFonts.mNode.mNext = &mFonts.mNode;
    mFonts.mNode.mPrev = &mFonts.mNode;
    mTextures.mCount = 0;
    mTextures.mNode.mNext = &mTextures.mNode;
    mTextures.mNode.mPrev = &mTextures.mNode;
}

void* nw::lyt::ArcGetStartAddrInMem(nw::lyt::ArcFileInfo* file)
{
    return &file->mHandle->mArchive[file->mOffset];
}

void* nw::lyt::getResourceSub(nw::lyt::ArcHandle* handle, const char16* rootDir, u32 type, const char16* name, u32* size)
{
    nw::lyt::ArcDirEntry arcDirEntry;
    nw::lyt::ArcDir arcDir;
    s32 entryIndex = -1;
    if (nw::lyt::ArcConvertPathToEntryNum(handle, rootDir) != -1 && nw::lyt::ArcChangeDir(handle, rootDir)) {
        if ((s32)type != 0) {
            field<u16>(&arcDir, 0x4) = type >> 0x18;
            field<u16>(&arcDir, 0x6) = type << 8 >> 0x18;
            field<u16>(&arcDir, 0x8) = type << 16 >> 0x18;
            field<u16>(&arcDir, 0xA) = (u8)type;
            field<u16>(&arcDir, 0xC) = 0;
            if (nw::lyt::ArcConvertPathToEntryNum(handle, (const char16*)&arcDir.mEntryIndex) != -1 && nw::lyt::ArcChangeDir(handle, (const char16*)&arcDir.mEntryIndex)) {
                entryIndex = nw::lyt::ArcConvertPathToEntryNum(handle, name);
                nw::lyt::ArcChangeDir(handle, L"..");
            }
        } else {
            nw::lyt::ArcOpenDir(handle, L".", &arcDir);
            if (nw::lyt::ArcReadDir(&arcDir, &arcDirEntry)) {
                for (;;) {
                    const char16* name2 = arcDirEntry.mName;
                    if (!arcDirEntry.mIsDir) {
                        if (nw::lyt::compareNoCase(name, name2) == 0) break;
                    } else {
                        nw::lyt::ArcChangeDir(handle, name2);
                        entryIndex = nw::lyt::findNameResource(handle, name);
                        nw::lyt::ArcChangeDir(handle, L"..");
                        if (entryIndex != -1) goto L37;
                    }
                    if (!nw::lyt::ArcReadDir(&arcDir, &arcDirEntry)) goto L37;
                }
                entryIndex = arcDirEntry.mEntryIndex;
            }
        L37:;
        }
        nw::lyt::ArcChangeDir(handle, L"..");
        if (entryIndex != -1) {
            nw::lyt::ArcFastOpen(handle, entryIndex, (nw::lyt::ArcFileInfo*)&arcDir.mEntryIndex);
            void* file = nw::lyt::ArcGetStartAddrInMem((nw::lyt::ArcFileInfo*)&arcDir.mEntryIndex);
            if (size) *size = arcDir.mEndIndex;
            return file;
        }
    }
    return NULL;
}

s32 nw::lyt::findNameResource(nw::lyt::ArcHandle* handle, const char16* name)
{
    nw::lyt::ArcDirEntry arcDirEntry;
    nw::lyt::ArcDir arcDir;
    s32 entryIndex = -1;
    nw::lyt::ArcOpenDir(handle, L".", &arcDir);
    if (nw::lyt::ArcReadDir(&arcDir, &arcDirEntry)) {
        for (;;) {
            const char16* name2 = arcDirEntry.mName;
            if (!arcDirEntry.mIsDir) {
                if (nw::lyt::compareNoCase(name, name2) == 0) break;
            } else {
                nw::lyt::ArcChangeDir(handle, name2);
                entryIndex = nw::lyt::findNameResource(handle, name);
                nw::lyt::ArcChangeDir(handle, L"..");
                if (entryIndex != -1) return entryIndex;
            }
            if (!nw::lyt::ArcReadDir(&arcDir, &arcDirEntry)) return entryIndex;
        }
        entryIndex = arcDirEntry.mEntryIndex;
    }
    return entryIndex;
}
