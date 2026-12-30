#include "Library/Nw/GroupFileReaderItem.hpp"

#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/GroupItemLocationInfo.hpp"
#include "Raw.hpp"
#include "Types.hpp"

u32 nw::snd::internal::GroupFileReader::getGroupItemExtraInfoNum()
{
    nw::snd::internal::GroupFileExtraInfoBlock* extraInfoBlockBody = mExtraInfoBlockBody;
    if (extraInfoBlockBody) extraInfoBlockBody = (nw::snd::internal::GroupFileExtraInfoBlock*)extraInfoBlockBody->mItemNum;
    return (s32)extraInfoBlockBody;
}

bool nw::snd::internal::GroupFileReader::readGroupItemExtraInfo(nw::snd::internal::GroupItemExtraInfo* outInfo, u32 index)
{
    nw::snd::internal::GroupFileExtraInfoBlock* extraInfoBlockBody = mExtraInfoBlockBody;
    if (extraInfoBlockBody) {
        s32 extraInfo = (s32)(extraInfoBlockBody->mItemNum > index ? (u8*)extraInfoBlockBody + extraInfoBlockBody[index * 2 + 2].mItemNum : NULL);
        if (extraInfo != 0) {
            copy<2>(outInfo, (void*)extraInfo);
            return true;
        }
    }
    return false;
}

bool nw::snd::internal::GroupFileReader::readGroupItemLocationInfo(nw::snd::internal::GroupItemLocationInfo* outInfo, u32 index)
{
    nw::snd::internal::GroupFileInfoBlock* infoBlockBody = mInfoBlockBody;
    if (infoBlockBody) {
        s32 locationInfo = (s32)(infoBlockBody->mItemNum > index ? (u8*)infoBlockBody + infoBlockBody[index * 2 + 2].mItemNum : NULL);
        if (locationInfo != 0) {
            outInfo->mFileId = field<s32>(locationInfo, 0x0);
            s32 offset = field<s32>(locationInfo, 0x8);
            outInfo->mAddress = offset != -1 ? offset + mFileBlockBody : 0;
            return true;
        }
    }
    return false;
}
