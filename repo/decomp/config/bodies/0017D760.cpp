void CourseSelectScene::drawUpperLayout(sead::Camera* camera, sead::Projection* projection, bool isLeftEye)
{
    al::LayoutStereoCamera* layoutCamera = rp::getUpperLayoutCamera(mLayoutKit);

    rp::setLayoutProjection(mLayoutKit, isLeftEye, true);
    al::drawKit(mLiveActorKit, "\202\121\202\143\203\101\203\103\203\122\203\223\201\151\217\343\211\346\226\312\201\152" /* ２Ｄアイコン（上画面） */);
    if (isLeftEye) {
        mLiveActorKit->mEffectSystem->drawGroup(layoutCamera->mProjectionLeft, layoutCamera->mViewLeft, 2);
    } else {
        mLiveActorKit->mEffectSystem->drawGroup(layoutCamera->mProjectionRight, layoutCamera->mViewRight, 2);
    }

    rp::setLayoutProjection(mLayoutKit, isLeftEye, false);
    al::drawKit(mLiveActorKit, "\202\121\202\143\203\170\201\133\203\130\201\151\217\343\211\346\226\312\201\152" /* ２Ｄベース（上画面） */);

    al::clearTopScreenDepth();
    mLayout->drawFrame(&camera->mMatrix);
    sGraphics->lockDrawContext();
    mLiveActorKit->mModelRenderer->startRecord(camera, projection);
    al::drawKit(mLiveActorKit, "\202\122\202\143\201\151\203\101\203\103\203\145\203\200\203\130\203\147\203\142\203\116\201\152" /* ３Ｄ（アイテムストック） */);
    nngxUpdateState(0x3FFF);
    sGraphics->unlockDrawContext();

    al::drawKit(mLiveActorKit, "\202\121\202\143\201\151\217\343\211\346\226\312\201\152" /* ２Ｄ（上画面） */);
    if (isLeftEye) {
        mLiveActorKit->mEffectSystem->drawGroup(layoutCamera->mProjectionLeft, layoutCamera->mViewLeft, 3);
    } else {
        mLiveActorKit->mEffectSystem->drawGroup(layoutCamera->mProjectionRight, layoutCamera->mViewRight, 3);
    }
}
