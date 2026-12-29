#include "Boss/Koopa.hpp"
#include "Boss/KoopaParts2.hpp"
#include "Library/LiveActor/LiveActor.hpp"

al::LiveActor* Koopa::getTrueFormLeafModel()
{
    return mParts->mTrueFormLeafModel;
}

al::LiveActor* Koopa::getTrueFormModel()
{
    return mParts->mTrueFormModel;
}
