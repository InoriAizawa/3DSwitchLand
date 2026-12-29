s32 rp::calcPhotoNumLeft(s32 archiveType, u32 photoSize, bool isTwl)
{
    return rp::calcPhotoNumLeftInSize(archiveType, rp::getPhotoFreeSize(archiveType, isTwl), photoSize, isTwl);
}
