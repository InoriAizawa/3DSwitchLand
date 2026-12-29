WipeRing::WipeRing(const al::LayoutInitInfo& info)
    : al::WipeSimple("\212\333\203\217\203\103\203\166" /* 丸ワイプ */, "WipeRing", info, NULL), mLowerRing(NULL)
{
    mLowerRing = al::createLayoutAppearWait("\203\217\203\103\203\166\203\212\203\223\203\117[\211\272]" /* ワイプリング[下] */, "WipeRingD", info);
}
