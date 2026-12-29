#include "Library/Nerve/al__BgmLineNrvStop.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineParts.hpp"
#include "Library/Collision/TriangleFilterBase.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveRate.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TriangleFilterMoveDir.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nerve/al__BgmLineNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/Triangle.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::BgmLineNrvStop::execute(al::NerveKeeper* a1)
{
    al::BgmLine* host = (al::BgmLine*)a1->mHost;
    if (!al::isStep((al::IUseNerve*)host, host->mStopFrames)) return;
    host->mIsActive = false;
    al::setNerve((al::LiveActor*)host, &sBgmLineNrvWait);
}

bool al::TriangleFilterMoveDir::isInvalidTriangle(const al::Triangle& triangle)
{
    al::TriangleFilterBase* filter = mFilter;
    if (!filter || vcall<s32>(filter, 0x0, (s32)&triangle) == 0) {
        sead::Vector3f* moveDir = mMoveDir;
        if (!moveDir || !(moveDir->x * triangle.mNormals[0].x + moveDir->y * triangle.mNormals[0].y + moveDir->z * triangle.mNormals[0].z > 0.0f)) return false;
    }
    return true;
}
