#pragma once

#include "MapObj/KickStone.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The bigger kick stone, with a model of its own.
// 0x98 bytes
class KickStoneStrong : public KickStone
{
public:
    KickStoneStrong(const char* name); // 0015E7D4
    virtual const char* getArchiveName(); // 003289B4 v60
    virtual const char* getBreakModelName(); // 003289D4 v64
    virtual s32 getKickNumMax(); // 003289CC v68

};
