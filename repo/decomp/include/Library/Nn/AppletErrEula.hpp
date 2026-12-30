#pragma once

#include "Types.hpp"

class ErrEulaParam;

namespace nn { namespace applet { void initErrEulaParam(ErrEulaParam* param); } } // 00297CD0
namespace nn { namespace applet { void startErrEula(u8* wakeupState, ErrEulaParam* param); } } // 00297D38
namespace nn { namespace applet { void preloadErrEula(); } } // 00297E04
namespace nn { namespace applet { void waitForPreloadedErrEula(); } } // 00297E6C
