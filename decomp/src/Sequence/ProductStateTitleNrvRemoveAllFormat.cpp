#include "Sequence/ProductStateTitleNrvRemoveAllFormat.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Sequence/ProductStateTitle.hpp"

void ProductStateTitleNrvRemoveAllFormat::execute(al::NerveKeeper* a1)
{
    ((ProductStateTitle*)a1->mHost)->exeRemoveAllFile();
}
