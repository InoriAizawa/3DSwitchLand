void Dokan::init(const al::ActorInitInfo& info)
{
    s32 b50[4];
    s32 string[2];
    s32 isGuide[2];
    s32 y;
    bool isSynced;
    f32 x;
    bool isSideName = al::isObjectName(info, "DokanSide");
    if (!isSideName && !al::isObjectName(info, "DokanSideOutOnly")) {
        mIsSide = false;
    } else {
        mIsSide = true;
    }
    bool isOutOnlyName = al::isObjectName(info, "DokanOutOnly");
    if (!isOutOnlyName && !al::isObjectName(info, "DokanSideOutOnly")) {
        mIsOutOnly = false;
    } else {
        mIsOutOnly = true;
    }
    s32 archiveName = (s32)(mIsSide ? (void*)"DokanSide" : (void*)"Dokan");
    field<s32>(b50, 0x8) = (s32)data_003D9C3C;
    al::initActorWithArchiveName(this, info, (const char*)archiveName, NULL);
    sead::Vector3f* trans = &al::getTrans(this);
    mDokanTrans.x = trans->x;
    mDokanTrans.y = trans->y;
    mDokanTrans.z = trans->z;
    mIsInWater = al::isInWater(mDokanTrans);
    al::tryGetArg6((s32*)&mSwitchBType, info);
    field<u8>(isGuide, 0x0) = 0;
    al::tryGetArg7((bool*)isGuide, info);
    if (field<u8>(isGuide, 0x0) != 0 && !mIsSide) {
        mDokanGuide = new DokanGuide(*info.mLayoutInitInfo, &mDokanTrans);
    }
    mExitCamera = al::initObjectCamera(this, info, "\217\157\214\373\203\112\203\201\203\211" /* 出口カメラ */);
    Dokan* lastDokan = this;
    s32 linkNum = al::calcLinkChildNum(info);
    s32 i = 0;
    if (linkNum > 0) {
        field<s32>(b50, 0xC) = (s32)data_003D22D4;
        do {
            al::getLinksActorObjectName(info, i);
            void* newDokan = operator new(0xC4);
            if (newDokan) {
                field<s32>(((sead::SafeString*)string), 0x0) = field<s32>(b50, 0x8);
                ((sead::SafeString*)string)->mStringTop = "Dokan";
                new (newDokan) al::MapObjActor((*(sead::SafeString*)string));
                field<s32>(newDokan, 0x0) = (s32)data_003D226C;
                field<s32>(newDokan, 0x4) = field<s32>(b50, 0xC);
                field<s32>(newDokan, 0x60) = 0;
                field<s32>(newDokan, 0x64) = 0;
                field<s32>(newDokan, 0x68) = 0;
                field<s32>(newDokan, 0x6C) = 0;
                field<s32>(newDokan, 0x8) = (s32)data_003D22E0;
                field<s32>(newDokan, 0xC) = (s32)data_003D22F4;
                f32 x25 = flt((s32)data_00430504);
                f32 x26 = data_00430508;
                f32 x27 = flt((s32)data_0043050C);
                field<f32>(newDokan, 0x70) = sead::Quatf::unit.x;
                field<f32>(newDokan, 0x74) = x25;
                field<f32>(newDokan, 0x78) = x26;
                field<f32>(newDokan, 0x7C) = x27;
                copy<3>((u8*)newDokan + 0x90, (void*)&sead::Vector3f::zero);
                s32 x28 = bits(sead::Vector3f::zero.x);
                y = bits(sead::Vector3f::zero.y);
                field<s32>(newDokan, 0xA4) = bits(sead::Vector3f::zero.z);
                field<s32>(newDokan, 0xB4) = 0;
                field<s32>(newDokan, 0x9C) = x28;
                field<s32>(newDokan, 0xA0) = y;
                field<u8>(newDokan, 0xB8) = 0;
                field<u8>(newDokan, 0xB9) = 0;
                field<u8>(newDokan, 0xBA) = 0;
                field<u8>(newDokan, 0xBB) = 0;
                field<s32>(newDokan, 0xBC) = 0;
                field<s32>(newDokan, 0xC0) = 0;
            }
            al::initLinksActor((al::LiveActor*)newDokan, info, i);
            i++;
            lastDokan->mExitDokan = (Dokan*)newDokan;
            lastDokan = (Dokan*)newDokan;
        } while (i < linkNum);
    }
    lastDokan->mExitDokan = this;
    al::initNerve(this, &sDokanNrvWait, 0);
    if (linkNum > 0) {
        if (!mIsOutOnly) goto LB7;
        Dokan* exitDokan = mExitDokan;
        if (exitDokan == this) goto LAB;
        while (exitDokan->mIsOutOnly) {
            exitDokan = exitDokan->mExitDokan;
            if (exitDokan == this) break;
        }
    }
    if (mIsOutOnly) goto LAB;
LB7:;
    isSynced = al::trySyncStageSwitchAppear(this);
    if (!isSynced) return;
    al::setNerve(this, &sDokanNrvAppear);
    al::onDrawClipping(this);
    return;
LAB:;
    al::setNerve(this, &sDokanNrvAppear);
    al::onDrawClipping(this);
    makeActorDead();
}

