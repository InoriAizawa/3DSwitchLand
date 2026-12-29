#include "Sequence/ProductStateTitleNrvRemoveAllConfirmSecond.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Sequence/ProductStateTitle.hpp"

void ProductStateTitleNrvRemoveAllConfirmSecond::execute(al::NerveKeeper* a1)
{
    ((ProductStateTitle*)a1->mHost)->exeRemoveAllFile();
}
