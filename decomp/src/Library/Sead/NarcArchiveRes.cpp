#include "Library/Sead/NarcArchiveRes.hpp"

#include "Library/Nn/MessageBox.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Sead/BinaryStreamFormat.hpp"
#include "Library/Sead/SeadDirectoryEntry.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 data_003D9C1C[];

sead::NarcArchiveRes::~NarcArchiveRes()
{

}

s32 sead::NarcArchiveRes::findEntry_(const sead::SafeString& path)
{
    s32 token[7];
    s32 currentName[2];
    s32 parentName[2];
    s32 endToken[11];
    s32 entryLength;
    s32 depth = 0;
    s32 currentDirectoryId = mCurrentDirectoryId;
    field<s32>(token, 0x18) = (s32)data_003D9C3C;
    sead::FixedSafeString<127> name;
    field<s32>(token, 0x0) = (s32)data_003D9C1C;
    field<s32>(token, 0x4) = (s32)&path;
    field<s32>(token, 0x8) = 0;
    s32 v2 = field<s32>(token, 0x18);
    field<s32>(token, 0x10) = (s32)"/\\";
    field<s32>(token, 0xC) = v2;
    field<s32>(endToken, 0x8) = path.calcLength() + 1;
    field<s32>(endToken, 0x0) = (s32)data_003D9C1C;
    s32 v3 = field<s32>(token, 0x18);
    field<s32>(endToken, 0x4) = (s32)&path;
    field<s32>(endToken, 0xC) = v3;
    field<s32>(endToken, 0x10) = (s32)cEmptyString;
    for (;;) {
        if (field<s32>(token, 0x4) == field<s32>(endToken, 0x4) && field<s32>(token, 0x8) == field<s32>(endToken, 0x8)) return currentDirectoryId;
        s32 position = field<s32>(token, 0x8);
        s32 length = ((sead::SafeString*)field<s32>(token, 0x4))->calcLength();
        if (position >= 0 && length >= position) {
            s32 nameLength = 0;
            const char* nameTop = name.cstr();
            for (;;) {
                s32 characterPointer = field<s32>(field<s32>(token, 0x4), 0x4) + position;
                if (field<u8>(characterPointer, 0x0) == 0) break;
                s8 character = field<s8>(characterPointer, 0x0);
                bool delimiterIndex = ((sead::SafeString*)((s32)token + 0xC))->include(field<s8>(characterPointer, 0x0));
                if (delimiterIndex) break;
                ((char*)nameTop)[nameLength] = character;
                position++;
                nameLength++;
            }
            s32 isParent = 0;
            ((char*)nameTop)[nameLength] = isParent;
            field<s32>(token, 0x8) = position + 1;
            if (nameLength != 0) {
                field<s32>(((sead::SafeString*)currentName), 0x0) = field<s32>(token, 0x18);
                ((sead::SafeString*)currentName)->mStringTop = ".";
                bool v10 = name.isEqual((*(sead::SafeString*)currentName));
                s32 isCurrent = !v10 ? isParent : 1;
                if (isCurrent != 0) goto LAC;
                field<s32>(((sead::SafeString*)parentName), 0x0) = field<s32>(token, 0x18);
                ((sead::SafeString*)parentName)->mStringTop = "..";
                bool v12 = name.isEqual((*(sead::SafeString*)parentName));
                if (v12) isParent = 1;
                if (isParent != 0) {
                    s32 directoryIndex = currentDirectoryId & ~0xF000;
                    if (directoryIndex == 0) {
                        currentDirectoryId = 0;
                        goto LAC;
                    }
                    currentDirectoryId = ((s32 (*)(s32))cEndianConvertU16[(sHostEndian ^ mEndian)])((mDirectoryEntryNum <= (u32)directoryIndex ? mDirectoryEntries : &mDirectoryEntries[directoryIndex])->mParentId);
                    goto LAC;
                }
                sead::NarcDirectoryEntry* directory = mDirectoryEntryNum <= (u32)(currentDirectoryId & ~0xF000) ? mDirectoryEntries : &mDirectoryEntries[(currentDirectoryId & ~0xF000)];
                s32 nameOffset = ((s32 (*)(s32))cEndianConvertU32[(sHostEndian ^ mEndian)])(directory->mNameOffset);
                u8* entryName = &mNameTable[nameOffset];
                s32 entryId = ((s32 (*)(s32))cEndianConvertU16[(mEndian ^ sHostEndian)])(directory->mFirstFileId);
                u8 nameInfo = *entryName;
                s32 wantedLength = (u8)nameLength;
                if (nameInfo == 0) break;
                for (;;) {
                    entryLength = nameInfo & 0x7F;
                    if (wantedLength == entryLength && strncmp(name.cstr(), (const char*)&entryName[1], entryLength) == 0) break;
                    if ((*entryName & 128) != 0) {
                        entryName = &entryName[entryLength + 3];
                    } else {
                        entryId = (u16)(entryId + 1);
                        entryName = &entryName[entryLength + 1];
                    }
                    nameInfo = *entryName;
                    if (nameInfo == 0) return -1;
                }
                if ((*entryName & 128) != 0) entryId = ((s32 (*)(s32))cEndianConvertU16[(sHostEndian ^ mEndian)])(field<u16>(entryName, entryLength + 0x1));
                if (entryId == -1) break;
                currentDirectoryId = (u16)entryId;
                depth++;
                continue;
            }
        }
        if (depth == 0 && (field<s32>(token, 0x4) != field<s32>(endToken, 0x4) || field<s32>(token, 0x8) != field<s32>(endToken, 0x8))) currentDirectoryId = 0xF000;
    LAC:;
        depth++;
    }
    return -1;
}

