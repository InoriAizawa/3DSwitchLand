#include "Library/Nerve/ButtonGroupNrvPause.hpp"

#include "Layout/ButtonBase.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Library/Nerve/ButtonGroupNrvActive.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"

void ButtonGroupNrvPause::execute(al::NerveKeeper* a1)
{
    ButtonGroup* host = (ButtonGroup*)a1->mHost;
    ButtonGroupEntry** p = host->mEntries.ptrs();
    while (p != &host->mEntries.ptrs()[host->mEntries.mPtrNum]) {
        ((*p)->mButton)->updateNerve();
        p = &p[1];
    }
}
