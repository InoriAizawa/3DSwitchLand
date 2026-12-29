void TitleScene::init()
{
    al::initRandomSeed(0);
    initAndLoadStageResource("TitleStage", 1, NULL);
    initSceneObjHolder();
    initActorFactory();
    initLiveActorKit();
    initCameraDirector();
    initLayoutKit();
    mLayoutKit->createLayoutCameraInfo();

    al::LayoutInitInfo layoutInitInfo;
    al::initLayoutInitInfo(&layoutInitInfo, mLiveActorKit);
    al::ByamlIter placementInfo;
    al::ActorInitInfo actorInitInfo;
    al::initActorInitInfo(&actorInitInfo, placementInfo, &layoutInitInfo, mLiveActorKit);

    mWipe = new DualWipe("\224\222\203\164\203\106\201\133\203\150" /* 白フェード */, "WipeFadeWhite", "WipeFadeWhiteD", layoutInitInfo, 0);
    initSound("TitleStage", 0, (al::SoundListenerTarget*)&sSoundListenerTargetPlayer, "\211\302\225\317\222\206\212\324\210\312\222\165" /* 可変中間位置 */, "TitleScene", 4);
    al::createSceneObj(cSceneObjId_TimerSePlayer);
    rp::createCameraShaker(mCameraDirector->mProjection);

    ItemDirector* itemDirector = new ItemDirector(false, false, 2);
    itemDirector->initCoinCharger(layoutInitInfo);
    al::setSceneObj((al::ISceneObj*)itemDirector, cSceneObjId_ItemDirector);
    mPlayerHolder = (PlayerHolder*)al::createSceneObj(cSceneObjId_PlayerHolder);
    al::setSceneObj((al::ISceneObj*)new CommonLayoutHolder(), cSceneObjId_CommonLayoutHolder);

    initAreaObj();
    initFog(mStageResourceKeeper->getResourceDesign(), 1);
    initLight(mStageResourceKeeper->getResourceDesign(), 1);
    initPlayer(mStageResourceKeeper->getResourceMap(), actorInitInfo);
    al::initPlacementMap(this, mStageResourceKeeper->getResourceDesign(), actorInitInfo, "ObjInfo");
    al::initPlacementMap(this, mStageResourceKeeper->getResourceSound(), actorInitInfo, "ObjInfo");
    al::initPlacementMap(this, mStageResourceKeeper->getResourceMap(), actorInitInfo, "ObjInfo");
    rp::getCommonLayoutHolder()->createLayouts(layoutInitInfo);
    mPlayerHolder->setPlayer(mPlayer);
    initCamera(mStageResourceKeeper->getResourceMap());

    al::createPadReplayWrapper(0);
    mPadDataPlayer = new al::PadDataPlayer();
    mTitleLogo = new TitleLogo(layoutInitInfo);
    mTitleLogo->kill();
    mTitleMenu = new TitleMenu(layoutInitInfo);
    mTitleMenu->kill();
    mStateStreetPass = new TitleSceneStateStreetPass(this, layoutInitInfo);
    mStateStreetPass->init();
    mStateStreetPass->kill();
    mFileSelectMenu = new FileSelectMenu(&layoutInitInfo);
    mFileSelectMenu->kill();

    endInit(actorInitInfo);
    mLiveActorKit->endInit();
    initNerve(&sTitleSceneNrvLoadSaveData, 0);
}
