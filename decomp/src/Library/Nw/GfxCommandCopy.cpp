#include "Library/Nw/GfxCommandCopy.hpp"

#include "Library/Crt/Printf.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Execute/ExecutorActorModelDrawModelCache.hpp"
#include "Library/Layout/CameraAxes.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nw/AmbientLight.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/GfxColorPack.hpp"
#include "Library/Nw/GfxMaterial.hpp"
#include "Library/Nw/MaterialShaderParameter.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Scene/Scene.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/SceneUpdate.hpp"
#include "Types.hpp"

// Copies that many words and returns where the next command goes.
u32* nw::gfx::copyCommands2(u32* dest, u32* commands)
{
    u32 commands2 = commands[1];
    *dest = *commands;
    dest[1] = commands2;
    return &dest[2];
}

u32* nw::gfx::copyCommands4(u32* dest, u32* commands)
{
    u32 commands2 = commands[2];
    u32 commands3 = commands[3];
    copy<2>(dest, commands);
    dest[2] = commands2;
    dest[3] = commands3;
    return &dest[4];
}

u32* nw::gfx::copyCommands6(u32* dest, u32* commands)
{
    u32 commands2 = commands[4];
    u32 commands3 = commands[5];
    copy<4>(dest, commands);
    dest[4] = commands2;
    dest[5] = commands3;
    return &dest[6];
}

u32* nw::gfx::copyCommands8(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    return &dest[8];
}

u32* nw::gfx::copyCommands10(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    u32 commands6 = commands[9];
    dest[8] = commands[8];
    dest[9] = commands6;
    return &dest[10];
}

u32* nw::gfx::copyCommands12(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    u32 commands6 = commands[10];
    u32 commands7 = commands[11];
    copy<2>(&dest[8], &commands[8]);
    dest[10] = commands6;
    dest[11] = commands7;
    return &dest[12];
}

u32* nw::gfx::copyCommands14(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    u32 commands6 = commands[12];
    u32 commands7 = commands[13];
    copy<4>(&dest[8], &commands[8]);
    dest[12] = commands6;
    dest[13] = commands7;
    return &dest[14];
}

u32* nw::gfx::copyCommands16(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    u32 commands9 = commands[12];
    u32 commands6 = commands[13];
    u32 commands7 = commands[14];
    u32 commands8 = commands[15];
    copy<4>(&dest[8], &commands[8]);
    dest[12] = commands9;
    dest[13] = commands6;
    dest[14] = commands7;
    dest[15] = commands8;
    return &dest[16];
}

u32* nw::gfx::copyCommands18(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    u32 commands9 = commands[12];
    u32 commands6 = commands[13];
    u32 commands7 = commands[14];
    u32 commands8 = commands[15];
    copy<4>(&dest[8], &commands[8]);
    dest[12] = commands9;
    dest[13] = commands6;
    dest[14] = commands7;
    dest[15] = commands8;
    u32 commands10 = commands[17];
    dest[16] = commands[16];
    dest[17] = commands10;
    return &dest[18];
}

u32* nw::gfx::copyCommands20(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    u32 commands9 = commands[12];
    u32 commands6 = commands[13];
    u32 commands7 = commands[14];
    u32 commands8 = commands[15];
    copy<4>(&dest[8], &commands[8]);
    dest[12] = commands9;
    dest[13] = commands6;
    dest[14] = commands7;
    dest[15] = commands8;
    u32 commands10 = commands[18];
    u32 commands11 = commands[19];
    copy<2>(&dest[16], &commands[16]);
    dest[18] = commands10;
    dest[19] = commands11;
    return &dest[20];
}

u32* nw::gfx::copyCommands22(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    u32 commands9 = commands[12];
    u32 commands6 = commands[13];
    u32 commands7 = commands[14];
    u32 commands8 = commands[15];
    copy<4>(&dest[8], &commands[8]);
    dest[12] = commands9;
    dest[13] = commands6;
    dest[14] = commands7;
    dest[15] = commands8;
    u32 commands10 = commands[20];
    u32 commands11 = commands[21];
    copy<4>(&dest[16], &commands[16]);
    dest[20] = commands10;
    dest[21] = commands11;
    return &dest[22];
}

