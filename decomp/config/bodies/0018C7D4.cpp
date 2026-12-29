bool StageClearInfo::countTime()
{
    if (mTimeLeft <= 0) return true;

    mTimeLeft--;
    setTimeText(mTimeCounter, "TxtTime", mTimeLeft);
    mCoinCountStep++;
    if (mCoinCountStep >= 10) {
        mCoinCountStep = 0;
        if (rp::addCoin_00138B60()) {
            if (mPlayerLeftNum == 1109) {
                al::startSeByName(mCoinCounter, "SeSy1000Up");
            } else if (mPlayerLeftNum == 999) {
                al::startSeByName(mCoinCounter, "SeSy1000Up");
            } else {
                al::startSeByName(mCoinCounter, "SeSy1Up");
            }
            mPlayerLeftNum++;
            mOneUpText->appear();
        }
        setCoinNumText(mCoinCounter, "TxtCoin", rp::getCoinNum());
        if (rp::getCoinNum() & 1) al::startLayoutAnim(mCoinCounter, "ResultFlash");
        al::startSeByName(mCoinCounter, "SeSyCoinCountUpResult");
    }
    if (mTimeLeft > 0) return false;

    al::startSeByName(mTimeCounter, "SeSyTimerCountDownResultEnd");
    return true;
}
