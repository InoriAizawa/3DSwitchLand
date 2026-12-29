#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace nn { namespace dbg { s32 Break(s32 reason); } } // 0028EC84
namespace nn { namespace svc { s64 Break(s32 reason); } } // 0028EC88
void nngxGetCmdlistParameteri(s32 name, s32* value); // 0028ECF8
