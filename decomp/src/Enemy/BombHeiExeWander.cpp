#include "Enemy/BombHeiExeWander.hpp"

#include "Boss/KoopaFunction.hpp"
#include "Enemy/BombHei.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/ActorShowModel.hpp"
#include "Library/LiveActor/ActorVelocityFast.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/BombHeiNrvFall.hpp"
#include "Library/Nerve/BombHeiNrvFindPlayer.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "MapObj/Grass.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void BombHei::exeWander()
{
    sead::Vector3f toPlayer;
    sead::Vector3f eyeWork;
    sead::Vector3f eyeTrans;
    al::updateNerveState(this);
    if (!rp::isPlayerStatueOnGround() && al::isNear(this, al::getPlayerActor(), mFindDistance)) {
        sead::Vector3f* playerTrans = &rp::getPlayerPos();
        eyeWork.setAdd(al::getTrans(this), sBombHeiEyeOffset);
        eyeTrans = eyeWork;
        toPlayer.setSub(*playerTrans, eyeTrans);
        f32 toPlayerX = toPlayer.x;
        f32 y = toPlayer.y;
        f32 toPlayerZ = toPlayer.z;
        sead::Vector3f* gravity = &al::getGravity(this);
        if (-gravity->x * toPlayerX + -gravity->y * y + -gravity->z * toPlayerZ >= 0.0f) {
            al::setNerve(this, &sBombHeiNrvFindPlayer);
            return;
        }
    }
    if (al::isOnGround(this, 3)) return;
    al::setNerve(this, &sBombHeiNrvFall);
}
