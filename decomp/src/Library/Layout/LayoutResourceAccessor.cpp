#include "Library/Layout/FontHolder.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Layout/LayoutResourceAccessor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nn/AppletSleep.hpp"
#include "Library/Nw/AutoStopwatch.hpp"
#include "Library/Nw/CharStrmReaderInitialize.hpp"
#include "Library/Nw/ResFont.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/TextureLoader.hpp"
#include "Library/Nw/TextureObject.hpp"
#include "Library/Resource/Resource.hpp"
#include "Raw.hpp"
#include "System/GameSystem.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void* al::LayoutResourceAccessor::getResource(u32 type, const char* name, u32* size)
{
    s32 path[20];
    al::Resource* resource;
    void* file_;
    if ((s32)type != 0x666E7461) {
        if ((s32)type >= 0x666E7461) {
            if ((s32)(type + (s32)(s32)0x9990919F) == 0x13) return al::getFontHolder()->findFont(name);
            if ((s32)(type + (s32)(s32)0x9990918C) == 0xDF9FEF3) {
                resource = mResource;
                new (((sead::FormatFixedSafeString<64>*)path)) sead::FormatFixedSafeString<64>("%s/%s", "timg", name);
                file_ = resource->getFile((*(sead::FormatFixedSafeString<64>*)path));
                if (size) goto L25;
                return file_;
            }
        } else {
            if ((s32)(type + (s32)(s32)0x9E919693) == 0) {
                resource = mResource;
                new (((sead::FormatFixedSafeString<64>*)path)) sead::FormatFixedSafeString<64>("%s/%s", "anim", name);
                file_ = resource->getFile((*(sead::FormatFixedSafeString<64>*)path));
                if (size) goto L25;
                return file_;
            }
            if ((s32)(type + (s32)(s32)0x9D93868C) == 0) {
                resource = mResource;
                new (((sead::FormatFixedSafeString<64>*)path)) sead::FormatFixedSafeString<64>("%s/%s", "blyt", name);
                file_ = resource->getFile((*(sead::FormatFixedSafeString<64>*)path));
                if (!size) return file_;
                goto L25;
            }
        }
        return NULL;
    }
    resource = mResource;
    new (((sead::FormatFixedSafeString<64>*)path)) sead::FormatFixedSafeString<64>("%s/%s", "fnta", name);
    file_ = resource->getFile((*(sead::FormatFixedSafeString<64>*)path));
    if (!size) return file_;
L25:;
    *size = resource->getFileSize((*(sead::FormatFixedSafeString<64>*)path));
    return file_;
}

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

void* al::LayoutResourceAccessor::getAnimByIndex(sead::BufferedSafeString* outName, s32 index, u32* outSize)
{
    mResource->getEntryName(outName, "anim", index);
    return getResource(0x616E696D, outName->cstr(), outSize);
}

void* al::LayoutResourceAccessor::findLayoutData()
{
    sead::FormatFixedSafeString<64> string("%s.bclyt", mName.cstr());
    return getResource(0x626C7974, string.cstr(), NULL);
}

al::LayoutResourceAccessor::LayoutResourceAccessor(const char* archiveName)
    : mName(archiveName)
{
    void* archivePath;
    mArchivePath = NULL;
    mResource = NULL;
    sead::FormatFixedSafeString<128> path("LayoutData/%s", mName.cstr());
    s32 v3 = path.calcLength();
    void* p2 = operator new(0xC);
    if (!p2) {
        archivePath = NULL;
    } else {
        archivePath = p2;
        field<s32>(archivePath, 0x4) = (s32)operator new[](v3 + 1);
        field<s32>(archivePath, 0x8) = v3 + 1;
        field<s32>(archivePath, 0x0) = (s32)data_003DA510;
        if (v3 + 1 <= 0) {
            field<s32>(archivePath, 0x4) = 0;
            field<s32>(archivePath, 0x8) = 0;
        } else {
            field<u8>(v3, field<s32>(archivePath, 0x4)) = 0;
        }
    }
    mArchivePath = (sead::SafeString*)archivePath;
    const char* p4 = path.cstr();
    ((sead::BufferedSafeString*)mArchivePath)->format("%s", p4);
    mResource = al::findOrCreateResource(*mArchivePath);
}

nw::font::ResFont* al::LayoutResourceAccessor::getFont(const char* name)
{
    return (nw::font::ResFont*)al::getFontHolder()->findFont(name);
}

nw::font::Font* al::FontHolder::findFont(const char* name)
{
    return (nw::font::Font*)nw::lyt::findFont(mFonts, name);
}

al::FontHolder* al::getFontHolder()
{
    GameSystem* gameSystem = getGameSystem();
    return gameSystem->mFontHolder;
}
