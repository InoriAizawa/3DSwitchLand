#include "Library/Action/ActionAnimCtrlFrameMax.hpp"

#include "Library/Action/ActionAnimCtrlPlayingAction.hpp"
#include "Library/Action/ActionAnimType.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "Types.hpp"

f32 al::ActionAnimCtrl::getActionFrameRate()
{
    al::ActionAnimInfo* currentInfo = mCurrentInfo;
    al::LiveActor* actor = mActor;
    if (!currentInfo) return al::getAnimFrameRate(actor, cActionAnimType_None);
    return al::getAnimFrameRate(actor, currentInfo->mActionAnimType);
}

bool al::ActionAnimCtrl::isExistAction(const char* actionName)
{
    s32 v2;
    al::ActionAnimInfo* infos;
    s32 i = 0;
    if (mInfoNum > 0) {
        for (;;) {
            infos = mInfos[i];
            if (al::isEqualString(infos->mActionName, actionName)) break;
            i++;
            if (mInfoNum <= i) goto L17;
        }
        if (infos) {
            v2 = 1;
            return v2;
        }
    }
L17:;
    v2 = 0;
    return v2;
}
