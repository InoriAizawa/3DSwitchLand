#include "Library/Nerve/FileSelectMenuNrvConfirm.hpp"

#include "Layout/FileSelectMenu.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void FileSelectMenuNrvConfirm::execute(al::NerveKeeper* a1)
{
    ((FileSelectMenu*)a1->mHost)->exeConfirm();
}
