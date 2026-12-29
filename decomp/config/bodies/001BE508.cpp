void al::ExecutorActorModelDraw::createDrawers()
{
    nw::ut::ResDictionary* b54;
    s32 b4c[10];
    const char* r5;
    s32 otherMaterial;
    s32 meshNum;
    s32 groupNum;
    s32 materialAnim;
    s32 memberTarget;
    s32 v54;
    s32 v55;
    const char* p5;
    s32 animFlag;
    bool v62;
    bool v64;
    bool v65;
    bool v66;
    bool v67;
    bool v68;
    bool v69;
    bool v70;
    bool v71;
    bool v72;
    bool v73;
    s32 material;
    s64 q1;
    s32 materialGroupNum = al::calcMaterialGroupIndices(mResModel, &mMeshNum, &mGroupIndices);
    mGroupNum = materialGroupNum;
    mGroups = (al::MaterialDrawGroup**)operator new[](materialGroupNum << 2);
    s32 groupIndex = 0;
    s32 v4 = groupIndex;
    s32 meshIndex = groupIndex;
    if (mResModel->mMeshNum > 0) {
        do {
            if (groupIndex <= mGroupIndices[meshIndex]) {
                nw::gfx::ResModel* resModel = mResModel;
                s32 meshesOffset = resModel->mMeshesOffset;
                s32 v6 = (s32)(meshesOffset != 0 ? (u8*)resModel + meshesOffset + 0xB8 : (u8*)(void*)v4);
                s32 v7 = field<s32>(v6, meshIndex * 4);
                nw::gfx::ResMesh* mesh = v7 != 0 ? (nw::gfx::ResMesh*)(v6 + (meshIndex << 2) + v7) : (nw::gfx::ResMesh*)v4;
                s32 materialsOffset = resModel->mMaterialsOffset;
                s32 materialIndex = mesh->mMaterialIndex;
                s32 v8 = (s32)(materialsOffset != 0 ? (u8*)resModel + materialsOffset + 0xC0 : (u8*)(void*)v4);
                if (v8 == 0) {
                    material = 0;
                } else {
                    s32 v10 = v8 + (materialIndex << 4);
                    s32 v11 = field<s32>(v10, 0x28);
                    material = v11 != 0 ? v11 + v10 + 0x28 : v4;
                }
                s32 shapeIndex = mesh->mShapeIndex;
                field<s32>(b4c, 0x4) = (s32)mModel->mMaterialsBegin[materialIndex];
                s32 shapesOffset = resModel->mShapesOffset;
                s32 v12 = (s32)(shapesOffset != 0 ? (u8*)resModel + shapesOffset + 0xC8 : (u8*)(void*)v4) + (shapeIndex << 2);
                s32 shapeOffset = field<s32>(v12, 0x0);
                field<s32>(b4c, 0x14) = shapeOffset != 0 ? shapeOffset + v12 : v4;
                void* p = operator new(0x2C);
                field<s32>(b4c, 0x0) = (s32)p;
                if (p) {
                    s32 v15 = field<s32>(material, 0xC);
                    nw::gfx::ResModel* resModel2 = mResModel;
                    const char* p2 = (const char*)(material + 0xC);
                    const char* materialName = v15 != 0 ? &p2[v15] : (const char*)v4;
                    s32 sameMaterialMeshNum = 0;
                    s32 otherMeshIndex = sameMaterialMeshNum;
                    if (resModel2->mMeshNum > 0) {
                        do {
                            s32 meshesOffset2 = resModel2->mMeshesOffset;
                            s32 materialsOffset2 = resModel2->mMaterialsOffset;
                            s32 v17 = (s32)(meshesOffset2 != 0 ? (u8*)resModel2 + meshesOffset2 + 0xB8 : (u8*)(void*)v4);
                            s32 v18 = field<s32>(v17, otherMeshIndex * 4);
                            s32 otherMaterialIndex = field<s32>(v18 != 0 ? v17 + (otherMeshIndex << 2) + v18 : v4, 0x1C);
                            s32 v20 = (s32)(materialsOffset2 != 0 ? (u8*)resModel2 + materialsOffset2 + 0xC0 : (u8*)(void*)v4);
                            if (v20 == 0) {
                                otherMaterial = 0;
                            } else {
                                s32 v22 = v20 + (otherMaterialIndex << 4);
                                s32 v23 = field<s32>(v22, 0x28);
                                otherMaterial = v23 != 0 ? v22 + v23 + 0x28 : v4;
                            }
                            s32 v24 = field<s32>(otherMaterial, 0xC);
                            q1 = ((s64 (*)(void*, void*))(bool (*)(const char*, const char*))&al::isEqualString)(v24 != 0 ? (void*)(otherMaterial + v24 + 0xC) : NULL, (void*)materialName);
                            bool isSameMaterial = (s32)q1;
                            p2 = (const char*)(s32)(q1 >> 32);
                            meshNum = resModel2->mMeshNum;
                            if (isSameMaterial) sameMaterialMeshNum++;
                            otherMeshIndex++;
                        } while (meshNum > otherMeshIndex);
                    }
                    s32 v26 = field<s32>(material, 0xC);
                    s32 v27 = material + 0xC;
                    nw::gfx::RenderContext* renderContext = mRenderContext;
                    if (v26 != 0) p2 = (const char*)(v26 + v27);
                    r5 = (const char*)b4c;
                    s32 v28 = mModelNum;
                    s32 v29 = sameMaterialMeshNum;
                    if (v26 == 0) p2 = (const char*)v4;
                    al::MaterialDrawGroup* materialDrawGroup = (al::MaterialDrawGroup*)field<s32>(r5, 0x0);
                    new (materialDrawGroup) al::MaterialDrawGroup(p2, (nw::gfx::Material*)field<s32>(r5, 0x4), mesh, (nw::gfx::ResShape*)field<s32>(b4c, 0x14), renderContext, v28, v29);
                    p = materialDrawGroup;
                }
                mGroups[groupIndex] = (al::MaterialDrawGroup*)p;
                groupIndex++;
            }
            meshIndex++;
        } while (mResModel->mMeshNum > meshIndex);
    }
    s32 k = 0;
    if (mGroupNum - 1 > 0) {
        do {
            groupNum = mGroupNum;
            r5 = (const char*)(k + 1);
            while (groupNum > (s32)r5) {
                al::MaterialDrawGroup** groups = mGroups;
                bool isDrawnAfter = nw::gfx::isMeshDrawnAfter(groups[k]->mMesh, groups[(s32)r5]->mMesh, mResModel, mModel);
                if (isDrawnAfter) {
                    al::MaterialDrawGroup** groups2 = mGroups;
                    al::MaterialDrawGroup* groups22 = groups2[k];
                    groups2[k] = groups2[(s32)r5];
                    mGroups[(s32)r5] = groups22;
                    for (s32 m = 0; mMeshNum > m; m++) {
                        s32* groupIndices = mGroupIndices;
                        s32 groupIndices2 = groupIndices[m];
                        if (groupIndices2 == k) {
                            groupIndices[m] = (s32)r5;
                        } else if ((u32)groupIndices2 == (u32)(s32)r5) {
                            groupIndices[m] = k;
                        }
                    }
                }
                groupNum = mGroupNum;
                r5 = &r5[1];
            }
            k++;
        } while (groupNum - 1 > k);
    }
    nw::gfx::AnimGroup* materialAnimGroup = mModel->mMaterialAnimGroup;
    s32 animIndex = 0;
    for (;;) {
        field<s32>(b4c, 0x8) = animIndex;
        nw::gfx::ResGraphicsFile* resFile = *mResFile;
        s32 v34 = field<s32>(b4c, 0x8);
        if (field<s32>(resFile, 0x6C) <= v34) break;
        s32 v35 = field<s32>(resFile, 0x70);
        s32 v36 = (s32)(v35 != 0 ? (u8*)resFile + v35 + 0x70 : (u8*)(void*)v4);
        if (v36 == 0) {
            materialAnim = 0;
        } else {
            s32 v38 = v36 + (v34 << 4);
            s32 v39 = field<s32>(v38, 0x28);
            materialAnim = v39 != 0 ? v39 + v38 + 0x28 : v4;
        }
        s32 memberNum = field<s32>(materialAnim, 0x18);
        for (s32 n = 0; n < memberNum; n++) {
            s32 v41 = field<s32>(materialAnim, 0x1C);
            s32 animMember = v41 != 0 ? materialAnim + v41 + 0x1C : v4;
            if (animMember != 0) {
                s32 v43 = animMember + (n << 4);
                s32 v44 = field<s32>(v43, 0x28);
                animMember = v44 == 0 ? v4 : v43 + v44 + 0x28;
            }
            s32 v45 = field<s32>(animMember, 0x4);
            s32 v46 = animMember + 4;
            if (v45 != 0) r5 = (const char*)(v45 + v46);
            nw::anim::ResAnimGroup* resAnimGroup = materialAnimGroup->mResAnimGroup;
            if (v45 == 0) r5 = (const char*)v4;
            s32 membersOffset = resAnimGroup->mMembersOffset;
            s32 memberDict = (s32)(membersOffset != 0 ? (u8*)resAnimGroup + membersOffset + 0x14 : (u8*)(void*)v4);
            nw::ut::ResDictionaryNode* resDictionaryNode = (nw::ut::ResDictionaryNode*)memberDict;
            s32 v48 = 0;
            if ((u32)(s32)resDictionaryNode != (u32)v48) {
                resDictionaryNode = (nw::ut::ResDictionaryNode*)r5;
                v48 = 0;
            }
            b54 = (nw::ut::ResDictionary*)memberDict;
            if ((u32)(s32)resDictionaryNode != (u32)v48) {
                nw::ut::ResDictionaryNode* resDictionaryNode2 = nw::ut::findDictionaryNode(&b54, r5, strlen(r5));
                resDictionaryNode = resDictionaryNode2;
                v48 = 0;
                if ((u32)(s32)resDictionaryNode != (u32)v48) {
                    s32 v52 = field<s32>(resDictionaryNode2, 0xC);
                    resDictionaryNode = (nw::ut::ResDictionaryNode*)v52;
                    v48 = 0;
                    memberTarget = (s32)((u32)(s32)resDictionaryNode == (u32)v48 ? (u8*)(void*)v4 : (u8*)resDictionaryNode2 + v52 + 0xC);
                    goto LFA;
                }
            }
            memberTarget = 0;
        LFA:;
            s32 v53 = memberTarget;
            if (v53 != 0) {
                switch (field<s32>(v53, 0x10)) {
                case 1:
                    v54 = field<s32>(memberTarget, 0x1C);
                    v55 = memberTarget + 0x1C;
                    if (v54 != 0) goto L11E;
                    break;
                case 2:
                    v54 = field<s32>(memberTarget, 0x1C);
                    v55 = memberTarget + 0x1C;
                    if (v54 != 0) goto L11E;
                    break;
                case 3:
                    v54 = field<s32>(memberTarget, 0x1C);
                    v55 = memberTarget + 0x1C;
                    if (v54 != 0) goto L11E;
                    break;
                case 4:
                    v54 = field<s32>(memberTarget, 0x1C);
                    v55 = memberTarget + 0x1C;
                    if (v54 != 0) goto L11E;
                    break;
                case 5:
                    v54 = field<s32>(memberTarget, 0x1C);
                    v55 = memberTarget + 0x1C;
                    if (v54 != 0) goto L11E;
                    break;
                case 0: default:
                    p5 = "Unknown";
                    goto L123;
                }
                p5 = (const char*)v4;
                goto L123;
            L11E:;
                p5 = (const char*)(v54 + v55);
            L123:;
                s32 targetGroupIndex = 0;
                if (mGroupNum > 0) {
                    for (;;) {
                        bool isTargetGroup = al::isEqualString(p5, mGroups[targetGroupIndex]->mMaterialName);
                        if (isTargetGroup) break;
                        targetGroupIndex++;
                        if (mGroupNum <= targetGroupIndex) goto L136;
                    }
                    r5 = (const char*)mGroups[targetGroupIndex];
                    goto L138;
                }
            L136:;
                r5 = (const char*)*mGroups;
            L138:;
                s32 v59 = field<s32>(memberTarget, 0x4);
                s32 v60 = memberTarget + 4;
                if (v59 != 0) p5 = (const char*)(v59 + v60);
                s32 memberType = field<s32>(memberTarget, 0x10);
                if (v59 == 0) p5 = NULL;
                switch (memberType) {
                case 1:
                    v62 = al::isEqualSubString(p5, "Constant0");
                    if (v62) {
                        animFlag = 0x30;
                        goto L192;
                    }
                    v64 = al::isEqualSubString(p5, "Constant1");
                    if (v64) {
                        animFlag = 0x50;
                        goto L192;
                    }
                    v65 = al::isEqualSubString(p5, "Constant2");
                    if (v65) {
                        animFlag = 0x90;
                        goto L192;
                    }
                    v66 = al::isEqualSubString(p5, "Constant3");
                    if (v66) {
                        animFlag = 0x110;
                        goto L192;
                    }
                    v67 = al::isEqualSubString(p5, "Constant4");
                    if (v67) {
                        animFlag = 0x210;
                        goto L192;
                    }
                    v68 = al::isEqualSubString(p5, "Constant5");
                    if (v68) {
                        animFlag = 0x410;
                        goto L192;
                    }
                    v69 = al::isEqualSubString(p5, "Emission");
                    if (v69) {
                        animFlag = 0x810;
                        goto L192;
                    }
                    v70 = al::isEqualSubString(p5, "Ambient");
                    if (v70) {
                        animFlag = 0x1010;
                        goto L192;
                    }
                    v71 = al::isEqualSubString(p5, "Diffuse");
                    if (v71) {
                        animFlag = 0x2010;
                        goto L192;
                    }
                    v72 = al::isEqualSubString(p5, "Specular0");
                    if (v72) {
                        animFlag = 0x4010;
                        goto L192;
                    }
                    v73 = al::isEqualSubString(p5, "Specular1");
                    if (v73) {
                        animFlag = 0x8010;
                        goto L192;
                    }
                    break;
                case 2:
                    animFlag = 4;
                    goto L192;
                case 3:
                    animFlag = 2;
                    goto L192;
                case 4:
                    animFlag = 8;
                    goto L192;
                case 5:
                    animFlag = 1;
                    goto L192;
                case 0: default:
                    break;
                }
                animFlag = 0;
            L192:;
                field<s32>(r5, 0x18) = field<s32>(r5, 0x18) | animFlag;
                field<s32>(r5, 0x14) = animFlag | field<s32>(r5, 0x14);
            }
        }
        animIndex = field<s32>(b4c, 0x8) + 1;
    }
}
