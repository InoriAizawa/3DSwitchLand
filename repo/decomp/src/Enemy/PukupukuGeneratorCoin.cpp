#include "Enemy/PooSpanner.hpp"
#include "Enemy/PukupukuGenerator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "System/PhotoDatabase.hpp"

void PukupukuGenerator::appearCoin(al::LiveActor* actor)
{
    if (mCoinNum < 3) {
        rp::appearCountUpCoinAbove(this, al::getTrans(actor));
        mCoinNum++;
    }
}
