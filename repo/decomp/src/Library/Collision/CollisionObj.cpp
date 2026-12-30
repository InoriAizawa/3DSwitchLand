#include "Library/Collision/CollisionObj.hpp"

#include "Enemy/BombHei.hpp"
#include "Enemy/HitSensor.hpp"
#include "Library/Collision/CollisionDirector.hpp"
#include "Library/Collision/CollisionStrikeSphere.hpp"
#include "Library/Collision/JMapData.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Collision/KCollisionServerPrism.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Math/MatrixIdentity.hpp"
#include "Library/Math/ParallelDirection.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Resource/ResourceGraphicsSetup.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/NarcArchiveRes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

al::CollisionObj::CollisionObj(al::LiveActor* parent, const al::ActorInitInfo& info, const char* collisionName, al::HitSensor* sensor, sead::Matrix34f* syncMtx)
    : al::LiveActor(al::getResourceName(al::getModelResource(parent)))
{
    al::initActorPoseTRSV(this);
    al::initActorCollisionWithResource(this, al::getModelResource(parent), collisionName, sensor, syncMtx, NULL);
    al::registerExecutorCollisionObj(this, info);
}

void al::CollisionParts::invalidate()
{
    if (!mIsValid) return;
    mIsValid = false;
    mIsJustValidated = false;
    al::CollisionPartsKeeperBase* collisionPartsKeeperBase = al::getCollisionPartsKeeper();
    collisionPartsKeeperBase->disconnectToCollisionPartsList(this);
}

void al::CollisionParts::initParts(const sead::Matrix34f& mtx)
{
    sead::Vector3f vector2;
    sead::Matrix34f matrix;
    sead::Vector3f vector;
    if (field<u8>(this, 0x142) != 0 || field<u8>(this, 0x143) != 0) {
        copyMatrix(&matrix, (sead::Matrix34f*)&mtx);
        makeEqualScale(&matrix);
        resetAllMtxPrivate(matrix);
        vector2.x = 1.0f;
        vector2.y = 1.0f;
        vector2.z = 1.0f;
        al::calcMtxScale(&vector2, mBaseMtx);
        f32 x16 = (vector2.x + vector2.y + vector2.z) * 0.33333334f;
        mBaseScale = x16;
        mBoundingRadius = mCollisionServer->mFarthestVertexDistance * x16;
    }
    vector.x = 1.0f;
    vector.y = 1.0f;
    vector.z = 1.0f;
    al::calcMtxScale(&vector, mBaseMtx);
    mCollisionServer->calcFarthestVertexDistance();
    f32 x24 = (vector.x + vector.y + vector.z) * 0.33333334f;
    mBaseScale = x24;
    mBoundingRadius = mCollisionServer->mFarthestVertexDistance * x24;
}

al::CollisionParts::CollisionParts(void* kcl, void* attributes)
{
    f32 y;
    mListNode.mPrev = NULL;
    mListNode.mNext = NULL;
    mListData = this;
    mList = NULL;
    mSyncMtx = NULL;
    mInvMtxScale.x = 1.0f;
    mInvMtxScale.y = 1.0f;
    mInvMtxScale.z = 1.0f;
    mInvScale = 1.0f;
    mInvScaleReciprocal = 1.0f;
    mCollisionServer = NULL;
    mPriority = -1;
    mConnectedSensor = NULL;
    mSpecialPurpose = NULL;
    mBaseMtxScale.x = 1.0f;
    mBaseMtxScale.y = 1.0f;
    mBaseMtxScale.z = 1.0f;
    mFramesSinceMoved = 0;
    mBoundingRadius = -1.0f;
    mBaseScale = 1.0f;
    mIsValid = true;
    mIsJustValidated = false;
    field<u8>(this, 0x142) = 1;
    field<u8>(this, 0x143) = 0;
    mEqualScaleType = 0;
    al::KCollisionServer* p = new al::KCollisionServer();
    mCollisionServer = p;
    (p)->initKCollisionServer(kcl, attributes);
    makeIdentity(&mPrevBaseMtx);
    makeIdentity(&mBaseMtx);
    makeIdentity(&mNextBaseMtx);
    makeIdentity(&mPrevBaseInvMtx);
    makeIdentity(&mBaseInvMtx);
    al::calcMtxScale(&mInvMtxScale, mBaseInvMtx);
    y = mInvMtxScale.y;
    mInvScale = (mInvMtxScale.x + y + mInvMtxScale.z) * 0.33333334f;
    mInvScaleReciprocal = 3.0f / (mInvMtxScale.x + y + mInvMtxScale.z);
}

