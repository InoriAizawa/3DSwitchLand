#include "Library/Nerve/FileSelectMenuNrvCloseHead.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Library/Layout/SimpleLayoutAppearWaitEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/FileSelectMenuNrvSelectFile.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

void FileSelectMenuNrvCloseHead::execute(al::NerveKeeper* a1)
{
    FileSelectMenu* host = (FileSelectMenu*)a1->mHost;
    s32 v = (s8)host->unk2D;
    (v == 0 || v == 1 ? host->mHeadCopy : host->mHeadDelete)->end();
    host->unk2D = 0xFF;
    al::setNerve((al::LiveActor*)host, &sFileSelectMenuNrvSelectFile);
}
