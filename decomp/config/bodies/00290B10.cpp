al::Resource* al::ResourceSystem::createResource(const sead::SafeString& name, al::ResourceCategory* category)
{
    sead::Heap* previousHeap = category->mHeap ? sHeapMgr->setCurrentHeap(category->mHeap) : (sead::Heap*)1; // 1: nothing to put back
    al::Resource* resource = new al::Resource(name);
    sead::StrTreeMap* map = &category->unk90;
    if (map->mNodeNum >= map->mMaxNodeNum) {
        sead::StrTreeMapNode* existingNode = map->findNode_(map->mRoot, name);
        void** value = existingNode ? &existingNode->mValue : NULL;
        if (value) *value = resource;
    } else {
        sead::StrTreeMapNode* node = map->mFreeNodes;
        if (node) {
            map->mFreeNodes = (sead::StrTreeMapNode*)node->unk0;
            node->mLeft = NULL;
            new (&node->mKey) sead::SafeString(&cEmptyString[0]);
            node->mRight = NULL;
            node->mColor = cTreeMapNodeColor_Red;
            node->unk0 = (S_001072F0__0*)data_003D94B0;
            node->mMap = map;
            node->mValue = resource;
            sead::BufferedSafeString key((char*)node->mKeyBuffer, 0x81);
            key.copy(name);
            node->mKey.mStringTop = key.mStringTop;
        }
        map->mNodeNum++;
        map->mRoot = map->insert(map->mRoot, node);
        map->mRoot->mColor = cTreeMapNodeColor_Black;
    }
    al::ByamlIter graphicsInfo;
    if (mCategoryTable) {
        for (s32 i = 0; i < mCategoryTable->getSize(); i++) {
            al::ByamlIter categoryIter;
            if (!mCategoryTable->tryGetIterByIndex(&categoryIter, i)) continue;
            al::ByamlIter infoList;
            if (!categoryIter.tryGetIterByKey(&infoList, "GraphicsInfo")) continue;
            for (s32 j = 0; j < infoList.getSize(); j++) {
                infoList.tryGetIterByIndex(&graphicsInfo, j);
                const char* archiveName = NULL;
                graphicsInfo.tryGetStringByKey(&archiveName, "Arc");
                if (al::isEqualString(name, sead::SafeString(archiveName))) {
                    resource->setGraphicsInfo(graphicsInfo);
                    goto found;
                }
            }
        }
    }
found:
    if ((s32)previousHeap != 1) sHeapMgr->setCurrentHeap(previousHeap);
    return resource;
}
