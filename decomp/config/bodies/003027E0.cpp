PhotoWriteParam::~PhotoWriteParam()
{
    vcall<void>(rp::getPhotoAllocator()->mAllocator, 0x4, (s32)mPath);
    vcall<void>(rp::getPhotoAllocator()->mAllocator, 0x4, (s32)mMakerNote); // the parent's part
}
