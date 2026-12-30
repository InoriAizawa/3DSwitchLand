#include "Layout/OneUpLayoutStart.hpp"

#include "Layout/CommonLayoutHolder.hpp"
#include "Layout/GameOneUp.hpp"
#include "Math/Vector.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

void rp::startOneUpLayout(f32 x, f32 y, f32 z)
{
    sead::Vector3f layoutPos;
    layoutPos.x = x;
    layoutPos.y = y;
    layoutPos.z = z;
    CommonLayoutHolder* commonLayoutHolder = rp::getCommonLayoutHolder();
    GameOneUp* m1UpLayout = commonLayoutHolder->m1UpLayout;
    m1UpLayout->appearAt(layoutPos);
}
