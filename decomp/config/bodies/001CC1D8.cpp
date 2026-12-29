void al::AreaObjDirector::createGroups(const al::ByamlIter& placementInfos)
{
    s32 areaName[3];
    const char* name;
    al::AreaObjGroup* creatorEntryNum = (al::AreaObjGroup*)((al::ByamlIter&)placementInfos).getSize();
    al::AreaObjGroup* areaObjGroup = creatorEntryNum;
    s32 i = 0;
    if ((s32)creatorEntryNum > 0) {
        do {
            al::ByamlIter infoIter;
            placementInfos.tryGetIterByIndex(&infoIter, i);
            field<s32>(areaName, 0x0) = 0;
            creatorEntryNum = (al::AreaObjGroup*)infoIter.tryGetStringByKey((const char**)areaName, "name");
            if (creatorEntryNum) {
                creatorEntryNum = (al::AreaObjGroup*)mCreatorEntryNum;
                s32 v5 = field<s32>(areaName, 0x0);
                s32 j = 0;
                if ((s32)creatorEntryNum > 0) {
                    for (;;) {
                        name = mCreatorEntries[j].mName;
                        if (name && al::isEqualStringPtr(name, (const char*)v5)) break;
                        creatorEntryNum = (al::AreaObjGroup*)mCreatorEntryNum;
                        j++;
                        if ((s32)creatorEntryNum <= j) goto L3F;
                    }
                    al::AreaObjCreatorEntry* creatorEntries = mCreatorEntries;
                    s32 creatorOffset = (j << 3) + 4;
                    creatorEntryNum = (al::AreaObjGroup*)((u8*)creatorEntries + creatorOffset);
                    if ((s32)((u8*)creatorEntries + creatorOffset) != 0) {
                        if (!mGroups[j]) {
                            mGroups[j] = new al::AreaObjGroup((const char*)field<s32>(areaName, 0x0));
                        }
                        creatorEntryNum = mGroups[j];
                        creatorEntryNum->addMaxAreaObjNum();
                    }
                }
            }
        L3F:;
            i++;
        } while ((s32)areaObjGroup > i);
    }
}
