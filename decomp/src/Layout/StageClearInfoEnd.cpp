#include "Layout/StageClearInfoEnd.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/StageClearInfo.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/StageClearInfoNrvEnd.hpp"

void StageClearInfo::end()
{
    al::setNerve((al::LiveActor*)this, &sStageClearInfoNrvEnd);
}
