#include "Library/Area/SwitchOnAreaGroupUpdate.hpp"

#include "Library/Area/AreaObj.hpp"
#include "Library/Area/SwitchKeepOnAreaGroup.hpp"
#include "Library/Clipping/ViewGroupHolder.hpp"
#include "Library/Nerve/NerveStepUtil.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sound/AudioKeeperIsPlayingSe.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Library/Stage/StageSwitchCompare.hpp"
#include "Library/Stage/StageSwitchTryOn.hpp"
#include "Library/Switch/StageSwitchIsOn.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "MapObj/PatanBoardParts.hpp"
#include "MapObj/SwitchOnAreaGroup.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool al::isInDeathArea(const sead::Vector3f& position)
{
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    s32 isInArea = (s32)liveActorKit->mAreaObjDirector->findAreaObj("DeathArea", position);
    if (isInArea != 0) isInArea = 1;
    return isInArea;
}

void al::holdSeByNameWithVolumePitch(al::IUseAudioKeeper* user, const sead::SafeString& name, f32 volume, f32 pitch)
{
    al::Se* se = user->getAudioKeeper()->holdSeByName(name, NULL, 2);
    al::setSeVolume((al::SoundVolumeControl*)se, volume);
    se->mTempoRatio = pitch;
}

void al::setSePitch(al::Se* sound, f32 pitch)
{
    s32 soundParam = vcall<s32>(sound, 0x8);
    if (field<f32>(soundParam, 0x4) == pitch) return;
    field<f32>(soundParam, 0x4) = pitch;
    sound->setChanged();
}

void al::SwitchOnAreaGroup::update(const sead::Vector3f& position)
{
    al::AreaObjGroup* areaGroup = mAreaGroup;
    if (areaGroup) {
        s32 areaObjNum = areaGroup->mAreaObjNum;
        if (areaObjNum > 0) {
            s32 i = 0;
            do {
                al::AreaObj* areaObj = mAreaGroup->getAreaObj(i);
                if (!al::isOnStageSwitchA((al::IUseStageSwitch*)areaObj) && areaObj->isInVolume(position)) al::onStageSwitchA((al::IUseStageSwitch*)areaObj);
                i++;
            } while (i < areaObjNum);
        }
    }
}

void al::SwitchKeepOnAreaGroup::update(const sead::Vector3f& position)
{
    al::AreaObjGroup* areaGroup = mAreaGroup;
    if (areaGroup) {
        mOnAreaNum = 0;
        s32 areaObjNum = areaGroup->mAreaObjNum;
        if (areaObjNum > 0) {
            s32 i = 0;
            do {
                al::AreaObj* areaObj = mAreaGroup->getAreaObj(i);
                for (s32 j = 0; mOnAreaNum > j; j++) {
                    if (al::isSameStageSwitchA((al::IUseStageSwitch*)areaObj, mOnAreas[j])) goto L31;
                }
                if (!areaObj->isInVolume(position)) {
                    al::tryOffStageSwitchA((al::IUseStageSwitch*)areaObj);
                } else {
                    al::tryOnStageSwitchA((al::IUseStageSwitch*)areaObj);
                    mOnAreas[mOnAreaNum] = (al::IUseStageSwitch*)areaObj;
                    mOnAreaNum++;
                }
            L31:;
                i++;
            } while (i < areaObjNum);
        }
    }
}
