void nw::gfx::AnimBinding::evaluate(s32 timing)
{
    nw::anim::ResAnimGroupMemberPtr resAnimGroupMemberPtr2;
    s32 result[17]; // an nw::anim::AnimResult: the table, the flags, then the values
    s32 value;
    s32 b44[2];
    nw::anim::ResAnimGroupMemberPtr resAnimGroupMemberPtr;
    nw::anim::ResAnimGroup* resAnimGroup3;
    s32 membersOffset2;
    s32 v32;
    s32 v35;
    void* blendOperationsBegin2;
    s32 v39;
    nw::anim::ResAnimGroupMember* member2;
    s32 v43;
    for (s32 v = 0; (s32)((u8*)mAnimGroupsEnd + -(s32)mAnimGroupsBegin) >> 2 > v; v++) {
        nw::gfx::AnimGroup* animGroupsBegin = mAnimGroupsBegin[v];
        if (animGroupsBegin && (u8)animGroupsBegin->mResAnimGroup->mEvaluationTiming == timing) {
            for (s32 v2 = 0; mMaxAnimObjectNumPerGroup > v2; v2++) {
                void* animObjectsBegin = mAnimObjectsBegin[v * mMaxAnimObjectNumPerGroup + v2];
                if (animObjectsBegin) {
                    s32 v3 = field<s32>(animObjectsBegin, 0xC);
                    if (v3 == 0) {
                        ((nw::gfx::AnimEvaluator*)animObjectsBegin)->updateCacheIfDirty();
                        s32 v6 = 0;
                        s32 v7 = -1;
                        s32 v8 = v6;
                        s32 v9 = field<s32>(field<s32>(animObjectsBegin, 0x54), 0x18);
                        if (v9 > 0) {
                            do {
                                s32 v10 = field<s32>(field<s32>(animObjectsBegin, 0x24), v8 * 4);
                                if (v10 != sNotFoundIndex) {
                                    void* targetFilter = animGroupsBegin->mTargetFilter;
                                    if (targetFilter) {
                                        s32 targetIndicesBegin = animGroupsBegin->mTargetIndicesBegin[v10];
                                        if (v7 != targetIndicesBegin) {
                                            v6 = ((s32 (*)(s32, s32))targetFilter)((s32)animGroupsBegin, targetIndicesBegin) ^ 1;
                                            v7 = targetIndicesBegin;
                                        }
                                        if ((s8)v6 != 0) goto LAF;
                                    }
                                    nw::anim::ResAnimGroup* resAnimGroup = animGroupsBegin->mResAnimGroup;
                                    s32 membersOffset = resAnimGroup->mMembersOffset;
                                    s32 v12 = (s32)(membersOffset == 0 ? NULL : (u8*)resAnimGroup + membersOffset + 0x14);
                                    if (v12 != 0) {
                                        s32 v13 = v12 + (v10 << 4);
                                        s32 v14 = field<s32>(v13, 0x28);
                                        v12 = v14 == 0 ? 0 : v13 + v14 + 0x28;
                                    }
                                    resAnimGroupMemberPtr.mMember = (nw::anim::ResAnimGroupMember*)v12;
                                    field<s32>(b44, 0x4) = (s32)(field<s32>(v12, 0x10) == 3 && field<s32>(v12, 0x14) == 0 ? b44 : animGroupsBegin->mTargetsBegin[v10]);
                                    s32 v15 = (s32)(membersOffset == 0 ? NULL : (u8*)resAnimGroup + membersOffset + 0x14);
                                    if (v15 != 0) {
                                        s32 v16 = v15 + (v10 << 4);
                                        s32 v17 = field<s32>(v16, 0x28);
                                        v15 = v17 == 0 ? 0 : v16 + v17 + 0x28;
                                    }
                                    void* blendOperationsBegin = animGroupsBegin->mBlendOperationsBegin[field<s32>(v15, 0xC)];
                                    if (!blendOperationsBegin) {
                                        value = vcall<s32>(animObjectsBegin, 0x18, field<s32>(b44, 0x4), v10);
                                    } else {
                                        field<s32>(result, 0x4) = 0;
                                        field<s32>(result, 0x0) = (s32)data_003D9100;
                                        s32 v19 = vcall<s32>(animObjectsBegin, 0x18, (s32)result, v10);
                                        value = v19;
                                        if (v19 != 0) vcall<void>(blendOperationsBegin, 0x14, field<s32>(b44, 0x4), value);
                                    }
                                    nw::anim::ResAnimGroupMember* member = resAnimGroupMemberPtr.mMember;
                                    s32 v23 = member->mObjectType != cAnimObjectType_TransformNode || member->mMemberType != 0 ? 0 : 1;
                                    if (v23 == 0 && value != 0) nw::gfx::setAnimValue(&resAnimGroupMemberPtr, animGroupsBegin->mTargetObjectsBegin[v10], (void*)field<s32>(b44, 0x4));
                                }
                            LAF:;
                                v8++;
                            } while (v8 < v9);
                        }
                    } else if (v3 != 1) {
                        vcall<void>(animObjectsBegin, 0x20);
                        nw::anim::ResAnimGroup* resAnimGroup2 = animGroupsBegin->mResAnimGroup;
                        if ((s32)(resAnimGroup2->mFlags & 1) == 0) {
                            s32 memberNum = resAnimGroup2->mMemberNum;
                            s32 v28 = 0;
                            s32 v29 = -1;
                            s32 v30 = v28;
                            if (memberNum > 0) {
                                do {
                                    void* targetFilter2 = animGroupsBegin->mTargetFilter;
                                    if (targetFilter2) {
                                        s32 targetIndicesBegin2 = animGroupsBegin->mTargetIndicesBegin[v30];
                                        if (v29 != targetIndicesBegin2) {
                                            v28 = ((s32 (*)(s32, s32))targetFilter2)((s32)animGroupsBegin, targetIndicesBegin2) ^ 1;
                                            v29 = targetIndicesBegin2;
                                        }
                                        if ((s8)v28 != 0) goto L16B;
                                    }
                                    resAnimGroup3 = animGroupsBegin->mResAnimGroup;
                                    membersOffset2 = resAnimGroup3->mMembersOffset;
                                    v32 = (s32)(membersOffset2 == 0 ? NULL : (u8*)resAnimGroup3 + membersOffset2 + 0x14);
                                    if (v32 != 0) {
                                        s32 v33 = v32 + (v30 << 4);
                                        s32 v34 = field<s32>(v33, 0x28);
                                        v32 = v34 == 0 ? 0 : v33 + v34 + 0x28;
                                    }
                                    resAnimGroupMemberPtr2.mMember = (nw::anim::ResAnimGroupMember*)v32;
                                    field<s32>(b44, 0x4) = (s32)(field<s32>(v32, 0x10) == 3 && field<s32>(v32, 0x14) == 0 ? b44 : animGroupsBegin->mTargetsBegin[v30]);
                                    v35 = (s32)(membersOffset2 == 0 ? NULL : (u8*)resAnimGroup3 + membersOffset2 + 0x14);
                                    if (v35 != 0) {
                                        s32 v36 = v35 + (v30 << 4);
                                        s32 v37 = field<s32>(v36, 0x28);
                                        v35 = v37 == 0 ? 0 : v36 + v37 + 0x28;
                                    }
                                    blendOperationsBegin2 = animGroupsBegin->mBlendOperationsBegin[field<s32>(v35, 0xC)];
                                    if (!blendOperationsBegin2) {
                                        v39 = vcall<s32>(animObjectsBegin, 0x18, field<s32>(b44, 0x4), v30);
                                    } else {
                                        field<s32>(result, 0x4) = 0;
                                        field<s32>(result, 0x0) = (s32)data_003D9100;
                                        v39 = vcall<s32>(animObjectsBegin, 0x18, (s32)result, v30);
                                        if (v39 != 0) vcall<void>(blendOperationsBegin2, 0x14, field<s32>(b44, 0x4), v39);
                                    }
                                    member2 = resAnimGroupMemberPtr2.mMember;
                                    v43 = member2->mObjectType != cAnimObjectType_TransformNode || member2->mMemberType != 0 ? 0 : 1;
                                    if (v43 == 0 && v39 != 0) nw::gfx::setAnimValue(&resAnimGroupMemberPtr2, animGroupsBegin->mTargetObjectsBegin[v30], (void*)field<s32>(b44, 0x4));
                                L16B:;
                                    v30++;
                                } while (v30 < memberNum);
                            }
                        } else {
                            s32 memberNum2 = resAnimGroup2->mMemberNum;
                            for (s32 i = 0; i < memberNum2; i++) {
                                void* targetFilter3 = animGroupsBegin->mTargetFilter;
                                if (!targetFilter3 || ((s32 (*)(s32, s32))targetFilter3)((s32)animGroupsBegin, animGroupsBegin->mTargetIndicesBegin[i]) != 0) vcall<void>(animObjectsBegin, 0x18, (s32)animGroupsBegin->mTargetsBegin[i], i);
                            }
                        }
                    } else {
                        if (field<s32>(animObjectsBegin, 0x64) != field<s32>(animObjectsBegin, 0x68) && field<u8>(animObjectsBegin, 0x58) != 0) {
                            if (field<s32>(animObjectsBegin, 0x54) != 0) {
                                for (s32 j = 0; field<s32>(field<s32>(field<s32>(animObjectsBegin, 0x8), 0x8), 0x10) > j; j++) {
                                    s32 v48 = field<s32>(field<s32>(animObjectsBegin, 0x14), j * 4);
                                    if (v48 != sNotFoundIndex) vcall<void>(animObjectsBegin, 0x18, field<s32>(animObjectsBegin, 0x64) + (v48 << 6), j);
                                }
                            }
                            field<u8>(animObjectsBegin, 0x58) = 0;
                        }
                        s32 v51 = field<s32>(field<s32>(animObjectsBegin, 0x54), 0x18);
                        for (s32 k = 0; k < v51; k++) {
                            s32 v52 = field<s32>(field<s32>(animObjectsBegin, 0x24), k * 4);
                            if (v52 != sNotFoundIndex) {
                                void* targetFilter4 = animGroupsBegin->mTargetFilter;
                                if (!targetFilter4 || ((s32 (*)(s32, s32))targetFilter4)((s32)animGroupsBegin, animGroupsBegin->mTargetIndicesBegin[v52]) != 0) ((nw::gfx::TransformAnimEvaluator*)animObjectsBegin)->evaluateToTarget((nw::gfx::CalculatedTransform*)animGroupsBegin->mTargetsBegin[v52], v52);
                            }
                        }
                    }
                }
            }
        }
    }
}
