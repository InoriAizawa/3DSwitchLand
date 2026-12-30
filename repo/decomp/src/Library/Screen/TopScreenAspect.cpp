#include "Library/Screen/TopScreenAspect.hpp"

#include "Library/Nw/BasicSoundPlayer.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Types.hpp"

f32 al::getTopScreenAspect()
{
    sead::Viewport* viewport = &al::getApplication()->mUpperViewport;
    return (viewport->mMaxX - viewport->mMinX) / (viewport->mMaxY - viewport->mMinY);
}
