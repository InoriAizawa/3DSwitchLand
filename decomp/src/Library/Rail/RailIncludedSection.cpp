#include "Library/Rail/RailIncludedSection.hpp"

#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Rail/Rail.hpp"
#include "Library/Rail/RailSectionCalc.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 al::Rail::getIncludedSectionIndex(f32 coord)
{
    return getIncludedSection(NULL, NULL, coord);
}

s32 al::Rail::getIncludedSection(al::RailSection** section, f32* sectionDistance, f32 coord)
{
    s32 sectionNum = mSectionNum;
    f32 x = field<f32>(mSections, sectionNum * 12 - 0x4);
    if (!mIsClosed) {
        if (coord < 0.0f) {
            coord = 0.0f;
        } else if (coord > x) {
            coord = x;
        }
    } else {
        coord = al::modf(coord, x);
        if (coord < 0.0f) {
            s32 sectionNum2 = mSectionNum;
            coord = field<f32>(mSections, sectionNum2 * 12 - 0x4) + coord;
        }
    }
    s32 sectionNum3 = mSectionNum;
    f32 distance = 0.0f;
    s32 sectionIndex = -1;
    s32 i = 0;
    if (sectionNum3 > 0) {
        al::RailSection* sections = mSections;
        while (!(sections[i].mLengthToEnd >= coord)) {
            i++;
            if (i >= sectionNum3) goto L3D;
        }
        distance = coord;
        if (i > 0) distance = distance - field<f32>(sections, i * 12 - 0x4);
        sectionIndex = i;
    }
L3D:;
    if (section) *section = &mSections[sectionIndex];
    if (sectionDistance) {
        f32 sectionLength = (*section)->getLength();
        f32 x6 = distance;
        if (x6 < 0.0f) {
            x6 = 0.0f;
        } else if (x6 > sectionLength) {
            x6 = sectionLength;
        }
        *sectionDistance = x6;
    }
    return sectionIndex;
}
