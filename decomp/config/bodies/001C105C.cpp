void al::ShadowKeeper::init(al::LiveActor* actor, const al::ActorInitInfo& info, const al::ByamlIter& iter)
{
    s32 b390;
    sead::Vector3f vector;
    s32 b368[10];
    const char* b340;
    const char* b33c;
    s32 b338[175];
    s32 b7c[1];
    const char* b6c;
    s32 v33;
    sead::Matrix34f* matrix34f2;
    al::ShadowMask* shadowMask;
    al::ShadowMask* shadowMask2;
    al::ShadowMask** shadows2;
    al::ShadowMask** shadows3;
    al::ShadowMask** shadows4;
    al::ShadowMask* r0_84;
    if (!((al::ByamlIter&)iter).isExistKey("DontUseShadow")) {
        al::ByamlIter byamlIter4;
        ((al::ByamlIter&)iter).tryGetIterByKey(&byamlIter4, "Shadows");
        if (!byamlIter4.isValid()) {
            void* p = allocFromHeap(16, NULL, 4);
            if (p) {
                mShadows = (al::ShadowMask**)p;
                mShadowNum = 0;
                mMaxShadowNum = 4;
                mFirstIndex = 0;
            }
            return;
        }
        s32 size = byamlIter4.getSize();
        if (size > 0) {
            void* p2 = allocFromHeap(size << 2, NULL, 4);
            if (p2) {
                mShadows = (al::ShadowMask**)p2;
                mShadowNum = 0;
                mMaxShadowNum = size;
                mFirstIndex = 0;
            }
        }
        for (s32 i = 0; i < size; i++) {
            al::ByamlIter byamlIter5;
            byamlIter4.tryGetIterByIndex(&byamlIter5, i);
            vector.x = 0.0f;
            vector.y = 0.0f;
            vector.z = 0.0f;
            field<f32>(b368, 0x0) = 0.0f;
            field<f32>(b368, 0x4) = 0.0f;
            field<f32>(b368, 0x8) = 0.0f;
            field<f32>(b368, 0xC) = 0.0f;
            field<f32>(b368, 0x10) = 0.0f;
            field<f32>(b368, 0x14) = 0.0f;
            field<f32>(b368, 0x18) = 0.0f;
            field<s32>(b368, 0x20) = 0;
            b338[2] = 128;
            field<s32>(b368, 0x1C) = 0;
            b338[1] = (s32)&b338[3];
            field<s32>(b368, 0x24) = 0;
            b33c = NULL;
            field<u8>(b338, 0x8B) = 0;
            b338[0] = (s32)data_003DA224;
            ((sead::BufferedSafeString*)b338)->copy(sEmptyString);
            b338[0] = (s32)data_003D9CBC;
            b338[36] = (s32)&b338[38];
            b338[37] = 128;
            field<u8>(b338[36], 0x7F) = 0;
            b338[35] = (s32)data_003DA224;
            ((sead::BufferedSafeString*)&b338[35])->copy(sEmptyString);
            b338[35] = (s32)data_003D9CBC;
            b338[70] = (s32)data_003DA510;
            b338[71] = (s32)&b338[73];
            b338[72] = 128;
            field<u8>(b338, 0x1A3) = 0;
            b338[70] = (s32)data_003DA224;
            ((sead::BufferedSafeString*)&b338[70])->copy(sEmptyString);
            b338[70] = (s32)data_003D9CBC;
            b338[105] = (s32)data_003DA510;
            b338[106] = (s32)&b338[108];
            b338[107] = 128;
            field<u8>(b338, 0x22F) = 0;
            b338[105] = (s32)data_003DA224;
            ((sead::BufferedSafeString*)&b338[105])->copy(sEmptyString);
            b338[105] = (s32)data_003D9CBC;
            b338[141] = (s32)&b338[143];
            b338[142] = 128;
            b338[140] = (s32)data_003DA510;
            field<u8>(b338[141], 0x7F) = 0;
            b338[140] = (s32)data_003DA224;
            if ((s32)&b338[140] != (s32)&sEmptyString) {
                field<u8>(b338[141], 0x0) = 0;
                s32 v10 = b338[141];
                vcall<void>((&b338[140]), 0x8);
                s32 v13 = sead::SafeString::calcLength((const char*)b338[141]);
                s32 v14 = sEmptyString.calcLength();
                s32 v15 = b338[142];
                if (v15 <= v14) v14 = v15 - 1;
                if (v14 > 0) {
                    memcpy((void*)v10, (void*)sEmptyString.cstr(), v14);
                    s32 v18 = v14;
                    if (v18 > v13) field<u8>(v10, v18) = 0;
                }
            }
            s32 j = 0;
            b338[140] = (s32)data_003D9CBC;
            field<u8>(b7c, 0x0) = j;
            field<u8>(b7c, 0x1) = j;
            b340 = "\211\145\203\173\203\212\203\205\201\133\203\200" /* 影ボリューム */;
            byamlIter5.tryGetStringByKey(&b340, "ExecCategory");
            byamlIter5.tryGetStringByKey((const char**)((s32)b368 + 0x1C), "Name");
            byamlIter5.tryGetStringByKey((const char**)((s32)b368 + 32), "ActorJointName");
            byamlIter5.tryGetStringByKey((const char**)((s32)b368 + 0x24), "VanishingPointShadowName");
            byamlIter5.tryGetStringByKey(&b33c, "ModelArcName");
            field<u8>(b7c, 0x1) = byamlIter5.isExistKey("UseActorTransRef");
            b6c = "NULL";
            if (!byamlIter5.tryGetStringByKey(&b6c, "TypeName")) {
                b390 = j;
                byamlIter5.tryGetIntByKey(&b390, "Type");
                v33 = b390;
            } else {
                const char* p3 = b6c;
                while (!al::isEqualString(p3, (const char*)data_003EF648[j])) {
                    j++;
                    if (j >= 0xA) {
                        j = 0;
                        break;
                    }
                }
                v33 = j;
            }
            al::ByamlIter byamlIter3;
            al::ByamlIter byamlIter2;
            al::ByamlIter byamlIter;
            if (byamlIter5.tryGetIterByKey(&byamlIter3, "Offset")) {
                byamlIter3.tryGetFloatByKey((f32*)&vector, "X");
                byamlIter3.tryGetFloatByKey(&vector.y, "Y");
                byamlIter3.tryGetFloatByKey(&vector.z, "Z");
            }
            if (byamlIter5.tryGetIterByKey(&byamlIter2, "RotateOffset")) {
                byamlIter2.tryGetFloatByKey((f32*)b368, "X");
                byamlIter2.tryGetFloatByKey((f32*)((s32)b368 + 4), "Y");
                byamlIter2.tryGetFloatByKey((f32*)((s32)b368 + 8), "Z");
            }
            if (byamlIter5.tryGetIterByKey(&byamlIter, "Size")) {
                byamlIter.tryGetFloatByKey((f32*)((s32)b368 + 0xC), "X");
                byamlIter.tryGetFloatByKey((f32*)((s32)b368 + 16), "Y");
                byamlIter.tryGetFloatByKey((f32*)((s32)b368 + 0x14), "Z");
            }
            byamlIter5.tryGetFloatByKey((f32*)((s32)b368 + 0x18), "ShadowOffset");
            sead::Matrix34f* matrix34f = NULL;
            sead::Vector3f* vector3f = (sead::Vector3f*)matrix34f;
            sead::Vector3f* vector3f2 = al::getScalePtr(actor);
            if (field<u8>(b7c, 0x1) == 0) {
                const char* p4 = (const char*)field<s32>(b368, 0x20);
                if (!p4) {
                    if (!actor->getBaseMtx()) goto L29F;
                    matrix34f2 = actor->getBaseMtx();
                } else {
                    matrix34f2 = al::getJointMtxPtr(actor, p4);
                }
                matrix34f = matrix34f2;
                goto L2A2;
            }
        L29F:;
            vector3f = al::getTransPtr(actor);
        L2A2:;
            s32 v63 = v33;
            if (v63 != 1 && v63 != 2) {
                if (v63 == 3) {
                    shadowMask = al::createShadowMaskCone((const char*)field<s32>(b368, 0x1C), info, (sead::Vector3f*)((s32)b368 + 0xC), matrix34f, field<f32>(b368, 0x18), vector3f, vector3f2, &vector, (sead::Vector3f*)b368);
                } else {
                    if (v63 == 4) {
                        shadowMask2 = al::createShadowMaskPyramid((const char*)field<s32>(b368, 0x1C), info, (sead::Vector3f*)((s32)b368 + 0xC), matrix34f, field<f32>(b368, 0x18), vector3f, vector3f2, &vector, (sead::Vector3f*)b368);
                    } else if (v63 == 5) {
                        shadowMask2 = al::createShadowMaskSphere((const char*)field<s32>(b368, 0x1C), info, (sead::Vector3f*)((s32)b368 + 0xC), matrix34f, field<f32>(b368, 0x18), vector3f, vector3f2, &vector, (sead::Vector3f*)b368);
                    } else if (v63 == 6) {
                        shadowMask2 = al::createShadowMaskCylinder((const char*)field<s32>(b368, 0x1C), info, (sead::Vector3f*)((s32)b368 + 0xC), matrix34f, field<f32>(b368, 0x18), vector3f, vector3f2, &vector, (sead::Vector3f*)b368);
                    } else if (v63 == 7) {
                        shadowMask2 = al::createShadowMaskCube((const char*)field<s32>(b368, 0x1C), info, matrix34f, vector3f, field<f32>(b368, 0xC), field<f32>(b368, 0x14), field<f32>(b368, 0x10), field<f32>(b368, 0x18), vector3f2, &vector, (sead::Vector3f*)b368);
                    } else if (v63 == 8) {
                        shadowMask2 = al::createShadowMaskBlock((const char*)field<s32>(b368, 0x1C), info, (sead::Vector3f*)((s32)b368 + 0xC), matrix34f, field<f32>(b368, 0x18), vector3f, vector3f2, &vector, (sead::Vector3f*)b368);
                    } else {
                        if (v63 != 9) goto L323;
                        shadowMask2 = al::createShadowMaskModel((const char*)field<s32>(b368, 0x1C), info, b33c, (sead::Vector3f*)((s32)b368 + 0xC), field<f32>(b368, 0x18), matrix34f, vector3f, vector3f2, &vector, (sead::Vector3f*)b368);
                    }
                    shadowMask = shadowMask2;
                }
                if (shadowMask) {
                    field<s32>(shadowMask, 0x74) = field<s32>(b368, 0x24);
                    vcall<void>(shadowMask, 0x60, (s32)&info, (s32)b340);
                    s32 shadowNum = mShadowNum;
                    s32 maxShadowNum = mMaxShadowNum;
                    if (maxShadowNum > shadowNum) {
                        mShadowNum = shadowNum + 1;
                        s32 v73 = shadowNum + mFirstIndex;
                        al::ShadowMask** shadows = mShadows;
                        if (maxShadowNum <= v73) v73 -= maxShadowNum;
                        shadows[v73] = shadowMask;
                    }
                }
            }
        L323:;
        }
        s32 shadowNum2 = mShadowNum;
        for (s32 k = 0; k < shadowNum2; k++) {
            s32 shadowNum3 = mShadowNum;
            if ((u32)shadowNum3 <= (u32)k) {
                shadows2 = mShadows;
            } else {
                s32 maxShadowNum2 = mMaxShadowNum;
                s32 v74 = mFirstIndex + k;
                if (maxShadowNum2 <= v74) v74 -= maxShadowNum2;
                shadows2 = &mShadows[v74];
            }
            al::ShadowMask* shadows22 = *shadows2;
            const char* p5 = (const char*)field<s32>(shadows22, 0x74);
            if (p5) {
                s32 m = 0;
                if (shadowNum3 > 0) {
                    for (;;) {
                        if ((u32)mShadowNum <= (u32)m) {
                            shadows3 = mShadows;
                        } else {
                            s32 maxShadowNum3 = mMaxShadowNum;
                            s32 v75 = mFirstIndex + m;
                            if (maxShadowNum3 <= v75) v75 -= maxShadowNum3;
                            shadows3 = &mShadows[v75];
                        }
                        if (al::isEqualString((*shadows3)->mShadowName, p5)) break;
                        m++;
                        if (m >= shadowNum3) goto L39A;
                    }
                    if ((u32)mShadowNum <= (u32)m) {
                        shadows4 = mShadows;
                    } else {
                        s32 maxShadowNum4 = mMaxShadowNum;
                        al::ShadowMask** shadows5 = mShadows;
                        s32 v77 = mFirstIndex + m;
                        if (maxShadowNum4 <= v77) v77 -= maxShadowNum4;
                        shadows4 = &shadows5[v77];
                    }
                    r0_84 = *shadows4;
                    goto L39B;
                }
            L39A:;
                r0_84 = NULL;
            L39B:;
                field<s32>(shadows22, 0x78) = (s32)r0_84;
            }
        }
    }
}
