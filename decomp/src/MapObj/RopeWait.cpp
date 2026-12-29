#include "MapObj/RopeWait.hpp"

#include "Enemy/HitSensor.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/RopeNrvFall.hpp"
#include "Library/Nerve/RopeNrvWalk.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "MapObj/Rope.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBoomerangCheck.hpp"
#include "Player/PlayerFireCheck.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PlayerRaccoonDogCheck.hpp"
#include "Player/PlayerRaccoonDogSpecialCheck.hpp"
#include "Player/PuppetControl.hpp"
#include "System/SafeString.hpp"
#include "Util/PadHoldUtil.hpp"

void Rope::exeWait()
{
    sead::Vector3f moveDir;
    sead::Vector3f jumpDir;
    if (al::isFirstStep(this)) rp::startPuppetAction(mPuppet, sead::SafeString("RopeWait"));
    if (mIsStop) {
        al::HitSensor* playerSensor = mPlayerSensor;
        if (!rp::isPadTriggerXY(0) || (!rp::isPlayerFire(playerSensor) && !rp::isPlayerBoomerang(playerSensor) && !rp::isPlayerRaccoonDog(playerSensor) && !rp::isPlayerRaccoonDogSpecial(playerSensor))) {
            if (!rp::isPuppetActionEnd(mPuppet)) {
                movePuppet();
                tryJump();
                return;
            }
            jumpDir.x = 0.0f;
            jumpDir.y = 0.0f;
            jumpDir.z = 0.0f;
            moveDir.x = 0.0f;
            moveDir.y = 0.0f;
            moveDir.z = 0.0f;
            endBind(moveDir, jumpDir, false);
            al::setNerve(this, &sRopeNrvFall);
            return;
        }
    }
    al::setNerve(this, &sRopeNrvWalk);
}
