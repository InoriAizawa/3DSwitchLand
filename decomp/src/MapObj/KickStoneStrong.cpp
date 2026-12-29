#include "MapObj/KickStoneStrong.hpp"

#include "MapObj/KickStone.hpp"
#include "Raw.hpp"
#include "Types.hpp"

KickStoneStrong::KickStoneStrong(const char* name)
    : KickStone(name)
{

}

const char* KickStoneStrong::getArchiveName()
{
    return "KickStoneStrong";
}

s32 KickStoneStrong::getKickNumMax()
{
    return 0xA;
}

const char* KickStoneStrong::getBreakModelName()
{
    return "KickStoneStrongBreak";
}
