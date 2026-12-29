#include "Layout/WipeClose.hpp"

#include "Layout/CommonLayoutHolder.hpp"
#include "Library/Layout/WipeSimple.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void rp::closeWipe(f32 frames)
{
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    commonLayoutHolder->mWhiteFadeUpper->startClose(toInt(frames));
}