// Also turns off the triangles that are too thin or broken; says whether all have attributes.
bool al::KCollisionServer::calcFarthestVertexDistance()
{
    sead::Vector3f vertex;
    sead::Vector3f edgeNormal1;
    sead::Vector3f edgeNormal2;
    sead::Vector3f edgeNormal3;
    s32 i = 0;
    s32 isAllAttribute = 1;
    al::KCPrismHeader* header = mHeader;
    f32 maxSquaredDistance = 0.0f;
    s32 prismNum = (s32)&header->mBlocks[(s32)header->mPrisms * -1 - 16] >> 4;
    if (prismNum != 0) {
        f32 x2 = maxSquaredDistance;
        do {
            al::KCPrismData* prism = &mHeader->mPrisms[i + 1];
            JMapInfo* attributeInfo = mAttributeInfo;
            u16 attributeIndex = prism->mAttributeIndex;
            if (attributeInfo && attributeIndex >= 0) {
                JMapData* data = attributeInfo->mData;
                if (data) data = (JMapData*)data->mEntryNum;
                if ((s32)data > attributeIndex) goto L21;
            }
            isAllAttribute = 0;
        L21:;
            u16 edgeNormal1Index = prism->mEdgeNormal1Index;
            edgeNormal1 = mHeader->mNormals[edgeNormal1Index];
            u16 edgeNormal2Index = prism->mEdgeNormal2Index;
            edgeNormal2 = mHeader->mNormals[edgeNormal2Index];
            u16 edgeNormal3Index = prism->mEdgeNormal3Index;
            edgeNormal3 = mHeader->mNormals[edgeNormal3Index];
            bool v3 = al::isParallelDirection(edgeNormal1, edgeNormal2, 0.01f);
            if (!v3 && !al::isParallelDirection(edgeNormal1, edgeNormal3, 0.01f) && !al::isParallelDirection(edgeNormal2, edgeNormal3, 0.01f)) {
                bool isBroken = isBrokenPrism(prism);
                if (!isBroken) {
                    s32 j = 0;
                    do {
                        getPosition(&vertex, prism, j);
                        f32 x10 = vertex.x;
                        f32 y = vertex.y;
                        f32 z = vertex.z;
                        j++;
                        f32 squaredDistance = x10 * x10 + y * y + z * z;
                        if (maxSquaredDistance < squaredDistance) maxSquaredDistance = squaredDistance;
                    } while (j < 3);
                } else {
                    f32 height = prism->mHeight;
                    s32 v6 = 0x7F800000 - (bits(height) & 0x7FFFFFFF);
                    if (!(height > x2)) height = -height;
                    prism->mHeight = v6 < 0 ? x2 : -height;
                }
            } else {
                f32 height2 = prism->mHeight;
                if (!(height2 > x2)) height2 = -height2;
                prism->mHeight = -height2;
            }
            i++;
        } while ((u32)i < (u32)prismNum);
    }
    mFarthestVertexDistance = __builtin_sqrtf(maxSquaredDistance);
    return isAllAttribute;
}

