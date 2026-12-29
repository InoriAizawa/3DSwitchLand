#include "Sequence/PlaySessionAddCoin.hpp"

#include "Types.hpp"

// True when the hundredth coin makes a 1-Up.
bool PlaySession::addCoin()
{
    s32 isOneUp;
    s32 coinNum = mCoinNum + 1;
    mCoinNum = coinNum;
    if (coinNum > 0x63) {
        mCoinNum = 0;
        isOneUp = 1;
    } else {
        isOneUp = 0;
    }
    return isOneUp;
}
