nw::lyt::TextureInfo al::LayoutResourceAccessor::loadTexture(const char* name)
{
    nw::lyt::TextureInfo result;
    u32 size = 0;
    void* resource = getResource(0x74696D67, name, &size); // "timg"
    if (resource && size != 0) {
        nw::lyt::TextureInfo textureInfo;
        nw::lyt::loadTexture(&textureInfo, resource, size, 0);
        if (textureInfo.mAddress) {
            result.mWidth = 0;
            result.mHeight = 0;
            result.mBufferWidth = 0;
            result.mBufferHeight = 0;
            memcpy(&result, &textureInfo, 0x11);
            return result;
        }
    }
    result.mTexture = 0;
    result.mAddress = NULL;
    result.mWidth = 0;
    result.mHeight = 0;
    result.mBufferWidth = 0;
    result.mBufferHeight = 0;
    return result;
}
