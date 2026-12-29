#include "Area/AudioVolumeSettingAreaHolder.hpp"

#include "Boss/KoopaMovePointSearch.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Sound/SeVolume.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void AudioVolumeSettingAreaHolder::movement()
{
    al::AreaObj* areaObj = rp::tryFindPlayerAreaObj(mAreaObjGroup);
    if (!areaObj) return;
    al::holdSeVolume((const char*)field<s32>(areaObj, 0x4C), field<s32>(areaObj, 0x50), field<s32>(areaObj, 0x54), 1);
}

AudioVolumeSettingAreaHolder::AudioVolumeSettingAreaHolder()
    : al::LiveActor("\203\111\201\133\203\146\203\102\203\111\211\271\227\312\220\335\222\350\203\107\203\212\203\101\212\307\227\235" /* オーディオ音量設定エリア管理 */)
{
    mAreaObjGroup = NULL;
}