void sead::NarcArchiveRes::doCreate_(u8* buffer, u32 bufferSize, sead::Heap* heap)
{
    mIsValid = prepareArchive_(buffer);
}

void* sead::NarcArchiveRes::getFileImpl_(const sead::SafeString& path, sead::ArchiveFileInfo* info)
{
    s32 entryId = convertPathToEntryIdImpl_(path);
    if (entryId < 0) return NULL;
    return getFileFastImpl_(entryId, info);
}

bool sead::NarcArchiveRes::prepareArchive_(void* data)
{
    if (field<u8>(data, 0x0) == 0x4E && field<u8>(data, 0x1) == 0x41 && field<u8>(data, 0x2) == 0x52 && field<u8>(data, 0x3) == 0x43) {
        mEndian = 1;
        if (((s32 (*)(s32))cEndianConvertU16[(sHostEndian ^ 1)])(field<u16>(data, 0x6)) == 0x100 && ((s32 (*)(s32))cEndianConvertU16[(mEndian ^ sHostEndian)])(field<u16>(data, 0xC)) == 16 && ((s32 (*)(s32))cEndianConvertU16[(mEndian ^ sHostEndian)])(field<u16>(data, 0xE)) == 3 && memcmp((u8*)data + 0x10, (void*)"BTAF", 4) == 0) {
            s32 fileTableSize = ((s32 (*)(s32))cEndianConvertU32[(mEndian ^ sHostEndian)])(field<s32>(data, 0x14));
            s32 fileNum = ((s32 (*)(s32))cEndianConvertU16[(mEndian ^ sHostEndian)])(field<u16>(data, 0x18));
            mFileNum = fileNum;
            if (fileNum > 0 && (s32)((u8*)data + 0x1C) != 0) {
                mFileEntryNum = fileNum;
                mFileEntries = (sead::NarcFileEntry*)((u8*)data + 0x1C);
            }
            void* nameTableBlock = (u8*)data + fileTableSize + 0x10;
            if (memcmp(nameTableBlock, (void*)"BTNF", 4) == 0) {
                s32 rawNameTableSize = field<s32>(nameTableBlock, 0x4);
                s32 nameTableSize = ((s32 (*)(s32, s32))cEndianConvertU32[(mEndian ^ sHostEndian)])(rawNameTableSize, rawNameTableSize);
                mNameTable = (u8*)((u8*)nameTableBlock + 0x8);
                u16 directoryNum = field<u16>(nameTableBlock, 0xE);
                if (directoryNum > 0 && (s32)((u8*)nameTableBlock + 0x8) != 0) {
                    mDirectoryEntries = (sead::NarcDirectoryEntry*)((u8*)nameTableBlock + 0x8);
                    mDirectoryEntryNum = directoryNum;
                }
                void* dataBlock = (u8*)data + fileTableSize + nameTableSize + 0x10;
                if (memcmp(dataBlock, (void*)"GMIF", 4) == 0) {
                    mFileDataStart = (s32)((u8*)dataBlock + 0x8);
                    return true;
                }
            }
        }
    }
    return false;
}

