#include "Area/ChangeCoverArea.hpp"

#include "Layout/CommonLayoutHolder.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"

ChangeCoverArea::ChangeCoverArea(const char* name)
    : al::AreaObj(name)
{
    rp::useGameChangeCover();
}

void rp::useGameChangeCover()
{
    rp::getCommonLayoutHolder()->mIsUseChangeCover = true;
}
