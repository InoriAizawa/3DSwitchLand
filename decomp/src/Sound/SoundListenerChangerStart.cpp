#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Scene/Scene.hpp"

void SoundListenerChanger::start(const char* environmentName)
{
    mPrevPoserName = al::setSoundListenerPoser("\203\112\203\201\203\211\210\312\222\165" /* カメラ位置 */);
    mPrevEnvironmentName = (const char*)al::setSoundEnvironment(environmentName, 2);
}
