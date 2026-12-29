#include "Layout/PhotoAlbumMenuParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupCreate.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/CounterWorld.hpp"
#include "Layout/FileInfo.hpp"
#include "Layout/PhotoAlbumMenu.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/PhotoAlbumMenuNrvAppear.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PhotoAlbumMenu::init(const al::LayoutInitInfo& info)
{
    al::initLayoutActor(this, info, "PhotoAlbumMenu", NULL);
    ButtonGroup* buttonGroup = rp::createButtonGroup((al::LayoutInitInfo*)&info);
    mButtonGroup = buttonGroup;
    rp::addButton(buttonGroup, this, "Button1", "\221\117\203\173\203\136\203\223" /* 前ボタン */, 0, "AlbumMenuPrevButton");
    rp::addButton(mButtonGroup, this, "Button2", "\216\237\203\173\203\136\203\223" /* 次ボタン */, 1, "AlbumMenuNextButton");
    rp::addButton(mButtonGroup, this, "ButtonSave", "\203\132\201\133\203\165\203\173\203\136\203\223" /* セーブボタン */, 2, "AlbumMenuSaveButton");
    rp::addButton(mButtonGroup, this, "ButtonBack", "\226\337\202\350\203\173\203\136\203\223" /* 戻りボタン */, 3, "ButtonBackButton");
    initNerve(&sPhotoAlbumMenuNrvAppear, 0);
    updatePage();
    kill();
}

void PhotoAlbumMenu::appear()
{
    al::setNerve((al::LiveActor*)this, &sPhotoAlbumMenuNrvAppear);
    al::LayoutActor::appear();
    updatePage();
}

PhotoAlbumMenu::PhotoAlbumMenu(s32 photoNum)
    : al::LayoutActor("\216\312\220\136\203\101\203\213\203\157\203\200\203\201\203\152\203\205\201\133" /* 写真アルバムメニュー */)
{
    mButtonGroup = NULL;
    mSelectIndex = 0;
    mPhotoNum = photoNum;
    mIsSavable = NULL;
    if (photoNum > 0) {
        void* p = operator new[](photoNum);
        mIsSavable = (bool*)p;
        s32 photoNum2 = mPhotoNum;
        if (photoNum2 > 0) {
            s32 v3 = photoNum2 & 1;
            s32 v4 = v3;
            if (v4 == 1) field<u8>(p, 0x0) = 1;
            s32 photoNum3 = mPhotoNum;
            s32 v5 = v4 == 1 ? 1 : 0;
            if (photoNum3 > v3) {
                do {
                    v3 += 2;
                    mIsSavable[v5] = true;
                    mIsSavable[v5 + 1] = true;
                    v5 += 2;
                } while (mPhotoNum > v3);
            }
        }
    }
}

void PhotoAlbumMenu::updatePage()
{
    sead::WFormatFixedSafeString<8> wFormatFixedSafeString(L"%2d", mSelectIndex + 1);
    al::setPaneString(this, sead::SafeString("TxtPage"), wFormatFixedSafeString.cstr(), 0);
    ButtonGroup* buttonGroup = mButtonGroup;
    if (!mIsSavable[mSelectIndex]) {
        rp::disableButton(buttonGroup, 2);
        return;
    }
    rp::enableButton(buttonGroup, 2);
}

void PhotoAlbumMenuNrvAppear::execute(al::NerveKeeper* a1)
{
    PhotoAlbumMenu* host = (PhotoAlbumMenu*)a1->mHost;
    if (al::isFirstStep(host)) al::startLayoutAnim(host, "Appear");
}
