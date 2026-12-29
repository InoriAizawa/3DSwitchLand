void EnemyStateBlowDown::setBlowDirFromSensor(al::HitSensor* sensor)
{
    sead::Vector3f front;
    sead::Vector3f* sensorTrans = &al::getActorTrans(sensor);
    al::faceToTarget(mActor, *sensorTrans);
    front = *&sead::Vector3f::ez;
    al::calcFrontDir(&front, mActor);
    f32 x9 = -front.y;
    f32 x10 = -front.z;
    mBlowDir.x = -front.x;
    mBlowDir.y = x9;
    mBlowDir.z = x10;
}
