static void startGet(CounterCollectCoin* counter, s32 index)
{
    if (!counter->mIsAlive) counter->appear();

    al::Se* se = al::startSeByName(counter, "SeSyGetCollectCoin");
    s32 gotNum = 0;
    for (s32 i = 0; i < 3; i++) {
        if (counter->mIsGot[i]) gotNum++;
    }
    switch (gotNum) {
    case 0:
        al::setSeParam(se, 0, 0);
        break;
    case 1:
        al::setSeParam(se, 0, 1);
        break;
    case 2:
        al::setSeParam(se, 0, 2);
        al::startSeByName(counter, "SeSyCollectCoinComplete");
        break;
    }
    counter->mIsGot[index] = true;

    al::IUseEffectKeeper* effectUser = counter;
    switch (rp::getCollectCoinNum()) {
    case 1:
        al::emitEffect(effectUser, "Get1", NULL);
        break;
    case 2: {
        const char* effectNames[] = { "GetRare0", "GetRare1" };
        al::emitEffect(effectUser, effectNames[index], NULL);
        break;
    }
    case 3: {
        const char* effectNames[] = { "Get0", "Get1", "Get2" };
        al::emitEffect(effectUser, effectNames[index], NULL);
        break;
    }
    }
    rp::replaceTextChar(counter, "TxtCoin", index, true);
    al::setNerve((al::LiveActor*)counter, &sCounterCollectCoinNrvFlash);
}

void rp::startCollectCoinGet(s32 index)
{
    CounterHolder* counterHolder = (CounterHolder*)al::getSceneObj(cSceneObjId_CounterHolder);
    startGet(counterHolder->mCounterCollectCoin, index);
}
