#pragma once

#include "Sequence/StageStartParam.hpp"
#include "System/SafeString.hpp"

// 0x50 bytes
class DemoStageStartParam : public StageStartParam
{
public:
    DemoStageStartParam(); // 001A2F28
    virtual const char* getStageName(); // 0032DE3C v00

    sead::FixedSafeString<64> mStageName; // 4
};
