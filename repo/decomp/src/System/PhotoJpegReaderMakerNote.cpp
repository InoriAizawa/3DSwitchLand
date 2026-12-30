#include "System/PhotoJpegReaderMakerNote.hpp"

#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/FsArchiveSize.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Raw.hpp"
#include "System/PhotoArchiveInternal.hpp"
#include "System/PhotoAttribute.hpp"
#include "System/PhotoJpegReader.hpp"
#include "Types.hpp"

bool PhotoJpegReader::readMakerNote(u8* makerNote)
{
    if (mDecoder->getUserData(1) && mDecoder->getUserDataSize(1) <= 64) {
        memcpy(makerNote, mDecoder->getUserData(1), 64);
        if (field<s32>(makerNote, 0x0) == 0x31534433) return true;
    }
    return false;
}

s32 PhotoIndexCacheHeader::getArchiveType()
{
    s32 archiveType = mArchiveType;
    if (archiveType != 0 && archiveType != 1) archiveType = 2;
    return archiveType;
}

bool PhotoAttribute::isParamSet(s32 index)
{
    s32 isSet = mParamMask & lsl(1, index);
    if (isSet != 0) isSet = 1;
    return isSet;
}

s32 PhotoAttribute::getParam(s32 index)
{
    return mParams[index];
}

s32 PhotoInfoCacheHeader::getArchiveType()
{
    s32 archiveType = mArchiveType;
    if (archiveType != 0 && archiveType != 1) archiveType = 2;
    return archiveType;
}

bool PhotoArchiveInternal::getSize(s64* outTotalBlockNum, s64* outFreeBlockNum, s32* outBlockSize)
{
    bool isSuccess = isMounted();
    if (isSuccess) {
        s32 result = nn::fs::getSharedExtSaveDataSize(outTotalBlockNum, outFreeBlockNum, outBlockSize, (s32)(s32)0xF0000001);
        if ((result >> 0x1F) + 1 == 0) {
            nn::applet::handleFailedResult(result);
            return false;
        }
        isSuccess = true;
    }
    return isSuccess;
}
