PauseMenu::PauseMenu(const char* name, const al::LayoutInitInfo& info)
    : al::LayoutActor(name), mButtonGroup(NULL), mUpperLayout(NULL), mConfirmWindow(NULL),
      mIsDisableCourseSelect(false), mIsDisableTitle(false)
{
    initNerve(&sPauseMenuNrvSelect, 0);
    al::initLayoutActor(this, info, "PauseMenu", NULL);
    mUpperLayout = al::createLayoutAppearWait("\203\174\201\133\203\131\203\201\203\152\203\205\201\133[\217\343]" /* ポーズメニュー[上] */, "HeadPause", info);
    al::createPaneGroup(this, "InOut", 1);
    mButtonGroup = rp::createButtonGroupUseCursor(info);
    rp::addButton(mButtonGroup, this, "Button1", "\203\173\203\136\203\223\201\106\203\122\203\223\203\145\203\102\203\152\203\205\201\133" /* ボタン：コンティニュー */, 0, "PauseMenuButton");
    rp::addButton(mButtonGroup, this, "Button2", "\203\173\203\136\203\223\201\106\203\122\201\133\203\130\203\132\203\214\203\116\203\147" /* ボタン：コースセレクト */, 1, "PauseMenuButton");
    rp::addButton(mButtonGroup, this, "Button3", "\203\173\203\136\203\223\201\106\203\136\203\103\203\147\203\213" /* ボタン：タイトル */, 2, "PauseMenuButton");
}
