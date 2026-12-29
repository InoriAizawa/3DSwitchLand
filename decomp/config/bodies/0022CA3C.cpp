void nw::lyt::Drawer::setTextures(nw::lyt::Material* material, bool isReset)
{
    if (!material) {
        data_003F07E8 = 0;
        data_003F0808 = 0;
        data_003F0828 = 0;
        if (isReset) resetTextureUnits();
        return;
    }
    bool isFirstQuad = mQuadCount == 0;
    bool isTextureChanged = false;
    s32 unitMask = 0;
    s32 texMapNum = material->mMemoryCount & 3;
    for (s32 i = 0; i < texMapNum; i++) {
        unitMask |= 1 << i;
        nw::lyt::TexMap* texMap = &material->mTexMaps[i];
        s32 unitCommands = (i << 5) + (s32)data_003F07E0;
        u32 image = texMap->mPhysicalAddress >> 3;
        if (field<u32>(unitCommands, 0x8) == image && field<u32>(unitCommands, 0x18) == texMap->mTextureParam) continue;
        field<u32>(unitCommands, 0x0) = texMap->mTextureSize;
        field<u32>(unitCommands, 0x8) = image;
        field<u32>(unitCommands, 0x10) = texMap->mHardwareFormat;
        field<u32>(unitCommands, 0x18) = texMap->mTextureParam;
        isTextureChanged = true;
    }
    if (isFirstQuad || isTextureChanged) {
        if (mQuadCount != 0) flush();
        copy<4>(sCommandPointer, (void*)data_003AF2F8);
        sCommandPointer = &sCommandPointer[4];
    }
    s32 unitConfig = unitMask | 0x11000;
    if (isFirstQuad) {
        sCommandPointer[0] = unitMask << 8;
        sCommandPointer[1] = 0x2006F;
        sCommandPointer[2] = unitConfig;
        sCommandPointer[3] = 0xB0080;
        sCommandPointer = &sCommandPointer[4];
    }
    if (isFirstQuad || isTextureChanged) {
        sCommandPointer[0] = unitConfig;
        sCommandPointer[1] = 0x40080;
        sCommandPointer = &sCommandPointer[2];
    }
    if (isTextureChanged) {
        memcpy(sCommandPointer, (void*)data_003F07E0, texMapNum << 5);
        sCommandPointer = &sCommandPointer[texMapNum * 8];
    }
}
