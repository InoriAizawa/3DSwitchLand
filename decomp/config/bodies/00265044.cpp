void al::calcQuatFaceToCamera(sead::Quatf* out, const sead::Vector3f& up)
{
    sead::Vector3f lookDir;
    sead::Vector3f toCamera;
    lookDir = *&sead::Vector3f::ez;
    al::getLiveActorKit();
    al::LiveActorKit* liveActorKit_ = al::getLiveActorKit();
    sead::Matrix34f* viewMtx = &liveActorKit_->mSceneCameraInfo->mLookAtCamera->mMatrix;
    f32 dirX = viewMtx->m[2][0];
    f32 dirY = viewMtx->m[2][1];
    f32 dirZ = viewMtx->m[2][2];
    lookDir.x = dirX;
    lookDir.y = dirY;
    lookDir.z = dirZ;
    lookDir.x = -dirX;
    lookDir.y = -dirY;
    lookDir.z = -dirZ;
    if (!al::isParallelDirection(lookDir, up, 0.01f)) {
        f32 toCameraZ = -lookDir.z;
        f32 toCameraY = -lookDir.y;
        toCamera.x = -lookDir.x;
        toCamera.y = toCameraY;
        toCamera.z = toCameraZ;
        al::makeQuatUpFront(out, up, toCamera);
    }
}
