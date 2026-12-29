#include "Library/Execute/ExecutorActorModelDrawModelCache.hpp"
#include "Library/Scene/Scene.hpp"
#include "Types.hpp"

al::AreaLight::AreaLight()
    : mPlayerLight(sDefaultPlayerLightParam), mCharaLight(sDefaultCharaLightParam), mObjLight(sDefaultObjLightParam)
{
    mName = NULL;
    mInterpolateStep = 0;
}
