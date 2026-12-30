#include "Library/Collision/KCollisionServerBlock.hpp"

#include "Library/Collision/CollisionObj.hpp"
#include "Library/Collision/KCollisionServerPrism.hpp"
#include "Library/Sead/Vector3u.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The corner with this index (0 to 2): only the first is in the file.
void al::KCollisionServer::getPosition(sead::Vector3f* position, al::KCPrismData* prism, s32 index)
{
    f32 y;
    f32 z;
    f32 x;
    f32 lastZ;
    if (index == 0) {
        u16 positionIndex = prism->mPositionIndex;
        sead::Vector3f* corner = &mHeader->mPositions[positionIndex];
        y = corner->y;
        z = corner->z;
        position->x = corner->x;
        position->y = y;
        position->z = z;
        return;
    }
    if (index == 1) {
        u16 positionIndex1 = prism->mPositionIndex;
        al::KCPrismHeader* header = mHeader;
        u16 edgeNormal2Index = prism->mEdgeNormal2Index;
        u16 faceNormalIndex = prism->mFaceNormalIndex;
        sead::Vector3f* normals = header->mNormals;
        sead::Vector3f* edgeNormal2 = &normals[edgeNormal2Index];
        sead::Vector3f* faceNormal1 = &normals[faceNormalIndex];
        f32 z2 = edgeNormal2->z;
        f32 y2 = faceNormal1->y;
        x = edgeNormal2->x;
        f32 z3 = faceNormal1->z;
        f32 y3 = edgeNormal2->y;
        u16 edgeNormal3Index = prism->mEdgeNormal3Index;
        f32 x2 = faceNormal1->x;
        sead::Vector3f* edgeNormal3 = &normals[edgeNormal3Index];
        f32 crossX = z2 * y2 - y3 * z3;
        f32 crossY = x * z3 - z2 * x2;
        f32 crossZ = y3 * x2 - x * y2;
        sead::Vector3f* corner1 = &header->mPositions[positionIndex1];
        f32 distance1 = prism->mHeight / (crossX * edgeNormal3->x + crossY * edgeNormal3->y + crossZ * edgeNormal3->z);
        position->x = corner1->x + distance1 * crossX;
        position->y = corner1->y + distance1 * crossY;
        position->z = corner1->z + distance1 * crossZ;
        return;
    }
    if (index == 2) {
        u16 positionIndex3 = prism->mPositionIndex;
        al::KCPrismHeader* header2nd = mHeader;
        u16 faceNormalIndex2 = prism->mFaceNormalIndex;
        u16 edgeNormal1Index = prism->mEdgeNormal1Index;
        sead::Vector3f* normals2 = header2nd->mNormals;
        sead::Vector3f* faceNormal2 = &normals2[faceNormalIndex2];
        sead::Vector3f* edgeNormal1 = &normals2[edgeNormal1Index];
        f32 z4 = faceNormal2->z;
        f32 y4 = edgeNormal1->y;
        f32 x7 = faceNormal2->x;
        f32 z5 = edgeNormal1->z;
        f32 y5 = faceNormal2->y;
        u16 edgeNormal3Index2 = prism->mEdgeNormal3Index;
        f32 x8 = edgeNormal1->x;
        sead::Vector3f* edgeNormal3Of2 = &normals2[edgeNormal3Index2];
        f32 crossX2 = z4 * y4 - y5 * z5;
        sead::Vector3f* corner2 = &header2nd->mPositions[positionIndex3];
        f32 crossY2 = x7 * z5 - z4 * x8;
        f32 crossZ2 = y5 * x8 - x7 * y4;
        f32 distance2 = prism->mHeight / (crossX2 * edgeNormal3Of2->x + crossY2 * edgeNormal3Of2->y + crossZ2 * edgeNormal3Of2->z);
        position->x = corner2->x + distance2 * crossX2;
        position->y = corner2->y + distance2 * crossY2;
        lastZ = corner2->z + distance2 * crossZ2;
    } else {
        lastZ = 0.0f;
        position->x = lastZ;
        position->y = lastZ;
    }
    position->z = lastZ;
}

u16* al::KCollisionServer::searchBlock(s32* blockShift, const sead::Vector3u& position)
{
    s32 entry;
    al::KCPrismHeader* header = mHeader;
    u32 y = position.y;
    u32 z = position.z;
    u32 x = position.x;
    s32 areaShiftZ = header->mAreaShiftZ;
    s32 firstShift = header->mBlockShift;
    s32 areaShiftY = header->mAreaShiftY;
    u8* blocks = header->mBlocks;
    *blockShift = firstShift;
    al::KCPrismHeader* header2 = mHeader;
    s32 offset = header2->mAreaShiftZ == -1 && header2->mAreaShiftY == -1 ? 0 : (lsl(lsr(z, firstShift), areaShiftZ) | lsl(lsr(y, firstShift), areaShiftY) | lsr(x, firstShift)) << 2;
    for (;;) {
        entry = field<s32>(blocks, offset);
        if (entry < 0) break;
        blocks = &blocks[entry];
        s32 shift = *blockShift - 1;
        *blockShift = shift;
        offset = (lsr(position.x, shift) & 1 | ((u32)(lsr(position.z, shift) << 0x1F) >> 0x1D | (lsr(position.y, shift) & 1) << 1)) << 2;
    }
    return (u16*)&blocks[(entry & 0x7FFFFFFF)];
}
