#include "Boss/KoopaSwitchPressEnd.hpp"

#include "Boss/Koopa.hpp"
#include "Boss/KoopaCameras.hpp"
#include "Boss/KoopaParts2.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/KoopaSwitchNrvEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/KoopaSwitch.hpp"

bool Koopa::isSwitchPressEnd()
{
    return al::isNerve(mParts->mSwitch, &sKoopaSwitchNrvEnd);
}
