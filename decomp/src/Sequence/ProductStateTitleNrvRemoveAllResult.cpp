#include "Sequence/ProductStateTitleNrvRemoveAllResult.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Sequence/ProductStateTitle.hpp"

void ProductStateTitleNrvRemoveAllResult::execute(al::NerveKeeper* a1)
{
    ((ProductStateTitle*)a1->mHost)->exeRemoveAllFile();
}
