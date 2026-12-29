#include "Library/Rail/RailPoint.hpp"

#include "Library/Camera/CameraPoseCalc.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Rail/Rail.hpp"
#include "Library/Rail/RailSectionCalc.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::calcRailPointPos(sead::Vector3f* pos, al::LiveActor* actor, s32 pointIndex)
{
    al::Rail* rail = actor->mRailKeeper->mRail;
    al::RailSection* sections = rail->mSections;
    s32 sectionOffset = pointIndex * 3;
    if (rail->mIsClosed || rail->mPointNum - 1 != pointIndex) {
        ((al::RailSection*)((u8*)sections + sectionOffset * 4))->calcStart(pos);
        return;
    }
    ((al::RailSection*)((u8*)sections + sectionOffset * 4 - 0xC))->calcEnd(pos);
}

f32 al::Rail::calcNearestCoord(const sead::Vector3f& position, f32 interval)
{
    s32 nearestLength[2];
    f32 coord;
    s32 nearestSectionIndex = 0;
    f32 nearestCoord = 3.40282347e38f;
    s32 sectionIndex = nearestSectionIndex;
    f32 minDistanceSq = nearestCoord;
    if (mSectionNum <= 0) {
        coord = nearestCoord;
    } else {
        do {
            s32 sectionOffset = sectionIndex * 3;
            f32 sectionLength = ((al::RailSection*)((u8*)mSections + sectionOffset * 4))->getLength();
            f32 distanceSq = ((al::RailSection*)((u8*)mSections + sectionOffset * 4))->calcNearestLength((f32*)nearestLength, position, sectionLength, interval);
            if (distanceSq < minDistanceSq) {
                minDistanceSq = distanceSq;
                nearestCoord = field<f32>(nearestLength, 0x0);
                nearestSectionIndex = sectionIndex;
            }
            sectionIndex++;
        } while (sectionIndex < mSectionNum);
        coord = nearestCoord;
        if (nearestSectionIndex > 0) coord = field<f32>(mSections, nearestSectionIndex * 12 - 0x4) + coord;
    }
    return coord;
}
