#include "Library/Nerve/FileSelectMenuNrvSelectFile.hpp"

#include "Layout/FileSelectMenu.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void FileSelectMenuNrvSelectFile::execute(al::NerveKeeper* a1)
{
    ((FileSelectMenu*)a1->mHost)->exeSelectFile();
}
