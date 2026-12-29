#include "Library/Nw/GroupFileReader.hpp"

#include "Library/Nw/GroupFileBlock.hpp"
#include "Library/Nw/GroupFileReaderItem.hpp"
#include "Types.hpp"

nw::snd::internal::GroupFileReader::GroupFileReader(nw::ut::BinaryFileHeader* groupFile)
{
    mInfoBlockBody = NULL;
    mFileBlockBody = 0;
    mExtraInfoBlockBody = NULL;
    if ((s32)groupFile->mSignature == 0x50524743) {
        s32 isVersionSupported = groupFile->mVersion + (s32)(s32)0xFF000000 <= 0x10000 ? 1 : 0;
        if (isVersionSupported != 0) {
            void* infoBlock = nw::snd::internal::getGroupInfoBlock(groupFile);
            void* fileBlock = nw::snd::internal::getGroupFileBlock(groupFile);
            void* extraInfoBlock = nw::snd::internal::getGroupExtraInfoBlock(groupFile);
            if (infoBlock && fileBlock) {
                mInfoBlockBody = (nw::snd::internal::GroupFileInfoBlock*)((u8*)infoBlock + 0x8);
                mFileBlockBody = (s32)((u8*)fileBlock + 0x8);
                if (extraInfoBlock) mExtraInfoBlockBody = (nw::snd::internal::GroupFileExtraInfoBlock*)((u8*)extraInfoBlock + 0x8);
            }
        }
    }
}
