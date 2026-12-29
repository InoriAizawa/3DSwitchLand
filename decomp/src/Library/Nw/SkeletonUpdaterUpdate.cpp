#include "Library/Nw/SkeletonUpdaterUpdate.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nw/CalculatedTransform.hpp"
#include "Library/Nw/CalculatedTransformWorld.hpp"
#include "Library/Nw/MatrixPose.hpp"
#include "Library/Nw/SkeletalModel.hpp"
#include "Library/Nw/Skeleton.hpp"
#include "Library/Nw/SkeletonUpdater.hpp"
#include "Library/Nw/TransformNode.hpp"
#include "Library/Nw/TransformPose.hpp"
#include "Library/Nw/WorldMatrixUpdater.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::SkeletonUpdater::updateSkeleton(nw::gfx::Skeleton* skeleton, nw::gfx::WorldMatrixUpdater* worldMatrixUpdater)
{
    s32 ba0[2];
    sead::Vector3f vector3;
    s32 b8c[2];
    s32 b84[2];
    sead::Vector3f vector2;
    s32 b70[2];
    s32 b68[2];
    sead::Vector3f vector;
    s32 b54[5];
    nw::gfx::CalculatedTransform* calculatedTransform4;
    nw::gfx::CalculatedTransform* calculatedTransform5;
    nw::gfx::CalculatedTransform* calculatedTransform;
    f32 y;
    f32 z;
    s32 v43;
    nw::gfx::CalculatedTransform* identity24;
    nw::gfx::CalculatedTransform* calculatedTransform9;
    nw::gfx::ResSkeleton* resource = skeleton->mResource;
    field<s32>(b54, 0x10) = (s32)resource;
    field<s32>(b54, 0xC) = (s32)(1 & ~resource->mFlags) != 0 ? 0 : 1;
    nw::gfx::TransformPose* transformPose = skeleton->getLocalTransformPose();
    nw::gfx::TransformPose* transformPose2 = skeleton->getWorldTransformPose();
    s32 i = 0;
    nw::gfx::MatrixPose* worldMatrixPose = skeleton->getWorldMatrixPose();
    sead::Matrix34f* begin = worldMatrixPose->mBegin;
    field<s32>(b54, 0x8) = (s32)worldMatrixPose->mEnd;
    s32 v = (u8)field<s32>(field<s32>(b54, 0x10), 0x24);
    if (v != 1) {
        s32 v2 = field<s32>(b54, 0x8);
        if (v != 0) {
            if ((u32)v2 != (u32)(s32)begin) {
                do {
                    nw::ut::MoveArray* preCalculateCallbacks = skeleton->mPreCalculateCallbacks;
                    void** begin2 = preCalculateCallbacks->mBegin;
                    void** end = preCalculateCallbacks->mEnd;
                    field<s32>(b8c, 0x4) = i;
                    field<s32>(b8c, 0x0) = (s32)skeleton;
                    void** p = begin2;
                    void** p2 = end;
                    while (p != p2) {
                        void* begin22 = *begin2;
                        vcall<void>(begin22, 0x0, field<s32>(b8c, 0x0), field<s32>(b8c, 0x4));
                        begin2 = &begin2[1];
                        p = begin2;
                        p2 = end;
                    }
                    s32 v5 = (s32)(1 & ~transformPose->mBegin[i].mFlags) != 0 ? 0 : 1;
                    if (v5 != 0) {
                        s32 v6 = field<s32>(b54, 0x10);
                        s32 v7 = field<s32>(v6, 0x1C);
                        s32 v8 = v7 == 0 ? 0 : v6 + v7 + 0x1C;
                        if (v8 != 0) {
                            s32 v9 = v8 + (i << 4);
                            s32 v10 = field<s32>(v9, 0x28);
                            v8 = v10 == 0 ? 0 : v9 + v10 + 0x28;
                        }
                        s32 v11 = field<s32>(v8, 0xC);
                        if (v11 != -1) {
                            calculatedTransform = &transformPose2->mBegin[v11];
                        } else {
                            nw::gfx::CalculatedTransform* calculatedTransform2 = (nw::gfx::CalculatedTransform*)field<s32>(b54, 0xC);
                            if (!calculatedTransform2) {
                                calculatedTransform = &skeleton->mModel->mWorldTransform;
                            } else {
                                nw::gfx::CalculatedTransform* identity = calculatedTransform2->getIdentity();
                                calculatedTransform = identity;
                                identity->getIdentity();
                            }
                        }
                        nw::gfx::CalculatedTransform* calculatedTransform3 = &transformPose2->mBegin[i];
                        nw::gfx::calcWorldTransformSoftimage(worldMatrixUpdater, calculatedTransform3, &vector3, &transformPose->mBegin[i], calculatedTransform);
                        f32 x9 = vector3.x;
                        y = vector3.y;
                        z = vector3.z;
                        f32 x10 = 1.0000001e-6f;
                        if (x9 * x9 + y * y + z * z < 1.0000001e-6f) {
                            vector3.x = !(x9 < 0.0f) ? x10 : -1.0000001e-6f;
                            vector3.y = !(y < 0.0f) ? x10 : -1.0000001e-6f;
                            if (z < 0.0f) x10 = -1.0000001e-6f;
                            vector3.z = x10;
                        }
                        calculatedTransform3->mScale = vector3;
                        nn::math::MTX34MultScale(begin, &calculatedTransform3->mMtx, &calculatedTransform3->mScale);
                        s32 v14 = calculatedTransform3->mFlags & ~0x7E0;
                        s32 v15 = (8 & ~v14) != 0 ? 0 : 1;
                        calculatedTransform3->mFlags = v14;
                        if (v15 == 0) {
                            calculatedTransform3->mFlags = v14 & ~0x600;
                            f32 x15 = calculatedTransform3->mScale.x;
                            if (x15 == calculatedTransform3->mScale.y && x15 == calculatedTransform3->mScale.z) {
                                s32 v16 = v14 & ~0x600 | 0x400;
                                calculatedTransform3->mFlags = v16;
                                if (bits(calculatedTransform3->mScale.x) == 0x3F800000) calculatedTransform3->mFlags = v16 | 0x200;
                            }
                        }
                    }
                    nw::ut::MoveArray* postCalculateCallbacks = skeleton->mPostCalculateCallbacks;
                    void** begin3 = postCalculateCallbacks->mBegin;
                    void** end2 = postCalculateCallbacks->mEnd;
                    field<s32>(ba0, 0x4) = i;
                    field<s32>(ba0, 0x0) = (s32)skeleton;
                    while (begin3 != end2) {
                        void* begin32 = *begin3;
                        vcall<void>(begin32, 0x0, field<s32>(ba0, 0x0), field<s32>(ba0, 0x4));
                        begin3 = &begin3[1];
                    }
                    begin = (sead::Matrix34f*)((u8*)begin + 0x30);
                    i++;
                } while ((u32)field<s32>(b54, 0x8) != (u32)(s32)begin);
            }
        } else if ((u32)v2 != (u32)(s32)begin) {
            do {
                nw::ut::MoveArray* preCalculateCallbacks2 = skeleton->mPreCalculateCallbacks;
                void** begin4 = preCalculateCallbacks2->mBegin;
                void** end3 = preCalculateCallbacks2->mEnd;
                field<s32>(b70, 0x4) = i;
                field<s32>(b70, 0x0) = (s32)skeleton;
                void** p3 = begin4;
                void** p4 = end3;
                while (p3 != p4) {
                    void* begin42 = *begin4;
                    vcall<void>(begin42, 0x0, field<s32>(b70, 0x0), field<s32>(b70, 0x4));
                    begin4 = &begin4[1];
                    p3 = begin4;
                    p4 = end3;
                }
                nw::gfx::CalculatedTransform* begin5 = transformPose->mBegin;
                s32 v21 = (s32)(1 & ~begin5[i].mFlags) != 0 ? 0 : 1;
                if (v21 != 0) {
                    s32 v22 = field<s32>(b54, 0x10);
                    s32 v23 = field<s32>(v22, 0x1C);
                    s32 v24 = v23 == 0 ? 0 : v22 + v23 + 0x1C;
                    if (v24 != 0) {
                        s32 v25 = v24 + (i << 4);
                        s32 v26 = field<s32>(v25, 0x28);
                        v24 = v26 == 0 ? 0 : v25 + v26 + 0x28;
                    }
                    s32 v27 = field<s32>(v24, 0xC);
                    if (v27 != -1) {
                        calculatedTransform4 = &begin5[v27];
                        calculatedTransform5 = &transformPose2->mBegin[v27];
                    } else {
                        nw::gfx::CalculatedTransform* calculatedTransform6 = (nw::gfx::CalculatedTransform*)field<s32>(b54, 0xC);
                        if (!calculatedTransform6) {
                            nw::gfx::SkeletalModel* model = skeleton->mModel;
                            calculatedTransform5 = &model->mWorldTransform;
                            calculatedTransform4 = &model->mLocalTransform;
                        } else {
                            nw::gfx::CalculatedTransform* identity13 = calculatedTransform6->getIdentity();
                            calculatedTransform5 = identity13;
                            calculatedTransform4 = identity13->getIdentity();
                        }
                    }
                    nw::gfx::CalculatedTransform* calculatedTransform7 = &transformPose2->mBegin[i];
                    nw::gfx::CalculatedTransform* calculatedTransform8 = &transformPose->mBegin[i];
                    nw::gfx::calcWorldTransformBasic(worldMatrixUpdater, calculatedTransform7, &vector2, calculatedTransform8, calculatedTransform5, calculatedTransform4);
                    f32 x28 = vector2.x;
                    f32 y2 = vector2.y;
                    f32 z2 = vector2.z;
                    f32 x29 = 1.0000001e-6f;
                    if (x28 * x28 + y2 * y2 + z2 * z2 < 1.0000001e-6f) {
                        vector2.x = !(x28 < 0.0f) ? x29 : -1.0000001e-6f;
                        vector2.y = !(y2 < 0.0f) ? x29 : -1.0000001e-6f;
                        if (z2 < 0.0f) x29 = -1.0000001e-6f;
                        vector2.z = x29;
                    }
                    calculatedTransform7->mScale = vector2;
                    nn::math::MTX34MultScale(begin, &calculatedTransform7->mMtx, &calculatedTransform8->mScale);
                    s32 v30 = calculatedTransform7->mFlags & ~0x7E0;
                    s32 v31 = (8 & ~v30) != 0 ? 0 : 1;
                    calculatedTransform7->mFlags = v30;
                    if (v31 == 0) {
                        calculatedTransform7->mFlags = v30 & ~0x600;
                        f32 x34 = calculatedTransform7->mScale.x;
                        if (x34 == calculatedTransform7->mScale.y && x34 == calculatedTransform7->mScale.z) {
                            s32 v32 = v30 & ~0x600 | 0x400;
                            calculatedTransform7->mFlags = v32;
                            if (bits(calculatedTransform7->mScale.x) == 0x3F800000) calculatedTransform7->mFlags = v32 | 0x200;
                        }
                    }
                }
                nw::ut::MoveArray* postCalculateCallbacks2 = skeleton->mPostCalculateCallbacks;
                void** begin6 = postCalculateCallbacks2->mBegin;
                void** end4 = postCalculateCallbacks2->mEnd;
                field<s32>(b84, 0x4) = i;
                field<s32>(b84, 0x0) = (s32)skeleton;
                while (begin6 != end4) {
                    void* begin62 = *begin6;
                    vcall<void>(begin62, 0x0, field<s32>(b84, 0x0), field<s32>(b84, 0x4));
                    begin6 = &begin6[1];
                }
                begin = (sead::Matrix34f*)((u8*)begin + 0x30);
                i++;
            } while ((u32)field<s32>(b54, 0x8) != (u32)(s32)begin);
        }
    } else {
        while ((u32)field<s32>(b54, 0x8) != (u32)(s32)begin) {
            nw::ut::MoveArray* preCalculateCallbacks3 = skeleton->mPreCalculateCallbacks;
            void** begin7 = preCalculateCallbacks3->mBegin;
            void** end5 = preCalculateCallbacks3->mEnd;
            field<s32>(b54, 0x4) = i;
            field<s32>(b54, 0x0) = (s32)skeleton;
            void** p5 = begin7;
            void** p6 = end5;
            while (p5 != p6) {
                void* begin72 = *begin7;
                vcall<void>(begin72, 0x0, field<s32>(b54, 0x0), field<s32>(b54, 0x4));
                begin7 = &begin7[1];
                p5 = begin7;
                p6 = end5;
            }
            nw::gfx::CalculatedTransform* begin8 = transformPose->mBegin;
            s32 v37 = (s32)(1 & ~begin8[i].mFlags) != 0 ? 0 : 1;
            if (v37 != 0) {
                s32 v38 = field<s32>(b54, 0x10);
                s32 v39 = field<s32>(v38, 0x1C);
                s32 v40 = v39 == 0 ? 0 : v38 + v39 + 0x1C;
                if (v40 != 0) {
                    s32 v41 = v40 + (i << 4);
                    s32 v42 = field<s32>(v41, 0x28);
                    if (v42 != 0) {
                        v43 = v42 + v41 + 0x28;
                        goto L4F;
                    }
                }
                v43 = 0;
            L4F:;
                s32 v44 = field<s32>(v43, 0xC);
                if (v44 != -1) {
                    identity24 = &begin8[v44];
                    calculatedTransform9 = &transformPose2->mBegin[v44];
                } else {
                    nw::gfx::CalculatedTransform* calculatedTransform10 = (nw::gfx::CalculatedTransform*)field<s32>(b54, 0xC);
                    if (!calculatedTransform10) {
                        nw::gfx::SkeletalModel* model2 = skeleton->mModel;
                        calculatedTransform9 = &model2->mWorldTransform;
                        identity24 = &model2->mLocalTransform;
                    } else {
                        nw::gfx::CalculatedTransform* identity25 = calculatedTransform10->getIdentity();
                        calculatedTransform9 = identity25;
                        identity24 = identity25->getIdentity();
                    }
                }
                s32 v45 = field<s32>(v43, 0x4) & 32;
                nw::gfx::CalculatedTransform* calculatedTransform11 = &transformPose2->mBegin[i];
                nw::gfx::CalculatedTransform* calculatedTransform12 = &transformPose->mBegin[i];
                nw::gfx::CalculatedTransform* calculatedTransform13 = identity24;
                nw::gfx::CalculatedTransform* calculatedTransform14 = calculatedTransform9;
                if ((s32)((u32)v45 >> 5) == 0) {
                    nw::gfx::calcWorldTransformBasic(worldMatrixUpdater, calculatedTransform11, &vector, calculatedTransform12, calculatedTransform14, calculatedTransform13);
                } else {
                    nw::gfx::calcWorldTransformMaya(worldMatrixUpdater, calculatedTransform11, &vector, calculatedTransform12, calculatedTransform14, calculatedTransform13);
                }
                f32 x51 = vector.x;
                f32 y3 = vector.y;
                f32 z3 = vector.z;
                f32 x52 = 1.0000001e-6f;
                if (x51 * x51 + y3 * y3 + z3 * z3 < 1.0000001e-6f) {
                    vector.x = !(x51 < 0.0f) ? x52 : -1.0000001e-6f;
                    vector.y = !(y3 < 0.0f) ? x52 : -1.0000001e-6f;
                    if (z3 < 0.0f) x52 = -1.0000001e-6f;
                    vector.z = x52;
                }
                calculatedTransform11->mScale = vector;
                nn::math::MTX34MultScale(begin, &calculatedTransform11->mMtx, &calculatedTransform12->mScale);
                s32 v50 = calculatedTransform11->mFlags & ~0x7E0;
                s32 v51 = (8 & ~v50) != 0 ? 0 : 1;
                calculatedTransform11->mFlags = v50;
                if (v51 == 0) {
                    calculatedTransform11->mFlags = v50 & ~0x600;
                    f32 x57 = calculatedTransform11->mScale.x;
                    if (x57 == calculatedTransform11->mScale.y && x57 == calculatedTransform11->mScale.z) {
                        s32 v52 = v50 & ~0x600 | 0x400;
                        calculatedTransform11->mFlags = v52;
                        if (bits(calculatedTransform11->mScale.x) == 0x3F800000) calculatedTransform11->mFlags = v52 | 0x200;
                    }
                }
            }
            nw::ut::MoveArray* postCalculateCallbacks3 = skeleton->mPostCalculateCallbacks;
            void** begin9 = postCalculateCallbacks3->mBegin;
            void** end6 = postCalculateCallbacks3->mEnd;
            field<s32>(b68, 0x4) = i;
            field<s32>(b68, 0x0) = (s32)skeleton;
            while (begin9 != end6) {
                void* begin92 = *begin9;
                vcall<void>(begin92, 0x0, field<s32>(b68, 0x0), field<s32>(b68, 0x4));
                begin9 = &begin9[1];
            }
            begin = (sead::Matrix34f*)((u8*)begin + 0x30);
            i++;
        }
    }
}
