#include "Layout/FileSelectMenu.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/FileSelectMenuNrvDecideCreatedFile.hpp"
#include "Library/Nerve/FileSelectMenuNrvDecideFile.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

bool FileSelectMenu::isFileDecideTiming()
{
    s32 isTiming;
    if (mFileIndex != -1 && (al::isNerve((al::LiveActor*)this, &sFileSelectMenuNrvDecideFile) || al::isNerve((al::LiveActor*)this, &sFileSelectMenuNrvDecideCreatedFile)) && al::isFirstStep(this)) {
        isTiming = 1;
    } else {
        isTiming = 0;
    }
    return isTiming;
}
