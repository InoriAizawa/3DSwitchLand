#include "Library/Cfl/CflShape.hpp"
#include "Library/Nerve/KoopaDoorLastNrvEnd.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/KoopaDoorLast.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"

bool KoopaDoorLast::isEntered()
{
    return al::isNerve(this, &sKoopaDoorLastNrvEnd);
}
