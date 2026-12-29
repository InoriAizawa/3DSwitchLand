#include "Input/PadHoldUp.hpp"

#include "Layout/TitleMenuParts.hpp"
#include "Types.hpp"

bool rp::isPadHoldUp(s32 port)
{
    return al::isPadHoldLeftStickUp(port);
}