void* sead::NarcArchiveRes::getFileFastImpl_(s32 entryId, sead::ArchiveFileInfo* info)
{
    s32 file;
    if (entryId < 0 || mFileNum <= entryId) {
        file = 0;
    } else {
        if (info) {
            u32 start = (mFileEntryNum > (u32)entryId ? &mFileEntries[entryId] : mFileEntries)->mStart;
            s32 startOffset = ((s32 (*)(s32, s32))cEndianConvertU32[(mEndian ^ sHostEndian)])(start, start);
            u32 end = (mFileEntryNum > (u32)entryId ? &mFileEntries[entryId] : mFileEntries)->mEnd;
            s32 endOffset = ((s32 (*)(s32, s32))cEndianConvertU32[(mEndian ^ sHostEndian)])(end, end);
            u32 start2 = (mFileEntryNum > (u32)entryId ? &mFileEntries[entryId] : mFileEntries)->mStart;
            info->mLength = endOffset - ((s32 (*)(s32, s32))cEndianConvertU32[(mEndian ^ sHostEndian)])(start2, start2);
            info->mStartOffset = startOffset;
        }
        sead::NarcFileEntry* fileEntries = mFileEntries;
        s32 convertIndex = mEndian ^ sHostEndian;
        if (mFileEntryNum > (u32)entryId) fileEntries = &fileEntries[entryId];
        u32 start3 = fileEntries->mStart;
        s32 fileOffset = ((s32 (*)(s32, s32))cEndianConvertU32[convertIndex])(start3, start3);
        file = fileOffset + mFileDataStart;
    }
    return (void*)file;
}

bool sead::NarcArchiveRes::openDirectoryImpl_(sead::NarcDirectoryHandle* handle, const sead::SafeString& path)
{
    s32 directoryId = findEntry_(path);
    if (directoryId < 0 || (s32)((u32)directoryId >> 0xF) == 0) return false;
    handle->mDirectoryId = directoryId;
    s32 nameOffset = ((s32 (*)(s32))cEndianConvertU32[(mEndian ^ sHostEndian)])((mDirectoryEntryNum > (u32)(directoryId & 0xFFF) ? &mDirectoryEntries[(directoryId & 0xFFF)] : mDirectoryEntries)->mNameOffset);
    handle->mPosition = &mNameTable[nameOffset];
    return true;
}

u32 sead::NarcArchiveRes::readDirectoryImpl_(sead::NarcDirectoryHandle* handle, sead::DirectoryEntry* entries, u32 num)
{
    s32 entryName[3];
    s32 readNum;
    s32 directoryId = handle->mDirectoryId;
    if (directoryId < 0) {
        readNum = 0;
    } else {
        readNum = (u32)directoryId >> 0xF;
        if (readNum != 0) {
            u8* position = handle->mPosition;
            s32 i = 0;
            for (;;) {
                u8 nameInfo = *position;
                if (nameInfo == 0 || num <= (u32)i) break;
                sead::DirectoryEntry* directoryEntry = &entries[i];
                new (entryName) sead::SafeString((const char*)&position[1]);
                field<s32>(entryName, 0x8) = (s32)entryName;
                directoryEntry->mName.copy(*(sead::SafeString*)entryName, nameInfo & 0x7F);
                if ((*position & 128) == 0) {
                    position = &position[(nameInfo & 0x7F) + 1];
                    directoryEntry->mIsDirectory = false;
                } else {
                    position = &position[(nameInfo & 0x7F) + 3];
                    directoryEntry->mIsDirectory = true;
                }
                i++;
            }
            readNum = i;
            handle->mPosition = position;
        }
    }
    return readNum;
}

bool sead::NarcArchiveRes::closeDirectoryImpl_(sead::NarcDirectoryHandle* handle)
{
    return true;
}

s32 sead::NarcArchiveRes::convertPathToEntryIdImpl_(const sead::SafeString& path)
{
    s32 entryId = findEntry_(path);
    if (entryId < 0 || (s32)((u32)entryId >> 0xF) != 0) entryId = -1;
    return entryId;
}

sead::NarcArchiveRes::NarcArchiveRes()
{
    mIsValid = false;
    mCurrentDirectoryId = 0;
    unk34 = 0;
    unk38 = 0;
    unk3C = 0;
    unk40 = 0;
    mFileNum = 0;
    mFileEntryNum = 0;
    mFileEntries = NULL;
    mNameTable = NULL;
    mDirectoryEntryNum = 0;
    mDirectoryEntries = NULL;
    mFileDataStart = 0;
}

s32 sead::NarcArchiveRes::getLoadDataAlignment()
{
    return 128;
}