void al::KCollisionServer::initKCollisionServer(void* a1, void* a2)
{
    mHeader = (al::KCPrismHeader*)a1;
    s32 v = field<s32>(a1, 0x0);
    if ((v & ~0xFF) == 0) {
        field<s32>(a1, 0x0) = (s32)((u8*)a1 + v);
        al::KCPrismHeader* header = mHeader;
        header->mNormals = (sead::Vector3f*)((u8*)header->mNormals + (s32)header);
        al::KCPrismHeader* header2 = mHeader;
        header2->mPrisms = (al::KCPrismData*)((u8*)header2->mPrisms + (s32)header2);
        al::KCPrismHeader* header3 = mHeader;
        header3->mBlocks = (u8*)((u8*)header3->mBlocks + (s32)header3);
    }
    if (!a2) return;
    mAttributeInfo->attach(a2);
}

al::KCollisionServer::KCollisionServer()
{
    mHeader = NULL;
    mAttributeInfo = new JMapInfo();
    mFarthestVertexDistance = 1.0f;
}

void al::initActorCollisionWithArchiveName(al::LiveActor* actor, const sead::SafeString& archiveName, const sead::SafeString& collisionName, al::HitSensor* sensor, sead::Matrix34f* syncMtx)
{
    al::initActorCollisionWithResource(actor, al::findOrCreateResource(archiveName), collisionName, sensor, syncMtx, NULL);
}

