#include "Sequence/ProductStateTitleNrvRemoveAllConfirmFirst.hpp"

#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Sequence/ProductStateTitle.hpp"

void ProductStateTitleNrvRemoveAllConfirmFirst::execute(al::NerveKeeper* a1)
{
    ((ProductStateTitle*)a1->mHost)->exeRemoveAllFile();
}
