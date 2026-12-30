void al::AreaObjDirector::placeAreaObjs(const al::ByamlIter& placementInfos)
{
    const char* b50[6];
    const char* name;
    s32 middleIndex;
    al::AreaObjGroup* creatorEntryNum = (al::AreaObjGroup*)((al::ByamlIter&)placementInfos).getSize();
    al::AreaObjGroup* areaObjGroup = creatorEntryNum;
    s32 i = 0;
    if ((s32)creatorEntryNum > 0) {
        do {
            al::ByamlIter byamlIter;
            placementInfos.tryGetIterByIndex(&byamlIter, i);
            b50[0] = NULL;
            creatorEntryNum = (al::AreaObjGroup*)byamlIter.tryGetStringByKey((const char**)b50, "name");
            if (creatorEntryNum) {
                creatorEntryNum = (al::AreaObjGroup*)mCreatorEntryNum;
                s32 v5 = (s32)b50[0];
                s32 j = 0;
                if ((s32)creatorEntryNum > 0) {
                    for (;;) {
                        name = mCreatorEntries[j].mName;
                        if (name && al::isEqualStringPtr(name, (const char*)v5)) break;
                        creatorEntryNum = (al::AreaObjGroup*)mCreatorEntryNum;
                        j++;
                        if ((s32)creatorEntryNum <= j) goto L4A;
                    }
                    al::AreaObjCreatorEntry* creatorEntries = mCreatorEntries;
                    s32 creatorOffset = (j << 3) + 4;
                    creatorEntryNum = (al::AreaObjGroup*)((u8*)creatorEntries + creatorOffset);
                    if ((s32)((u8*)creatorEntries + creatorOffset) != 0) {
                        al::AreaObj* areaObj = (al::AreaObj*)((s32 (*)(s32))creatorEntryNum->mName)((s32)b50[0]);
                        areaObj->init(byamlIter);
                        s32 lowIndex = 0;
                        b50[4] = b50[0];
                        s32 groupNum = mGroupNum;
                        if (groupNum > 0) {
                            for (;;) {
                                middleIndex = (s32)(lowIndex + groupNum + ((u32)(lowIndex + groupNum) >> 0x1F)) >> 1;
                                s32 order = strcmp(b50[4], mGroups[middleIndex]->mName);
                                if (order > 0) {
                                    lowIndex = middleIndex + 1;
                                } else {
                                    if (order >= 0) break;
                                    groupNum = middleIndex;
                                    if (order == 0) break;
                                }
                                if (groupNum <= lowIndex) goto L47;
                            }
                            creatorEntryNum = mGroups[middleIndex];
                            goto L48;
                        }
                    L47:;
                        creatorEntryNum = NULL;
                    L48:;
                        creatorEntryNum->registerAreaObj(areaObj);
                    }
                }
            }
        L4A:;
            i++;
        } while ((s32)areaObjGroup > i);
    }
}