u32* nw::gfx::copyCommands24(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    u32 commands9 = commands[12];
    u32 commands6 = commands[13];
    u32 commands7 = commands[14];
    u32 commands8 = commands[15];
    copy<4>(&dest[8], &commands[8]);
    dest[12] = commands9;
    dest[13] = commands6;
    dest[14] = commands7;
    dest[15] = commands8;
    u32 commands13 = commands[20];
    u32 commands10 = commands[21];
    u32 commands11 = commands[22];
    u32 commands12 = commands[23];
    copy<4>(&dest[16], &commands[16]);
    dest[20] = commands13;
    dest[21] = commands10;
    dest[22] = commands11;
    dest[23] = commands12;
    return &dest[24];
}

u32* nw::gfx::copyCommands26(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    u32 commands9 = commands[12];
    u32 commands6 = commands[13];
    u32 commands7 = commands[14];
    u32 commands8 = commands[15];
    copy<4>(&dest[8], &commands[8]);
    dest[12] = commands9;
    dest[13] = commands6;
    dest[14] = commands7;
    dest[15] = commands8;
    u32 commands13 = commands[20];
    u32 commands10 = commands[21];
    u32 commands11 = commands[22];
    u32 commands12 = commands[23];
    copy<4>(&dest[16], &commands[16]);
    dest[20] = commands13;
    dest[21] = commands10;
    dest[22] = commands11;
    dest[23] = commands12;
    u32 commands14 = commands[25];
    dest[24] = commands[24];
    dest[25] = commands14;
    return &dest[26];
}

u32* nw::gfx::copyCommands28(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    u32 commands9 = commands[12];
    u32 commands6 = commands[13];
    u32 commands7 = commands[14];
    u32 commands8 = commands[15];
    copy<4>(&dest[8], &commands[8]);
    dest[12] = commands9;
    dest[13] = commands6;
    dest[14] = commands7;
    dest[15] = commands8;
    u32 commands13 = commands[20];
    u32 commands10 = commands[21];
    u32 commands11 = commands[22];
    u32 commands12 = commands[23];
    copy<4>(&dest[16], &commands[16]);
    dest[20] = commands13;
    dest[21] = commands10;
    dest[22] = commands11;
    dest[23] = commands12;
    u32 commands14 = commands[26];
    u32 commands15 = commands[27];
    copy<2>(&dest[24], &commands[24]);
    dest[26] = commands14;
    dest[27] = commands15;
    return &dest[28];
}

u32* nw::gfx::copyCommands30(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    u32 commands9 = commands[12];
    u32 commands6 = commands[13];
    u32 commands7 = commands[14];
    u32 commands8 = commands[15];
    copy<4>(&dest[8], &commands[8]);
    dest[12] = commands9;
    dest[13] = commands6;
    dest[14] = commands7;
    dest[15] = commands8;
    u32 commands13 = commands[20];
    u32 commands10 = commands[21];
    u32 commands11 = commands[22];
    u32 commands12 = commands[23];
    copy<4>(&dest[16], &commands[16]);
    dest[20] = commands13;
    dest[21] = commands10;
    dest[22] = commands11;
    dest[23] = commands12;
    u32 commands14 = commands[28];
    u32 commands15 = commands[29];
    copy<4>(&dest[24], &commands[24]);
    dest[28] = commands14;
    dest[29] = commands15;
    return &dest[30];
}

u32* nw::gfx::copyCommands32(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    u32 commands9 = commands[12];
    u32 commands6 = commands[13];
    u32 commands7 = commands[14];
    u32 commands8 = commands[15];
    copy<4>(&dest[8], &commands[8]);
    dest[12] = commands9;
    dest[13] = commands6;
    dest[14] = commands7;
    dest[15] = commands8;
    u32 commands13 = commands[20];
    u32 commands10 = commands[21];
    u32 commands11 = commands[22];
    u32 commands12 = commands[23];
    copy<4>(&dest[16], &commands[16]);
    dest[20] = commands13;
    dest[21] = commands10;
    dest[22] = commands11;
    dest[23] = commands12;
    u32 commands17 = commands[28];
    u32 commands14 = commands[29];
    u32 commands15 = commands[30];
    u32 commands16 = commands[31];
    copy<4>(&dest[24], &commands[24]);
    dest[28] = commands17;
    dest[29] = commands14;
    dest[30] = commands15;
    dest[31] = commands16;
    return &dest[32];
}

