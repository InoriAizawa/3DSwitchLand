// Shows a foot print of the model that belongs to the ground's material and hides the oldest when there are too many.
void FootPrintController::put(const sead::Vector3f& offset)
{
    sead::Quatf slopeQuat;
    sead::Vector3f arrowTmp;
    sead::Vector3f printPosTmp;
    sead::Vector3f frontOffsetTmp;
    sead::Vector3f upPosTmp;
    sead::Vector3f downDir;
    sead::Vector3f sidePosTmp;
    sead::Vector3f upOffsetTmp;
    sead::Vector3f sidePos;
    sead::Vector3f upPos;
    sead::Vector3f frontOffset;
    sead::Vector3f printPos;
    sead::Matrix34f printMtx;
    sead::Vector3f upOffset;
    sead::Vector3f arrow;
    sead::Vector3f upDir;
    sead::Matrix34f slopeMtx;
    sead::Vector3f sideOffset;
    sead::Vector3f sideOffsetTmp;
    sead::Vector3f frontDir;
    sead::Matrix34f actorMtx;
    sead::Vector3f sideDir;
    void* oldestPrint;
    al::calcSideDir(&sideDir, mActor);
    al::calcUpDir(&upDir, mActor);
    al::calcFrontDir(&frontDir, mActor);
    sead::Vector3f* actorTrans = &al::getTrans(mActor);
    sideOffsetTmp.setMul(sideDir, offset.x);
    f32 sideOffsetY = sideOffsetTmp.y;
    f32 sideOffsetZ = sideOffsetTmp.z;
    sideOffset.x = sideOffsetTmp.x;
    sideOffset.y = sideOffsetY;
    sideOffset.z = sideOffsetZ;
    sidePosTmp.setAdd(*actorTrans, sideOffset);
    f32 sidePosY = sidePosTmp.y;
    f32 sidePosZ = sidePosTmp.z;
    sidePos.x = sidePosTmp.x;
    sidePos.y = sidePosY;
    sidePos.z = sidePosZ;
    upOffsetTmp.setMul(upDir, offset.y + 5.0f);
    upOffset = upOffsetTmp;
    upPosTmp.setAdd(sidePos, upOffset);
    upPos = upPosTmp;
    frontOffsetTmp.setMul(frontDir, offset.z);
    f32 frontOffsetY = frontOffsetTmp.y;
    f32 frontOffsetZ = frontOffsetTmp.z;
    frontOffset.x = frontOffsetTmp.x;
    frontOffset.y = frontOffsetY;
    frontOffset.z = frontOffsetZ;
    printPosTmp.setAdd(upPos, frontOffset);
    f32 printPosY = printPosTmp.y;
    f32 printPosZ = printPosTmp.z;
    printPos.x = printPosTmp.x;
    printPos.y = printPosY;
    printPos.z = printPosZ;
    al::Triangle triangle;
    f32 downZ = -upDir.z;
    f32 downY = -upDir.y;
    downDir.x = -upDir.x;
    downDir.y = downY;
    downDir.z = downZ;
    arrowTmp.setMul(downDir, 100.0f);
    f32 arrowY = arrowTmp.y;
    f32 arrowZ = arrowTmp.z;
    arrow.x = arrowTmp.x;
    arrow.y = arrowY;
    arrow.z = arrowZ;
    bool isHit = al::getFirstPolyOnArrow(&arrowTmp, &triangle, printPos, arrow, NULL, NULL);
    if (isHit) {
        makeIdentity(&actorMtx);
        actorMtx.m[0][0] = sideDir.x;
        actorMtx.m[1][0] = sideDir.y;
        actorMtx.m[2][0] = sideDir.z;
        actorMtx.m[0][1] = upDir.x;
        actorMtx.m[1][1] = upDir.y;
        actorMtx.m[2][1] = upDir.z;
        actorMtx.m[0][2] = frontDir.x;
        actorMtx.m[1][2] = frontDir.y;
        actorMtx.m[2][2] = frontDir.z;
        bool isRotated = makeVectorRotation(&slopeQuat, &upDir, &triangle.getNormal(0));
        if (!isRotated) {
            makeIdentity(&slopeMtx);
        } else {
            makeRotation(&slopeMtx, &slopeQuat);
        }
        al::multMtx(&printMtx, slopeMtx, actorMtx);
        s32 isFollowPos = al::isInAreaObj("FootPrintFollowPosArea", printPos);
        s32 modelListNodeOffset = mModelListNodeOffset;
        s32 modelNode = (s32)((u8*)mModelList.mNext + -modelListNodeOffset);
        while (modelNode != (s32)((u8*)this + -mModelListNodeOffset + 0x14)) {
            s32 nextInfoNode = field<s32>(modelNode, 0x4);
            s32 infoNodeOffset = field<s32>(modelNode, 0xC);
            for (;;) {
                s32 printInfo = nextInfoNode - infoNodeOffset;
                if (printInfo == modelNode - field<s32>(modelNode, 0xC)) break;
                const char* floorMaterialName = rp::getFloorMaterialName(triangle);
                bool isSameMaterial = al::isEqualString(floorMaterialName, (const char*)field<s32>(printInfo, 0x0));
                if (isSameMaterial) {
                    al::updatePoseMtx((al::LiveActor*)field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4), &printMtx);
                    al::setTrans((al::LiveActor*)field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4), printPos);
                    field<s32>(field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4), 0x60) = (s32)(isFollowPos != 0 ? triangle.mCollisionParts : NULL);
                    s32 printModel = field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4);
                    vcall<void>(printModel, 0xC);
                    sead::PtrArrayImpl* shownPrints = mShownPrints;
                    s32 shownPrint = field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4);
                    s32 ptrNum = shownPrints->mPtrNum;
                    if (ptrNum < shownPrints->mPtrNumMax) {
                        shownPrints->mPtrs[ptrNum] = (void*)shownPrint;
                        shownPrints->mPtrNum++;
                    }
                    const char* animType = (const char*)field<s32>(printInfo, 0x4);
                    if (animType) {
                        bool isMcl = al::isEqualString("Mcl", animType);
                        if (!isMcl) {
                            bool isMtp = al::isEqualString("Mtp", (const char*)field<s32>(printInfo, 0x4));
                            if (!isMtp) {
                                bool isMts = al::isEqualString("Mts", (const char*)field<s32>(printInfo, 0x4));
                                if (!isMts) {
                                    bool isSkl = al::isEqualString("Skl", (const char*)field<s32>(printInfo, 0x4));
                                    if (!isSkl) {
                                        bool isVis = al::isEqualString("Vis", (const char*)field<s32>(printInfo, 0x4));
                                        if (isVis) al::startVisAnim((al::LiveActor*)field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4), (const char*)field<s32>(printInfo, 0x8));
                                    } else {
                                        al::startSklAnim((al::LiveActor*)field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4), (const char*)field<s32>(printInfo, 0x8), 0);
                                    }
                                } else {
                                    al::startMtsAnim((al::LiveActor*)field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4), (const char*)field<s32>(printInfo, 0x8));
                                }
                            } else {
                                al::startMtpAnim((al::LiveActor*)field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4), (const char*)field<s32>(printInfo, 0x8));
                            }
                        } else {
                            al::startMclAnim((al::LiveActor*)field<s32>(field<s32>(modelNode, 0x18), field<s32>(modelNode, 0x14) * 4), (const char*)field<s32>(printInfo, 0x8));
                        }
                    }
                    s32 nextIndex = field<s32>(modelNode, 0x14) + 1;
                    field<s32>(modelNode, 0x14) = nextIndex;
                    if ((u32)nextIndex >= 16) field<s32>(modelNode, 0x14) = 0;
                    sead::PtrArrayImpl* shownPrints2 = mShownPrints;
                    s32 ptrNum2 = shownPrints2->mPtrNum;
                    if (ptrNum2 >= shownPrints2->mPtrNumMax) {
                        if (ptrNum2 <= 0) {
                            oldestPrint = NULL;
                        } else {
                            void** ptrs = shownPrints2->mPtrs;
                            oldestPrint = *ptrs;
                            moveMemory(ptrs, &ptrs[1], (ptrNum2 << 2) - 4);
                            shownPrints2->mPtrNum--;
                        }
                        vcall<void>(oldestPrint, 0x14);
                    }
                }
                nextInfoNode = field<s32>(printInfo, infoNodeOffset + 0x4);
            }
            modelNode = field<s32>(modelListNodeOffset, modelNode + 0x4) - modelListNodeOffset;
        }
    }
}
