#include "Library/Rail/Rail.hpp"

#include "Library/Effect/EffectEmitEmitter.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Rail/RailPointByaml.hpp"
#include "Library/Rail/RailSectionCalc.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);

void al::Rail::init(const al::ByamlIter& iter)
{
    const char* closedType;
    sead::Vector3f end;
    sead::Vector3f start;
    sead::Vector3f startHandle;
    sead::Vector3f endHandle;
    mIsClosed = false;
    ((al::ByamlIter&)iter).tryGetStringByKey(&closedType, "closed");
    mIsClosed = al::isEqualString(closedType, "OPEN") ^ 1;
    al::ByamlIter pointsIter;
    ((al::ByamlIter&)iter).tryGetIterByKey(&pointsIter, "Points");
    s32 size = pointsIter.getSize();
    mPointNum = size;
    if (size > 0) {
        mPointIters = (al::ByamlIter**)operator new[](size << 2);
        for (s32 i = 0; mPointNum > i; i++) {
            al::ByamlIter* pointIter = new al::ByamlIter();
            mPointIters[i] = pointIter;
            pointsIter.tryGetIterByIndex(pointIter, i);
        }
        s32 sectionNum = !mIsClosed ? mPointNum - 1 : mPointNum;
        mSectionNum = sectionNum;
        void* sections = operator new[](sectionNum * 0xC);
        if (sections) constructArray(sections, (void*)&construct<al::RailSection>, 0xC, sectionNum);
        mSections = (al::RailSection*)sections;
        f32 lengthToEnd = 0.0f;
        s32 j = 0;
        if (mSectionNum > 0) {
            do {
                al::ByamlIter startIter;
                al::ByamlIter endIter;
                pointsIter.tryGetIterByIndex(&startIter, j);
                pointsIter.tryGetIterByIndex(&endIter, (j + 1) % mPointNum);
                start = *&sead::Vector3f::zero;
                startHandle = *&sead::Vector3f::zero;
                endHandle = *&sead::Vector3f::zero;
                end = *&sead::Vector3f::zero;
                al::tryGetRailPointTrans(&start, startIter);
                al::tryGetRailPointHandleNext(&startHandle, startIter);
                al::tryGetRailPointHandlePrev(&endHandle, endIter);
                al::tryGetRailPointTrans(&end, endIter);
                s32 sectionOffset = j * 3;
                ((al::RailSection*)((u8*)mSections + sectionOffset * 4))->set(start, startHandle, endHandle, end);
                lengthToEnd = ((al::RailSection*)((u8*)mSections + sectionOffset * 4))->getLength() + lengthToEnd;
                j++;
                field<f32>(mSections, sectionOffset * 4 + 0x8) = lengthToEnd;
            } while (mSectionNum > j);
        }
    }
}

al::Rail::Rail()
{
    mPointIters = NULL;
    mSections = NULL;
    mSectionNum = 0;
    mPointNum = 0;
    mIsClosed = false;
}
