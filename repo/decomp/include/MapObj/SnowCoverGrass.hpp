#pragma once

#include "Library/LiveActor/PartsModel.hpp"
#include "System/SafeString.hpp"

// 0x88 bytes
class SnowCoverGrass : public al::PartsModel
{
public:
    SnowCoverGrass(const sead::SafeString& a1); // 001543D4
    bool startThaw(); // 00154330
    bool startBreak(); // 00154378

};
