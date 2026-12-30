#include "System/PhotoWriteParamBase.hpp"

#include "Library/Nn/Dsp.hpp"
#include "Raw.hpp"
#include "System/PhotoAllocator.hpp"
#include "System/PhotoArchiveCache.hpp"
#include "System/PhotoDatabase.hpp"
#include "System/PhotoFileUtil.hpp"
#include "Types.hpp"

PhotoWriteParamBase::PhotoWriteParamBase()
{
    mFirstUserData = NULL;
    mFirstUserDataSize = 0;
    PhotoAllocator* photoAllocator = rp::getPhotoAllocator();
    nn::fnd::IAllocator* allocator = photoAllocator->mAllocator;
    PhotoMakerNote* photoMakerNote = (PhotoMakerNote*)vcall<s32>(allocator, 0x0, 64, 4);
    mMakerNote = photoMakerNote;
    mIsUniqueIdSet = false;
    photoMakerNote->init();
    PhotoMakerNote* makerNote = mMakerNote;
    s32 category = makerNote->getCategory() & 0x7F;
    makerNote->mType = 4;
    makerNote->setCategory(category);
    PhotoMakerNote* makerNote2 = mMakerNote;
    s32 flags = makerNote2->mFlags | 4;
    makerNote2->mFlags = flags;
    mMakerNote->mFlags = flags & ~16;
    u32 transferableId = rp::getPhotoTransferableId();
    PhotoMakerNote* makerNote3 = mMakerNote;
    makerNote3->mParams[0] = transferableId;
    makerNote3->mParamMask |= 1;
}

u32 rp::getPhotoTransferableId()
{
    if (!sIsPhotoTransferableIdKnown) {
        sPhotoTransferableId = nn::cfg::getTransferableId(0x204);
        sIsPhotoTransferableIdKnown = true;
    }
    return sPhotoTransferableId;
}
