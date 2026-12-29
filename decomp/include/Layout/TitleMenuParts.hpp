#pragma once

#include "Types.hpp"

class TitleMenuNrvAppearStart;
class TitleMenuNrvDecide;
class TitleMenuNrvWait;
class TitleMenuNrvWaitLoad;

namespace al { bool isPadHoldLeftStickUp(s32 port); } // 001DE894
namespace al { bool isPadHoldLeftStickDown(s32 port); } // 001E2888

extern TitleMenuNrvWaitLoad sTitleMenuNrvWaitLoad;
extern TitleMenuNrvAppearStart sTitleMenuNrvAppearStart;
extern TitleMenuNrvWait sTitleMenuNrvWait;
extern TitleMenuNrvDecide sTitleMenuNrvDecide;
