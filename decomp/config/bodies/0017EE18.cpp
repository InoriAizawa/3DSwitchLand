void KinopioHouseScene::init()
{
    rp::createMiiParts();
    setCurrentScene();
    const char* stageName = mStartParam->getStageName();
    s32 scenario = mStartParam->getScenario();
    initAndLoadStageResource(stageName, scenario, NULL);
    initSceneObjHolder();
    initActorFactory();
    initLiveActorKit();
    initCameraDirector();

    BottomScreenCameraParam cameraParam;
    cameraParam.mTarget.x = -52.0f;
    cameraParam.mTarget.y = 78.0f;
    cameraParam.mTarget.z = 0.0f;
    cameraParam.mDistance = 1800.0f;
    cameraParam.mPitchDegree = 5.0f;
    cameraParam.mYawDegree = 0.0f;
    cameraParam.mFovyDegree = 10.0f;
    mBottomScreenCamera = new BottomScreenCamera("\211\272\211\346\226\312\202\122\202\143\203\112\203\201\203\211" /* 下画面３Ｄカメラ */, cameraParam, al::getTopScreenAspect());
    initLayoutKit();
    mLayoutKit->createLayoutCameraInfo();

    al::LayoutInitInfo layoutInitInfo;
    al::initLayoutInitInfo(&layoutInitInfo, mLiveActorKit);
    al::ByamlIter placementInfo;
    al::ActorInitInfo actorInitInfo;
    al::initActorInitInfo(&actorInitInfo, placementInfo, &layoutInitInfo, mLiveActorKit);

    mScreenFade = new ScreenColorFade();
    initSound(stageName, scenario, (al::SoundListenerTarget*)&sSoundListenerTargetPlayer, "\211\302\225\317\222\206\212\324\210\312\222\165" /* 可変中間位置 */, "KinopioHouseScene", 4);
    rp::createCameraShaker(mCameraDirector->mProjection);

    ItemDirector* itemDirector = new ItemDirector(false, false, 2);
    itemDirector->initCoinCharger(layoutInitInfo);
    al::setSceneObj((al::ISceneObj*)itemDirector, cSceneObjId_ItemDirector);
    CourseId courseId;
    al::setSceneObj((al::ISceneObj*)new CounterHolder(&layoutInitInfo, *CourseId::fromStartParam(&courseId, mStartParam)), cSceneObjId_CounterHolder);
    if (!al::isEqualString(mStartParam->getStageName(), "KinopioHouseAlbumStage")) {
        const char* gameOver = "KinopioGameOver*";
        if (!sead::isMatchPattern(stageName, &gameOver)) mPresentMessage = new KinopioHousePresentMessage(layoutInitInfo);
    }
    rp::killCounterCollectCoin();
    const char* gameOver = "KinopioGameOver*";
    if (sead::isMatchPattern(stageName, &gameOver)) rp::killCounterWorld();
    al::setSceneObj((al::ISceneObj*)new CommonLayoutHolder(), cSceneObjId_CommonLayoutHolder);
    rp::useMessageWindow();
    rp::useGuideView3D();
    mItemStockDirector = static_cast<ItemStockDirector*>(al::createSceneObj(cSceneObjId_ItemStockDirector));
    mItemStockDirector->init(actorInitInfo, layoutInitInfo);
    mPlayerHolder = (PlayerHolder*)al::createSceneObj(cSceneObjId_PlayerHolder);

    mPauseMenu = new PauseMenu("\203\174\201\133\203\131\203\201\203\152\203\205\201\133" /* ポーズメニュー */, layoutInitInfo);
    mPauseMenu->setKinopioHouse();
    const char* gameOverRevival = "KinopioGameOver*";
    if (sead::isMatchPattern(stageName, &gameOverRevival) && !al::isEqualString(stageName, "KinopioGameOverRevivalStage")) {
        mGuidePlay = new al::SimpleLayoutAppearWait("\221\200\215\354\203\113\203\103\203\150" /* 操作ガイド */, "GuidePlay", layoutInitInfo);
        mGuidePlay->kill();
    }

    initAreaObj();
    initFog(mStageResourceKeeper->getResourceDesign(), scenario);
    initLight(mStageResourceKeeper->getResourceDesign(), scenario);

    al::Resource* mapResource = mStageResourceKeeper->getResourceMap();
    al::ByamlIter startInfoIter;
    if (al::tryGetPlacementInfo(&startInfoIter, mapResource, "StartInfo")) {
        s32 checkpointIndex = rp::getCheckpointIndex();
        s32 startNum = startInfoIter.getSize();
        al::ByamlIter playerStartIter;
        for (s32 i = 0; i < startNum; i++) {
            al::ByamlIter startIter;
            startInfoIter.tryGetIterByIndex(&startIter, i);
            s32 marioNo = -1;
            startIter.tryGetIntByKey(&marioNo, "MarioNo");
            if (marioNo == checkpointIndex) playerStartIter = startIter;
        }

        al::ActorInitInfo playerInitInfo;
        al::initActorInitInfo(&playerInitInfo, &playerStartIter, actorInitInfo);
        mPlayerActor = new PlayerActor(mCameraDirector->mBaseLookAtCamera);
        mPlayerActor->initPlayer(playerInitInfo, PlayerActorInitInfo());
        setPlayerActor(mPlayerActor);
        rp::changePlayerFigureToStart();
    }

    al::initPlacementMap(this, mStageResourceKeeper->getResourceDesign(), actorInitInfo, "ObjInfo");
    al::initPlacementMap(this, mStageResourceKeeper->getResourceSound(), actorInitInfo, "ObjInfo");
    al::initPlacementMap(this, mStageResourceKeeper->getResourceMap(), actorInitInfo, "ObjInfo");
    initGoal(mStageResourceKeeper->getResourceMap(), actorInitInfo);
    mPlayerHolder->setPlayer(mPlayerActor);
    initCamera(mStageResourceKeeper->getResourceMap());
    rp::getCommonLayoutHolder()->createLayouts(layoutInitInfo);

    endInit(actorInitInfo);
    mLiveActorKit->endInit();
    initNerve(&sKinopioHouseSceneNrvWait, 0);
}
