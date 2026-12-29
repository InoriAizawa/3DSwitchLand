#include "Library/Nerve/FileSelectMenuNrvDecideNewFile.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/ButtonLuigiParts.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Controller/PadTriggerDirection.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/FileSelectMenuNrvDelay.hpp"
#include "Library/Nerve/FileSelectMenuNrvMessageWindow.hpp"
#include "Library/Nerve/FileSelectMenuNrvSelectMiiNewFile.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

// The Mii that stands for the console's owner.
s32 cfl::getMyMiiIndex()
{
    s32 v2;
    cfl::Database* sCflDatabase2 = sCflDatabase;
    if (sCflDatabase2) {
        s32 isReady = 0;
        v2 = cfl::isSuspended(1);
        if (v2 == 0) {
            v2 = cfl::isSuspended(0);
            if (v2 == 0) isReady = 1;
        }
        s32 v5 = isReady;
        s32 v6 = 0;
        if (v5 != v6) {
            v2 = (u8)sCflDatabase2->mFlags;
            v5 = v2;
            v6 = 0x64;
        }
        if ((u32)v5 < (u32)v6) return v2;
    }
    v2 = 0;
    return v2;
}

bool cfl::isOfficialDataAvailable(s32 index)
{
    s32 v = 0;
    if ((u32)index < 0x64 && cfl::getOfficialData(index, true)) v = 1;
    return v;
}

// The place of the owner's Mii in the console's Mii list, or -1.
s32 tryGetMyMiiIndex()
{
    s32 result;
    s32 index = cfl::getMyMiiIndex();
    if (cfl::isOfficialDataAvailable((u16)index)) {
        result = index;
    } else {
        result = -1;
    }
    return result;
}

void FileSelectMenuNrvDecideNewFile::execute(al::NerveKeeper* a1)
{
    FileSelectMenu* host = (FileSelectMenu*)a1->mHost;
    rp::updateButtonGroup(host->mFileButtons);
    rp::updateButtonGroup(host->mInfoButtons);
    if (al::isFirstStep(host)) {
        host->mFileButtons->pause();
        host->setActive(false, false);
    }
    if (!rp::isButtonReleased(host->mFileButtons, host->mFileIndex)) return;
    rp::releaseButton(host->mFileButtons, host->mFileIndex);
    if (tryGetMyMiiIndex() >= 0) {
        host->mNextNerve = &sFileSelectMenuNrvSelectMiiNewFile;
        host->mWaitStep = 1;
        al::setNerve((al::LiveActor*)host, &sFileSelectMenuNrvDelay);
        return;
    }
    host->mNextResultWindow = host->mNoMyMiiWindow;
    host->mNextNerve = &sFileSelectMenuNrvSelectMiiNewFile;
    al::setNerve((al::LiveActor*)host, &sFileSelectMenuNrvMessageWindow);
}
