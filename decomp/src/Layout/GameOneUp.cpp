#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonGroupValidate.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/GameOneUp.hpp"
#include "Layout/SpotlightParts.hpp"
#include "Library/HitSensor/SensorMsgPlayerAttack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/GameOneUpNrvAppear.hpp"
#include "Library/Nerve/GameOneUpNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersWarpCube.hpp"
#include "Types.hpp"

void GameOneUp::appearAt(const sead::Vector3f& worldPos)
{
    sead::Vector3f layoutPos;
    al::calcLayoutPosFromWorldPos(&layoutPos, worldPos, 0.0f);
    layoutPos.z += 80.0f;
    al::setLayoutTrans(this, layoutPos);
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sGameOneUpNrvAppear);
}

void GameOneUpNrvAppear::execute(al::NerveKeeper* a1)
{
    ((GameOneUp*)a1->mHost)->exeAppear();
}

GameOneUp::GameOneUp(const char* name, const al::LayoutInitInfo& info)
    : al::LayoutActor(name)
{
    mPlayerLeftNum = 0;
    mPlayerLeftNum = rp::getPlayerLeftNum();
    initNerve(&sGameOneUpNrvWait, 0);
    al::initLayoutActor(this, info, "GameOneUp", NULL);
    al::initLayoutAudioKeeper(this, "OneUpIcon", 4);
}
