#include "Input/PadHoldDown.hpp"

#include "Layout/TitleMenuParts.hpp"
#include "Types.hpp"

bool rp::isPadHoldDown(s32 port)
{
    return al::isPadHoldLeftStickDown(port);
}
