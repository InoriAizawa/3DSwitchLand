void StageScene::init()
{
    const char* bac;
    s32 ba0[2];
    s32 bottomCameraParam[7];
    s32 b28[2];
    ProductStageStartParam* startParam = mStartParam;
    if (startParam->getCourseType() == cCourseType_MysteryBox) rp::createMiiParts();
    setCurrentScene();
    ProductStageStartParam* startParam2 = mStartParam;
    const char* stageName = startParam2->getStageName();
    ProductStageStartParam* startParam3 = mStartParam;
    s32 scenarioNo = startParam3->getScenario();
    al::initRandomSeed(al::calcHashCode(stageName));
    initAndLoadStageResource(stageName, scenarioNo, NULL);
    initSceneObjHolder();
    initActorFactory();
    initLiveActorKit();
    initCameraDirector();
    s32 v18 = data_003B1C3C;
    s32 v19 = data_003B1C40;
    s32 v21 = data_003B1C44;
    s32 v20 = data_003B1C48;
    s32 v22 = data_003B1C4C;
    s32 v23 = data_003B1C50;
    field<s32>(bottomCameraParam, 0x18) = data_003B1C54;
    field<s32>(bottomCameraParam, 0x0) = v18;
    field<s32>(bottomCameraParam, 0x4) = v19;
    field<s32>(bottomCameraParam, 0x8) = v21;
    field<s32>(bottomCameraParam, 0xC) = v20;
    field<s32>(bottomCameraParam, 0x10) = v22;
    field<s32>(bottomCameraParam, 0x14) = v23;
    field<f32>(bottomCameraParam, 0x0) = -52.0f;
    field<f32>(bottomCameraParam, 0x4) = 78.0f;
    field<f32>(bottomCameraParam, 0x8) = 0.0f;
    void* p2 = operator new(0x2C);
    void* p3 = p2;
    if (p3) {
        new (p3) BottomScreenCamera("\211\272\211\346\226\312\202\122\202\143\203\112\203\201\203\211" /* 下画面３Ｄカメラ */, *(BottomScreenCameraParam*)bottomCameraParam, al::getTopScreenAspect());
        p2 = p3;
    }
    mBottomScreenCamera = (BottomScreenCamera*)p2;
    initLayoutKit();
    mLayoutKit->createLayoutCameraInfo();
    al::LayoutInitInfo layoutInitInfo;
    al::initLayoutInitInfo(&layoutInitInfo, mLiveActorKit);
    al::ByamlIter byamlIter;
    al::ActorInitInfo actorInitInfo2;
    al::initActorInitInfo(&actorInitInfo2, byamlIter, &layoutInitInfo, mLiveActorKit);
    mScreenFade = new ScreenColorFade();
    rp::createCameraShaker(mCameraDirector->mProjection);
    al::ISceneObj* iSceneObj = al::createSceneObj(cSceneObjId_StageInfo);
    ((StageInfo*)iSceneObj)->init(stageName, scenarioNo);
    bool isSpecialWorldStage = false;
    CourseId::fromStartParam((CourseId*)b28, mStartParam);
    if (((CourseId*)b28)->isSpecialWorld()) {
        CourseId::fromStartParam((CourseId*)ba0, mStartParam);
        if (((CourseId*)ba0)->isStage()) isSpecialWorldStage = true;
    }
    CourseId::fromStartParam((CourseId*)ba0, mStartParam);
    bool isMysteryBoxLong = ((CourseId*)ba0)->isMysteryBox() && rp::isMysteryBoxReceived() && rp::isMysteryBoxLongStage();
    CourseId::fromStartParam((CourseId*)ba0, mStartParam);
    bool isMysteryBoxShort = ((CourseId*)ba0)->isMysteryBox() && !rp::isMysteryBoxLongStage();
    s32 powerUpItemNum = ((StageInfo*)iSceneObj)->getPowerUpItemNum();
    ItemDirector* itemDirector = new ItemDirector(isSpecialWorldStage, isMysteryBoxLong, powerUpItemNum);
    if (isMysteryBoxShort) itemDirector->mIsValidPopCoin = false;
    al::setSceneObj((al::ISceneObj*)itemDirector, cSceneObjId_ItemDirector);
    itemDirector->initCoinCharger(layoutInitInfo);
    initSound(stageName, scenarioNo, &sSoundListenerTargetPlayer, "\211\302\225\317\222\206\212\324\210\312\222\165" /* 可変中間位置 */, "StageScene", 4);
    al::getSceneAudio()->initStageSe(stageName);
    al::getSceneAudio()->initWaterSoundModifier();
    if (rp::isShortStageTimer()) rp::setHurryUpBgmDisabled(true);
    al::createSceneObj(cSceneObjId_TimerSePlayer);
    mSoundListenerChanger = new SoundListenerChanger();
    al::ISceneObj* iSceneObj3 = al::createSceneObj(cSceneObjId_PatapataWingWarper);
    if (iSceneObj3) iSceneObj3 = (al::ISceneObj*)((u8*)iSceneObj3 + -0x8);
    mPatapataWingWarper = (PatapataWingWarper*)(void*)iSceneObj3;
    field<s32>(iSceneObj3, 0x28) = (s32)mScreenFade;
    mPlayerHolder = (PlayerHolder*)al::createSceneObj(cSceneObjId_PlayerHolder);
    mMissText = new al::SimpleLayoutAppear("\203\176\203\130\203\145\203\114\203\130\203\147" /* ミステキスト */, "HeadMiss", layoutInitInfo, NULL);
    void* p9 = operator new(0x38);
    void* p10 = p9;
    if (p10) {
        CourseId::fromStartParam((CourseId*)ba0, mStartParam);
        new (p10) CourseClear(layoutInitInfo, *(CourseId*)ba0);
        p9 = p10;
    }
    mCourseClearText = (CourseClear*)p9;
    mTimeUpText = new al::SimpleLayoutAppear("\203\136\203\103\203\200\203\101\203\142\203\166\203\145\203\114\203\130\203\147" /* タイムアップテキスト */, "HeadTimeUp", layoutInitInfo, NULL);
    mPauseMenu = new PauseMenu("\203\174\201\133\203\131\203\201\203\152\203\205\201\133" /* ポーズメニュー */, layoutInitInfo);
    mCinemaFrame = new al::SimpleLayoutAppearWaitEnd("\203\126\203\154\203\175\203\164\203\214\201\133\203\200" /* シネマフレーム */, "CinemaFrame", layoutInitInfo, NULL);
    ProductStageStartParam* startParam4 = mStartParam;
    if (startParam4->vf1C() == 0) mPauseMenu->mIsDisableTitle = true;
    mWipeRing = new WipeRing(layoutInitInfo);
    void* p17 = operator new(0x24);
    void* p18 = p17;
    if (p18) {
        CourseId::fromStartParam((CourseId*)ba0, mStartParam);
        new (p18) CounterHolder(&layoutInitInfo, *(CourseId*)ba0);
        p17 = p18;
    }
    al::setSceneObj((al::ISceneObj*)p17, cSceneObjId_CounterHolder);
    CommonLayoutHolder* p19 = new CommonLayoutHolder();
    al::setSceneObj((al::ISceneObj*)p19, cSceneObjId_CommonLayoutHolder);
    rp::useGuideView3D();
    al::ISceneObj* iSceneObj4 = al::createSceneObj(cSceneObjId_ItemStockDirector);
    if (iSceneObj4) iSceneObj4 = (al::ISceneObj*)((u8*)iSceneObj4 + -0x8);
    mItemStockDirector = (ItemStockDirector*)(void*)iSceneObj4;
    ((ItemStockDirector*)(void*)iSceneObj4)->init(actorInitInfo2, layoutInitInfo);
    void* p20 = new CounterTimeLimit(&layoutInitInfo);
    mCounterTimeLimit = (CounterTimeLimit*)p20;
    if (p20) p20 = (u8*)p20 + 0x30;
    al::setSceneObj((al::ISceneObj*)p20, cSceneObjId_CounterTimeLimit);
    initAreaObj();
    initFog(mStageResourceKeeper->getResourceDesign(), scenarioNo);
    initLight(mStageResourceKeeper->getResourceDesign(), scenarioNo);
    initPlayer(mStageResourceKeeper->getResourceMap(), actorInitInfo2);
    al::initPlacementMap(this, mStageResourceKeeper->getResourceDesign(), actorInitInfo2, "ObjInfo");
    al::initPlacementMap(this, mStageResourceKeeper->getResourceSound(), actorInitInfo2, "ObjInfo");
    al::initPlacementMap(this, mStageResourceKeeper->getResourceMap(), actorInitInfo2, "ObjInfo");
    initGoal(mStageResourceKeeper->getResourceMap(), actorInitInfo2);
    al::Resource* resource = mStageResourceKeeper->getResourceMap();
    if (!mStartEvent) {
        al::ByamlIter byamlIter2;
        if (al::tryGetPlacementInfo(&byamlIter2, resource, "StartEventObjInfo") && !rp::isOnSessionFlag("\203\130\203\145\201\133\203\127\212\112\216\156\203\146\203\202\216\300\215\163" /* ステージ開始デモ実行 */) && byamlIter2.getSize() > 0) {
            al::ByamlIter byamlIter3;
            if (byamlIter2.tryGetIterByIndex(&byamlIter3, 0)) {
                bac = NULL;
                if (al::tryGetObjectName(&bac, byamlIter3)) {
                    void* p21 = rp::findStartEventCreator(bac);
                    if (p21) {
                        al::ActorInitInfo actorInitInfo;
                        al::initActorInitInfo(&actorInitInfo, &byamlIter3, actorInitInfo2);
                        s32 v127 = ((s32 (*)(s32))p21)((s32)bac);
                        mStartEvent = (StartEvent*)v127;
                        vcall<void>(v127, 0x4, (s32)&actorInitInfo);
                    }
                }
            }
        }
    }
    mPlayerHolder->setPlayer(mPlayerActor);
    initCamera(mStageResourceKeeper->getResourceMap());
    rp::getCommonLayoutHolder()->createLayouts(layoutInitInfo);
    if (mMysteryBoxRuleObj) mPauseMenu->setKinopioHouse();
    CourseId::fromStartParam((CourseId*)ba0, mStartParam);
    if (((CourseId*)ba0)->isChampionship()) rp::killCounterCollectCoin();
    StageSceneStateGameOver* p22 = new StageSceneStateGameOver((s32)this, (s32)mStartParam);
    mGameOverState = p22;
    (p22)->init(actorInitInfo2);
    endInit(actorInitInfo2);
    mLiveActorKit->endInit();
    initNerve(&sStageSceneNrvOpeningDemo, 4);
    al::initNerveState((al::IUseNerve*)this, mGameOverState, &sStageSceneNrvGameOver, "\203\121\201\133\203\200\203\111\201\133\203\157\201\133\217\363\221\324" /* ゲームオーバー状態 */);
    al::waitFileLoadDoneAll();
}
