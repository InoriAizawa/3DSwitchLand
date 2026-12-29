#include "Library/Collision/KCollisionServerPrism.hpp"

#include "Library/Collision/CollisionObj.hpp"
#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Sead/Vector3u.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::getPrismAttributes(JMapInfoIter* out, al::KCollisionServer* server, al::KCPrismData* prism)
{
    JMapInfo* attributeInfo = server->mAttributeInfo;
    out->mIndex = prism->mAttributeIndex;
    out->mInfo = attributeInfo;
}

sead::Vector3f& al::KCollisionServer::getFaceNormal(al::KCPrismData* prism)
{
    u16 faceNormalIndex = prism->mFaceNormalIndex;
    return mHeader->mNormals[faceNormalIndex];
}

sead::Vector3f& al::KCollisionServer::getEdgeNormal1(al::KCPrismData* prism)
{
    u16 edgeNormal1Index = prism->mEdgeNormal1Index;
    return mHeader->mNormals[edgeNormal1Index];
}

sead::Vector3f& al::KCollisionServer::getEdgeNormal2(al::KCPrismData* prism)
{
    u16 edgeNormal2Index = prism->mEdgeNormal2Index;
    return mHeader->mNormals[edgeNormal2Index];
}

sead::Vector3f& al::KCollisionServer::getEdgeNormal3(al::KCPrismData* prism)
{
    u16 edgeNormal3Index = prism->mEdgeNormal3Index;
    return mHeader->mNormals[edgeNormal3Index];
}

bool al::KCollisionServer::calcBlockArea(sead::Vector3u* min, sead::Vector3u* max, const sead::Vector3f& minPosition, const sead::Vector3f& maxPosition)
{
    min->x = toInt(minPosition.x - mHeader->mAreaMin.x);
    min->y = toInt(minPosition.y - mHeader->mAreaMin.y);
    min->z = toInt(minPosition.z - mHeader->mAreaMin.z);
    max->x = toInt(maxPosition.x - mHeader->mAreaMin.x);
    max->y = toInt(maxPosition.y - mHeader->mAreaMin.y);
    max->z = toInt(maxPosition.z - mHeader->mAreaMin.z);
    if ((s32)min->x < 0) min->x = 0;
    if ((s32)min->y < 0) min->y = 0;
    if ((s32)min->z < 0) min->z = 0;
    s32 maxX = ~mHeader->mAreaMaskX;
    if (maxX < (s32)max->x) max->x = maxX;
    s32 maxY = ~mHeader->mAreaMaskY;
    if (maxY < (s32)max->y) max->y = maxY;
    s32 maxZ = ~mHeader->mAreaMaskZ;
    if (maxZ < (s32)max->z) max->z = maxZ;
    return (s32)max->x >= (s32)min->x && (s32)max->y >= (s32)min->y && (s32)min->z <= (s32)max->z ? 1 : 0;
}