u32* nw::gfx::copyCommands34(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    u32 commands9 = commands[12];
    u32 commands6 = commands[13];
    u32 commands7 = commands[14];
    u32 commands8 = commands[15];
    copy<4>(&dest[8], &commands[8]);
    dest[12] = commands9;
    dest[13] = commands6;
    dest[14] = commands7;
    dest[15] = commands8;
    u32 commands13 = commands[20];
    u32 commands10 = commands[21];
    u32 commands11 = commands[22];
    u32 commands12 = commands[23];
    copy<4>(&dest[16], &commands[16]);
    dest[20] = commands13;
    dest[21] = commands10;
    dest[22] = commands11;
    dest[23] = commands12;
    u32 commands17 = commands[28];
    u32 commands14 = commands[29];
    u32 commands15 = commands[30];
    u32 commands16 = commands[31];
    copy<4>(&dest[24], &commands[24]);
    dest[28] = commands17;
    dest[29] = commands14;
    dest[30] = commands15;
    dest[31] = commands16;
    u32 commands18 = commands[33];
    dest[32] = commands[32];
    dest[33] = commands18;
    return &dest[34];
}

u32* nw::gfx::copyCommands36(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    u32 commands9 = commands[12];
    u32 commands6 = commands[13];
    u32 commands7 = commands[14];
    u32 commands8 = commands[15];
    copy<4>(&dest[8], &commands[8]);
    dest[12] = commands9;
    dest[13] = commands6;
    dest[14] = commands7;
    dest[15] = commands8;
    u32 commands13 = commands[20];
    u32 commands10 = commands[21];
    u32 commands11 = commands[22];
    u32 commands12 = commands[23];
    copy<4>(&dest[16], &commands[16]);
    dest[20] = commands13;
    dest[21] = commands10;
    dest[22] = commands11;
    dest[23] = commands12;
    u32 commands17 = commands[28];
    u32 commands14 = commands[29];
    u32 commands15 = commands[30];
    u32 commands16 = commands[31];
    copy<4>(&dest[24], &commands[24]);
    dest[28] = commands17;
    dest[29] = commands14;
    dest[30] = commands15;
    dest[31] = commands16;
    u32 commands18 = commands[34];
    u32 commands19 = commands[35];
    copy<2>(&dest[32], &commands[32]);
    dest[34] = commands18;
    dest[35] = commands19;
    return &dest[36];
}

u32* nw::gfx::copyCommands38(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    u32 commands9 = commands[12];
    u32 commands6 = commands[13];
    u32 commands7 = commands[14];
    u32 commands8 = commands[15];
    copy<4>(&dest[8], &commands[8]);
    dest[12] = commands9;
    dest[13] = commands6;
    dest[14] = commands7;
    dest[15] = commands8;
    u32 commands13 = commands[20];
    u32 commands10 = commands[21];
    u32 commands11 = commands[22];
    u32 commands12 = commands[23];
    copy<4>(&dest[16], &commands[16]);
    dest[20] = commands13;
    dest[21] = commands10;
    dest[22] = commands11;
    dest[23] = commands12;
    u32 commands17 = commands[28];
    u32 commands14 = commands[29];
    u32 commands15 = commands[30];
    u32 commands16 = commands[31];
    copy<4>(&dest[24], &commands[24]);
    dest[28] = commands17;
    dest[29] = commands14;
    dest[30] = commands15;
    dest[31] = commands16;
    u32 commands18 = commands[36];
    u32 commands19 = commands[37];
    copy<4>(&dest[32], &commands[32]);
    dest[36] = commands18;
    dest[37] = commands19;
    return &dest[38];
}

