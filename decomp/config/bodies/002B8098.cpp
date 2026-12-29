nw::lyt::Drawer::Drawer()
{
    clear(); // what the parent's constructor does
    field<s32>(this, 0x0) = (s32)data_003D8830; // its own table again: clear has set the parent's
    unk688 = 0;
    unk68C = 0;
    mTexCoordNum = 0;
    mIsDefaultBlend = true;
    mIsAlphaTest = false;
    mTevMode = 6;
}