bool JMapInfo::attach(void* data)
{
    s32 v;
    if (data) {
        mData = (JMapData*)data;
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

JMapInfo::JMapInfo()
{
    mData = NULL;
    mName = "Undifined";
}

void al::registerExecutorCollisionObj(al::LiveActor* actor, const al::ActorInitInfo& info)
{
    al::registerExecutorActor(actor, info.mExecuteDirector, "\203\122\203\212\203\127\203\207\203\223\222\156\214\140\221\225\217\374[Movement]" /* コリジョン地形装飾[Movement] */, "\203\122\203\212\203\127\203\207\203\223\222\156\214\140\221\225\217\374[Movement]" /* コリジョン地形装飾[Movement] */);
}

void al::initActorCollisionWithResource(al::LiveActor* actor, al::Resource* resource, const sead::SafeString& collisionName, al::HitSensor* sensor, sead::Matrix34f* syncMtx, const char* suffix)
{
    const char* specialPurpose;
    s32 priority;
    sead::Matrix34f matrix;
    al::CollisionParts* parts;
    sead::FormatFixedSafeString<256> kclName("%s.kcl", collisionName.cstr());
    sead::FormatFixedSafeString<256> paName("%s.pa", collisionName.cstr());
    if (resource->isExistFile(kclName)) {
        void* p3 = resource->getKcl(collisionName);
        void* p4 = NULL;
        if (resource->isExistFile(paName)) p4 = resource->getPa(collisionName);
        priority = -1;
        specialPurpose = NULL;
        sead::FormatFixedSafeString<64> initFileName("InitCollision");
        if (suffix) initFileName.format("InitCollision_%s", suffix);
        sead::FormatFixedSafeString<64> bymlName("%s.byml", initFileName.cstr());
        if (resource->isExistFile(bymlName.cstr())) {
            al::ByamlIter byamlIter(resource->getByml(initFileName.cstr()));
            byamlIter.tryGetStringByKey(&specialPurpose, "SpecialPurpose");
            byamlIter.tryGetIntByKey(&priority, "Priority");
        }
        f32 specialPurpose2 = flt((s32)specialPurpose);
        f32 priority2 = flt(priority);
        parts = new al::CollisionParts(p3, p4);
        field<u8>(parts, 0x144) = 1;
        field<f32>(parts, 0x124) = specialPurpose2;
        field<f32>(parts, 0x118) = priority2;
        al::makeMtxSRT(&matrix, actor);
        field<s32>(parts, 0x120) = (s32)sensor;
        (parts)->initParts(matrix);
        field<s32>(parts, 0x10) = (s32)syncMtx;
        al::LiveActorKit* liveActorKit = al::getLiveActorKit();
        al::CollisionPartsKeeperBase* partsKeeper = liveActorKit->mCollisionDirector->mPartsKeeper;
        partsKeeper->addCollisionParts(parts);
        (parts)->invalidate();
        actor->mCollisionParts = parts;
    }
}

al::CollisionObj::CollisionObj(al::LiveActor* parent, const al::ActorInitInfo& info, const char* collisionName, sead::Matrix34f* syncMtx)
    : al::LiveActor(al::getResourceName(al::getModelResource(parent)))
{
    al::initActorPoseTRSV(this);
    al::initActorCollisionWithResource(this, al::getModelResource(parent), collisionName, NULL, syncMtx, NULL);
    al::registerExecutorCollisionObj(this, info);
}

al::CollisionObj::CollisionObj(const al::ActorInitInfo& info, const char* archiveName, const char* collisionName, sead::Matrix34f* syncMtx)
    : al::LiveActor(archiveName)
{
    al::initActorPoseTRSV(this);
    al::initActorCollisionWithArchiveName(this, archiveName, collisionName, NULL, syncMtx);
    al::registerExecutorCollisionObj(this, info);
}

// Whether something in it is no number.
bool al::KCollisionServer::isBrokenPrism(al::KCPrismData* prism)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 v;
    if (0x7F800000 - (bits(prism->mHeight) & 0x7FFFFFFF) >= 0) {
        u16 faceNormalIndex = prism->mFaceNormalIndex;
        u16 edgeNormal2Index = prism->mEdgeNormal2Index;
        u16 edgeNormal1Index = prism->mEdgeNormal1Index;
        sead::Vector3f* normals = mHeader->mNormals;
        u16 edgeNormal3Index = prism->mEdgeNormal3Index;
        sead::Vector3f* vector3f = &normals[faceNormalIndex];
        sead::Vector3f* vector3f2 = &normals[edgeNormal1Index];
        sead::Vector3f* vector3f3 = &normals[edgeNormal2Index];
        f32 x = vector3f->x;
        f32 y = vector3f->y;
        f32 z = vector3f->z;
        sead::Vector3f* vector3f4 = &normals[edgeNormal3Index];
        f32 x2 = vector3f2->x;
        f32 y2 = vector3f2->y;
        f32 z2 = vector3f2->z;
        f32 x3 = vector3f3->x;
        f32 y3 = vector3f3->y;
        f32 z3 = vector3f3->z;
        f32 x4 = vector3f4->x;
        f32 y4 = vector3f4->y;
        f32 z4 = vector3f4->z;
        getPosition(&vector3, prism, 0);
        getPosition(&vector2, prism, 1);
        getPosition(&vector, prism, 2);
        if (x == x && y == y && z == z && x2 == x2 && y2 == y2 && z2 == z2 && x3 == x3 && y3 == y3 && z3 == z3 && x4 == x4 && y4 == y4 && z4 == z4) {
            f32 x5 = vector3.x;
            if (x5 == x5) {
                f32 y5 = vector3.y;
                if (y5 == y5) {
                    f32 z5 = vector3.z;
                    if (z5 == z5) {
                        f32 x6 = vector2.x;
                        if (x6 == x6) {
                            f32 y6 = vector2.y;
                            if (y6 == y6) {
                                f32 z6 = vector2.z;
                                if (z6 == z6) {
                                    f32 x7 = vector.x;
                                    if (x7 == x7) {
                                        f32 y7 = vector.y;
                                        if (y7 == y7) {
                                            f32 z7 = vector.z;
                                            if (z7 == z7) {
                                                v = 0;
                                                return v;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    v = 1;
    return v;
}

void* al::Resource::getPa(const sead::SafeString& name)
{
    sead::FormatFixedSafeString<128> string("%s.pa", name.cstr());
    sead::NarcArchiveRes* archive = mArchive;
    return archive->getFileImpl_(string, NULL);
}

void* al::Resource::getKcl(const sead::SafeString& name)
{
    sead::FormatFixedSafeString<128> string("%s.kcl", name.cstr());
    sead::NarcArchiveRes* archive = mArchive;
    return archive->getFileImpl_(string, NULL);
}
