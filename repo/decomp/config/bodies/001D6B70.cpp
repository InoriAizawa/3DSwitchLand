void al::SoundDataBase::loadProperties(const al::ByamlIter& iter)
{
    const char* soundName;
    bool isOn;
    al::SoundProperty* property;
    s32 size = ((al::ByamlIter&)iter).getSize();
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mProperties, size, NULL, 4);
    for (s32 i = 0; i < size; i++) {
        al::ByamlIter byamlIter2;
        ((al::ByamlIter&)iter).tryGetIterByIndex(&byamlIter2, i);
        property = new al::SoundProperty();
        soundName = NULL;
        byamlIter2.tryGetStringByKey(&soundName, "SoundName");
        field<s32>(property, 0x0) = al::getSoundId(soundName);
        al::ByamlIter byamlIter;
        if (byamlIter2.tryGetIterByKey(&byamlIter, "BitFlag")) {
            for (s32 j = 0; j < 5; j++) {
                if (byamlIter.tryGetBoolByKey(&isOn, al::getSoundPropertyName(j)) && isOn) field<s32>(property, 0x4) = lsl(1, j);
            }
        }
        byamlIter2.tryGetIntByKey((s32*)((u8*)property + 0x8), "LimitPlayingNum");
        byamlIter2.tryGetIntByKey((s32*)((u8*)property + 0xC), "LimitFrameFrame");
        byamlIter2.tryGetIntByKey((s32*)((u8*)property + 0x10), "LimitFramePlayingNum");
        s32 ptrNum = mProperties.mPtrNum;
        if (mProperties.mPtrNumMax > ptrNum) {
            mProperties.ptrs()[ptrNum] = property;
            mProperties.mPtrNum++;
        }
    }
    heapSortPtrArray((sead::PtrArrayImpl*)&mProperties, (void*)&compareValues);
}
