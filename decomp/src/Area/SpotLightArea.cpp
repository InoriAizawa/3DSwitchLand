#include "Area/SpotLightArea.hpp"

#include "Layout/CommonLayoutHolder.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"

SpotLightArea::SpotLightArea(const char* name)
    : al::AreaObj(name)
{
    rp::useSpotLight();
}

void rp::useSpotLight()
{
    rp::getCommonLayoutHolder()->mIsUseSpotLight = true;
}
