void TreeA::calcClimbPose(sead::Vector3f* trans, sead::Vector3f* front, f32 height, f32 degree)
{
    sead::Vector3f climbTrans;
    sead::Vector3f offset;
    sead::Vector3f treeFront;
    sead::Vector3f up;
    sead::Vector3f vector;
    up = sead::Vector3f::ey;
    al::calcUpDirByQuat(&up, this);
    sead::Vector3f* treeTrans = &al::getTrans(this);
    vector.setMul(up, height);
    offset = vector;
    climbTrans.setAdd(*treeTrans, offset);
    *trans = climbTrans;
    treeFront = sead::Vector3f::ez;
    al::calcFrontDirByQuat(&treeFront, this);
    f32 x16 = -treeFront.x;
    f32 x17 = -treeFront.y;
    f32 x18 = -treeFront.z;
    offset.x = x16;
    front->x = x16;
    front->y = x17;
    front->z = x18;
    al::rotateVectorDegree(front, up, degree);
}