al::SoundSource* al::createSoundSource(const al::ByamlIter& iter)
{
    f32 radius;
    void* source = NULL;
    al::ByamlIter byamlIter;
    radius = 0.0f;
    if (!((al::ByamlIter&)iter).tryGetFloatByKey(&radius, "Radius")) {
        if (!((al::ByamlIter&)iter).tryGetIterByKey(&byamlIter, "Vector3f")) {
            if (!((al::ByamlIter&)iter).tryGetIterByKey(&byamlIter, "Box2f")) return (al::SoundSource*)source;
            void* boxSource = operator new(0x18);
            if (!boxSource) {
                source = NULL;
            } else {
                source = boxSource;
                field<s32>(source, 0x0) = (s32)data_003D760C;
                field<s32>(source, 0x4) = 0;
                field<f32>(boxSource, 0x8) = 0.0f;
                field<f32>(boxSource, 0x10) = 0.0f;
                field<f32>(boxSource, 0xC) = 0.0f;
                field<f32>(boxSource, 0x14) = 0.0f;
            }
            byamlIter.tryGetFloatByKey((f32*)((u8*)source + 0x8), "MinX");
            byamlIter.tryGetFloatByKey((f32*)((u8*)source + 0xC), "MinY");
            byamlIter.tryGetFloatByKey((f32*)((u8*)source + 0x10), "MaxX");
            byamlIter.tryGetFloatByKey((f32*)((u8*)source + 0x14), "MaxY");
        } else {
            source = operator new(0x14);
            if (source) {
                field<s32>(source, 0x0) = (s32)data_003D7798;
                field<s32>(source, 0x4) = 0;
                field<f32>(source, 0x8) = 0.0f;
                field<f32>(source, 0xC) = 0.0f;
                field<f32>(source, 0x10) = 0.0f;
            }
            byamlIter.tryGetFloatByKey((f32*)((u8*)source + 0x8), "x");
            byamlIter.tryGetFloatByKey((f32*)((u8*)source + 0xC), "y");
            byamlIter.tryGetFloatByKey((f32*)((u8*)source + 0x10), "z");
        }
    } else {
        void* sphereSource = operator new(0xC);
        if (sphereSource) {
            field<s32>(sphereSource, 0x0) = 0;
            field<s32>(sphereSource, 0x4) = 0;
            field<s32>(sphereSource, 0x8) = 0;
            field<s32>(sphereSource, 0x0) = (s32)data_003D7688;
            field<s32>(sphereSource, 0x4) = 0;
        }
        source = sphereSource;
        field<s32>(sphereSource, 0x8) = bits(radius);
    }
    if (source) ((al::ByamlIter&)iter).tryGetStringByKey((const char**)((u8*)source + 0x4), "SoundSourceName");
    return (al::SoundSource*)source;
}
