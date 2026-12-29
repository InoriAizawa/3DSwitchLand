#pragma once

#include "Types.hpp"

enum MaterialBufferOption
{
    cMaterialBufferOption_None = 0,
    cMaterialBufferOption_ShaderParameter = 1,
    cMaterialBufferOption_ShadingParameter = 2,
    cMaterialBufferOption_MaterialColor = 4,
    cMaterialBufferOption_Rasterization = 8,
    cMaterialBufferOption_TextureCoordinator = 16,
    cMaterialBufferOption_TextureMapper = 32,
    cMaterialBufferOption_ProceduralTextureMapper = 64,
    cMaterialBufferOption_FragmentLighting = 128,
    cMaterialBufferOption_FragmentLightingTable = 256,
    cMaterialBufferOption_TextureCombiner = 512,
    cMaterialBufferOption_AlphaTest = 1024,
    cMaterialBufferOption_FragmentOperation = 2048,
    cMaterialBufferOption_SceneEnvironment = 4096,
};
