#include "Player/PlayerArchiveNamesGet.hpp"

#include "Demo/DemoSceneObj.hpp"
#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Model/AnimPlayerSimple.hpp"
#include "Library/Model/AnimPlayerSkl.hpp"
#include "Library/Resource/GraphicsFileSetup.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/RestartObj.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerAnimArchiveNames.hpp"
#include "Player/PlayerArchiveNames.hpp"
#include "Sound/LuigiSoundReplacer.hpp"
#include "Sound/PlayerSoundReplacer.hpp"
#include "Types.hpp"

extern PlayerArchiveNames sMarioArchiveNames;
extern PlayerArchiveNames sLuigiArchiveNames;
extern PlayerAnimArchiveNames sPlayerAnimArchiveNames;

void al::startVisAnim(al::LiveActor* actor, const char* animName)
{
    actor->mModelKeeper->mModelCtr->mVisAnim->startAnim(animName);
}

void al::startSklAnim(al::LiveActor* actor, const char* animName, s32 index)
{
    al::ModelCtr* modelCtr = actor->mModelKeeper->mModelCtr;
    if (index == 0) modelCtr->mSklAnim->clearBlendAnims();
    modelCtr->mSklAnim->startAnim(animName, index, NULL);
}

bool makeVectorRotation(sead::Quatf* out, sead::Vector3f* from, sead::Vector3f* to)
{
    f32 fromX = from->x;
    f32 toX = to->x;
    f32 fromY = from->y;
    f32 fromZ = from->z;
    f32 toY = to->y;
    f32 toZ = to->z;
    f32 dotPlusOne = 1.0f + fromX * toX + fromY * toY + fromZ * toZ;
    if (!(1.1920929e-7f >= dotPlusOne)) {
        f32 root = __builtin_sqrtf(dotPlusOne * 2.0f);
        f32 invRoot = 1.0f / root;
        out->x = (fromY * toZ - fromZ * toY) * invRoot;
        out->y = (fromZ * toX - fromX * toZ) * invRoot;
        out->z = (fromX * toY - fromY * toX) * invRoot;
        out->w = root * 0.5f;
        return true;
    }
    f32 x4 = 0.0f;
    f32 x5 = 0.0f;
    f32 x6 = 1.0f;
    out->x = 0.0f;
    out->y = x4;
    out->z = x5;
    out->w = x6;
    return false;
}

PlayerArchiveNames* rp::getPlayerArchiveNames()
{
    PlayerArchiveNames* playerArchiveNames;
    if (rp::isPlayerLuigi()) {
        playerArchiveNames = &sLuigiArchiveNames;
    } else {
        playerArchiveNames = &sMarioArchiveNames;
    }
    return playerArchiveNames;
}

PlayerSoundReplacer* rp::getPlayerSoundReplacer()
{
    LuigiSoundReplacer* luigiSoundReplacer;
    if (rp::isPlayerLuigi()) {
        luigiSoundReplacer = &sPlayerModelSoundReplacerLuigi;
    } else {
        luigiSoundReplacer = (LuigiSoundReplacer*)&sPlayerModelSoundReplacer;
    }
    return (PlayerSoundReplacer*)luigiSoundReplacer;
}

PlayerAnimArchiveNames* rp::getPlayerAnimArchiveNames()
{
    return &sPlayerAnimArchiveNames;
}

bool rp::isDemoActionShowModel(const char* actionName)
{
    if (!actionName) return (s32)actionName;
    return al::isEqualString("<ShowModel>", actionName);
}

bool rp::isDemoActionHideModel(const char* actionName)
{
    if (!actionName) return (s32)actionName;
    return al::isEqualString("<HideModel>", actionName);
}

const char* DemoSceneObj::getActionName(s32 index)
{
    return index >= 0 && mActionNum > index ? mActionNames[index] : NULL;
}
