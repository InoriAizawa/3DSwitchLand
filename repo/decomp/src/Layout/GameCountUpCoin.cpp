#include "Layout/GameCountUpCoin.hpp"

#include "Library/Layout/LayoutActor.hpp"
#include "Types.hpp"

void GameCountUpCoin::setCount(s32 count)
{
    setCoinNumText(this, "TxtCountUp", count);
}

f32 GameCountUpCoin::getOffsetZ()
{
    return 55.0f;
}
