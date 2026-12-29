void al::SystemKit::createResourceSystem()
{
    s32 szsName[2];
    const u32 cWorkSize = 0x80000;
    sead::Decompressor* decompressor;
    void* factory;
    void* archiveFactory = operator new(0x4C);
    if (!archiveFactory) {
        factory = NULL;
    } else {
        field<s32>(archiveFactory, 0x10) = 0;
        field<s32>(archiveFactory, 0x14) = 0;
        field<s32>(archiveFactory, 0x18) = (s32)archiveFactory;
        field<s32>(archiveFactory, 0x1C) = 0;
        new (archiveFactory) sead::IDisposer();
        factory = archiveFactory;
        field<s32>(archiveFactory, 0x0) = (s32)data_003D9D60;
        field<s32>(factory, 0x24) = (s32)((u8*)archiveFactory + 0x2C);
        field<s32>(factory, 0x28) = 32;
        field<u8>(archiveFactory, 0x4B) = 0;
        field<u8>(field<s32>(archiveFactory, 0x24), 0x0) = 0;
        field<s32>(archiveFactory, 0x20) = (s32)data_003D9CE4;
        field<s32>(factory, 0x0) = (s32)data_003DA460;
    }
    sResourceMgr->registerFactory((sead::ResourceFactory*)factory, "narc");
    void* workBuffer = operator new[](cWorkSize);
    new (szsName) sead::SafeString("szs");
    void* szsDecompressor = operator new(0x54);
    if (!szsDecompressor) {
        decompressor = NULL;
    } else {
        field<s32>(szsDecompressor, 0x10) = 0;
        field<s32>(szsDecompressor, 0x14) = 0;
        field<s32>(szsDecompressor, 0x18) = (s32)szsDecompressor;
        field<s32>(szsDecompressor, 0x1C) = 0;
        new (szsDecompressor) sead::IDisposer();
        field<s32>(szsDecompressor, 0x0) = (s32)data_003D95F4;
        field<s32>(szsDecompressor, 0x20) = (s32)data_003DA510;
        field<s32>(szsDecompressor, 0x24) = (s32)((u8*)szsDecompressor + 0x2C);
        field<s32>(szsDecompressor, 0x28) = 32;
        field<u8>(szsDecompressor, 0x4B) = 0;
        field<s32>(szsDecompressor, 0x20) = (s32)data_003DA260;
        ((sead::BufferedSafeString*)((u8*)szsDecompressor + 0x20))->copy("szs");
        field<s32>(szsDecompressor, 0x20) = (s32)data_003D9CE4;
        decompressor = (sead::Decompressor*)szsDecompressor;
        field<s32>(szsDecompressor, 0x0) = (s32)data_003D9EFC;
        field<s32>(szsDecompressor, 0x4C) = cWorkSize;
        field<s32>(szsDecompressor, 0x50) = (s32)workBuffer;
    }
    sResourceMgr->registerDecompressor(decompressor, *(sead::SafeString*)szsName);
    void* resourceSystem = operator new(0x58);
    if (resourceSystem) new (resourceSystem) al::ResourceSystem();
    mResourceSystem = (al::ResourceSystem*)resourceSystem;
}
