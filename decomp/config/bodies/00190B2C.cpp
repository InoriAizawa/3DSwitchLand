bool al::isFallNextMove(const sead::Vector3f& trans, const sead::Vector3f& velocity, const sead::Vector3f& gravity, f32 frontDistance, f32 upDistance, f32 downDistance)
{
    if (al::isNearZero(gravity, 0.001f)) return false;

    sead::Vector3f front;
    al::verticalizeVec(&front, gravity, velocity);
    if (al::isNearZero(front, 0.001f)) return false;
    al::normalize(&front);
    front.setMul(front, frontDistance);

    // From above the place in front down to below it.
    sead::Vector3f nextTrans;
    nextTrans.setAdd(front, trans);
    sead::Vector3f down;
    down.setMul(gravity, upDistance);
    sead::Vector3f start;
    start.setSub(nextTrans, down);
    al::Triangle triangle;
    sead::Vector3f arrow;
    arrow.setMul(gravity, upDistance + downDistance);
    sead::Vector3f hitPosition;
    if (!al::getFirstPolyOnArrow(&hitPosition, &triangle, start, arrow, NULL, NULL)) return true;
    return al::isDamageFireFloor(triangle);
}
