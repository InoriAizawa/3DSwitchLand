#include "Player/PlayerStatueParts.hpp"

#include "Library/Effect/EffectEmitAtPos.hpp"
#include "Library/Execute/InitExecutorDefault.hpp"
#include "Library/LiveActor/ActorActionStart.hpp"
#include "MapObj/MysteryBoxRuleObj.hpp"
#include "Player/IUseEffectKeeper.hpp"
#include "Player/IUsePlayerModelHide.hpp"
#include "Player/PlayerActor.hpp"
#include "Player/PlayerStatue.hpp"
#include "Player/PlayerStatueModel.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

void PlayerStatue::emitEffect(const char* effectName)
{
    al::IUseEffectKeeper* model = (al::IUseEffectKeeper*)(void*)mModel;
    if (model) model = (al::IUseEffectKeeper*)((u8*)model + 0x4);
    al::emitEffect(model, effectName, NULL);
}

void PlayerStatue::kill()
{
    PlayerStatueModel* model = mModel;
    model->kill();
    IUsePlayerModelHide* modelHolder = mModelHolder;
    modelHolder->showModel();
}

void PlayerStatue::appear()
{
    PlayerStatueModel* model = mModel;
    model->appear();
    IUsePlayerModelHide* modelHolder = mModelHolder;
    modelHolder->hideModel();
}

PlayerStatue::PlayerStatue(PlayerActor* player, const al::ActorInitInfo& info, const char* archiveName, IUsePlayerModelHide* modelHolder)
{
    mModelHolder = modelHolder;
    mModel = NULL;
    mModel = new PlayerStatueModel(player, info, archiveName);
}

void PlayerStatue::startAction(const char* actionName)
{
    al::tryStartAction(mModel, actionName);
}

bool PlayerStatue::isDead()
{
    return al::isDead(mModel);
}
