#include "Library/Input/PadTriggerTouch.hpp"

#include "Library/Area/AreaObjFind.hpp"
#include "Types.hpp"

bool al::isPadTriggerTouch(s32 port)
{
    return al::isPadTrigger(port, 0x8000);
}