u32* nw::gfx::copyCommands78(u32* dest, u32* commands)
{
    u32 commands5 = commands[4];
    u32 commands2 = commands[5];
    u32 commands3 = commands[6];
    u32 commands4 = commands[7];
    copy<4>(dest, commands);
    dest[4] = commands5;
    dest[5] = commands2;
    dest[6] = commands3;
    dest[7] = commands4;
    u32 commands9 = commands[12];
    u32 commands6 = commands[13];
    u32 commands7 = commands[14];
    u32 commands8 = commands[15];
    copy<4>(&dest[8], &commands[8]);
    dest[12] = commands9;
    dest[13] = commands6;
    dest[14] = commands7;
    dest[15] = commands8;
    u32 commands13 = commands[20];
    u32 commands10 = commands[21];
    u32 commands11 = commands[22];
    u32 commands12 = commands[23];
    copy<4>(&dest[16], &commands[16]);
    dest[20] = commands13;
    dest[21] = commands10;
    dest[22] = commands11;
    dest[23] = commands12;
    u32 commands17 = commands[28];
    u32 commands14 = commands[29];
    u32 commands15 = commands[30];
    u32 commands16 = commands[31];
    copy<4>(&dest[24], &commands[24]);
    dest[28] = commands17;
    dest[29] = commands14;
    dest[30] = commands15;
    dest[31] = commands16;
    u32 commands21 = commands[36];
    u32 commands18 = commands[37];
    u32 commands19 = commands[38];
    u32 commands20 = commands[39];
    copy<4>(&dest[32], &commands[32]);
    dest[36] = commands21;
    dest[37] = commands18;
    dest[38] = commands19;
    dest[39] = commands20;
    u32 commands25 = commands[44];
    u32 commands22 = commands[45];
    u32 commands23 = commands[46];
    u32 commands24 = commands[47];
    copy<4>(&dest[40], &commands[40]);
    dest[44] = commands25;
    dest[45] = commands22;
    dest[46] = commands23;
    dest[47] = commands24;
    u32 commands29 = commands[52];
    u32 commands26 = commands[53];
    u32 commands27 = commands[54];
    u32 commands28 = commands[55];
    copy<4>(&dest[48], &commands[48]);
    dest[52] = commands29;
    dest[53] = commands26;
    dest[54] = commands27;
    dest[55] = commands28;
    u32 commands33 = commands[60];
    u32 commands30 = commands[61];
    u32 commands31 = commands[62];
    u32 commands32 = commands[63];
    copy<4>(&dest[56], &commands[56]);
    dest[60] = commands33;
    dest[61] = commands30;
    dest[62] = commands31;
    dest[63] = commands32;
    u32 commands37 = commands[68];
    u32 commands34 = commands[69];
    u32 commands35 = commands[70];
    u32 commands36 = commands[71];
    copy<4>(&dest[64], &commands[64]);
    dest[68] = commands37;
    dest[69] = commands34;
    dest[70] = commands35;
    dest[71] = commands36;
    u32 commands38 = commands[76];
    u32 commands39 = commands[77];
    copy<4>(&dest[72], &commands[72]);
    dest[76] = commands38;
    dest[77] = commands39;
    return &dest[78];
}

s32 strcasecmp(const char* a, const char* b)
{
    s32 lowerA;
    s32 lowerB;
    s32 i = 0;
    for (;;) {
        lowerA = tolower(a[i]);
        lowerB = tolower(b[i]);
        if (lowerA != lowerB || a[i] == 0) break;
        i++;
    }
    return lowerA - lowerB;
}

sead::Matrix34f* nn::math::MTX34Identity()
{
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard)) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    return &sIdentityMtx34;
}

