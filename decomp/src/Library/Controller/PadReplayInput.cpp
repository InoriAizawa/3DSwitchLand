#include "Library/Controller/PadReplayInput.hpp"

#include "Library/Collision/JMapInfoValue.hpp"
#include "Library/Sead/ControllerBase.hpp"
#include "Types.hpp"

sead::ControllerBase* al::getPadReplayInput(s32 port)
{
    s32 wrapper = (s32)al::getPadReplayWrapper(port);
    if (wrapper != 0) wrapper += 16;
    return (sead::ControllerBase*)wrapper;
}
