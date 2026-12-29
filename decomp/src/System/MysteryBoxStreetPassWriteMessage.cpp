#include "System/MysteryBoxStreetPassWriteMessage.hpp"

#include "Library/Cfl/CflDataSource.hpp"
#include "Library/Cfl/CflResult.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Sead/Stream.hpp"
#include "Library/Sead/sead__RamWriteStream.hpp"
#include "Raw.hpp"
#include "Save/CourseListStageCourse.hpp"
#include "Save/CurrentFileMii.hpp"
#include "Save/GameDataFileKinopioHouse.hpp"
#include "Save/GameDataFileRead.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/Heap.hpp"
#include "System/StreetPassSendMessage.hpp"
#include "Types.hpp"

bool MysteryBoxStreetPass::writeMessage(MysteryBoxData* box)
{
    s32 b48[8];
    s32 v19;
    s32 v = getMiiPackSize(1);
    s32 v2 = v + (getStageCourseNum() << 1) + 5 & ~3;
    new (b48) sead::RamWriteStream(mBuffer, v2, 0);
    cfl::WrappedPack* wrappedPack = mWrappedPack;
    if (cfl::wrap(wrappedPack, 0, cCflDataSource_StoreDataOfficial, getCurrentFileMii(), 0) != cCflResult_Success) {
        field<s32>(b48, 0x0) = (s32)data_003D9C0C;
        field<s32>(b48, 0x0) = (s32)data_003D95CC;
        ((sead::Stream*)b48)->flush();
        return false;
    }
    s8 v5 = box->mStageType;
    s32 v7 = calcStarNum();
    s32 v9 = isAssistBlockUnused();
    ((sead::Stream*)b48)->writeMemBlock(wrappedPack, getMiiPackSize(1));
    if (v9 != 0) v7 = (s8)(v7 | 128);
    ((sead::Stream*)b48)->writeS8(v5);
    ((sead::Stream*)b48)->writeS8((s8)v7);
    getStageBestTimes((u16*)(field<s32>(b48, 0x14) + field<s32>(b48, 0x1C)));
    ((sead::Stream*)b48)->skip(getStageCourseNum() << 1);
    if (sendStreetPassMessage(mBuffer, v2) == 0) {
        v19 = 1;
    } else {
        v19 = 0;
    }
    field<s32>(b48, 0x0) = (s32)data_003D9C0C;
    field<s32>(b48, 0x0) = (s32)data_003D95CC;
    ((sead::Stream*)b48)->flush();
    return v19;
}