// The material's colors multiplied by those of the light that is on.
void nw::gfx::sendMaterialColorsWithLight(nw::gfx::Material* material)
{
    u32 commands[7];
    s32 specular1Blue;
    s32 specular1RedGreen;
    s32 sceneAmbient;
    al::LiveActorKit* liveActorKit = al::getLiveActorKit();
    al::LightDirector* lightDirector = liveActorKit->mLightDirector;
    nw::gfx::ResMaterialData* fragmentLighting = material->mFragmentLighting;
    s32 fragmentShaderOffset = fragmentLighting->mFragmentShaderOffset;
    s32* fragmentShader = &fragmentLighting->mFragmentShaderOffset;
    if (fragmentShaderOffset != 0) fragmentShader = (s32*)((u8*)fragmentShader + fragmentShaderOffset);
    nw::gfx::ResMaterialData* materialColor = material->mMaterialColor;
    if (fragmentShaderOffset == 0) fragmentShader = NULL;
    u32* diffuseCommand = sCommandPointer;
    s32 v = (32 & ~fragmentShader[4]) == 0 ? 1 : 0;
    *diffuseCommand = (s32)(s32)0x80000015;
    diffuseCommand[1] = (s32)(s32)0x804F02C0;
    nw::gfx::writeUniform1x4((f32*)&diffuseCommand[2], &materialColor->mColor.mDiffuse.r);
    u32* ambientCommand = &sCommandPointer[6];
    sCommandPointer = ambientCommand;
    *ambientCommand = (s32)(s32)0x80000014;
    ambientCommand[1] = (s32)(s32)0x804F02C0;
    nw::gfx::writeUniform1x4((f32*)&ambientCommand[2], &materialColor->mColor.mAmbient.r);
    u32* lightCommand = &sCommandPointer[6];
    sCommandPointer = lightCommand;
    nw::gfx::AmbientLight* ambientLight = lightDirector->mAmbientLight;
    *lightCommand = 0;
    lightCommand[1] = 0x101C2;
    lightCommand[2] = 0;
    lightCommand[3] = 0xF01D9;
    sCommandPointer = &lightCommand[4];
    if (!ambientLight) {
        u32 emission = materialColor->mColor.mPackedEmission;
        sceneAmbient = emission << 0x18 >> 4 | emission << 16 >> 0x18 << 0xA | emission << 8 >> 0x18;
    } else {
        u32 ambientColor = materialColor->mColor.mPackedAmbient;
        u32 emissionColor = materialColor->mColor.mPackedEmission;
        s32 ambientLightColor = field<s32>(ambientLight->mResource, 0xC8);
        s32 ambientRed = ((u32)((s16)(((u8)ambientLightColor << 1) + 1) * (s16)(((u8)ambientColor << 1) + 1)) >> 0xA) + (u8)emissionColor;
        s32 ambientGreen = (emissionColor << 16 >> 0x18) + ((u32)((s16)((s32)((u32)(ambientLightColor & 0xFF00) >> 7) + 1) * (s16)((s32)((ambientColor & 0xFF00) >> 7) + 1)) >> 0xA);
        s32 ambientBlue = (emissionColor << 8 >> 0x18) + ((u32)((s16)((s32)((u32)(ambientLightColor & 0xFF0000) >> 0xF) + 1) * (s16)((s32)((ambientColor & 0xFF0000) >> 0xF) + 1)) >> 0xA);
        if ((u32)ambientRed > 0xFF) ambientRed = 0xFF;
        s32 v9 = ambientRed << 0x14;
        if ((u32)ambientGreen > 0xFF) ambientGreen = 0xFF;
        s32 v10 = v9 | ambientGreen << 0xA;
        if ((u32)ambientBlue > 0xFF) ambientBlue = 0xFF;
        sceneAmbient = ambientBlue | v10;
    }
    lightCommand[4] = sceneAmbient;
    lightCommand[5] = 0xF01C0;
    sCommandPointer = &lightCommand[6];
    al::LightParam* activeLight = lightDirector->mActiveLight;
    u32 specular0Light = nw::gfx::packColor(*(sead::Color4f*)&activeLight->mColors[8]);
    u32 specular0Material = materialColor->mColor.mPackedSpecular0;
    u32 diffuseLight = nw::gfx::packColor(*(sead::Color4f*)&activeLight->mColors[4]);
    u32 diffuseMaterial = materialColor->mColor.mPackedDiffuse;
    u32 lightAmbient = nw::gfx::packColor(*(sead::Color4f*)activeLight);
    u32 ambientMaterial = materialColor->mColor.mPackedAmbient;
    u32 specular1Light = nw::gfx::packColor(*(sead::Color4f*)&activeLight->mColors[12]);
    if (v == 0) {
        u32 specular1Material = materialColor->mColor.mPackedSpecular1;
        specular1RedGreen = (u32)((s16)(((u8)specular1Light << 1) + 1) * (s16)(((u8)specular1Material << 1) + 1)) >> 0xA << 0x14 | (u32)((s16)((s32)((specular1Light & 0xFF00) >> 7) + 1) * (s16)((s32)((specular1Material & 0xFF00) >> 7) + 1)) >> 0xA << 0xA;
        specular1Blue = (u32)((s16)((s32)((specular1Light & 0xFF0000) >> 0xF) + 1) * (s16)((s32)((specular1Material & 0xFF0000) >> 0xF) + 1)) >> 0xA;
    } else {
        specular1Blue = specular1Light << 8 >> 0x18;
        specular1RedGreen = specular1Light << 0x18 >> 4 | specular1Light << 16 >> 0x18 << 0xA;
    }
    commands[5] = 0;
    commands[1] = (s32)(s32)0x803F0140;
    commands[4] = (u32)((s16)(((u8)lightAmbient << 1) + 1) * (s16)(((u8)ambientMaterial << 1) + 1)) >> 0xA << 0x14 | (u32)((s16)((s32)((lightAmbient & 0xFF00) >> 7) + 1) * (s16)((s32)((ambientMaterial & 0xFF00) >> 7) + 1)) >> 0xA << 0xA | (u32)((s16)((s32)((lightAmbient & 0xFF0000) >> 0xF) + 1) * (s16)((s32)((ambientMaterial & 0xFF0000) >> 0xF) + 1)) >> 0xA;
    commands[0] = (u32)((s16)(((u8)specular0Light << 1) + 1) * (s16)(((u8)specular0Material << 1) + 1)) >> 0xA << 0x14 | (u32)((s16)((s32)((specular0Light & 0xFF00) >> 7) + 1) * (s16)((s32)((specular0Material & 0xFF00) >> 7) + 1)) >> 0xA << 0xA | (u32)((s16)((s32)((specular0Light & 0xFF0000) >> 0xF) + 1) * (s16)((s32)((specular0Material & 0xFF0000) >> 0xF) + 1)) >> 0xA;
    commands[2] = specular1Blue | specular1RedGreen;
    commands[3] = (u32)((s16)(((u8)diffuseLight << 1) + 1) * (s16)(((u8)diffuseMaterial << 1) + 1)) >> 0xA << 0x14 | (u32)((s16)((s32)((diffuseLight & 0xFF00) >> 7) + 1) * (s16)((s32)((diffuseMaterial & 0xFF00) >> 7) + 1)) >> 0xA << 0xA | (u32)((s16)((s32)((diffuseLight & 0xFF0000) >> 0xF) + 1) * (s16)((s32)((diffuseMaterial & 0xFF0000) >> 0xF) + 1)) >> 0xA;
    sCommandPointer = nw::gfx::copyCommands6(sCommandPointer, (u32*)commands);
}

