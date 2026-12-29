#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerModel.hpp"
#include "Player/PlayerSoundNameWithMaterial.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerModel::makeActorDead()
{
    al::LiveActor::makeActorDead();
    for (s32 i = 0; (u32)mSubActorNum > (u32)i; i++) {
        al::LiveActor* subActors = mSubActors[i];
        subActors->makeActorDead();
    }
}

void PlayerModel::makeActorAppeared()
{
    al::LiveActor::makeActorAppeared();
    for (s32 i = 0; (u32)mSubActorNum > (u32)i; i++) {
        al::LiveActor* subActors = mSubActors[i];
        subActors->makeActorAppeared();
    }
}

void PlayerModel::movement()
{
    if (!mIsValidMovement) return;
    al::LiveActor::movement();
}

void PlayerModel::initExecutor(const al::ActorInitInfo& info)
{
    al::registerExecutorActor(this, info.mExecuteDirector, "\203\166\203\214\203\103\203\204\201\133\203\202\203\146\203\213" /* プレイヤーモデル */, "\203\166\203\214\203\103\203\204\201\133\203\202\203\146\203\213" /* プレイヤーモデル */);
}

PlayerModel::PlayerModel(const char* name, const char* archiveName, const char* silhouetteArchiveName, const char* animArchiveName, const char* effectName, const char* seName, const al::ActorInitInfo& info, const sead::Vector3f& trans, const sead::Vector3f& rotate, PlayerSoundNameWithMaterial* soundNameWithMaterial, s32 subActorNumMax)
    : al::LiveActor(name)
{
    s32 string[3];
    mSubActorNum = 0;
    mSubActors = NULL;
    mIsValidMovement = true;
    mSubActorNumMax = subActorNumMax;
    al::initActorPoseTRSV(this, trans, rotate);
    if (!silhouetteArchiveName) {
        al::initActorModel(this, info, archiveName, 5, animArchiveName);
    } else {
        al::initActorModelSilhouette(this, info, archiveName, 5, silhouetteArchiveName, animArchiveName, NULL);
    }
    al::initActorPlayerLight(this);
    initExecutor(info);
    al::invalidateClipping(this);
    al::initActorShadow(this, info, "InitShadow");
    field<s32>(((sead::SafeString*)string), 0x0) = (s32)data_003D9C3C;
    ((sead::SafeString*)string)->mStringTop = seName;
    al::initActorSeKeeper(this, (*(sead::SafeString*)string), 8, NULL, NULL);
    mAudioKeeper->unk38 = (s32)soundNameWithMaterial;
    if (effectName) al::initActorEffectKeeper(this, info, effectName);
    al::initActorActionKeeper(this, archiveName, NULL, NULL);
    al::LiveActor::makeActorDead();
    for (s32 i = 0; (u32)mSubActorNum > (u32)i; i++) {
        al::LiveActor* subActors = mSubActors[i];
        subActors->makeActorDead();
    }
    if (subActorNumMax != 0) mSubActors = (al::LiveActor**)operator new[](subActorNumMax << 2);
}
