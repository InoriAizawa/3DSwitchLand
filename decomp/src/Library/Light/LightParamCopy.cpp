#include "Library/Execute/ExecutorActorModelDrawModelCache.hpp"
#include "Types.hpp"

al::LightParam::LightParam(const al::LightParam& other)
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
    f32 x = other.mDirection.x;
    f32 y = other.mDirection.y;
    mDirection.z = other.mDirection.z;
    mDirection.x = x;
    mDirection.y = y;
    mIsCameraFollow = other.mIsCameraFollow;
}
