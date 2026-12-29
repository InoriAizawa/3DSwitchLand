PauseMenuMap::PauseMenuMap(const char* name, const al::LayoutInitInfo& info)
    : al::LayoutActor(name), mButtonGroup(NULL), mUpperLayout(NULL), unk38(0)
{
    initNerve(&sPauseMenuMapNrvWait, 0);
    al::initLayoutActor(this, info, "PauseMenuMap", NULL);
    mUpperLayout = al::createLayoutAppearWait("\203\174\201\133\203\131\203\201\203\152\203\205\201\133[\217\343]" /* ポーズメニュー[上] */, "HeadPause", info);
    al::createPaneGroup(this, "InOut", 1);
    mButtonGroup = rp::createButtonGroupUseCursor(info);
    rp::addButton(mButtonGroup, this, "Button1", "\203\173\203\136\203\223\201\106\203\122\203\223\203\145\203\102\203\152\203\205\201\133" /* ボタン：コンティニュー */, 0, "PauseMenuButton");
    rp::addButton(mButtonGroup, this, "Button2", "\203\173\203\136\203\223\201\106\203\132\201\133\203\165\203\107\203\223\203\150" /* ボタン：セーブエンド */, 1, "PauseMenuButtonSave");
}
