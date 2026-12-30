#include "Library/Sound/WaterSoundModifier.hpp"

#include "Library/Rail/RailKeeperInitCamera.hpp"
#include "Library/Sound/Se.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Library/Sound/SoundVolumeControl.hpp"
#include "Library/Sound/SoundVolumeControlHolder.hpp"
#include "Player/PlayerParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern s32 sWaterSoundPlayerIds[7];

static s32 findPlayerIndex(s32 playerId)
{
    for (s32 i = 0; i < 7; i++) {
        if (sWaterSoundPlayerIds[i] == playerId) return i;
    }
    return -1;
}

void al::WaterSoundModifier::modify(al::Se* se)
{
    const al::SoundProperty* property = se->getProperty();
    if (!property || (property->mBitFlag & 2) == 0) {
        s32 index = findPlayerIndex(se->getPlayerId());
        if (index >= 0) se->addVolumeControl(mUnderWaterControls->mVolumeControls.unsafeAt(index));
    }
    if (property && (property->mBitFlag & 4) != 0) {
        s32 index = findPlayerIndex(se->getPlayerId());
        if (index >= 0) se->addVolumeControl(mAboveWaterControls->mVolumeControls.unsafeAt(index));
    }
}

al::WaterSoundModifier::WaterSoundModifier()
{
    mAboveWaterControls = NULL;
    mUnderWaterControls = NULL;
    mAboveWaterControls = new al::SoundVolumeControlHolder(0, "\220\205\217\343\203\107\203\164\203\106\203\116\203\147\203\175\203\213\203\140\203\176\203\114\203\124\201\133" /* 水上エフェクトマルチミキサー */, 7);
    mUnderWaterControls = new al::SoundVolumeControlHolder(0, "\220\205\222\206\203\107\203\164\203\106\203\116\203\147\203\175\203\213\203\140\203\176\203\114\203\124\201\133" /* 水中エフェクトマルチミキサー */, 7);
    for (s32 i = 0; i < 7; i++) {
        s32 v5 = (i << 3) + (s32)data_003ADD2C;
        al::SoundVolumeControl* p5 = mAboveWaterControls->mVolumeControls.unsafeAt(i);
        p5->setLpfFreq(field<f32>(v5, 0x0));
        al::setSeVolume(p5, field<f32>(v5, 0x4));
        al::SoundVolumeControl* p6 = mUnderWaterControls->mVolumeControls.unsafeAt(i);
        p6->setLpfFreq(0.0f);
        al::setSeVolume(p6, 1.0f);
    }
}
