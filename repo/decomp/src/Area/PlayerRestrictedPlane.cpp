#include "Area/PlayerRestrictedPlane.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/ShapeModelNo.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PlayerRestrictedPlane::init(const al::ByamlIter& placementInfo)
{
    s32 b10;
    al::AreaObj::init(placementInfo);
    b10 = -1;
    al::tryGetShapeModelNo(&b10, placementInfo);
}

PlayerRestrictedPlane::PlayerRestrictedPlane(const char* name)
    : al::AreaObj(name)
{

}
