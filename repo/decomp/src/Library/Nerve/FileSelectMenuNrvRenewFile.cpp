#include "Library/Nerve/FileSelectMenuNrvRenewFile.hpp"

#include "Layout/FileSelectMenu.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void FileSelectMenuNrvRenewFile::execute(al::NerveKeeper* a1)
{
    ((FileSelectMenu*)a1->mHost)->exeRenewFile();
}
