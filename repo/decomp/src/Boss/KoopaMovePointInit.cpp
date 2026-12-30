#include "Area/SoundEmitAreaParts.hpp"
#include "Boss/KoopaAttackKind.hpp"
#include "Boss/KoopaFunction.hpp"
#include "Boss/KoopaMovePointInit.hpp"
#include "Boss/KoopaMovePointKind.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/PackunTrace.hpp"
#include "Enemy/TentenGeneratorParts.hpp"
#include "Item/CoinChargerStart.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/MapObj/MapObjActorTypes.hpp"
#include "Library/Placement/PlacementArg.hpp"
#include "Library/Placement/PlacementArg0ByIter.hpp"
#include "Library/Placement/PlacementArg3Bool.hpp"
#include "Library/Placement/PlacementArgBool.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchInitB.hpp"
#include "MapObj/Grass.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void KoopaMovePoint::init(const al::ActorInitInfo& info)
{
    al::initActorPoseTQSV(this);
    al::initActorSRT(this, info);
    al::tryGetArg0(&mAreaId, info);
    al::tryGetArg1((s32*)&mKind, info);
    al::tryGetArg2((s32*)&mAttackKind, info);
    al::tryGetArg3(&mRange, info);
    al::initStageSwitchWriteA(&((al::IUseStageSwitch&)*this), info);
    al::initStageSwitchWriteB(&((al::IUseStageSwitch&)*this), info);
    mAreaGroup = al::createLinkAreaGroup(this, info, NULL, "\216\161\213\237\203\107\203\212\203\101\203\117\203\213\201\133\203\166" /* 子供エリアグループ */, "\216\161\213\237\203\107\203\212\203\101" /* 子供エリア */);
    makeActorDead();
}

bool KoopaMovePoint::isInRange(const sead::Vector3f& pos)
{
    bool v;
    if (!al::isNear(this, pos, mRange)) {
        v = al::isInAreaObj(mAreaGroup, pos);
        if (!v) return v;
    }
    v = true;
    return v;
}

KoopaMovePoint::KoopaMovePoint()
    : al::MapObjActor("\203\116\203\142\203\160\210\332\223\256\222\156\223\137" /* クッパ移動地点 */)
{
    mAreaId = -1;
    mKind = (KoopaMovePointKind)-1;
    mAttackKind = (KoopaAttackKind)-1;
    mRange = 1500.0f;
    mIsValid = true;
    mAreaGroup = NULL;
}
