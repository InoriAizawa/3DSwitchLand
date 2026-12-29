void nw::lyt::Drawer::beginDraw(nw::lyt::DrawInfo* drawInfo)
{
    beginDraw((u32)0);
    nn::math::MTX44Copy((sead::Matrix44f*)((u8*)this + 0x34), &drawInfo->mProjectionMtx);
    field<s32>(this, 0x30) = field<s32>(this, 0x34);
    field<s32>(this, 0x34) = 0x13F02C1;
    memcpy(sCommandPointer, (u8*)this + 0x28, 0x60);
    sCommandPointer = &sCommandPointer[24];
}
