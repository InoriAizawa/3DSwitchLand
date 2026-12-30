void sead::PrimitiveRenderer::drawTexturedQuad(sead::TextureCtr* texture, const sead::PrimitiveQuadArg& quad, const sead::PrimitiveUvArg& uv)
{
    sead::Vector3f turnedScale;
    sead::Vector3f scale;
    sead::Matrix34f quadMatrix;
    sead::Matrix34f matrix34;
    sead::Vector3f rotation;
    f32 width = quad.mSize.x;
    f32 height = quad.mSize.y;
    if (!quad.mIsHorizontal) {
        scale.y = height;
        scale.x = width;
        scale.z = 1.0f;
        makeScaleTranslationMatrix(&quadMatrix, &scale, &quad.mCenter);
    } else {
        turnedScale.x = height;
        turnedScale.y = width;
        turnedScale.z = 1.0f;
        rotation.x = 0.0f;
        rotation.y = 0.0f;
        rotation.z = 1.5707964f;
        makeSrtMatrix(&quadMatrix, &turnedScale, &rotation, &quad.mCenter);
    }
    al::multMtx(&matrix34, mModelMatrix, quadMatrix);
    sead::PrimitiveRendererCtr* rendererImpl = mRendererImpl;
    rendererImpl->drawTexturedQuad(matrix34, texture, quad.mStartColor, quad.mEndColor, uv.mOffset, uv.mSize);
}
