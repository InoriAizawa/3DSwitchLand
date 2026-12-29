static const u16 cUnknownName[] = {'?', '?', '?', 0};

bool cfl::convertRflMii(cfl::CharInfo* charInfo, cfl::RflMiiData* data, u16* creatorName)
{
    u16 name;
    s32 v14;
    u16 creatorName2;
    s32 v29;
    charInfo->mVersion = 3;
    charInfo->mFaceType = data->mFace >> 0xD;
    charInfo->mSkinColor = (u32)(data->mFace << 0x13) >> 0x1D;
    charInfo->mFaceWrinkle = data_003AC7AC[(0x1E & data->mFace >> 5)];
    charInfo->mFaceMakeup = data_003AC7AD[(0x1E & data->mFace >> 5)];
    charInfo->mHairType = data->mHair >> 9;
    charInfo->mHairColor = (u32)(data->mHair << 0x17) >> 0x1D;
    charInfo->mHairFlip = (u32)(data->mHair << 0x1A) >> 0x1F;
    charInfo->mEyeType = field<u16>(data, 0x28) >> 0xA;
    charInfo->mEyeColor = field<u16>(data, 0x2A) >> 0xD;
    u16 v = field<u16>(data, 0x2A);
    charInfo->mEyeAspect = 3;
    charInfo->mEyeScale = (u32)(v << 0x13) >> 0x1C;
    charInfo->mEyeRotate = (u32)(field<u16>(data, 0x28) << 0x16) >> 0x1B;
    charInfo->mEyeSpacing = (u32)(field<u16>(data, 0x2A) << 0x17) >> 0x1C;
    charInfo->mEyeY = field<u16>(data, 0x28) & 0x1F;
    charInfo->mEyebrowType = field<u16>(data, 0x24) >> 0xB;
    charInfo->mEyebrowColor = field<u16>(data, 0x26) >> 0xD;
    u16 v2 = field<u16>(data, 0x26);
    charInfo->mEyebrowAspect = 3;
    charInfo->mEyebrowScale = (u32)(v2 << 0x13) >> 0x1C;
    charInfo->mEyebrowRotate = (u32)(field<u16>(data, 0x24) << 0x15) >> 0x1B;
    charInfo->mEyebrowSpacing = field<u16>(data, 0x26) & 0xF;
    charInfo->mEyebrowY = (u32)(field<u16>(data, 0x26) << 0x17) >> 0x1B;
    charInfo->mNoseType = data->mNose >> 0xC;
    charInfo->mNoseScale = (u32)(data->mNose << 0x14) >> 0x1C;
    charInfo->mNoseY = (u32)(data->mNose << 0x18) >> 0x1B;
    charInfo->mMouthType = data->mMouth >> 0xB;
    charInfo->mMouthColor = (u32)(data->mMouth << 0x15) >> 0x1E;
    u16 mouth = data->mMouth;
    charInfo->mMouthAspect = 3;
    charInfo->mMouthScale = (u32)(mouth << 0x17) >> 0x1C;
    charInfo->mMouthY = data->mMouth & 0x1F;
    charInfo->mMustacheType = data->mBeard >> 0xE;
    charInfo->mBeardType = (u32)(data->mBeard << 0x12) >> 0x1E;
    charInfo->mBeardColor = (u32)(data->mBeard << 0x14) >> 0x1D;
    charInfo->mMustacheScale = (u32)(data->mBeard << 0x17) >> 0x1C;
    charInfo->mMustacheY = data->mBeard & 0x1F;
    charInfo->mGlassType = data->mGlass >> 0xC;
    charInfo->mGlassColor = (u32)(data->mGlass << 0x14) >> 0x1D;
    charInfo->mGlassScale = (u32)(data->mGlass << 0x17) >> 0x1C;
    charInfo->mGlassY = data->mGlass & 0x1F;
    charInfo->mMoleType = data->mMole >> 0xF;
    charInfo->mMoleScale = (u32)(data->mMole << 0x11) >> 0x1C;
    charInfo->mMoleX = (u32)(data->mMole << 0x1A) >> 0x1B;
    charInfo->mMoleY = (u32)(data->mMole << 0x15) >> 0x1B;
    charInfo->mHeight = data->mHeight;
    charInfo->mBuild = data->mBuild;
    charInfo->mGender = (u32)(data->mPersonal << 0x11) >> 0x1F;
    charInfo->mFavoriteColor = (u32)(data->mPersonal << 0x1B) >> 0x1C;
    charInfo->mIsFavorite = data->mPersonal & 1;
    charInfo->mIsCopyable = 0;
    charInfo->mHasNgWord = 0;
    charInfo->mIsLocalOnly = (u32)(data->mFace & 4) >> 2;
    charInfo->mRegionMove = 0;
    charInfo->mFontRegion = 0;
    charInfo->mRoomIndex = 0;
    charInfo->mPositionInRoom = 0;
    charInfo->mAuthorType = 0;
    field<s32>(charInfo, 0x118) = 0;
    field<s32>(charInfo, 0x11C) = 0;
    memcpy((void*)charInfo->mName, (void*)data->mName, 0x14);
    s32 i = 0;
    s32 v5 = i;
    charInfo->mName[10] = 0;
    for (;;) {
        name = charInfo->mName[v5];
        if (name != 0) {
            s32 v6 = name;
            s32 v7 = 0x25;
            if (v6 != v7) {
                v6 = name;
                v7 = 0x5C;
            }
            s32 v8 = v6 == v7 ? 1 : 0;
            s32 v9 = v8 == 0 && name != 64 && name != 0xFF20 ? 0 : 1;
            if (v9 != 0 || (u32)(name - 0xE000) < 0x1900) break;
            bool v10 = cfl::isNumberLetter(name);
            if (v10) {
                i++;
                if (i > 5) break;
            }
            v5++;
            if (v5 < 0xA) continue;
        }
        v14 = 0;
    LE3:;
        cfl::clearCreateID(&charInfo->mCreateID);
        cfl::copyAuthorID((cfl::AuthorID*)&charInfo->mCreateID, (cfl::AuthorID*)data->mCreateID);
        charInfo->mBirthMonth = (u32)(data->mPersonal << 0x12) >> 0x1C;
        charInfo->mBirthDay = (u32)(data->mPersonal << 0x16) >> 0x1B;
        if (!creatorName) {
            __aeabi_memclr((void*)charInfo->mCreatorName, 0x14);
        } else {
            memcpy((void*)charInfo->mCreatorName, creatorName, 0x14);
        }
        s32 j = 0;
        s32 v20 = j;
        charInfo->mCreatorName[10] = 0;
        for (;;) {
            creatorName2 = charInfo->mCreatorName[v20];
            if (creatorName2 != 0) {
                s32 v21 = creatorName2;
                s32 v22 = 0x25;
                if (v21 != v22) {
                    v21 = creatorName2;
                    v22 = 0x5C;
                }
                s32 v23 = v21 == v22 ? 1 : 0;
                s32 v24 = v23 == 0 && creatorName2 != 64 && creatorName2 != 0xFF20 ? 0 : 1;
                if (v24 != 0 || (u32)(creatorName2 - 0xE000) < 0x1900) break;
                bool v25 = cfl::isNumberLetter(creatorName2);
                if (v25) {
                    j++;
                    if (j > 0) break;
                }
                v20++;
                if (v20 < 0xA) continue;
            }
            v29 = 0;
        L124:;
            s32 v30 = cfl::isMadeOnThisPlatform(&charInfo->mCreateID);
            charInfo->mBirthPlatform = v30 == 0 ? 1 : 2;
            s32 v31 = v14 | v29;
            if (v31 != 0) v31 = 1;
            return v31;
        }
        cfl::copyString(&charInfo->mCreatorName[0], (u16*)cUnknownName, 0xA);
        v29 = 1;
        goto L124;
    }
    cfl::copyString(&charInfo->mName[0], (u16*)cUnknownName, 0xA);
    v14 = 1;
    goto LE3;
}
