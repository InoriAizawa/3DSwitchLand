#pragma once

#include "Library/Area/AreaObj.hpp"
#include "Raw.hpp"

class ChangeCoverArea;

// 0x4c bytes
class ChangeCoverArea : public al::AreaObj
{
public:
    ChangeCoverArea(const char* name); // 00159F80

};

namespace rp { void useGameChangeCover(); } // 002CE888
