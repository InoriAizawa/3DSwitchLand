#include "Library/Shadow/ShadowVolumeFill.hpp"

#include "Library/Shadow/ShadowVolumeDraw.hpp"

void rp::fillShadowVolume()
{
    rp::drawShadowVolumeFill(false);
    rp::drawShadowVolumeFill(true);
    rp::drawShadowVolumeColor();
}
