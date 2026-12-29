#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductStateStageNrvDestroy.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvCloseBackground.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvEnd.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvEula.hpp"
#include "Library/Sound/SoundName.hpp"
#include "Library/System/StreetPassSystemCheck.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void TitleSceneStateStreetPass::exeStart()
{
    TitleSceneStateStreetPassNrvEula* titleSceneStateStreetPassNrvEula;
    s32 v14;
    mIsWindowShown = false;
    s32 v = al::checkStreetPassBox();
    if (v == 1) return;
    if (v != 0) {
        mIsExistBox = false;
        if ((!rp::isEmptyAllFiles() || !mIsFirstTime) && !mIsConfig) {
            v14 = 0;
        } else {
            v14 = 1;
        }
        s32 v16 = rp::isExistStreetPassBox();
        s32 v17 = 0;
        if (v16 != v17) {
            v16 = mIsFirstTime;
            v17 = 0;
        }
        if (v16 == v17) {
            setExistStreetPassBox(false);
            if (v14 == 0) goto L72;
        } else {
            setExistStreetPassBox(false);
        }
        s32 v25 = rp::isEmptyAllFiles();
        s32 v26 = 0;
        bool isBackgroundClosed = mIsBackgroundClosed;
        if (v25 != v26) {
            v25 = mIsFirstTime;
            v26 = 0;
        }
        if (v25 == v26) {
            titleSceneStateStreetPassNrvEula = (TitleSceneStateStreetPassNrvEula*)&sTitleSceneStateStreetPassNrvBegin02;
            mIsWindowShown = true;
            if (!isBackgroundClosed) goto L6E;
            goto L6C;
        }
        titleSceneStateStreetPassNrvEula = (TitleSceneStateStreetPassNrvEula*)&sTitleSceneStateStreetPassNrvBegin00;
        mIsWindowShown = true;
        if (!isBackgroundClosed) goto L6E;
        goto L6C;
    }
    mIsExistBox = true;
    setExistStreetPassBox(true);
    if (!rp::isStreetPassRestrictedByParentalControl()) {
        if ((rp::isEulaAgreed() ^ 1) == 0) {
            mIsStreetPassAllowed = true;
            al::setNerve((al::LiveActor*)this, &sTitleSceneStateStreetPassNrvEnd);
            return;
        }
        if (mIsConfig || (mIsFirstTime && !rp::isEulaDisagreed())) {
            titleSceneStateStreetPassNrvEula = &sTitleSceneStateStreetPassNrvEula;
            bool v10 = mIsBackgroundClosed;
            mIsWindowShown = true;
            if (v10) goto L6C;
            goto L6E;
        }
    } else if (mIsConfig || (mIsFirstTime && !rp::isEulaDisagreed())) {
        titleSceneStateStreetPassNrvEula = (TitleSceneStateStreetPassNrvEula*)&sTitleSceneStateStreetPassNrvParentalLock;
        bool v12 = mIsBackgroundClosed;
        mIsWindowShown = true;
        if (v12) goto L6C;
        goto L6E;
    }
L72:;
    mIsStreetPassAllowed = false;
    al::setNerve((al::LiveActor*)this, &sTitleSceneStateStreetPassNrvEnd);
    return;
L6E:;
    mNextNerve = titleSceneStateStreetPassNrvEula;
    al::setNerve((al::LiveActor*)this, &sTitleSceneStateStreetPassNrvCloseBackground);
    return;
L6C:;
    al::setNerve((al::LiveActor*)this, titleSceneStateStreetPassNrvEula);
}
