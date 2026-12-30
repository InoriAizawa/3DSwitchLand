#include "Library/Sead/RomSoundArchiveImpl.hpp"

#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nw/RomSoundArchive.hpp"
#include "Library/Nw/SoundArchiveFileReaderInit.hpp"
#include "Library/Nw/WaveArchiveFileReaderWave.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void nw::snd::SoundArchive::initialize(nw::snd::internal::SoundArchiveFileReader* fileReader)
{
    mFileReader = fileReader;
    mFileBlockOffset = fileReader->getFileBlockOffset();
}

void nw::snd::SoundArchive::setExternalFileRoot(const char* path)
{
    u32 maxLength;
    u32 length = strlen(path);
    s32 i = 0;
    u32 copyLength = length >= 0xFF ? 0xFF : (s32)length;
    const char* dest = &mExtFileRoot[0];
    const char* src = path;
    if (copyLength > (u32)i) {
        do {
            const char* p3 = dest;
            dest = &dest[1];
            *((char*)p3) = *src;
            char nextChar = src[1];
            src = &src[1];
            i++;
            if (nextChar == 0) break;
            maxLength = length >= 0xFF ? 0xFF : (s32)length;
        } while (maxLength > (u32)i);
    }
    *((char*)dest) = 0;
    if (path[length - 1] != 0x2F) {
        s32 v5 = (s32)((u8*)this + length);
        length = (s32)length + 1;
        field<u8>(v5, 0x8) = 0x2F;
    }
    mExtFileRoot[length] = 0;
}

bool nw::snd::RomSoundArchive::loadHeader(void* buffer, u32 size)
{
    s32 readSize;
    s32 offset = mArchiveReader.getInfoBlockOffset();
    u32 infoBlockSize = mArchiveReader.getInfoBlockSize();
    if (size >= infoBlockSize) {
        readSize = 0;
        s32 result = mFile.mFile.trySetPosition(offset >> 0x1F, offset, offset >> 0x1F, readSize);
        if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
        s32 readResult = mFile.mFile.tryRead(&readSize, buffer, infoBlockSize);
        if ((s32)((u32)readResult >> 0x1F) != 0) nn::err::throwFatalResult(readResult);
        if (readSize == (s32)infoBlockSize) {
            mArchiveReader.setInfoBlock(buffer);
            return true;
        }
    }
    return false;
}

bool nw::snd::RomSoundArchive::loadLabelStringData(void* buffer, u32 size)
{
    s32 readSize;
    s32 offset = mArchiveReader.getStringBlockOffset();
    u32 stringBlockSize_ = mArchiveReader.getStringBlockSize();
    if (offset != -1 && size >= stringBlockSize_) {
        readSize = 0;
        s32 result = mFile.mFile.trySetPosition(offset >> 0x1F, offset, offset >> 0x1F, readSize);
        if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
        s32 readResult = mFile.mFile.tryRead(&readSize, buffer, stringBlockSize_);
        if ((s32)((u32)readResult >> 0x1F) != 0) nn::err::throwFatalResult(readResult);
        if (readSize == (s32)stringBlockSize_) {
            mArchiveReader.setStringBlock(buffer);
            return true;
        }
    }
    return false;
}

bool nw::snd::RomSoundArchive::open(const char* path)
{
    s32 widePath[63];
    s32 headerBuffer[4];
    s32 directory[33];
    s32 readSize[31];
    char nextChar;
    const char* pathPos = path;
    s32 length = mbstowcs(NULL, path, 0) + 1;
    const char* p2 = pathPos;
    if ((u32)length > 0x106) length = 0x106;
    mbstowcs((const char16*)widePath, p2, length);
    mFile.mFile.mSizeLow = 0;
    mFile.mFile.mSizeHigh = 0;
    mFile.mFile.mPositionLow = 0;
    mFile.mFile.mPositionHigh = 0;
    s32 result = mFile.mFile.tryOpen((const char16*)widePath, 1);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::throwFatalResult(result);
    void* header = (void*)((s32)headerBuffer + 0xB7 & ~0x1F);
    s32 isLoaded = 1;
    mIsOpened = isLoaded;
    s32 readResult = mFile.mFile.tryRead((s32*)readSize, header, 64);
    if ((s32)((u32)readResult >> 0x1F) != 0) nn::err::throwFatalResult(readResult);
    if (field<s32>(readSize, 0x0) != 64) {
        isLoaded = 0;
    } else {
        mArchiveReader.initialize(header);
        initialize(&mArchiveReader);
    }
    if (isLoaded != 0) {
        s32 slashPos = (s32)strlen(pathPos) - 1;
        if (slashPos >= 0) {
            for (;;) {
                s32 character = (s8)pathPos[slashPos];
                if (character == 0x2F || character == 0x5C) break;
                slashPos--;
                if (slashPos < 0) return true;
            }
            if (slashPos >= 0x100) return false;
            s32 dest = (s32)directory;
            s32 i = 0;
            do {
                s32 copyLength = 0xFF > (u32)slashPos ? slashPos : 0xFF;
                if ((u32)copyLength <= (u32)i) break;
                s32 v22 = dest;
                dest++;
                field<u8>(v22, 0x0) = *pathPos;
                nextChar = pathPos[1];
                pathPos = &pathPos[1];
                i++;
            } while (nextChar != 0);
            field<u8>(dest, 0x0) = 0;
            field<u8>(directory, slashPos) = 0;
            setExternalFileRoot((const char*)directory);
        }
        return true;
    }
    return false;
}

bool sead::RomSoundArchiveImpl::open(const char* path)
{
    s32 result = ((nw::snd::RomSoundArchive&)*this).open(path);
    if (result != 0) {
        u32 infoBlockSize = nw::snd::RomSoundArchive::mArchiveReader.getInfoBlockSize();
        void* infoBlock = allocFromHeap(infoBlockSize, mHeap, 32);
        s32 isLoaded = 0;
        mInfoBlockBuffer = infoBlock;
        if (infoBlock && ((nw::snd::RomSoundArchive&)*this).loadHeader(infoBlock, infoBlockSize)) {
            if (mIsStringBlockNeeded) {
                u32 stringBlockSize = nw::snd::RomSoundArchive::mArchiveReader.getStringBlockSize();
                void* stringBlock = allocFromHeap(stringBlockSize, mHeap, 32);
                mStringBlockBuffer = stringBlock;
                if (!stringBlock || !((nw::snd::RomSoundArchive&)*this).loadLabelStringData(stringBlock, stringBlockSize)) goto L29;
            }
            isLoaded = 1;
        }
    L29:;
        result = isLoaded;
    }
    return result;
}
