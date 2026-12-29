#include "Library/Cfl/CflCreateID.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflDatabase.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool cfl::isMadeOnThisPlatform(cfl::CreateID* id)
{
    u8 v = field<u8>(id, 0x0);
    if ((v & 16) != 0 || (v & 64) == 0) return false;
    return true;
}

bool cfl::isDatabaseMounted()
{
    return sIsCflDatabaseMounted;
}
