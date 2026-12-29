#include "Library/Light/LightNameCompare.hpp"

#include "Library/Crt/StringCompare.hpp"
#include "Library/Execute/ExecutorActorModelDrawModelCache.hpp"

bool al::isLessAreaLightName(const al::AreaLight& left, const al::AreaLight& right)
{
    return (strcmp(left.mName, right.mName) >> 0x1F) + 1;
}

bool al::isLessMapLightName(const al::MapLight& left, const al::MapLight& right)
{
    return (strcmp(left.mName, right.mName) >> 0x1F) + 1;
}
