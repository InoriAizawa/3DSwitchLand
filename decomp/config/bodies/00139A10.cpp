void GeneratorBox::init(const al::ActorInitInfo& info)
{
    f32 shadowScale;
    sead::Vector3f shadowSize;
    sead::Vector3f scaledShadowSize;
    const char* objectName;
    sead::Vector3f vector;
    f32 x;
    f32 y;
    al::initActor(this, info);
    al::initNerve(this, &sGeneratorBoxNrvWait, 0);
    al::tryGetArg0(&mChildNum, info);
    al::tryGetArg1(&mLimitTime, info);
    sead::Vector3f* vector3f = al::getShadowSize(this, "Body");
    f32 x9 = vector3f->x;
    f32 z = vector3f->z;
    shadowSize.y = vector3f->y;
    shadowSize.z = z;
    shadowSize.x = x9;
    if (al::tryGetArg4(&shadowSize.y, info)) al::setShadowSize(this, "Body", shadowSize);
    if (al::tryGetArg5(&shadowScale, info)) {
        vector.setMul(shadowSize, shadowScale * 0.01f);
        y = vector.y;
        f32 z2 = vector.z;
        scaledShadowSize.x = vector.x;
        scaledShadowSize.y = y;
        scaledShadowSize.z = z2;
        al::setShadowSize(this, "Body", scaledShadowSize);
    }
    if ((u32)mChildNum > 0x14) mChildNum = 0x14;
    objectName = NULL;
    if (!al::tryGetObjectName(&objectName, info)) {
        kill();
        return;
    }
    sead::FormatFixedSafeString<64> childName(objectName);
    childName.append("Child");
    s32 isSmall = 1;
    if (!childName.isEqual("GeneratorBoxSmallChild")) isSmall = 0;
    s32 i = 0;
    if (isSmall != 0) mChildInterval = 100.0f;
    s32 childNum = mChildNum;
    if (childNum > 0) {
        do {
            void* p2 = operator new(0x68);
            void* p3 = p2;
            if (p3) {
                new (p3) GeneratorBoxChild("GeneratorBoxChild");
                p2 = p3;
            }
            mChildren[i] = (GeneratorBoxChild*)p2;
            al::ByamlIter byamlIter;
            al::ActorInitInfo shadowSize2;
            shadowSize2.initViewIdHost(&byamlIter, info);
            s32 v26 = (s32)((u8*)this + i * 4);
            ((GeneratorBoxChild*)field<s32>(v26, 0x60))->initChild(shadowSize2, "GeneratorBoxChild");
            i++;
            field<s32>(field<s32>(v26, 0x60), 0x60) = (s32)this;
            childNum = mChildNum;
        } while (childNum > i);
    }
    s32 j = 0;
    if (childNum - 1 > 0) {
        do {
            mChildren[j]->mNextChild = mChildren[j + 1];
            j++;
        } while (mChildNum - 1 > j);
    }
    if (al::isExistRail(info)) {
        initRailKeeper(info);
        al::setSyncRailToNearestPos(this);
    }
    al::setClippingInfo(this, NULL, 200.0f + mChildInterval * (f32)mChildNum);
    updateChildrenPose();
    makeActorAppeared();
}

