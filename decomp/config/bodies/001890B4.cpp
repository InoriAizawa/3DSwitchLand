void EnemyStateBlowDown::faceToAttacker(const sead::Vector3f& attackerTrans)
{
    sead::Vector3f frontDir;
    al::faceToTarget(mActor, attackerTrans);
    frontDir = *&sead::Vector3f::ez;
    al::calcFrontDir(&frontDir, mActor);
    f32 x9 = -frontDir.y;
    f32 x10 = -frontDir.z;
    mBlowDir.x = -frontDir.x;
    mBlowDir.y = x9;
    mBlowDir.z = x10;
}
