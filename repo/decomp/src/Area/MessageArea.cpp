#include "Area/MessageArea.hpp"

#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void MessageArea::init(const al::ByamlIter& placementInfo)
{
    s32 b10;
    al::AreaObj::init(placementInfo);
    b10 = -1;
    al::tryGetArg0(&b10, placementInfo);
    unk4C = 0;
    unk50 = 0;
}

MessageArea::MessageArea(const char* name)
    : al::AreaObj(name)
{
    unk4C = 0;
    unk50 = 0;
    rp::useMessageWindow();
}
