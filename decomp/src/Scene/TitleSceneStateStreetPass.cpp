#include "Scene/TitleSceneStateStreetPassParts.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Item/ItemAppearUtil.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/WindowConfirm.hpp"
#include "Layout/WindowConfirmSingle.hpp"
#include "Layout/WipeHolderCloseEndSoftReset.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvEnd.hpp"
#include "Library/Nerve/TitleSceneStateStreetPassNrvStart.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Player/PlayerCollisionUtil.hpp"
#include "Save/GameDataCommonWrite.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "Save/GameDataHolderWrite.hpp"
#include "Scene/TitleScene.hpp"
#include "Scene/TitleSceneStateStreetPass.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

void rp::setStreetPassSettingShown()
{
    getGameDataHolder()->mCommonData->mIsStreetPassSettingShown = true;
}

bool rp::isStreetPassSettingShown()
{
    GameDataHolder* gameDataHolder = getGameDataHolder();
    return gameDataHolder->mCommonData->mIsStreetPassSettingShown;
}

void TitleSceneStateStreetPass::init()
{
    initNerve(&sTitleSceneStateStreetPassNrvStart, 0);
}

bool TitleSceneStateStreetPass::isEnd()
{
    s32 result;
    if (!al::isFirstStep((al::IUseNerve*)this) && al::isNerve((al::LiveActor*)this, &sTitleSceneStateStreetPassNrvEnd)) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

void TitleSceneStateStreetPass::appear()
{
    mIsDead = false;
    al::setNerve((al::LiveActor*)this, &sTitleSceneStateStreetPassNrvStart);
}

void TitleSceneStateStreetPassNrvStart::execute(al::NerveKeeper* a1)
{
    ((TitleSceneStateStreetPass*)a1->mHost)->exeStart();
}

TitleSceneStateStreetPass::TitleSceneStateStreetPass(TitleScene* scene, const al::LayoutInitInfo& info)
{
    mScene = scene;
    mPrevWindow = NULL;
    mNextNerve = NULL;
    mIsConfig = false;
    mIsBackgroundClosed = true;
    mIsExistBox = false;
    mIsStreetPassAllowed = false;
    mIsWindowShown = false;
    mBackground = new DualWipe("\202\267\202\352\202\277\202\252\202\242\220\335\222\350\224\167\214\151" /* すれちがい設定背景 */, "StreetPassBG", "StreetPassBGD", info, 0);
    mWindowSetting = rp::createWindowStreetPassSetting(info);
    mWindowBegin00 = rp::createWindowStreetPassBegin00(info);
    mWindowBegin01 = rp::createWindowStreetPassBegin01(info);
    mWindowBegin02 = rp::createWindowStreetPassBegin02(info);
    mWindowSuccess = rp::createWindowStreetPassSuccess(info);
    mWindowWireless = rp::createWindowStreetPassWireless(info);
    mWindowDisable = rp::createWindowStreetPassDisable(info);
    mWindowNotAvailable = rp::createWindowStreetPassNotAvailable(info);
    mWindowMessageBoxFull = rp::createWindowStreetPassMessageBoxFull(info);
    mWindowParentalLock = rp::createWindowStreetPassParentalLock(info);
    mIsFirstTime = rp::isStreetPassSettingShown() ^ 1;
    rp::setStreetPassSettingShown();
}

WindowConfirm* rp::createWindowStreetPassSetting(const al::LayoutInitInfo& info)
{
    return rp::createWindowConfirm("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\202\267\202\352\202\277\202\252\202\242\222\312\220\115\202\360\202\265\202\334\202\267\202\251" /* 確認ウインドウ:すれちがい通信をしますか */, "StreetPassSetting", info);
}

WindowConfirmSingle* rp::createWindowStreetPassBegin00(const al::LayoutInitInfo& info)
{
    return rp::createWindowConfirmSingle("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\202\267\202\352\202\277\202\252\202\242\212\112\216\156\212\155\224\10600" /* 確認ウインドウ:すれちがい開始確認00 */, "StreetPassBegin00", info);
}

WindowConfirmSingle* rp::createWindowStreetPassBegin01(const al::LayoutInitInfo& info)
{
    return rp::createWindowConfirmSingle("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\202\267\202\352\202\277\202\252\202\242\212\112\216\156\212\155\224\10601" /* 確認ウインドウ:すれちがい開始確認01 */, "StreetPassBegin01", info);
}

WindowConfirmSingle* rp::createWindowStreetPassBegin02(const al::LayoutInitInfo& info)
{
    return rp::createWindowConfirmSingle("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\202\267\202\352\202\277\202\252\202\242\212\112\216\156\212\155\224\10602" /* 確認ウインドウ:すれちがい開始確認02 */, "StreetPassBegin02", info);
}

WindowConfirmSingle* rp::createWindowStreetPassDisable(const al::LayoutInitInfo& info)
{
    return rp::createWindowConfirmSingle("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\202\267\202\352\202\277\202\252\202\242\226\263\214\370" /* 確認ウインドウ:すれちがい無効 */, "StreetPassDisable", info);
}

WindowConfirmSingle* rp::createWindowStreetPassSuccess(const al::LayoutInitInfo& info)
{
    return rp::createWindowConfirmSingle("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\202\267\202\352\202\277\202\252\202\242\220\254\214\367" /* 確認ウインドウ:すれちがい成功 */, "StreetPassSuccess", info);
}

WindowConfirmSingle* rp::createWindowStreetPassWireless(const al::LayoutInitInfo& info)
{
    return rp::createWindowConfirmSingle("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\226\263\220\374\203\130\203\103\203\142\203\140" /* 確認ウインドウ:無線スイッチ */, "StreetPassWireless", info);
}

WindowConfirmSingle* rp::createWindowStreetPassNotAvailable(const al::LayoutInitInfo& info)
{
    return rp::createWindowConfirmSingle("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\202\267\202\352\202\277\202\252\202\242\227\230\227\160\202\305\202\253\202\334\202\271\202\361" /* 確認ウインドウ:すれちがい利用できません */, "StreetPassNotAvailable", info);
}

WindowConfirmSingle* rp::createWindowStreetPassParentalLock(const al::LayoutInitInfo& info)
{
    return rp::createWindowConfirmSingle("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\202\267\202\352\202\277\202\252\202\242\203\171\203\101\203\214\203\223\203\136\203\213\203\215\203\142\203\116" /* 確認ウインドウ:すれちがいペアレンタルロック */, "StreetPassParentalLock", info);
}

WindowConfirmSingle* rp::createWindowStreetPassMessageBoxFull(const al::LayoutInitInfo& info)
{
    return rp::createWindowConfirmSingle("\212\155\224\106\203\105\203\103\203\223\203\150\203\105:\202\267\202\352\202\277\202\252\202\242BoxFull" /* 確認ウインドウ:すれちがいBoxFull */, "StreetPassMessageBoxFull", info);
}
