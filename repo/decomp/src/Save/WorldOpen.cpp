#include "Save/WorldOpen.hpp"

#include "Layout/FileInfo.hpp"
#include "Library/Area/AreaObjFind.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectPlayerNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/CourseSelectPlayer.hpp"
#include "Scene/CourseSelectPlayerRunDirection.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool isWorldOpen(s32 worldIndex)
{
    s32 courseId[2];
    s32 openCourseId[2];
    bool isOpen;
    GameDataFile* currentFile;
    const char* flag;
    s32 checkWorldIndex = worldIndex == 8 ? 7 : worldIndex;
    field<s32>(courseId, 0x0) = checkWorldIndex;
    field<s32>(courseId, 0x4) = 0;
    s32 worldNumber = ((CourseId*)courseId)->getWorldNumber();
    if (worldNumber == 1) {
        bool isSpecial = ((CourseId*)courseId)->isSpecialWorld();
        if (!isSpecial) {
            isOpen = true;
            return isOpen;
        }
        currentFile = getGameDataHolder()->getCurrentFile();
        flag = "\203\155\201\133\203\175\203\213\203\107\203\223\203\146\203\102\203\223\203\117" /* ノーマルエンディング */;
    } else {
        sead::FormatFixedSafeString<64> flagName;
        field<s32>(openCourseId, 0x0) = checkWorldIndex;
        field<s32>(openCourseId, 0x4) = 0;
        bool isSpecialOpen = ((CourseId*)openCourseId)->isSpecialWorld();
        if (!isSpecialOpen) {
            flagName.format("\203\217\201\133\203\213\203\150%02d\203\111\201\133\203\166\203\223" /* ワールド%02dオープン */, ((CourseId*)openCourseId)->getWorldNumber());
        } else {
            flagName.format("\203\130\203\171\203\126\203\203\203\213\203\217\201\133\203\213\203\150%02d\203\111\201\133\203\166\203\223" /* スペシャルワールド%02dオープン */, ((CourseId*)openCourseId)->getWorldNumber());
        }
        const char* openFlag = flagName.cstr();
        currentFile = getGameDataHolder()->getCurrentFile();
        flag = openFlag;
    }
    isOpen = currentFile->isFlagOn(flag);
    return isOpen;
}

bool al::isPadTriggerA(s32 port)
{
    return al::isPadTrigger(port, 1);
}

bool CourseSelectPlayer::isWait()
{
    return al::isNerve((al::LiveActor*)this, &sCourseSelectPlayerNrvWait);
}
