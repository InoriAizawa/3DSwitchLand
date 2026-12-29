static f32 calcDistance(const sead::Vector3f& a, const sead::Vector3f& b)
{
    f32 x = a.x - b.x;
    f32 y = a.y - b.y;
    f32 z = a.z - b.z;
    return __builtin_sqrtf(x * x + y * y + z * z);
}

void RailCamera::calcNearestRailPos(sead::Vector3f* outPos)
{
    const f32 cInterval = 10.0f;
    const s32 cSearchNum = 10;

    s32 currentIndex = (s32)(mRailKeeper->mRailRider->mCoord * 0.1f);
    s32 index = currentIndex - cSearchNum;
    s32 endIndex = currentIndex + cSearchNum;
    s32 lastIndex = (s32)(mRailKeeper->mRail->getTotalLength() * 0.1f);
    if (index < 0) index = 0;
    if (endIndex >= lastIndex) endIndex = lastIndex;

    f32 nearestIndex = currentIndex;
    sead::Vector3f nearestPos = sead::Vector3f::zero;
    mRailKeeper->mRail->calcPos(&nearestPos, nearestIndex * cInterval);
    f32 nearestDistance = calcDistance(nearestPos, rp::getPlayerPos());
    for (; index < endIndex; index++) {
        sead::Vector3f pos = sead::Vector3f::zero;
        mRailKeeper->mRail->calcPos(&pos, index * cInterval);
        f32 distance = calcDistance(pos, rp::getPlayerPos());
        if (distance < nearestDistance) {
            nearestDistance = distance;
            nearestIndex = index;
            nearestPos = pos;
        }
    }

    mRailKeeper->mRailRider->setCoord(nearestIndex * cInterval);
    *outPos = mRailKeeper->mRailRider->mPosition;
}
