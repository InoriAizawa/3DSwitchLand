#pragma once

#include "Types.hpp"

namespace nn { namespace ubl { class ListEntry; } }

namespace nn { namespace ubl { s32 initialize(); } } // 001FB574
namespace nn { namespace ubl { s32 writeLocalList(); } } // 001FB9CC

extern s32 data_003D7C7C;
extern s32 data_003D7C88;
extern bool sIsUblInitialized;
extern const char* sUblArchiveName;
extern s32* sSdCardEvent;
extern nn::ubl::ListEntry sUblLocalList[1000];
extern nn::ubl::ListEntry* sUblGlobalFirstEntries;
extern nn::ubl::ListEntry* sUblGlobalSecondEntries;
