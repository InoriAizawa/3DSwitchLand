#include "Library/Nerve/TitleSceneStateStreetPassNrvEula.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/WindowConfirmSingle.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvCreate.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvEnd.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvNotAvailable.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/AppletErrEula.hpp"
#include "Library/Nn/AppletTransition.hpp"
#include "Library/System/Language.hpp"
#include "Raw.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

// Shows the agreement that StreetPass needs; says whether the player agreed.
bool rp::startEulaApplet(bool isHomeButton, bool isSoftwareReset)
{
    s32 bfa0[996];
    s32 eulaLanguage;
    nn::applet::preloadErrEula();
    nn::applet::waitForPreloadedErrEula();
    nn::applet::initErrEulaParam((ErrEulaParam*)bfa0);
    field<u8>(bfa0, 0xEE4) = isHomeButton;
    field<u16>(bfa0, 0x8) = 1;
    field<u8>(bfa0, 0xEE5) = isSoftwareReset;
    field<u16>(bfa0, 0xA) = 0;
    field<u8>(bfa0, 0xEE6) = 0;
    field<s32>(bfa0, 0x0) = 2;
    s32 language = al::getLanguage();
    if (language == 0xA) {
        eulaLanguage = 0xB;
    } else {
        if (language > 0xA) {
            if (language == 0x25) goto L41;
            if (language > 0x25) {
                if (language == 0x36) {
                    eulaLanguage = 7;
                    goto L36;
                }
                if (language == 0x47) {
                    eulaLanguage = 8;
                    goto L36;
                }
            } else {
                if (language == 16) {
                    eulaLanguage = 1;
                    goto L36;
                }
                if (language == 0x21) goto L3F;
                if (language == 0x22) goto L43;
            }
        } else {
            switch (language) {
            case 1:
                goto L3F;
            case 2:
                goto L43;
            case 3:
                eulaLanguage = 4;
                goto L36;
            case 4:
                eulaLanguage = 5;
                goto L36;
            case 5:
                goto L41;
            case 8:
                eulaLanguage = 9;
                goto L36;
            case 9:
                eulaLanguage = 0xA;
                goto L36;
            case 0: case 6: case 7: default:
                break;
            }
        }
        eulaLanguage = 0;
        goto L36;
    L3F:;
        eulaLanguage = 2;
        goto L36;
    L43:;
        eulaLanguage = 3;
        goto L36;
    L41:;
        eulaLanguage = 6;
    }
L36:;
    field<u16>(bfa0, 0xA) = eulaLanguage;
    nn::applet::startErrEula((u8*)((s32)bfa0 + 0xF80), (ErrEulaParam*)bfa0);
    s32 v11 = field<s32>(bfa0, 0xF70);
    if (v11 != 1) v11 = 0;
    return v11;
}

void TitleSceneStateStreetPassNrvEula::execute(al::NerveKeeper* a1)
{
    TitleSceneStateStreetPass* host = (TitleSceneStateStreetPass*)a1->mHost;
    WindowConfirmSingle* prevWindow = host->mPrevWindow;
    if (prevWindow && prevWindow->mIsAlive) return;
    if (!rp::startEulaApplet(false, false)) {
        al::setNerve((al::LiveActor*)host, &sTitleSceneStateStreetPassNrvNotAvailable);
        return;
    }
    if (!host->mIsExistBox) {
        al::setNerve((al::LiveActor*)host, &sTitleSceneStateStreetPassNrvCreate);
        return;
    }
    host->mIsStreetPassAllowed = true;
    al::setNerve((al::LiveActor*)host, &sTitleSceneStateStreetPassNrvEnd);
}
