#include "Area/SwitchOnArea.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Rail/BezierRailPartLength.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Raw.hpp"
#include "Scene/SceneObjId.hpp"
#include "Types.hpp"
#include "Util/PlayerConditionUtil.hpp"

SwitchOnArea::SwitchOnArea(const char* name)
    : al::AreaObj(name)
{
    field<u8>(this, 0x49) = 0;
    al::createSceneObj(cSceneObjId_SwitchAreaDirector);
}

void SwitchOnArea::init(const al::ByamlIter& placementInfo)
{
    al::AreaObj::init(placementInfo);
    al::tryGetArgBool((bool*)((u8*)this + 0x49), placementInfo, "Arg0");
}

bool SwitchOnArea::isInVolume(const sead::Vector3f& position)
{
    u8 v = field<u8>(this, 0x49);
    if (v != 0) {
        bool v2 = rp::isPlayerOnGround((al::LiveActor*)v);
        if (!v2) return v2;
    }
    return al::AreaObj::isInVolume(position);
}
