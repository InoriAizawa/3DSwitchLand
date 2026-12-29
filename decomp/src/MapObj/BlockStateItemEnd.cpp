#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/BlockStateItemNrvEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/BlockStateItem.hpp"
#include "MapObj/BlockStateItemReceiveMsg.hpp"

bool BlockStateItem::isEnd()
{
    return al::isNerve((al::LiveActor*)this, &sBlockStateItemNrvEnd);
}