void nw::gfx::writeLookupTable(nw::gfx::ResImageLookupTable* table, s32 tableType)
{
    void* commands = NULL;
    u32* command = sCommandPointer;
    if (tableType == 0x17) {
        *command = (s32)commands;
        command[1] = 0xF00E6;
    } else {
        *command = (tableType + ((u32)tableType >= 7)) * 0x100;
        command[1] = 0xF01C5;
    }
    sCommandPointer = &command[2];
    s32 commandsOffset = table->mCommandsOffset;
    if (commandsOffset != 0) commands = (u8*)table + commandsOffset + 0x10;
    s32 commandsSize = table->mCommandsSize;
    memcpy(sCommandPointer, commands, commandsSize);
    sCommandPointer = (u32*)((u8*)sCommandPointer + (commandsSize & ~3));
}

// Each register gets its values from the last to the first, with 0 for those that are missing.
void nw::gfx::writeUniform1x4(f32* command, f32* values)
{
    f32 values2 = values[1];
    f32 values3 = values[2];
    f32 values4 = values[3];
    command[3] = *values;
    command[2] = values2;
    command[1] = values3;
    *command = values4;
}

// The header is the second word of the command, between the first value and the rest.
void nw::gfx::writeUniform1x4WithHeader(f32* command, f32* values, u32 header)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    f32 values5 = values[3];
    command[1] = flt(header);
    command[4] = values2;
    command[3] = values3;
    command[2] = values4;
    *command = values5;
}

void nw::gfx::writeUniform2x4(f32* command, f32* values)
{
    f32 values2 = values[1];
    f32 values3 = values[2];
    f32 values4 = values[3];
    f32 values5 = values[4];
    f32 values6 = values[5];
    f32 values7 = values[6];
    f32 values8 = values[7];
    command[3] = *values;
    command[2] = values2;
    command[1] = values3;
    *command = values4;
    command[7] = values5;
    command[6] = values6;
    command[5] = values7;
    command[4] = values8;
}

void nw::gfx::writeUniform2x4WithHeader(f32* command, f32* values, u32 header)
{
    f32 values2 = *values;
    f32 values3 = values[1];
    f32 values4 = values[2];
    f32 values5 = values[3];
    f32 values6 = values[4];
    f32 values7 = values[5];
    f32 values8 = values[6];
    f32 values9 = values[7];
    command[1] = flt(header);
    command[4] = values2;
    command[3] = values3;
    command[2] = values4;
    *command = values5;
    command[8] = values6;
    command[7] = values7;
    command[6] = values8;
    command[5] = values9;
}
