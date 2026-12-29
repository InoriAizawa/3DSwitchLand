#include "Library/Audio/BgmLineFanfare.hpp"

#include "Library/Audio/BgmLine.hpp"
#include "Library/Audio/BgmLineInfo.hpp"
#include "Library/Audio/BgmPlayParamList.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/al__BgmLineNrvWait.hpp"

al::BgmLineFanfare::BgmLineFanfare(al::BgmLineInfo* info, al::BgmPlayParamList* playParamList)
    : al::BgmLine(info, playParamList)
{
    unk28 = 0;
}
