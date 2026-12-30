void al::SoundDataBase::requestObjects()
{
    for (s32 i = 0; i < mObjectNum; i++) {
        // USER:ACTION, or only the user.
        const char* objectName = mObjectNames[i];
        sead::FixedSafeString<128> buffer;
        sead::SafeString userName;
        sead::SafeString actionGroupName;
        al::splitString(&userName, &buffer, &actionGroupName, objectName, al::findColonIndex(objectName));
        s32 index = al::binarySearchPtrArray(&mUserInfos, (void*)userName.cstr(), (void*)(s32 (*)(al::SoundUserInfo*, const char*))&al::compareSoundUserInfoName);
        al::SoundUserInfo* userInfo = index >= 0 ? mUserInfos.unsafeAt(index) : NULL;
        userInfo->requestSounds(actionGroupName.cstr());
    }
}
