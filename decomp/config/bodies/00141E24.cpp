void Koopa::startBlowDamage(f32 speedH, f32 speedUp)
{
    sead::Vector3f vector3;
    sead::Vector3f vector;
    al::faceToTarget(this, rp::getPlayerPos());
    vector3 = *&sead::Vector3f::ez;
    al::calcFrontDir(&vector3, this);
    f32 x9 = -vector3.y;
    f32 x10 = -vector3.z;
    vector.x = -vector3.x;
    vector.y = x9;
    vector.z = x10;
    al::calcVelocityBlowDir(al::getVelocityPtr(this), this, vector, speedH, speedUp);
    al::tryStartAction(this, "BlowDamage");
}
