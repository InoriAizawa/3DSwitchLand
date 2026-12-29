#include "Layout/GameOneUpExeAppear.hpp"

#include "Layout/ButtonGroupValidate.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/GameOneUp.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutAnimatorIsAnimEnd.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Sound/SeStop.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Types.hpp"

void GameOneUp::exeAppear()
{
    if (al::isFirstStep(this)) {
        al::startLayoutAnim(this, "Appear");
        al::stopSeByName(&((al::IUseAudioKeeper&)*this), "SeSy1Up", 0);
        s32 curPlayerLeftNum = rp::getPlayerLeftNum();
        s32 playerLeftNum = mPlayerLeftNum;
        if ((playerLeftNum >= 0x456 || curPlayerLeftNum < 0x456) && (playerLeftNum >= 0x3E8 || curPlayerLeftNum < 0x3E8)) {
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSy1Up");
        } else {
            al::startSeByName(&((al::IUseAudioKeeper&)*this), "SeSy1000Up");
        }
        mPlayerLeftNum = curPlayerLeftNum;
    }
    if (!al::isLayoutAnimEnd(this)) return;
    kill();
}
