#include "Library/Nw/GlTexture.hpp"

#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/NngxTextureCube.hpp"
#include "Library/Nn/Texture.hpp"
#include "Library/Nw/GlTexParameter.hpp"
#include "Library/Nw/GroupFileReader.hpp"
#include "Library/Nw/TextureImage.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

bool nw::ut::isValidBinaryFile(nw::ut::BinaryFileHeader* header, u32 signature, u32 version, u16 minBlockNum)
{
    if ((s32)header->mSignature == (s32)signature && header->mByteOrder - 0xFE00 == 0xFF) {
        u32 version2 = header->mVersion;
        if ((s32)(version >> 0x18) == (s32)(version2 >> 0x18) && version << 8 >> 0x18 >= version2 << 8 >> 0x18 && version << 0x18 <= version2 << 0x18 && header->mFileSize >= (u32)((minBlockNum << 3) + 0x14) && header->mBlockNum >= minBlockNum) return true;
    }
    return false;
}

void glTexParameteri(s32 target, s32 name, s32 value)
{
    s32 b8;
    b8 = value;
    glTexParameteriv(target, name, &b8);
}

void glTexParameterf(s32 target, s32 name, f32 value)
{
    s32 b14[2];
    field<f32>(b14, 0x0) = value;
    glTexParameterfv(target, name, (f32*)b14);
}

void glTexImage2D(s32 target, s32 level, s32 internalFormat, s32 width, s32 height, s32 border, s32 format, s32 type, void* data)
{
    bool isNativeFormat;
    s32 nativeFormat;
    s32 setLevel;
    nngx::TextureImage* textureImage;
    void* texture;
    s32 activeTexture2;
    nngx::TextureCube* textureCube;
    s32 v6;
    u8 v5;
    s32 v7;
    s32 v8;
    nngx::ContextState* sContextState2 = sContextState;
    nngx::convertNativeFormat(format, &nativeFormat, &isNativeFormat);
    s32 memoryFlags = (u32)target >> 16 << 16;
    if ((memoryFlags & (s32)0xFF000000) == 0) memoryFlags = memoryFlags | (!data ? 0x2000000 : 0x1000000);
    if ((memoryFlags & 0xFF0000) == 0) memoryFlags = memoryFlags | (!data ? 0x30000 : 0x10000);
    s32 v3 = (u16)target - 0x8517;
    if ((u16)target != 0x8517) {
        if ((u16)target > 0x8517) {
            if (v3 != 1 && v3 != 2 && v3 != 3) return;
        } else {
            s32 v4 = (u16)target - 0xDE1;
            if (v4 == 0) {
                s32 activeTexture = sContextState2->mActiveTexture;
                void* object = (sContextState2->mTextureBindings2D[activeTexture] != 0 ? sTextureState->mBoundTextures2D[activeTexture] : (nngx::TextureNode*)sTextureState)->mObject;
                v5 = isNativeFormat;
                v6 = 0;
                v7 = memoryFlags;
                v8 = nativeFormat;
                setLevel = level == 0 ? 1 : -level;
                textureImage = (nngx::TextureImage*)((u8*)object + 0x34);
                texture = object;
                goto L4E;
            }
            if (v4 - 0x7400 != 0x334 && v4 - 0x7734 != 1) return;
        }
    }
    activeTexture2 = sContextState2->mActiveTexture;
    textureCube = sContextState2->mTextureBindingsCube[activeTexture2] == 0 ? sTextureState->mDefaultTextureCube : (nngx::TextureCube*)sTextureState->mBoundTexturesCube[activeTexture2]->mObject;
    v6 = 0;
    v5 = isNativeFormat;
    v7 = memoryFlags;
    v8 = nativeFormat;
    textureImage = (nngx::TextureImage*)((u8*)textureCube + (u16)target * 68 - 0x235960);
    setLevel = level == 0 ? 1 : -level;
    texture = textureCube;
L4E:;
    nngx::setTexImage((nngx::Texture*)texture, textureImage, setLevel, width, height, v8, type, data, v6, v5, v7);
    s32 v12 = sContextState2->mActiveTexture + 0xA;
    field<s32>(sContextState2, ((u32)v12 >> 5) * 4) = field<s32>(sContextState2, ((u32)v12 >> 5) * 4) | lsl(1, v12 & 0x1F);
}
