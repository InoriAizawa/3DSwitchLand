#include "Player/PlayerModelCreate.hpp"

#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAnimArchiveNames.hpp"
#include "Player/PlayerArchiveNames.hpp"
#include "Player/PlayerDecoration.hpp"
#include "Player/PlayerDecorationCreate.hpp"
#include "Player/PlayerFigure.hpp"
#include "Player/PlayerModel.hpp"
#include "Player/PlayerModelHolderParts.hpp"
#include "Player/PlayerParts.hpp"
#include "Player/PlayerSoundNameWithMaterial.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// The player's model by itself, as the course select and demos use it.
al::LiveActor* rp::createPlayerModel(PlayerFigure figure, const al::ActorInitInfo& info, const PlayerActorInitInfo& playerInfo, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, bool* isHideParts)
{
    PlayerArchiveNames* archiveNames;
    PlayerAnimArchiveNames* animArchiveNames3;
    void* modelBoomerang;
    void* model;
    PlayerArchiveNames* archiveNames3;
    PlayerAnimArchiveNames* animArchiveNames4;
    PlayerModel* modelRaccoonDogSpecial;
    PlayerDecoration* tailSpecial;
    PlayerArchiveNames* archiveNames4;
    PlayerAnimArchiveNames* animArchiveNames5;
    PlayerModel* modelRaccoonDogWhite;
    PlayerDecoration* tailWhite;
    PlayerAnimArchiveNames* animArchiveNames;
    void* modelFire;
    PlayerArchiveNames* archiveNames2;
    PlayerAnimArchiveNames* animArchiveNames2;
    PlayerModel* modelRaccoonDog;
    PlayerDecoration* tail;
    switch (figure) {
    case cPlayerFigure_Mini:
        return rp::createPlayerModelMini(info, playerInfo, trans, rotate, soundNameWithMaterial, isHideParts);
    case cPlayerFigure_Fire:
        archiveNames = playerInfo.mArchiveNames;
        animArchiveNames = playerInfo.mAnimArchiveNames;
        modelFire = operator new(0x70);
        if (modelFire) {
            new (modelFire) PlayerModel("\203\164\203\100\203\103\203\101\203\202\203\146\203\213" /* ファイアモデル */, archiveNames->mFire, archiveNames->mFireSilhouette, animArchiveNames->mAnim, animArchiveNames->mEffect, animArchiveNames->mSe, info, trans, rotate, soundNameWithMaterial, 2);
            model = modelFire;
            goto L88;
        }
        break;
    case cPlayerFigure_RaccoonDog:
        archiveNames2 = playerInfo.mArchiveNames;
        animArchiveNames2 = playerInfo.mAnimArchiveNames;
        modelRaccoonDog = new PlayerModel("\202\275\202\312\202\253\203\202\203\146\203\213" /* たぬきモデル */, archiveNames2->mRaccoonDog, archiveNames2->mRaccoonDogSilhouette, animArchiveNames2->mAnim, animArchiveNames2->mEffect, animArchiveNames2->mSe, info, trans, rotate, soundNameWithMaterial, 3);
        rp::appendPlayerHands(modelRaccoonDog, info, archiveNames2, isHideParts);
        tail = rp::createPlayerTail("\202\265\202\301\202\333\203\160\201\133\203\143" /* しっぽパーツ */, archiveNames2->mRaccoonDogTail, animArchiveNames2->mTailAnim, info, (al::LiveActor*)modelRaccoonDog, "Hip", false, NULL, "Wait");
        tail->mOffset = NULL;
        tail->setLightTransByModel(modelRaccoonDog);
        (modelRaccoonDog)->appendSubActor(tail);
        al::setShadowBaseMtx((al::LiveActor*)modelRaccoonDog, al::getJointMtxPtr(tail, "Tail1"), "Tail");
        return (al::LiveActor*)modelRaccoonDog;
    case cPlayerFigure_Boomerang:
        archiveNames = playerInfo.mArchiveNames;
        animArchiveNames3 = playerInfo.mAnimArchiveNames;
        modelBoomerang = operator new(0x70);
        if (modelBoomerang) {
            new (modelBoomerang) PlayerModel("\203\165\201\133\203\201\203\211\203\223\203\202\203\146\203\213" /* ブーメランモデル */, archiveNames->mBoomerang, archiveNames->mBoomerangSilhouette, animArchiveNames3->mAnim, animArchiveNames3->mEffect, animArchiveNames3->mSe, info, trans, rotate, soundNameWithMaterial, 2);
            model = modelBoomerang;
            goto L88;
        }
        break;
    case cPlayerFigure_RaccoonDogSpecial:
        archiveNames3 = playerInfo.mArchiveNames;
        animArchiveNames4 = playerInfo.mAnimArchiveNames;
        modelRaccoonDogSpecial = new PlayerModel("\223\301\216\352\202\275\202\312\202\253\203\202\203\146\203\213" /* 特殊たぬきモデル */, archiveNames3->mRaccoonDogSpecial, archiveNames3->mRaccoonDogSpecialSilhouette, animArchiveNames4->mAnim, animArchiveNames4->mEffect, animArchiveNames4->mSe, info, trans, rotate, soundNameWithMaterial, 3);
        rp::appendPlayerHands(modelRaccoonDogSpecial, info, archiveNames3, isHideParts);
        tailSpecial = rp::createPlayerTail("\202\265\202\301\202\333\203\160\201\133\203\143" /* しっぽパーツ */, archiveNames3->mRaccoonDogSpecialTail, animArchiveNames4->mTailAnim, info, (al::LiveActor*)modelRaccoonDogSpecial, "Hip", false, NULL, "Wait");
        tailSpecial->mOffset = NULL;
        tailSpecial->setLightTransByModel(modelRaccoonDogSpecial);
        (modelRaccoonDogSpecial)->appendSubActor(tailSpecial);
        al::setShadowBaseMtx((al::LiveActor*)modelRaccoonDogSpecial, al::getJointMtxPtr(tailSpecial, "Tail1"), "Tail");
        return (al::LiveActor*)modelRaccoonDogSpecial;
    case cPlayerFigure_RaccoonDogWhite:
        archiveNames4 = playerInfo.mArchiveNames;
        animArchiveNames5 = playerInfo.mAnimArchiveNames;
        modelRaccoonDogWhite = new PlayerModel("\202\250\217\225\202\257\203\202\203\146\203\213" /* お助けモデル */, archiveNames4->mRaccoonDogWhite, archiveNames4->mRaccoonDogWhiteSilhouette, animArchiveNames5->mAnim, animArchiveNames5->mEffect, animArchiveNames5->mSe, info, trans, rotate, soundNameWithMaterial, 3);
        rp::appendPlayerHands(modelRaccoonDogWhite, info, archiveNames4, isHideParts);
        tailWhite = rp::createPlayerTail("\202\265\202\301\202\333\203\160\201\133\203\143" /* しっぽパーツ */, archiveNames4->mRaccoonDogWhiteTail, animArchiveNames5->mTailAnim, info, (al::LiveActor*)modelRaccoonDogWhite, "Hip", false, NULL, "Wait");
        tailWhite->mOffset = NULL;
        tailWhite->setLightTransByModel(modelRaccoonDogWhite);
        (modelRaccoonDogWhite)->appendSubActor(tailWhite);
        al::setShadowBaseMtx((al::LiveActor*)modelRaccoonDogWhite, al::getJointMtxPtr(tailWhite, "Tail1"), "Tail");
        return (al::LiveActor*)modelRaccoonDogWhite;
    case cPlayerFigure_Super: default:
        return rp::createPlayerModelSuper(info, playerInfo, trans, rotate, soundNameWithMaterial, isHideParts);
    }
    model = NULL;
L88:;
    rp::appendPlayerHands((PlayerModel*)model, info, archiveNames, isHideParts);
    return (al::LiveActor*)model;
}
