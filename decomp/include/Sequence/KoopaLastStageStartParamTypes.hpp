#pragma once

#include "Sequence/ProductStageStartParam.hpp"

// 0x10 bytes, as far as is known
class KoopaLastStageStartParam : public ProductStageStartParam
{
public:
    virtual const char* getStageName(); // 0032F298 v00

};
