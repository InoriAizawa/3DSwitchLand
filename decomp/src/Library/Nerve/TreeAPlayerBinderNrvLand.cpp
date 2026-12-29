#include "Library/Nerve/TreeAPlayerBinderNrvLand.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Math/RotateVec.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveGreaterEqualStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TreeAPlayerBinderNrvEnd.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerPuppet.hpp"
#include "Player/PlayerPuppetMsg.hpp"
#include "Player/PlayerPuppetUtil.hpp"
#include "Player/PuppetControl.hpp"
#include "Player/PuppetFunction.hpp"
#include "Player/TreeAPlayerBinder.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void TreeAPlayerBinderNrvLand::execute(al::NerveKeeper* a1)
{
    sead::Vector3f landOffset;
    sead::Vector3f landPos;
    sead::Vector3f backDir2;
    sead::Vector3f newTrans2;
    sead::Vector3f vector2;
    sead::Vector3f halfOffset;
    sead::Vector3f backOffset;
    sead::Vector3f backDir;
    sead::Vector3f newTrans;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    TreeAPlayerBinder* host = (TreeAPlayerBinder*)a1->mHost;
    bool isFirst = al::isFirstStep((al::IUseNerve*)host);
    PlayerBindPuppet* puppet = host->mPuppet;
    if (!isFirst) {
        sead::Vector3f* puppetTrans = &rp::getPuppetTrans(puppet);
        f32 x9 = puppetTrans->x;
        y = puppetTrans->y;
        newTrans.z = puppetTrans->z;
        newTrans.x = x9;
        newTrans.y = y;
        sead::Vector3f* puppetFront = &rp::getPuppetFront(host->mPuppet);
        f32 x14 = -puppetFront->z;
        f32 x15 = -puppetFront->y;
        backDir.x = -puppetFront->x;
        backDir.y = x15;
        backDir.z = x14;
        vector.setMul(backDir, 35.0f);
        f32 y2 = vector.y;
        z = vector.z;
        backOffset.x = vector.x;
        backOffset.y = y2;
        backOffset.z = z;
        vector2.setDiv(backOffset, 2.0f);
        f32 y3 = vector2.y;
        f32 z2 = vector2.z;
        halfOffset.x = vector2.x;
        halfOffset.y = y3;
        halfOffset.z = z2;
        newTrans.setAdd(newTrans, halfOffset);
        rp::setPuppetTrans(host->mPuppet, newTrans);
    } else {
        rp::getPuppetFront(puppet);
        sead::Vector3f* puppetTrans2 = &rp::getPuppetTrans(host->mPuppet);
        f32 x38 = puppetTrans2->x;
        f32 y4 = puppetTrans2->y;
        landPos.z = puppetTrans2->z;
        landPos.x = x38;
        landPos.y = y4;
        sead::Vector3f* puppetFront2 = &rp::getPuppetFront(host->mPuppet);
        f32 x43 = -puppetFront2->z;
        f32 x44 = -puppetFront2->y;
        backDir2.x = -puppetFront2->x;
        backDir2.y = x44;
        backDir2.z = x43;
        newTrans2.setMul(backDir2, 25.0f);
        landOffset = newTrans2;
        landPos.setAdd(landPos, landOffset);
        landPos.y += -80.0f;
        rp::setPuppetTrans(host->mPuppet, landPos);
        rp::startPuppetAction(host->mPuppet, sead::SafeString("Wait"));
    }
    if (!al::isGreaterEqualStep((al::IUseNerve*)host, 2)) return;
    rp::endPuppetAndNull(&host->mPuppet, &sTreeALandBindEndParam);
    al::setNerve((al::LiveActor*)host, &sTreeAPlayerBinderNrvEnd);
}
