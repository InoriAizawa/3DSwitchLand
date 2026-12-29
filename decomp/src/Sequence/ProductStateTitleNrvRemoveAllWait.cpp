#include "Sequence/ProductStateTitleNrvRemoveAllWait.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Sequence/ProductStateTitle.hpp"

void ProductStateTitleNrvRemoveAllWait::execute(al::NerveKeeper* a1)
{
    ((ProductStateTitle*)a1->mHost)->exeRemoveAllFile();
}
