#include "Library/Nerve/FileSelectMenuNrvSelectMii.hpp"

#include "Layout/FileSelectMenu.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void FileSelectMenuNrvSelectMii::execute(al::NerveKeeper* a1)
{
    ((FileSelectMenu*)a1->mHost)->exeSelectMii();
}
