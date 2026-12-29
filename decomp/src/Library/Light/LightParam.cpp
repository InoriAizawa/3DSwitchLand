#include "Library/Light/LightParam.hpp"

#include "Library/Clipping/ClippingActorInfoIsGroup.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Execute/ExecutorActorModelDrawModelCache.hpp"
#include "Library/LiveActor/ActorLightType.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Scene/Scene.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void al::LightParam::init(const sead::Color4f& ambient, const sead::Color4f& diffuse, const sead::Color4f& specular0, const sead::Color4f& specular1, const sead::Color4f& constantColor5, const sead::Vector3f& direction, bool isCameraFollow)
{
    f32 g = ambient.g;
    f32 b = ambient.b;
    f32 a = ambient.a;
    mColors[0] = ambient.r;
    mColors[1] = g;
    mColors[2] = b;
    mColors[3] = a;
    f32 g2 = diffuse.g;
    f32 b2 = diffuse.b;
    f32 a8 = diffuse.a;
    mColors[4] = diffuse.r;
    mColors[5] = g2;
    mColors[6] = b2;
    mColors[7] = a8;
    f32 g3 = specular0.g;
    f32 b3 = specular0.b;
    f32 a9 = specular0.a;
    mColors[8] = specular0.r;
    mColors[9] = g3;
    mColors[10] = b3;
    mColors[11] = a9;
    f32 g4 = specular1.g;
    f32 b4 = specular1.b;
    f32 a10 = specular1.a;
    mColors[12] = specular1.r;
    mColors[13] = g4;
    mColors[14] = b4;
    mColors[15] = a10;
    f32 g5 = constantColor5.g;
    f32 b5 = constantColor5.b;
    f32 a11 = constantColor5.a;
    mColors[16] = constantColor5.r;
    mColors[19] = a11;
    mColors[17] = g5;
    mColors[18] = b5;
    mDirection = direction;
    mIsCameraFollow = isCameraFollow;
}

void al::LightParam::copy(const al::LightParam& other)
{
    f32 colors = other.mColors[1];
    f32 colors2 = other.mColors[2];
    f32 colors3 = other.mColors[3];
    mColors[0] = other.mColors[0];
    mColors[1] = colors;
    mColors[2] = colors2;
    mColors[3] = colors3;
    f32 colors4 = other.mColors[5];
    f32 colors5 = other.mColors[6];
    f32 colors6 = other.mColors[7];
    mColors[4] = other.mColors[4];
    mColors[5] = colors4;
    mColors[6] = colors5;
    mColors[7] = colors6;
    f32 colors7 = other.mColors[9];
    f32 colors8 = other.mColors[10];
    f32 colors9 = other.mColors[11];
    mColors[8] = other.mColors[8];
    mColors[9] = colors7;
    mColors[10] = colors8;
    mColors[11] = colors9;
    f32 colors10 = other.mColors[13];
    f32 colors11 = other.mColors[14];
    f32 colors12 = other.mColors[15];
    mColors[12] = other.mColors[12];
    mColors[13] = colors10;
    mColors[14] = colors11;
    mColors[15] = colors12;
    f32 colors13 = other.mColors[17];
    f32 colors14 = other.mColors[18];
    f32 colors15 = other.mColors[19];
    mColors[16] = other.mColors[16];
    mColors[17] = colors13;
    mColors[18] = colors14;
    mColors[19] = colors15;
    mDirection = other.mDirection;
    mIsCameraFollow = other.mIsCameraFollow;
}

void sead::Color4u8::setf(f32 r_, f32 g_, f32 b_, f32 a_)
{
    r = toUInt(r_ * 255.0f);
    g = toUInt(g_ * 255.0f);
    b = toUInt(b_ * 255.0f);
    a = toUInt(a_ * 255.0f);
}

void al::LightDirector::setDefaultLight(const ActorLightType& lightType)
{
    switch (lightType) {
    case cActorLightType_Player:
        setLight(&mDefaultAreaLight->mPlayerLight);
        return;
    case cActorLightType_Terrain:
        setLight(&mDefaultMapLight->mLight);
        return;
    case cActorLightType_Chara:
        setLight(&mDefaultAreaLight->mCharaLight);
        return;
    case cActorLightType_TerrainObj:
        setLight(&mDefaultAreaLight->mObjLight);
        return;
    case 0: default:
        return;
    }
}

void al::LightDirector::setLight(al::LightParam* light)
{
    sead::Vector3f direction;
    s32 constantColor5[2];
    al::LightParam* specialLight;
    const char* specialLightName = mSpecialLightName;
    if (!specialLightName) {
        mActiveLight = light;
    } else {
        if (al::isEqualString(specialLightName, "\203\121\201\133\203\200\203\111\201\133\203\157\201\133" /* ゲームオーバー */)) {
            specialLight = mGameOverLight;
        } else {
            specialLight = mBlackLight;
        }
        mActiveLight = specialLight;
    }
    direction = mActiveLight->mDirection;
    al::calcLightDirection(mActiveLight, &direction);
    f32 x5 = direction.x;
    f32 y = direction.y;
    f32 z = direction.z;
    mActiveDirectionW = 0.0f;
    mActiveDirection.x = x5;
    mActiveDirection.y = y;
    mActiveDirection.z = z;
    mResFragmentLight->mLightKind = 0;
    nw::gfx::ResFragmentLight* resFragmentLight = mResFragmentLight;
    f32 y2 = direction.y;
    f32 z2 = direction.z;
    resFragmentLight->mDirection.x = direction.x;
    resFragmentLight->mDirection.y = y2;
    resFragmentLight->mDirection.z = z2;
    al::LightParam* activeLight = mActiveLight;
    ((sead::Color4u8*)constantColor5)->a = 0xFF;
    ((sead::Color4u8*)constantColor5)->b = 0;
    ((sead::Color4u8*)constantColor5)->g = 0;
    ((sead::Color4u8*)constantColor5)->r = 0;
    ((sead::Color4u8*)constantColor5)->setf(activeLight->mColors[16], activeLight->mColors[17], activeLight->mColors[18], activeLight->mColors[19]);
    mActiveConstantColor5.r = ((sead::Color4u8*)constantColor5)->a;
    mActiveConstantColor5.g = ((sead::Color4u8*)constantColor5)->b;
    mActiveConstantColor5.b = ((sead::Color4u8*)constantColor5)->g;
    mActiveConstantColor5.a = ((sead::Color4u8*)constantColor5)->r;
}
