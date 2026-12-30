#include "Library/Nerve/FileSelectMenuNrvDecideCreatedFile.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/FileSelectMenu.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/FileSelectMenuNrvEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneNrvFileSelect.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void FileSelectMenuNrvDecideCreatedFile::execute(al::NerveKeeper* a1)
{
    al::setNerve((al::LiveActor*)(FileSelectMenu*)a1->mHost, &sFileSelectMenuNrvEnd);
}
