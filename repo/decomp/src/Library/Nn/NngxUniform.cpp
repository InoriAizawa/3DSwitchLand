#include "Library/Nn/NngxUniform.hpp"

#include "Library/Nn/NngxShader.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/Program.hpp"
#include "Library/Nn/ProgramState.hpp"
#include "Library/Nn/Shader.hpp"
#include "Library/Nn/Uniform.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void nngx::setUniformFloats(s32 location, f32* values, s32 componentNum, s32 count, bool isTransposed, bool isMatrix)
{
    s32 v127;
    s32 v128;
    s32 v129;
    s32 v130;
    s32 v131;
    s32 v132;
    s32 v126;
    f32 values11;
    bool isPolygonOffsetFillEnabled;
    f32 depthRangeNear;
    f32 x12;
    s32 v134;
    s32 v135;
    s32 v136;
    s32 v137;
    f32 values12;
    f32 values13;
    s32 registerValues12;
    f32 values14;
    s32 v159;
    s32 v160;
    s32 registerValues13;
    f32 values15;
    s32 v161;
    s32 v162;
    s32 v163;
    s32 v164;
    s32 v165;
    s32 v166;
    f32 values16;
    f32* p10;
    s32* p11;
    s32 m;
    f32 values17;
    f32 x23;
    f32 materialAmbient;
    f32 x24;
    f32 materialAmbient2;
    s32 v169;
    f32 x25;
    s32 v170;
    f32 x16;
    f32 x19;
    f32 x22;
    s32 v168;
    f32 values19;
    f32 materialAmbient5;
    s32 v174;
    f32 materialAmbient6;
    f32 values20;
    f32 materialAmbient7;
    f32 values21;
    f32 materialAmbient8;
    f32 values22;
    f32 x33;
    f32 x40;
    f32 x41;
    s32 registerValues16;
    f32 x42;
    s32 v185;
    f32 x43;
    s32 v186;
    f32 values18;
    f32* p13;
    f32* p14;
    s32 n;
    f32 materialAmbient3;
    f32 sceneAmbient;
    f32 x30;
    f32 x31;
    f32 materialAmbient4;
    s32 v172;
    f32 x32;
    s32 v173;
    f32 values25;
    f32 materialDiffuse;
    s32 v189;
    f32 materialDiffuse2;
    f32 values26;
    f32 materialDiffuse3;
    f32 values27;
    f32 materialDiffuse4;
    f32 values28;
    f32 values29;
    f32 materialSpecular0;
    s32 v200;
    f32 materialSpecular02;
    f32 values30;
    f32 materialSpecular03;
    f32 values31;
    f32 materialSpecular04;
    f32 values32;
    f32 values33;
    f32 materialSpecular1;
    s32 v211;
    f32 materialSpecular12;
    f32 values34;
    f32 materialSpecular13;
    f32 values35;
    f32 materialSpecular14;
    f32 values36;
    s32 v231;
    f32 values37;
    f32* p16;
    s32 v232;
    s32 v233;
    s32 v235;
    f32 materialAmbient9;
    f32 values38;
    f32 x70;
    f32 x71;
    f32 x72;
    s32 v236;
    f32 x73;
    s32 v237;
    f32 x74;
    s32 v238;
    s32 v239;
    s32 v244;
    f32 values39;
    f32* p17;
    f32* p18;
    s32 v245;
    s32 v246;
    f32 materialDiffuse5;
    f32 values40;
    f32 x78;
    f32 x79;
    f32 x80;
    s32 v247;
    f32 x81;
    s32 v248;
    f32 x82;
    s32 v249;
    s32 v250;
    s32 v255;
    f32 values41;
    f32* p20;
    f32* p21;
    s32 v256;
    s32 v257;
    f32 materialSpecular05;
    f32 values42;
    f32 x86;
    f32 x87;
    f32 x88;
    s32 v258;
    f32 x89;
    s32 v259;
    f32 x90;
    s32 v260;
    s32 v261;
    s32 v266;
    f32 values43;
    f32* p24;
    f32* p25;
    s32 v267;
    bool v268;
    s32 v269;
    bool isUpdateForced;
    f32 values44;
    f32 materialSpecular15;
    f32 x94;
    f32 x95;
    f32 x96;
    s32 v270;
    f32 x97;
    s32 v271;
    f32 x98;
    s32 v272;
    s32 v273;
    s32 v79;
    s32 v80;
    s32 v89;
    s32 v46;
    f32* vertexUniformValues;
    s32* p30;
    s32 v4;
    f32 values2;
    s32 i;
    s32 v13;
    f32* p2;
    s32 v14;
    s32 v16;
    s32 v34;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;
    s32 v17;
    s32 v22;
    f32 values3;
    f32* p3;
    f32* p4;
    s32 j;
    s32 v26;
    s32 v27;
    s32 v28;
    s32 v25;
    f32 values4;
    s32 v30;
    s32 v31;
    s32 v29;
    s32 v140;
    s32 v141;
    s32 v142;
    s32 v143;
    s32 v144;
    s32 v145;
    s32 v146;
    s32 v147;
    s32 v148;
    s32 v149;
    s32 v150;
    s32 v151;
    f32* p7;
    f32 p72;
    f32* p8;
    s32 k;
    s32 registerValues9;
    s32 v152;
    f32 x13;
    f32 values5;
    s32 shadowBias24;
    s32 registerValues2;
    s32 v97;
    s32 registerValues3;
    s32 shadowScaleExponent;
    s32 values6;
    s32 lodBiasBits;
    s32 lodBiasExponent;
    s32 lodBiasFloat16;
    s32 v102;
    s32 registerValues4;
    s32 registerValues5;
    s32 v103;
    s32 v104;
    f32 values7;
    s32 v105;
    s32 v106;
    s32 v107;
    s32 v109;
    s32 v110;
    s32 v111;
    s32 registerValues6;
    s32 v112;
    f32 values8;
    s32 v113;
    s32 v114;
    s32 v115;
    s32 v117;
    s32 v118;
    s32 v119;
    s32 registerValues7;
    f32 values9;
    s32 v120;
    f32 x10;
    s32 v121;
    s32 v122;
    s32 v123;
    s32 v124;
    s32 v125;
    f32 shadowPenumbraScale;
    f32 x11;
    if (location == -1) return;
    if (count != 0) {
        nngx::ProgramState* sProgramState2 = sProgramState;
        nngx::Program* currentProgram = sProgramState2->mCurrentProgram;
        nngx::ContextState* sContextState2 = sContextState;
        if ((location & 0x40000) != 0) {
            s32 fixedUniformId = (u32)(location << 0xE) >> 16;
            nngx::Shader** p = &sProgramState->mShaders[510];
            if (fixedUniformId != 0x64) {
                if (fixedUniformId <= 0x64) {
                    switch (fixedUniformId) {
                    case 1:
                        currentProgram->mShadowZBias = *values;
                        values5 = *values;
                        if (!(values5 <= 0.0f) && 0xFF != (s32)((u32)(bits(values5) << 1) >> 0x18)) {
                            f32 x7 = values5 * 16777216.0f;
                            shadowBias24 = x7 < 16777216.0f ? toUInt(x7) : 0xFFFFFF;
                        } else {
                            shadowBias24 = 0;
                        }
                        currentProgram->mRegisterMasks[42] |= 7;
                        registerValues2 = currentProgram->mRegisterValues[42];
                        if (sContextState2->mIsUpdateForced) {
                            currentProgram->mRegisterValues[42] = shadowBias24 & 0xFFFFFE | registerValues2 & (s32)0xFF000001;
                            currentProgram->mRegisterDirtyFlags[1] |= 0x400;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[45] = (nngx::Shader*)~currentProgram->mRegisterValues[42];
                            return;
                        }
                        v97 = shadowBias24 & 0xFFFFFE;
                        if ((registerValues2 & 0xFFFFFE) == v97) return;
                        currentProgram->mRegisterValues[42] = v97 | registerValues2 & (s32)0xFF000001;
                        currentProgram->mRegisterDirtyFlags[1] |= 0x400;
                        sContextState2->mDirtyFlags |= 0x80000;
                        return;
                    case 2:
                        currentProgram->mShadowZScale = *values;
                        values6 = bits(*values);
                        currentProgram->mRegisterMasks[42] |= 8;
                        registerValues3 = currentProgram->mRegisterValues[42];
                        shadowScaleExponent = ((s32)((u32)values6 >> 0x17) - 0x7F) * 0x1000000 & (s32)0xFF000000;
                        if (sContextState2->mIsUpdateForced) {
                            currentProgram->mRegisterValues[42] = shadowScaleExponent | registerValues3 & 0xFFFFFF;
                            currentProgram->mRegisterDirtyFlags[1] |= 0x400;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[45] = (nngx::Shader*)~currentProgram->mRegisterValues[42];
                            return;
                        }
                        if ((registerValues3 & (s32)0xFF000000) == shadowScaleExponent) return;
                        currentProgram->mRegisterValues[42] = shadowScaleExponent | registerValues3 & 0xFFFFFF;
                        currentProgram->mRegisterDirtyFlags[1] |= 0x400;
                        sContextState2->mDirtyFlags |= 0x80000;
                        return;
                    case 19:
                        currentProgram->mProceduralTextureBias = *values;
                        lodBiasBits = bits(*values);
                        lodBiasExponent = lodBiasBits & 0x7FFFFFFF;
                        if (lodBiasExponent != 0) lodBiasExponent = (s32)((u32)(lodBiasBits << 1) >> 0x18) - 0x70;
                        lodBiasFloat16 = lodBiasExponent < 0 ? (s32)((u32)lodBiasBits >> 0x1F << 0xF) : (s32)((u32)(lodBiasBits << 9) >> 0x16 | lodBiasExponent << 0xA | (u32)lodBiasBits >> 0x1F << 0xF);
                        v102 = 0xFF00000 & lodBiasFloat16 << 0x14;
                        currentProgram->mRegisterMasks[44] |= 0xC;
                        registerValues4 = currentProgram->mRegisterValues[44];
                        if (!sContextState2->mIsUpdateForced) {
                            if ((registerValues4 & 0xFF00000) != v102) {
                                currentProgram->mRegisterValues[44] = registerValues4 & ~0xFF00000 | v102;
                                currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[44] = registerValues4 & ~0xFF00000 | v102;
                            currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[47] = (nngx::Shader*)~currentProgram->mRegisterValues[44];
                        }
                        currentProgram->mRegisterMasks[48] |= 0xC;
                        registerValues5 = currentProgram->mRegisterValues[48];
                        if (sContextState2->mIsUpdateForced) {
                            currentProgram->mRegisterValues[48] = 0x7FFFFFF & (u32)lodBiasFloat16 >> 8 << 0x13 | registerValues5 & ~0x7F80000;
                            currentProgram->mRegisterDirtyFlags[1] |= 0x10000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[51] = (nngx::Shader*)~currentProgram->mRegisterValues[48];
                            return;
                        }
                        v103 = 0x7FFFFFF & (u32)lodBiasFloat16 >> 8 << 0x13;
                        if ((0x7F80000 & registerValues5) == v103) return;
                        currentProgram->mRegisterValues[48] = v103 | registerValues5 & ~0x7F80000;
                        currentProgram->mRegisterDirtyFlags[1] |= 0x10000;
                        sContextState2->mDirtyFlags |= 0x80000;
                        return;
                    case 21:
                        v104 = bits(values[1]);
                        values7 = values[2];
                        v105 = v104 & 0x7FFFFFFF;
                        if (v105 != 0) v105 = (s32)((u32)(v104 << 1) >> 0x18) - 0x70;
                        v106 = v105 >= 0 ? (s32)((u32)(v104 << 9) >> 0x16 | v105 << 0xA | (u32)v104 >> 0x1F << 0xF) : (s32)((u32)v104 >> 0x1F << 0xF);
                        if (values7 == 0.0f || 0xFF == (s32)((u32)(bits(values7) << 1) >> 0x18)) {
                            v107 = 0;
                        } else {
                            f32 x8 = (values7 + 8.0f) * 4096.0f;
                            if (x8 < 0.0f) {
                                x8 = 0.0f;
                            } else if (x8 >= 65536.0f) {
                                x8 = 65535.0f;
                            }
                            v107 = toUInt(x8 < 32768.0f ? x8 + 32768.0f : x8 - 32768.0f);
                        }
                        currentProgram->mRegisterMasks[45] |= 0xF;
                        if (!sContextState2->mIsUpdateForced) {
                            s32 v108 = v107 | v106 << 16;
                            if (currentProgram->mRegisterValues[45] != v108) {
                                currentProgram->mRegisterValues[45] = v108;
                                currentProgram->mRegisterDirtyFlags[1] |= 0x2000;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[45] = v107 | v106 << 16;
                            currentProgram->mRegisterDirtyFlags[1] |= 0x2000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[48] = (nngx::Shader*)~currentProgram->mRegisterValues[45];
                        }
                        v109 = bits(*values);
                        v110 = v109 & 0x7FFFFFFF;
                        if (v110 != 0) v110 = (s32)((u32)(v109 << 1) >> 0x18) - 0x70;
                        v111 = v110 < 0 ? (s32)((u32)v109 >> 0x1F << 0xF) : (s32)((u32)(v109 << 9) >> 0x16 | v110 << 0xA | (u32)v109 >> 0x1F << 0xF);
                        currentProgram->mRegisterMasks[47] |= 3;
                        registerValues6 = currentProgram->mRegisterValues[47];
                        if (!sContextState2->mIsUpdateForced) {
                            if ((u16)registerValues6 != (u16)v111) {
                                currentProgram->mRegisterValues[47] = (u16)v111 | registerValues6 & (-0x10000);
                                currentProgram->mRegisterDirtyFlags[1] |= 0x8000;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[47] = (u16)v111 | registerValues6 & (-0x10000);
                            currentProgram->mRegisterDirtyFlags[1] |= 0x8000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[50] = (nngx::Shader*)~currentProgram->mRegisterValues[47];
                        }
                        currentProgram->mProceduralTextureNoiseU[0] = *values;
                        currentProgram->mProceduralTextureNoiseU[1] = values[1];
                        currentProgram->mProceduralTextureNoiseU[2] = values[2];
                        return;
                    case 22:
                        v112 = bits(values[1]);
                        values8 = values[2];
                        v113 = v112 & 0x7FFFFFFF;
                        if (v113 != 0) v113 = (s32)((u32)(v112 << 1) >> 0x18) - 0x70;
                        v114 = v113 >= 0 ? (s32)((u32)(v112 << 9) >> 0x16 | v113 << 0xA | (u32)v112 >> 0x1F << 0xF) : (s32)((u32)v112 >> 0x1F << 0xF);
                        if (values8 == 0.0f || 0xFF == (s32)((u32)(bits(values8) << 1) >> 0x18)) {
                            v115 = 0;
                        } else {
                            f32 x9 = (values8 + 8.0f) * 4096.0f;
                            if (x9 < 0.0f) {
                                x9 = 0.0f;
                            } else if (x9 >= 65536.0f) {
                                x9 = 65535.0f;
                            }
                            v115 = toUInt(x9 < 32768.0f ? x9 + 32768.0f : x9 - 32768.0f);
                        }
                        currentProgram->mRegisterMasks[46] |= 0xF;
                        if (!sContextState2->mIsUpdateForced) {
                            s32 v116 = v115 | v114 << 16;
                            if (currentProgram->mRegisterValues[46] != v116) {
                                currentProgram->mRegisterValues[46] = v116;
                                currentProgram->mRegisterDirtyFlags[1] |= 0x4000;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[46] = v115 | v114 << 16;
                            currentProgram->mRegisterDirtyFlags[1] |= 0x4000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[49] = (nngx::Shader*)~currentProgram->mRegisterValues[46];
                        }
                        v117 = bits(*values);
                        v118 = v117 & 0x7FFFFFFF;
                        if (v118 != 0) v118 = (s32)((u32)(v117 << 1) >> 0x18) - 0x70;
                        v119 = v118 < 0 ? (s32)((u32)v117 >> 0x1F << 0xF) : (s32)((u32)(v117 << 9) >> 0x16 | v118 << 0xA | (u32)v117 >> 0x1F << 0xF);
                        currentProgram->mRegisterMasks[47] |= 0xC;
                        registerValues7 = currentProgram->mRegisterValues[47];
                        if (!sContextState2->mIsUpdateForced) {
                            if ((s32)((u32)registerValues7 >> 16 << 16) != v119 << 16) {
                                currentProgram->mRegisterValues[47] = (u16)registerValues7 | v119 << 16 & (-0x10000);
                                currentProgram->mRegisterDirtyFlags[1] |= 0x8000;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[47] = (u16)registerValues7 | v119 << 16 & (-0x10000);
                            currentProgram->mRegisterDirtyFlags[1] |= 0x8000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[50] = (nngx::Shader*)~currentProgram->mRegisterValues[47];
                        }
                        currentProgram->mProceduralTextureNoiseV[0] = *values;
                        currentProgram->mProceduralTextureNoiseV[1] = values[1];
                        currentProgram->mProceduralTextureNoiseV[2] = values[2];
                        return;
                    case 31:
                        currentProgram->mShadowPenumbraScale = *values;
                        values9 = *values;
                        v120 = bits(-values9) & 0x7FFFFFFF;
                        x10 = currentProgram->mShadowPenumbraBias + values9;
                        if (v120 != 0) v120 = (s32)((u32)(bits(-values9) << 1) >> 0x18) - 0x70;
                        v121 = (u32)bits(-values9) >> 0x1F;
                        v122 = v120 >= 0 ? (s32)((u32)(bits(-values9) << 9) >> 0x16 | v120 << 0xA | v121 << 0xF) : v121 << 0xF;
                        v123 = bits(x10) & 0x7FFFFFFF;
                        if (v123 != 0) v123 = (s32)((u32)(bits(x10) << 1) >> 0x18) - 0x70;
                        v124 = (u32)bits(x10) >> 0x1F;
                        v125 = v123 < 0 ? v124 << 0xF : (s32)((u32)(bits(x10) << 9) >> 0x16 | v123 << 0xA | v124 << 0xF);
                        currentProgram->mRegisterMasks[91] |= 0xF;
                        if (sContextState2->mIsUpdateForced) {
                            currentProgram->mRegisterValues[91] = v125 | v122 << 16;
                            currentProgram->mRegisterDirtyFlags[2] |= 0x8000000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[94] = (nngx::Shader*)~currentProgram->mRegisterValues[91];
                            return;
                        }
                        v126 = v125 | v122 << 16;
                        if (currentProgram->mRegisterValues[91] == v126) return;
                        break;
                    case 32:
                        currentProgram->mShadowPenumbraBias = *values;
                        shadowPenumbraScale = currentProgram->mShadowPenumbraScale;
                        v127 = bits(-shadowPenumbraScale) & 0x7FFFFFFF;
                        x11 = shadowPenumbraScale + *values;
                        if (v127 != 0) v127 = (s32)((u32)(bits(-shadowPenumbraScale) << 1) >> 0x18) - 0x70;
                        v128 = (u32)bits(-shadowPenumbraScale) >> 0x1F;
                        v129 = v127 >= 0 ? (s32)((u32)(bits(-shadowPenumbraScale) << 9) >> 0x16 | v127 << 0xA | v128 << 0xF) : v128 << 0xF;
                        v130 = bits(x11) & 0x7FFFFFFF;
                        if (v130 != 0) v130 = (s32)((u32)(bits(x11) << 1) >> 0x18) - 0x70;
                        v131 = (u32)bits(x11) >> 0x1F;
                        v132 = v130 < 0 ? v131 << 0xF : (s32)((u32)(bits(x11) << 9) >> 0x16 | v130 << 0xA | v131 << 0xF);
                        currentProgram->mRegisterMasks[91] |= 0xF;
                        if (sContextState2->mIsUpdateForced) {
                            currentProgram->mRegisterValues[91] = v132 | v129 << 16;
                            currentProgram->mRegisterDirtyFlags[2] |= 0x8000000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[94] = (nngx::Shader*)~currentProgram->mRegisterValues[91];
                            return;
                        }
                        v126 = v132 | v129 << 16;
                        if (currentProgram->mRegisterValues[91] == v126) return;
                        break;
                    case 33:
                        currentProgram->mRegisterMasks[39] |= 0xF;
                        if (!sContextState2->mIsUpdateForced) {
                            f32 values10 = *values;
                            s32 registerValues8 = currentProgram->mRegisterValues[39];
                            s32 v133 = values10 != 0.0f ? 0 : 1;
                            if (registerValues8 != v133) {
                                currentProgram->mRegisterValues[39] = values10 != 0.0f ? 0 : 1;
                                currentProgram->mRegisterDirtyFlags[1] |= 128;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[39] = *values != 0.0f ? 0 : 1;
                            currentProgram->mRegisterDirtyFlags[1] |= 128;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[42] = (nngx::Shader*)~currentProgram->mRegisterValues[39];
                        }
                        values11 = *values;
                        isPolygonOffsetFillEnabled = sContextState2->mIsPolygonOffsetFillEnabled;
                        if (values11 == 0.0f) {
                            depthRangeNear = sContextState2->mDepthRangeNear;
                            x12 = depthRangeNear - sContextState2->mDepthRangeFar;
                        } else {
                            x12 = -values11;
                            depthRangeNear = 0.0f;
                        }
                        if (isPolygonOffsetFillEnabled) {
                            f32 polygonOffsetUnits = sContextState2->mPolygonOffsetUnits;
                            if (polygonOffsetUnits != 0.0f) depthRangeNear = depthRangeNear + polygonOffsetUnits * (sContextState2->mDepthBufferFormat == 0 ? 0.000015259022f : 5.960465e-8f);
                        }
                        v134 = bits(x12);
                        v135 = v134 & 0x7FFFFFFF;
                        if (v135 != 0) v135 = (s32)((u32)(v134 << 1) >> 0x18) - 64;
                        v136 = v135 >= 0 ? (s32)((u32)(v134 << 9) >> 16 | v135 << 16 | (u32)v134 >> 0x1F << 0x17) : (s32)((u32)v134 >> 0x1F << 0x17);
                        if (depthRangeNear == 0.0f) {
                            v137 = 0;
                        } else {
                            s32 v138 = bits(depthRangeNear);
                            s32 v139 = v138 & 0x7FFFFFFF;
                            if (v139 != 0) v139 = (s32)((u32)(v138 << 1) >> 0x18) - 64;
                            v137 = v139 < 0 ? (s32)((u32)v138 >> 0x1F << 0x17) : (s32)((u32)(v138 << 9) >> 16 | v139 << 16 | (u32)v138 >> 0x1F << 0x17);
                        }
                        currentProgram->mRegisterMasks[23] |= 0xF;
                        if (!sContextState2->mIsUpdateForced) {
                            if (currentProgram->mRegisterValues[23] != v136) {
                                currentProgram->mRegisterValues[23] = v136;
                                currentProgram->mRegisterDirtyFlags[0] |= 0x800000;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[23] = v136;
                            currentProgram->mRegisterDirtyFlags[0] |= 0x800000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[26] = (nngx::Shader*)~currentProgram->mRegisterValues[23];
                        }
                        currentProgram->mRegisterMasks[24] |= 0xF;
                        if (!sContextState2->mIsUpdateForced) {
                            if (currentProgram->mRegisterValues[24] != v137) {
                                currentProgram->mRegisterValues[24] = v137;
                                currentProgram->mRegisterDirtyFlags[0] |= 0x1000000;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[24] = v137;
                            currentProgram->mRegisterDirtyFlags[0] |= 0x1000000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[27] = (nngx::Shader*)~currentProgram->mRegisterValues[24];
                        }
                        currentProgram->mWScale = *values;
                        return;
                    case 35:
                        v140 = bits(*values);
                        v141 = v140 & 0x7FFFFFFF;
                        if (v141 != 0) v141 = (s32)((u32)(v140 << 1) >> 0x18) - 64;
                        v142 = v141 < 0 ? (s32)((u32)v140 >> 0x1F << 0x17) : (s32)((u32)(v140 << 9) >> 16 | v141 << 16 | (u32)v140 >> 0x1F << 0x17);
                        currentProgram->mRegisterMasks[34] |= 0xF;
                        if (!sContextState2->mIsUpdateForced) {
                            if (currentProgram->mRegisterValues[34] != v142) {
                                currentProgram->mRegisterValues[34] = v142;
                                currentProgram->mRegisterDirtyFlags[1] |= 4;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[34] = v142;
                            currentProgram->mRegisterDirtyFlags[1] |= 4;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[37] = (nngx::Shader*)~currentProgram->mRegisterValues[34];
                        }
                        v143 = bits(values[1]);
                        v144 = v143 & 0x7FFFFFFF;
                        if (v144 != 0) v144 = (s32)((u32)(v143 << 1) >> 0x18) - 64;
                        v145 = v144 < 0 ? (s32)((u32)v143 >> 0x1F << 0x17) : (s32)((u32)(v143 << 9) >> 16 | v144 << 16 | (u32)v143 >> 0x1F << 0x17);
                        currentProgram->mRegisterMasks[35] |= 0xF;
                        if (!sContextState2->mIsUpdateForced) {
                            if (currentProgram->mRegisterValues[35] != v145) {
                                currentProgram->mRegisterValues[35] = v145;
                                currentProgram->mRegisterDirtyFlags[1] |= 8;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[35] = v145;
                            currentProgram->mRegisterDirtyFlags[1] |= 8;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[38] = (nngx::Shader*)~currentProgram->mRegisterValues[35];
                        }
                        v146 = bits(values[2]);
                        v147 = v146 & 0x7FFFFFFF;
                        if (v147 != 0) v147 = (s32)((u32)(v146 << 1) >> 0x18) - 64;
                        v148 = v147 < 0 ? (s32)((u32)v146 >> 0x1F << 0x17) : (s32)((u32)(v146 << 9) >> 16 | v147 << 16 | (u32)v146 >> 0x1F << 0x17);
                        currentProgram->mRegisterMasks[36] |= 0xF;
                        if (!sContextState2->mIsUpdateForced) {
                            if (currentProgram->mRegisterValues[36] != v148) {
                                currentProgram->mRegisterValues[36] = v148;
                                currentProgram->mRegisterDirtyFlags[1] |= 16;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[36] = v148;
                            currentProgram->mRegisterDirtyFlags[1] |= 16;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[39] = (nngx::Shader*)~currentProgram->mRegisterValues[36];
                        }
                        v149 = bits(values[3]);
                        v150 = v149 & 0x7FFFFFFF;
                        if (v150 != 0) v150 = (s32)((u32)(v149 << 1) >> 0x18) - 64;
                        v151 = v150 < 0 ? (s32)((u32)v149 >> 0x1F << 0x17) : (s32)((u32)(v149 << 9) >> 16 | v150 << 16 | (u32)v149 >> 0x1F << 0x17);
                        currentProgram->mRegisterMasks[37] |= 0xF;
                        if (!sContextState2->mIsUpdateForced) {
                            if (currentProgram->mRegisterValues[37] != v151) {
                                currentProgram->mRegisterValues[37] = v151;
                                currentProgram->mRegisterDirtyFlags[1] |= 32;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[37] = v151;
                            currentProgram->mRegisterDirtyFlags[1] |= 32;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[40] = (nngx::Shader*)~currentProgram->mRegisterValues[37];
                        }
                        p7 = &values[-1];
                        p72 = p7[1];
                        p8 = &currentProgram->mWScale;
                        k = 2;
                        do {
                            p7 = &p7[2];
                            f32* p9 = p8;
                            f32 p73 = *p7;
                            p8 = &p8[2];
                            p9[1] = p72;
                            p72 = p7[1];
                            k--;
                            *p8 = p73;
                        } while (k != 0);
                        return;
                    case 38:
                        currentProgram->mAlphaRef = *values;
                        x13 = 0.5f + *values * 255.0f;
                        currentProgram->mRegisterMasks[90] |= 2;
                        registerValues9 = currentProgram->mRegisterValues[90];
                        v152 = 0xFF00 & toUInt(x13) << 8;
                        if (sContextState2->mIsUpdateForced) {
                            currentProgram->mRegisterValues[90] = v152 | registerValues9 & ~0xFF00;
                            currentProgram->mRegisterDirtyFlags[2] |= 0x4000000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[93] = (nngx::Shader*)~currentProgram->mRegisterValues[90];
                            return;
                        }
                        if ((registerValues9 & 0xFF00) == v152) return;
                        currentProgram->mRegisterValues[90] = v152 | registerValues9 & ~0xFF00;
                        currentProgram->mRegisterDirtyFlags[2] |= 0x4000000;
                        sContextState2->mDirtyFlags |= 0x80000;
                        return;
                    case 39:
                        currentProgram->mRegisterMasks[85] |= 7;
                        values12 = *values;
                        if (!sContextState2->mIsUpdateForced) {
                            s32 v153 = toUInt(0.5f + values12 * 255.0f);
                            s32 v154 = toUInt(0.5f + values[1] * 255.0f);
                            s32 v155 = toUInt(0.5f + values[2] * 255.0f);
                            s32 registerValues10 = currentProgram->mRegisterValues[85];
                            if (((v153 | v154 << 8 | v155 << 16) & 0xFFFFFF) != (registerValues10 & 0xFFFFFF)) {
                                currentProgram->mRegisterValues[85] = registerValues10 & (s32)0xFF000000 | (v153 | v154 << 8 | v155 << 16) & 0xFFFFFF;
                                currentProgram->mRegisterDirtyFlags[2] |= 0x200000;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[85] = (toUInt(0.5f + values12 * 255.0f) | toUInt(0.5f + values[1] * 255.0f) << 8 | toUInt(0.5f + values[2] * 255.0f) << 16) & 0xFFFFFF | currentProgram->mRegisterValues[85] & (s32)0xFF000000;
                            currentProgram->mRegisterDirtyFlags[2] |= 0x200000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[88] = (nngx::Shader*)~currentProgram->mRegisterValues[85];
                        }
                        currentProgram->mGasLightXY[0] = *values;
                        currentProgram->mGasLightXY[1] = values[1];
                        currentProgram->mGasLightXY[2] = values[2];
                        return;
                    case 40:
                        currentProgram->mRegisterMasks[86] |= 7;
                        if (!sContextState2->mIsUpdateForced) {
                            s32 v156 = toUInt(0.5f + *values * 255.0f);
                            s32 v157 = toUInt(0.5f + values[1] * 255.0f);
                            s32 v158 = toUInt(0.5f + values[2] * 255.0f);
                            s32 registerValues11 = currentProgram->mRegisterValues[86];
                            if (((v156 | v157 << 8 | v158 << 16) & 0xFFFFFF) != (registerValues11 & 0xFFFFFF)) {
                                currentProgram->mRegisterValues[86] = registerValues11 & (s32)0xFF000000 | (v156 | v157 << 8 | v158 << 16) & 0xFFFFFF;
                                currentProgram->mRegisterDirtyFlags[2] |= 0x400000;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[86] = (toUInt(0.5f + *values * 255.0f) | toUInt(0.5f + values[1] * 255.0f) << 8 | toUInt(0.5f + values[2] * 255.0f) << 16) & 0xFFFFFF | currentProgram->mRegisterValues[86] & (s32)0xFF000000;
                            currentProgram->mRegisterDirtyFlags[2] |= 0x400000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[89] = (nngx::Shader*)~currentProgram->mRegisterValues[86];
                        }
                        currentProgram->mRegisterMasks[87] |= 1;
                        values13 = values[3];
                        registerValues12 = currentProgram->mRegisterValues[87];
                        if (!sContextState2->mIsUpdateForced) {
                            f32 x14 = values13 <= 1.0f ? values13 : 1.0f;
                            if ((u8)registerValues12 != (u8)toUInt(0.5f + x14 * 255.0f)) {
                                if (values13 > 1.0f) values13 = 1.0f;
                                currentProgram->mRegisterValues[87] = registerValues12 & ~0xFF | (u8)toUInt(0.5f + values13 * 255.0f);
                                currentProgram->mRegisterDirtyFlags[2] |= 0x800000;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            if (values13 > 1.0f) values13 = 1.0f;
                            currentProgram->mRegisterValues[87] = registerValues12 & ~0xFF | (u8)toUInt(0.5f + values13 * 255.0f);
                            currentProgram->mRegisterDirtyFlags[2] |= 0x800000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[90] = (nngx::Shader*)~currentProgram->mRegisterValues[87];
                        }
                        currentProgram->mGasLightZ[0] = *values;
                        currentProgram->mGasLightZ[1] = values[1];
                        currentProgram->mGasLightZ[2] = values[2];
                        currentProgram->mGasLightZ[3] = values[3];
                        return;
                    case 41:
                        values14 = *values;
                        if (!(values14 <= 0.0f) && 0xFF != (s32)((u32)(bits(values14) << 1) >> 0x18)) {
                            f32 x15 = values14 * 256.0f;
                            v159 = x15 < 16777216.0f ? toUInt(x15) : 0xFFFFFF;
                        } else {
                            v159 = 0;
                        }
                        v160 = v159 & 0xFFFFFF;
                        currentProgram->mRegisterMasks[88] |= 7;
                        registerValues13 = currentProgram->mRegisterValues[88];
                        if (!sContextState2->mIsUpdateForced) {
                            if ((registerValues13 & 0xFFFFFF) != v160) {
                                currentProgram->mRegisterValues[88] = v160 | registerValues13 & (s32)0xFF000000;
                                currentProgram->mRegisterDirtyFlags[2] |= 0x1000000;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[88] = v160 | registerValues13 & (s32)0xFF000000;
                            currentProgram->mRegisterDirtyFlags[2] |= 0x1000000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[91] = (nngx::Shader*)~currentProgram->mRegisterValues[88];
                        }
                        currentProgram->mGasDeltaZ = *values;
                        return;
                    case 42:
                        values15 = *values;
                        if (values15 == 0.0f) values15 = 0.0f;
                        v161 = bits(values15);
                        v162 = v161 & 0x7FFFFFFF;
                        if (v162 != 0) v162 = (s32)((u32)(v161 << 1) >> 0x18) - 0x70;
                        v163 = v162 < 0 ? (s32)((u32)v161 >> 0x1F << 0xF) : (s32)((u32)(v161 << 9) >> 0x16 | v162 << 0xA | (u32)v161 >> 0x1F << 0xF);
                        currentProgram->mRegisterMasks[83] |= 0xF;
                        if (!sContextState2->mIsUpdateForced) {
                            if (currentProgram->mRegisterValues[83] != v163) {
                                currentProgram->mRegisterValues[83] = v163;
                                currentProgram->mRegisterDirtyFlags[2] |= 0x80000;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[83] = v163;
                            currentProgram->mRegisterDirtyFlags[2] |= 0x80000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[86] = (nngx::Shader*)~currentProgram->mRegisterValues[83];
                        }
                        currentProgram->mGasAccumulationMax = *values;
                        return;
                    case 44:
                        v164 = bits(*values);
                        v165 = v164 & 0x7FFFFFFF;
                        if (v165 != 0) v165 = (s32)((u32)(v164 << 1) >> 0x18) - 0x70;
                        v166 = v165 < 0 ? (s32)((u32)v164 >> 0x1F << 0xF) : (s32)((u32)(v164 << 9) >> 0x16 | v165 << 0xA | (u32)v164 >> 0x1F << 0xF);
                        currentProgram->mRegisterMasks[82] |= 0xF;
                        if (!sContextState2->mIsUpdateForced) {
                            if (currentProgram->mRegisterValues[82] != v166) {
                                currentProgram->mRegisterValues[82] = v166;
                                currentProgram->mRegisterDirtyFlags[2] |= 0x40000;
                                sContextState2->mDirtyFlags |= 0x80000;
                            }
                        } else {
                            currentProgram->mRegisterValues[82] = v166;
                            currentProgram->mRegisterDirtyFlags[2] |= 0x40000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[85] = (nngx::Shader*)~currentProgram->mRegisterValues[82];
                        }
                        currentProgram->mGasAttenuation = *values;
                        return;
                    case 51:
                        values16 = *values;
                        p10 = &values[-1];
                        p11 = &currentProgram->mLightEnvConfig;
                        m = 2;
                        do {
                            p10 = &p10[2];
                            s32* p12 = p11;
                            f32 p102 = *p10;
                            p11 = &p11[2];
                            (f32&)p12[1] = values16;
                            values16 = p10[1];
                            m--;
                            (f32&)*p11 = p102;
                        } while (m != 0);
                        currentProgram->mRegisterMasks[180] |= 0xF;
                        if (!sContextState2->mIsUpdateForced) {
                            x16 = 255.0f;
                            f32 x17 = currentProgram->mMaterialEmission[2] + values[2] * currentProgram->mMaterialAmbient[2];
                            f32 x18 = currentProgram->mMaterialEmission[1] + values[1] * currentProgram->mMaterialAmbient[1];
                            s32 registerValues14 = currentProgram->mRegisterValues[180];
                            x19 = currentProgram->mMaterialEmission[0] + *values * currentProgram->mMaterialAmbient[0];
                            s32 v167 = toUInt(0.5f + (x17 <= 1.0f ? x17 : 1.0f) * x16) | toUInt(0.5f + (x18 <= 1.0f ? x18 : 1.0f) * x16) << 0xA;
                            f32 x20 = x19 <= 1.0f ? x19 : 1.0f;
                            if ((v167 | toUInt(0.5f + x20 * x16) << 0x14) == registerValues14) return;
                            if (x17 > 1.0f) x17 = 1.0f;
                            f32 x21 = 0.5f + x17 * x16;
                            if (x18 > 1.0f) x18 = 1.0f;
                            x22 = 0.5f;
                            v168 = toUInt(x21) | toUInt(x22 + x18 * x16) << 0xA;
                            if (x19 <= 1.0f) goto L869;
                            goto L6BF;
                        }
                        values17 = values[1];
                        x23 = currentProgram->mMaterialEmission[2] + values[2] * currentProgram->mMaterialAmbient[2];
                        materialAmbient = currentProgram->mMaterialAmbient[1];
                        if (x23 > 1.0f) x23 = 1.0f;
                        x24 = currentProgram->mMaterialEmission[1] + values17 * materialAmbient;
                        materialAmbient2 = currentProgram->mMaterialAmbient[0];
                        v169 = toUInt(0.5f + x23 * 255.0f);
                        if (x24 > 1.0f) x24 = 1.0f;
                        x25 = currentProgram->mMaterialEmission[0] + *values * materialAmbient2;
                        v170 = v169 | toUInt(0.5f + x24 * 255.0f) << 0xA;
                        if (x25 > 1.0f) x25 = 1.0f;
                        currentProgram->mRegisterValues[180] = v170 | toUInt(0.5f + x25 * 255.0f) << 0x14;
                        currentProgram->mRegisterDirtyFlags[5] |= 0x100000;
                        sContextState2->mDirtyFlags |= 0x80000;
                        p[183] = (nngx::Shader*)~currentProgram->mRegisterValues[180];
                        return;
                    case 52:
                        values18 = *values;
                        p13 = &values[-1];
                        p14 = &currentProgram->mMaterialSpecular1[3];
                        n = 2;
                        do {
                            p13 = &p13[2];
                            f32* p15 = p14;
                            f32 p132 = *p13;
                            p14 = &p14[2];
                            p15[1] = values18;
                            values18 = p13[1];
                            n--;
                            *p14 = p132;
                        } while (n != 0);
                        currentProgram->mRegisterMasks[180] |= 0xF;
                        if (!sContextState2->mIsUpdateForced) {
                            x16 = 255.0f;
                            f32 x26 = values[2] + currentProgram->mSceneAmbient[2] * currentProgram->mMaterialAmbient[2];
                            f32 x27 = values[1] + currentProgram->mSceneAmbient[1] * currentProgram->mMaterialAmbient[1];
                            s32 registerValues15 = currentProgram->mRegisterValues[180];
                            x19 = *values + currentProgram->mSceneAmbient[0] * currentProgram->mMaterialAmbient[0];
                            s32 v171 = toUInt(0.5f + (x26 <= 1.0f ? x26 : 1.0f) * x16) | toUInt(0.5f + (x27 <= 1.0f ? x27 : 1.0f) * x16) << 0xA;
                            f32 x28 = x19 <= 1.0f ? x19 : 1.0f;
                            if ((v171 | toUInt(0.5f + x28 * x16) << 0x14) == registerValues15) return;
                            if (x26 > 1.0f) x26 = 1.0f;
                            f32 x29 = 0.5f + x26 * x16;
                            if (x27 > 1.0f) x27 = 1.0f;
                            x22 = 0.5f;
                            v168 = toUInt(x29) | toUInt(x22 + x27 * x16) << 0xA;
                            if (x19 > 1.0f) goto L6BF;
                            goto L869;
                        }
                        sceneAmbient = currentProgram->mSceneAmbient[1];
                        x30 = values[2] + currentProgram->mSceneAmbient[2] * currentProgram->mMaterialAmbient[2];
                        materialAmbient3 = currentProgram->mMaterialAmbient[1];
                        if (x30 > 1.0f) x30 = 1.0f;
                        x31 = values[1] + sceneAmbient * materialAmbient3;
                        materialAmbient4 = currentProgram->mMaterialAmbient[0];
                        v172 = toUInt(0.5f + x30 * 255.0f);
                        if (x31 > 1.0f) x31 = 1.0f;
                        x32 = *values + currentProgram->mSceneAmbient[0] * materialAmbient4;
                        v173 = v172 | toUInt(0.5f + x31 * 255.0f) << 0xA;
                        if (x32 > 1.0f) x32 = 1.0f;
                        currentProgram->mRegisterValues[180] = v173 | toUInt(0.5f + x32 * 255.0f) << 0x14;
                        currentProgram->mRegisterDirtyFlags[5] |= 0x100000;
                        sContextState2->mDirtyFlags |= 0x80000;
                        p[183] = (nngx::Shader*)~currentProgram->mRegisterValues[180];
                        return;
                    case 53:
                        values19 = *values;
                        materialAmbient5 = currentProgram->mMaterialAmbient[0];
                        currentProgram->mMaterialAmbient[0] = values19;
                        v174 = 0;
                        materialAmbient6 = currentProgram->mMaterialAmbient[1];
                        values20 = values[1];
                        if (materialAmbient5 != values19) v174 = 1;
                        currentProgram->mMaterialAmbient[1] = values20;
                        materialAmbient7 = currentProgram->mMaterialAmbient[2];
                        values21 = values[2];
                        if (materialAmbient6 != values20) v174 = 1;
                        currentProgram->mMaterialAmbient[2] = values21;
                        materialAmbient8 = currentProgram->mMaterialAmbient[3];
                        values22 = values[3];
                        if (materialAmbient7 != values21) v174 = 1;
                        currentProgram->mMaterialAmbient[3] = values22;
                        if (materialAmbient8 != values22) v174 = 1;
                        if (v174 == 0) return;
                        x33 = 1.0f;
                        for (s32 v175 = 0; v175 < 8; v175++) {
                            s32 v176 = (s32)((u8*)currentProgram + v175 * 112 + 0x800);
                            s32 v177 = v175 * 0xB;
                            f32 x34 = field<f32>(v176, 0x1A4) * currentProgram->mMaterialAmbient[0];
                            f32 x35 = field<f32>(v176, 0x1A8) * currentProgram->mMaterialAmbient[1];
                            f32 x36 = field<f32>(v176, 0x1AC) * currentProgram->mMaterialAmbient[2];
                            currentProgram->mRegisterMasks[v177 + 95] |= 0xF;
                            f32 x37 = x36;
                            if (!sContextState2->mIsUpdateForced) {
                                s32 v178 = toUInt(0.5f + (x37 <= 1.0f ? x36 : x33) * 255.0f) | toUInt(0.5f + (x35 <= 1.0f ? x35 : x33) * 255.0f) << 0xA;
                                f32 x38 = x34 <= 1.0f ? x34 : x33;
                                s32 v179 = (s32)((u8*)currentProgram + v177 * 4);
                                if ((v178 | toUInt(0.5f + x38 * 255.0f) << 0x14) != field<s32>(v179, 0x630)) {
                                    if (x36 > 1.0f) x36 = x33;
                                    if (x35 > 1.0f) x35 = x33;
                                    s32 v180 = toUInt(0.5f + x36 * 255.0f) | toUInt(0.5f + x35 * 255.0f) << 0xA;
                                    if (x34 > 1.0f) x34 = x33;
                                    field<s32>(v179, 0x630) = v180 | toUInt(0.5f + x34 * 255.0f) << 0x14;
                                    s32 v181 = (s32)((u8*)currentProgram + (v177 + 0x5F >> 5) * 4);
                                    field<s32>(v181, 0x7A8) = field<s32>(v181, 0x7A8) | lsl(1, v177 + 0x5F & 0x1F);
                                    sContextState2->mDirtyFlags |= 0x80000;
                                }
                            } else {
                                if (x37 > 1.0f) x36 = x33;
                                f32 x39 = 0.5f + x36 * 255.0f;
                                if (x35 > 1.0f) x35 = x33;
                                s32 v182 = toUInt(x39) | toUInt(0.5f + x35 * 255.0f) << 0xA;
                                if (x34 > 1.0f) x34 = x33;
                                s32 v183 = (s32)((u8*)currentProgram + v177 * 4);
                                field<s32>(v183, 0x630) = v182 | toUInt(0.5f + x34 * 255.0f) << 0x14;
                                s32 v184 = (s32)((u8*)currentProgram + (v177 + 0x5F >> 5) * 4);
                                field<s32>(v184, 0x7A8) = field<s32>(v184, 0x7A8) | lsl(1, v177 + 0x5F & 0x1F);
                                sContextState2->mDirtyFlags |= 0x80000;
                                sProgramState2->mRegisterValues[v177 + 95] = ~field<s32>(v183, 0x630);
                            }
                        }
                        currentProgram->mRegisterMasks[180] |= 0xF;
                        if (sContextState2->mIsUpdateForced) {
                            f32 sceneAmbient2 = currentProgram->mSceneAmbient[1];
                            f32 values23 = values[1];
                            f32 x44 = currentProgram->mMaterialEmission[2] + currentProgram->mSceneAmbient[2] * values[2];
                            f32 values24 = *values;
                            if (x44 > 1.0f) x44 = x33;
                            f32 x45 = currentProgram->mMaterialEmission[1] + sceneAmbient2 * values23;
                            s32 v187 = toUInt(0.5f + x44 * 255.0f);
                            if (x45 > 1.0f) x45 = x33;
                            f32 x46 = currentProgram->mMaterialEmission[0] + currentProgram->mSceneAmbient[0] * values24;
                            s32 v188 = v187 | toUInt(0.5f + x45 * 255.0f) << 0xA;
                            if (x46 <= 1.0f) x33 = x46;
                            currentProgram->mRegisterValues[180] = v188 | toUInt(0.5f + x33 * 255.0f) << 0x14;
                            currentProgram->mRegisterDirtyFlags[5] |= 0x100000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            p[183] = (nngx::Shader*)~currentProgram->mRegisterValues[180];
                            return;
                        }
                        x40 = currentProgram->mMaterialEmission[2] + currentProgram->mSceneAmbient[2] * values[2];
                        x41 = currentProgram->mMaterialEmission[1] + currentProgram->mSceneAmbient[1] * values[1];
                        registerValues16 = currentProgram->mRegisterValues[180];
                        x42 = currentProgram->mMaterialEmission[0] + currentProgram->mSceneAmbient[0] * *values;
                        v185 = toUInt(0.5f + (x40 <= 1.0f ? x40 : x33) * 255.0f) | toUInt(0.5f + (x41 <= 1.0f ? x41 : x33) * 255.0f) << 0xA;
                        x43 = x42 <= 1.0f ? x42 : x33;
                        if ((v185 | toUInt(0.5f + x43 * 255.0f) << 0x14) == registerValues16) return;
                        if (x40 > 1.0f) x40 = x33;
                        if (x41 > 1.0f) x41 = x33;
                        v186 = toUInt(0.5f + x40 * 255.0f) | toUInt(0.5f + x41 * 255.0f) << 0xA;
                        if (x42 <= 1.0f) x33 = x42;
                        currentProgram->mRegisterValues[180] = v186 | toUInt(0.5f + x33 * 255.0f) << 0x14;
                        currentProgram->mRegisterDirtyFlags[5] |= 0x100000;
                        sContextState2->mDirtyFlags |= 0x80000;
                        return;
                    case 54:
                        values25 = *values;
                        materialDiffuse = currentProgram->mMaterialDiffuse[0];
                        currentProgram->mMaterialDiffuse[0] = values25;
                        v189 = 0;
                        materialDiffuse2 = currentProgram->mMaterialDiffuse[1];
                        values26 = values[1];
                        if (materialDiffuse != values25) v189 = 1;
                        currentProgram->mMaterialDiffuse[1] = values26;
                        materialDiffuse3 = currentProgram->mMaterialDiffuse[2];
                        values27 = values[2];
                        if (materialDiffuse2 != values26) v189 = 1;
                        currentProgram->mMaterialDiffuse[2] = values27;
                        materialDiffuse4 = currentProgram->mMaterialDiffuse[3];
                        values28 = values[3];
                        if (materialDiffuse3 != values27) v189 = 1;
                        currentProgram->mMaterialDiffuse[3] = values28;
                        if (materialDiffuse4 != values28) v189 = 1;
                        if (v189 == 0) return;
                        for (s32 v190 = 0; v190 < 8; v190++) {
                            s32 v191 = (s32)((u8*)currentProgram + v190 * 112 + 0x800);
                            s32 v192 = v190 * 0xB;
                            f32 x47 = field<f32>(v191, 0x1B4) * currentProgram->mMaterialDiffuse[0];
                            f32 x48 = field<f32>(v191, 0x1B8) * currentProgram->mMaterialDiffuse[1];
                            f32 x49 = field<f32>(v191, 0x1BC) * currentProgram->mMaterialDiffuse[2];
                            currentProgram->mRegisterMasks[v192 + 94] |= 0xF;
                            f32 x50 = x49;
                            if (!sContextState2->mIsUpdateForced) {
                                s32 v193 = toUInt(0.5f + (x50 <= 1.0f ? x49 : 1.0f) * 255.0f) | toUInt(0.5f + (x48 <= 1.0f ? x48 : 1.0f) * 255.0f) << 0xA;
                                f32 x51 = x47 <= 1.0f ? x47 : 1.0f;
                                s32 v194 = (s32)((u8*)currentProgram + v192 * 4);
                                if ((v193 | toUInt(0.5f + x51 * 255.0f) << 0x14) != field<s32>(v194, 0x62C)) {
                                    if (x49 > 1.0f) x49 = 1.0f;
                                    if (x48 > 1.0f) x48 = 1.0f;
                                    s32 v195 = toUInt(0.5f + x49 * 255.0f) | toUInt(0.5f + x48 * 255.0f) << 0xA;
                                    if (x47 > 1.0f) x47 = 1.0f;
                                    field<s32>(v194, 0x62C) = v195 | toUInt(0.5f + x47 * 255.0f) << 0x14;
                                    s32 v196 = (s32)((u8*)currentProgram + (v192 + 0x5E >> 5) * 4);
                                    field<s32>(v196, 0x7A8) = field<s32>(v196, 0x7A8) | lsl(1, v192 + 0x5E & 0x1F);
                                    sContextState2->mDirtyFlags |= 0x80000;
                                }
                            } else {
                                if (x50 > 1.0f) x49 = 1.0f;
                                if (x48 > 1.0f) x48 = 1.0f;
                                s32 v197 = toUInt(0.5f + x49 * 255.0f) | toUInt(0.5f + x48 * 255.0f) << 0xA;
                                if (x47 > 1.0f) x47 = 1.0f;
                                s32 v198 = (s32)((u8*)currentProgram + v192 * 4);
                                field<s32>(v198, 0x62C) = v197 | toUInt(0.5f + x47 * 255.0f) << 0x14;
                                s32 v199 = (s32)((u8*)currentProgram + (v192 + 0x5E >> 5) * 4);
                                field<s32>(v199, 0x7A8) = field<s32>(v199, 0x7A8) | lsl(1, v192 + 0x5E & 0x1F);
                                sContextState2->mDirtyFlags |= 0x80000;
                                sProgramState2->mRegisterValues[v192 + 94] = ~field<s32>(v198, 0x62C);
                            }
                        }
                        return;
                    case 55:
                        values29 = *values;
                        materialSpecular0 = currentProgram->mMaterialSpecular0[0];
                        currentProgram->mMaterialSpecular0[0] = values29;
                        v200 = 0;
                        materialSpecular02 = currentProgram->mMaterialSpecular0[1];
                        values30 = values[1];
                        if (materialSpecular0 != values29) v200 = 1;
                        currentProgram->mMaterialSpecular0[1] = values30;
                        materialSpecular03 = currentProgram->mMaterialSpecular0[2];
                        values31 = values[2];
                        if (materialSpecular02 != values30) v200 = 1;
                        currentProgram->mMaterialSpecular0[2] = values31;
                        materialSpecular04 = currentProgram->mMaterialSpecular0[3];
                        values32 = values[3];
                        if (materialSpecular03 != values31) v200 = 1;
                        currentProgram->mMaterialSpecular0[3] = values32;
                        if (materialSpecular04 != values32) v200 = 1;
                        if (v200 == 0) return;
                        for (s32 v201 = 0; v201 < 8; v201++) {
                            s32 v202 = (s32)((u8*)currentProgram + v201 * 112 + 0x800);
                            s32 v203 = v201 * 0xB;
                            f32 x52 = field<f32>(v202, 0x1C4) * currentProgram->mMaterialSpecular0[0];
                            f32 x53 = field<f32>(v202, 0x1C8) * currentProgram->mMaterialSpecular0[1];
                            f32 x54 = field<f32>(v202, 0x1CC) * currentProgram->mMaterialSpecular0[2];
                            currentProgram->mRegisterMasks[v203 + 92] |= 0xF;
                            f32 x55 = x54;
                            if (!sContextState2->mIsUpdateForced) {
                                s32 v204 = toUInt(0.5f + (x55 <= 1.0f ? x54 : 1.0f) * 255.0f) | toUInt(0.5f + (x53 <= 1.0f ? x53 : 1.0f) * 255.0f) << 0xA;
                                f32 x56 = x52 <= 1.0f ? x52 : 1.0f;
                                s32 v205 = (s32)((u8*)currentProgram + v203 * 4);
                                if ((v204 | toUInt(0.5f + x56 * 255.0f) << 0x14) != field<s32>(v205, 0x624)) {
                                    if (x54 > 1.0f) x54 = 1.0f;
                                    if (x53 > 1.0f) x53 = 1.0f;
                                    s32 v206 = toUInt(0.5f + x54 * 255.0f) | toUInt(0.5f + x53 * 255.0f) << 0xA;
                                    if (x52 > 1.0f) x52 = 1.0f;
                                    field<s32>(v205, 0x624) = v206 | toUInt(0.5f + x52 * 255.0f) << 0x14;
                                    s32 v207 = (s32)((u8*)currentProgram + (v203 + 0x5C >> 5) * 4);
                                    field<s32>(v207, 0x7A8) = field<s32>(v207, 0x7A8) | lsl(1, v203 + 0x5C & 0x1F);
                                    sContextState2->mDirtyFlags |= 0x80000;
                                }
                            } else {
                                if (x55 > 1.0f) x54 = 1.0f;
                                if (x53 > 1.0f) x53 = 1.0f;
                                s32 v208 = toUInt(0.5f + x54 * 255.0f) | toUInt(0.5f + x53 * 255.0f) << 0xA;
                                if (x52 > 1.0f) x52 = 1.0f;
                                s32 v209 = (s32)((u8*)currentProgram + v203 * 4);
                                field<s32>(v209, 0x624) = v208 | toUInt(0.5f + x52 * 255.0f) << 0x14;
                                s32 v210 = (s32)((u8*)currentProgram + (v203 + 0x5C >> 5) * 4);
                                field<s32>(v210, 0x7A8) = field<s32>(v210, 0x7A8) | lsl(1, v203 + 0x5C & 0x1F);
                                sContextState2->mDirtyFlags |= 0x80000;
                                sProgramState2->mRegisterValues[v203 + 92] = ~field<s32>(v209, 0x624);
                            }
                        }
                        return;
                    case 56:
                        values33 = *values;
                        materialSpecular1 = currentProgram->mMaterialSpecular1[0];
                        currentProgram->mMaterialSpecular1[0] = values33;
                        v211 = 0;
                        materialSpecular12 = currentProgram->mMaterialSpecular1[1];
                        values34 = values[1];
                        if (materialSpecular1 != values33) v211 = 1;
                        currentProgram->mMaterialSpecular1[1] = values34;
                        materialSpecular13 = currentProgram->mMaterialSpecular1[2];
                        values35 = values[2];
                        if (materialSpecular12 != values34) v211 = 1;
                        currentProgram->mMaterialSpecular1[2] = values35;
                        materialSpecular14 = currentProgram->mMaterialSpecular1[3];
                        values36 = values[3];
                        if (materialSpecular13 != values35) v211 = 1;
                        currentProgram->mMaterialSpecular1[3] = values36;
                        if (materialSpecular14 != values36) v211 = 1;
                        if (v211 == 0) return;
                        for (s32 v212 = 0; v212 < 8; v212++) {
                            if (currentProgram->mIsReflectionLutDisabled) {
                                s32 v213 = (s32)((u8*)currentProgram + v212 * 112 + 0x800);
                                s32 v214 = v212 * 0xB;
                                f32 x57 = field<f32>(v213, 0x1D4) * currentProgram->mMaterialSpecular1[0];
                                f32 x58 = field<f32>(v213, 0x1D8) * currentProgram->mMaterialSpecular1[1];
                                f32 x59 = field<f32>(v213, 0x1DC) * currentProgram->mMaterialSpecular1[2];
                                currentProgram->mRegisterMasks[v214 + 93] |= 0xF;
                                f32 x60 = x59;
                                if (!sContextState2->mIsUpdateForced) {
                                    s32 v215 = toUInt(0.5f + (x60 <= 1.0f ? x59 : 1.0f) * 255.0f) | toUInt(0.5f + (x58 <= 1.0f ? x58 : 1.0f) * 255.0f) << 0xA;
                                    f32 x61 = x57 <= 1.0f ? x57 : 1.0f;
                                    s32 v216 = (s32)((u8*)currentProgram + v214 * 4);
                                    if ((v215 | toUInt(0.5f + x61 * 255.0f) << 0x14) != field<s32>(v216, 0x628)) {
                                        if (x59 > 1.0f) x59 = 1.0f;
                                        if (x58 > 1.0f) x58 = 1.0f;
                                        s32 v217 = toUInt(0.5f + x59 * 255.0f) | toUInt(0.5f + x58 * 255.0f) << 0xA;
                                        if (x57 > 1.0f) x57 = 1.0f;
                                        field<s32>(v216, 0x628) = v217 | toUInt(0.5f + x57 * 255.0f) << 0x14;
                                        s32 v218 = (s32)((u8*)currentProgram + (v214 + 0x5D >> 5) * 4);
                                        field<s32>(v218, 0x7A8) = field<s32>(v218, 0x7A8) | lsl(1, v214 + 0x5D & 0x1F);
                                        sContextState2->mDirtyFlags |= 0x80000;
                                    }
                                } else {
                                    if (x60 > 1.0f) x59 = 1.0f;
                                    if (x58 > 1.0f) x58 = 1.0f;
                                    s32 v219 = toUInt(0.5f + x59 * 255.0f) | toUInt(0.5f + x58 * 255.0f) << 0xA;
                                    if (x57 > 1.0f) x57 = 1.0f;
                                    s32 v220 = (s32)((u8*)currentProgram + v214 * 4);
                                    field<s32>(v220, 0x628) = v219 | toUInt(0.5f + x57 * 255.0f) << 0x14;
                                    s32 v221 = (s32)((u8*)currentProgram + (v214 + 0x5D >> 5) * 4);
                                    field<s32>(v221, 0x7A8) = field<s32>(v221, 0x7A8) | lsl(1, v214 + 0x5D & 0x1F);
                                    sContextState2->mDirtyFlags |= 0x80000;
                                    sProgramState2->mRegisterValues[v214 + 93] = ~field<s32>(v220, 0x628);
                                }
                            } else {
                                s32 v222 = v212 * 0xB;
                                currentProgram->mRegisterMasks[v222 + 93] |= 0xF;
                                s32 v223 = (s32)((u8*)currentProgram + v212 * 112 + 0x800);
                                f32 x62 = field<f32>(v223, 0x1DC);
                                f32 x63 = x62;
                                if (!sContextState2->mIsUpdateForced) {
                                    f32 x64 = field<f32>(v223, 0x1D8);
                                    f32 x65 = field<f32>(v223, 0x1D4);
                                    s32 v224 = toUInt(0.5f + (x63 <= 1.0f ? x62 : 1.0f) * 255.0f) | toUInt(0.5f + (x64 <= 1.0f ? x64 : 1.0f) * 255.0f) << 0xA;
                                    f32 x66 = x65 <= 1.0f ? x65 : 1.0f;
                                    s32 v225 = (s32)((u8*)currentProgram + v222 * 4);
                                    if ((v224 | toUInt(0.5f + x66 * 255.0f) << 0x14) != field<s32>(v225, 0x628)) {
                                        if (x62 > 1.0f) x62 = 1.0f;
                                        if (x64 > 1.0f) x64 = 1.0f;
                                        s32 v226 = toUInt(0.5f + x62 * 255.0f) | toUInt(0.5f + x64 * 255.0f) << 0xA;
                                        if (x65 > 1.0f) x65 = 1.0f;
                                        field<s32>(v225, 0x628) = v226 | toUInt(0.5f + x65 * 255.0f) << 0x14;
                                        s32 v227 = (s32)((u8*)currentProgram + (v222 + 0x5D >> 5) * 4);
                                        field<s32>(v227, 0x7A8) = field<s32>(v227, 0x7A8) | lsl(1, v222 + 0x5D & 0x1F);
                                        sContextState2->mDirtyFlags |= 0x80000;
                                    }
                                } else {
                                    if (x63 > 1.0f) x62 = 1.0f;
                                    f32 x67 = 0.5f + x62 * 255.0f;
                                    f32 x68 = field<f32>(v223, 0x1D8);
                                    if (x68 > 1.0f) x68 = 1.0f;
                                    f32 x69 = field<f32>(v223, 0x1D4);
                                    s32 v228 = toUInt(x67) | toUInt(0.5f + x68 * 255.0f) << 0xA;
                                    s32 v229 = (s32)((u8*)currentProgram + v222 * 4);
                                    if (x69 > 1.0f) x69 = 1.0f;
                                    field<s32>(v229, 0x628) = v228 | toUInt(0.5f + x69 * 255.0f) << 0x14;
                                    s32 v230 = (s32)((u8*)currentProgram + (v222 + 0x5D >> 5) * 4);
                                    field<s32>(v230, 0x7A8) = field<s32>(v230, 0x7A8) | lsl(1, v222 + 0x5D & 0x1F);
                                    sContextState2->mDirtyFlags |= 0x80000;
                                    sProgramState2->mRegisterValues[v222 + 93] = ~field<s32>(v229, 0x628);
                                }
                            }
                        }
                        return;
                    case 65: case 66: case 67: case 68: case 69: case 70: case 71: case 72:
                        v231 = (s32)((u32)(location << 0xE) >> 16) - 0x41;
                        values37 = *values;
                        p16 = &values[-1];
                        v232 = (s32)&currentProgram->mLights[v231];
                        v233 = 2;
                        do {
                            p16 = &p16[2];
                            s32 v234 = v232;
                            f32 p162 = *p16;
                            v232 += 8;
                            field<f32>(v234, 0x4) = values37;
                            values37 = p16[1];
                            v233--;
                            field<f32>(v232, 0x0) = p162;
                        } while (v233 != 0);
                        v235 = v231 * 0xB;
                        currentProgram->mRegisterMasks[v235 + 95] |= 0xF;
                        values38 = values[2];
                        materialAmbient9 = currentProgram->mMaterialAmbient[2];
                        if (sContextState2->mIsUpdateForced) {
                            f32 x75 = values38 * materialAmbient9;
                            f32 materialAmbient10 = currentProgram->mMaterialAmbient[1];
                            if (x75 > 1.0f) x75 = 1.0f;
                            f32 x76 = values[1] * materialAmbient10;
                            s32 v240 = toUInt(0.5f + x75 * 255.0f);
                            if (x76 > 1.0f) x76 = 1.0f;
                            s32 v241 = (s32)((u8*)currentProgram + v235 * 4);
                            f32 x77 = *values * currentProgram->mMaterialAmbient[0];
                            s32 v242 = v240 | toUInt(0.5f + x76 * 255.0f) << 0xA;
                            if (x77 > 1.0f) x77 = 1.0f;
                            field<s32>(v241, 0x630) = v242 | toUInt(0.5f + x77 * 255.0f) << 0x14;
                            s32 v243 = (s32)((u8*)currentProgram + (v235 + 0x5F >> 5) * 4);
                            field<s32>(v243, 0x7A8) = field<s32>(v243, 0x7A8) | lsl(1, v235 + 0x5F & 0x1F);
                            sContextState2->mDirtyFlags |= 0x80000;
                            sProgramState2->mRegisterValues[v235 + 95] = ~field<s32>(v241, 0x630);
                            return;
                        }
                        x70 = values38 * materialAmbient9;
                        x71 = values[1] * currentProgram->mMaterialAmbient[1];
                        x72 = *values * currentProgram->mMaterialAmbient[0];
                        v236 = toUInt(0.5f + (x70 <= 1.0f ? x70 : 1.0f) * 255.0f) | toUInt(0.5f + (x71 <= 1.0f ? x71 : 1.0f) * 255.0f) << 0xA;
                        x73 = x72 <= 1.0f ? x72 : 1.0f;
                        v237 = (s32)((u8*)currentProgram + v235 * 4);
                        if ((v236 | toUInt(0.5f + x73 * 255.0f) << 0x14) == field<s32>(v237, 0x630)) return;
                        if (x70 > 1.0f) x70 = 1.0f;
                        x74 = 0.5f + x70 * 255.0f;
                        if (x71 > 1.0f) x71 = 1.0f;
                        v238 = toUInt(x74) | toUInt(0.5f + x71 * 255.0f) << 0xA;
                        if (x72 > 1.0f) x72 = 1.0f;
                        field<s32>(v237, 0x630) = v238 | toUInt(0.5f + x72 * 255.0f) << 0x14;
                        v239 = (s32)((u8*)currentProgram + (v235 + 0x5F >> 5) * 4);
                        field<s32>(v239, 0x7A8) = field<s32>(v239, 0x7A8) | lsl(1, v235 + 0x5F & 0x1F);
                        sContextState2->mDirtyFlags |= 0x80000;
                        return;
                    case 73: case 74: case 75: case 76: case 77: case 78: case 79: case 80:
                        v244 = (s32)((u32)(location << 0xE) >> 16) - 0x49;
                        values39 = *values;
                        p17 = &values[-1];
                        p18 = &currentProgram->mLights[v244].mAmbient[3];
                        v245 = 2;
                        do {
                            p17 = &p17[2];
                            f32* p19 = p18;
                            f32 p172 = *p17;
                            p18 = &p18[2];
                            p19[1] = values39;
                            values39 = p17[1];
                            v245--;
                            *p18 = p172;
                        } while (v245 != 0);
                        v246 = v244 * 0xB;
                        currentProgram->mRegisterMasks[v246 + 94] |= 0xF;
                        values40 = values[2];
                        materialDiffuse5 = currentProgram->mMaterialDiffuse[2];
                        if (sContextState2->mIsUpdateForced) {
                            f32 x83 = values40 * materialDiffuse5;
                            f32 materialDiffuse6 = currentProgram->mMaterialDiffuse[1];
                            if (x83 > 1.0f) x83 = 1.0f;
                            f32 x84 = values[1] * materialDiffuse6;
                            s32 v251 = toUInt(0.5f + x83 * 255.0f);
                            if (x84 > 1.0f) x84 = 1.0f;
                            f32 x85 = *values * currentProgram->mMaterialDiffuse[0];
                            s32 v252 = v251 | toUInt(0.5f + x84 * 255.0f) << 0xA;
                            if (x85 > 1.0f) x85 = 1.0f;
                            s32 v253 = (s32)((u8*)currentProgram + v246 * 4);
                            field<s32>(v253, 0x62C) = v252 | toUInt(0.5f + x85 * 255.0f) << 0x14;
                            s32 v254 = (s32)((u8*)currentProgram + (v246 + 0x5E >> 5) * 4);
                            field<s32>(v254, 0x7A8) = field<s32>(v254, 0x7A8) | lsl(1, v246 + 0x5E & 0x1F);
                            sContextState2->mDirtyFlags |= 0x80000;
                            sProgramState2->mRegisterValues[v246 + 94] = ~field<s32>(v253, 0x62C);
                            return;
                        }
                        x78 = values40 * materialDiffuse5;
                        x79 = values[1] * currentProgram->mMaterialDiffuse[1];
                        x80 = *values * currentProgram->mMaterialDiffuse[0];
                        v247 = toUInt(0.5f + (x78 <= 1.0f ? x78 : 1.0f) * 255.0f) | toUInt(0.5f + (x79 <= 1.0f ? x79 : 1.0f) * 255.0f) << 0xA;
                        x81 = x80 <= 1.0f ? x80 : 1.0f;
                        v248 = (s32)((u8*)currentProgram + v246 * 4);
                        if ((v247 | toUInt(0.5f + x81 * 255.0f) << 0x14) == field<s32>(v248, 0x62C)) return;
                        if (x78 > 1.0f) x78 = 1.0f;
                        x82 = 0.5f + x78 * 255.0f;
                        if (x79 > 1.0f) x79 = 1.0f;
                        v249 = toUInt(x82) | toUInt(0.5f + x79 * 255.0f) << 0xA;
                        if (x80 > 1.0f) x80 = 1.0f;
                        field<s32>(v248, 0x62C) = v249 | toUInt(0.5f + x80 * 255.0f) << 0x14;
                        v250 = (s32)((u8*)currentProgram + (v246 + 0x5E >> 5) * 4);
                        field<s32>(v250, 0x7A8) = field<s32>(v250, 0x7A8) | lsl(1, v246 + 0x5E & 0x1F);
                        sContextState2->mDirtyFlags |= 0x80000;
                        return;
                    case 81: case 82: case 83: case 84: case 85: case 86: case 87: case 88:
                        v255 = (s32)((u32)(location << 0xE) >> 16) - 0x51;
                        values41 = *values;
                        p20 = &values[-1];
                        p21 = &currentProgram->mLights[v255].mDiffuse[3];
                        v256 = 2;
                        do {
                            p20 = &p20[2];
                            f32* p23 = p21;
                            f32 p202 = *p20;
                            p21 = &p21[2];
                            p23[1] = values41;
                            values41 = p20[1];
                            v256--;
                            *p21 = p202;
                        } while (v256 != 0);
                        v257 = v255 * 0xB;
                        currentProgram->mRegisterMasks[v257 + 92] |= 0xF;
                        values42 = values[2];
                        materialSpecular05 = currentProgram->mMaterialSpecular0[2];
                        if (sContextState2->mIsUpdateForced) {
                            f32 x91 = values42 * materialSpecular05;
                            f32 materialSpecular06 = currentProgram->mMaterialSpecular0[1];
                            if (x91 > 1.0f) x91 = 1.0f;
                            f32 x92 = values[1] * materialSpecular06;
                            s32 v262 = toUInt(0.5f + x91 * 255.0f);
                            if (x92 > 1.0f) x92 = 1.0f;
                            f32 x93 = *values * currentProgram->mMaterialSpecular0[0];
                            s32 v263 = v262 | toUInt(0.5f + x92 * 255.0f) << 0xA;
                            if (x93 > 1.0f) x93 = 1.0f;
                            s32 v264 = (s32)((u8*)currentProgram + v257 * 4);
                            field<s32>(v264, 0x624) = v263 | toUInt(0.5f + x93 * 255.0f) << 0x14;
                            s32 v265 = (s32)((u8*)currentProgram + (v257 + 0x5C >> 5) * 4);
                            field<s32>(v265, 0x7A8) = field<s32>(v265, 0x7A8) | lsl(1, v257 + 0x5C & 0x1F);
                            sContextState2->mDirtyFlags |= 0x80000;
                            sProgramState2->mRegisterValues[v257 + 92] = ~field<s32>(v264, 0x624);
                            return;
                        }
                        x86 = values42 * materialSpecular05;
                        x87 = values[1] * currentProgram->mMaterialSpecular0[1];
                        x88 = *values * currentProgram->mMaterialSpecular0[0];
                        v258 = toUInt(0.5f + (x86 <= 1.0f ? x86 : 1.0f) * 255.0f) | toUInt(0.5f + (x87 <= 1.0f ? x87 : 1.0f) * 255.0f) << 0xA;
                        x89 = x88 <= 1.0f ? x88 : 1.0f;
                        v259 = (s32)((u8*)currentProgram + v257 * 4);
                        if ((v258 | toUInt(0.5f + x89 * 255.0f) << 0x14) == field<s32>(v259, 0x624)) return;
                        if (x86 > 1.0f) x86 = 1.0f;
                        x90 = 0.5f + x86 * 255.0f;
                        if (x87 > 1.0f) x87 = 1.0f;
                        v260 = toUInt(x90) | toUInt(0.5f + x87 * 255.0f) << 0xA;
                        if (x88 > 1.0f) x88 = 1.0f;
                        field<s32>(v259, 0x624) = v260 | toUInt(0.5f + x88 * 255.0f) << 0x14;
                        v261 = (s32)((u8*)currentProgram + (v257 + 0x5C >> 5) * 4);
                        field<s32>(v261, 0x7A8) = field<s32>(v261, 0x7A8) | lsl(1, v257 + 0x5C & 0x1F);
                        sContextState2->mDirtyFlags |= 0x80000;
                        return;
                    case 89: case 90: case 91: case 92: case 93: case 94: case 95: case 96:
                        v266 = (s32)((u32)(location << 0xE) >> 16) - 0x59;
                        values43 = *values;
                        p24 = &values[-1];
                        p25 = &currentProgram->mLights[v266].mSpecular0[3];
                        v267 = 2;
                        do {
                            p24 = &p24[2];
                            f32* p26 = p25;
                            f32 p242 = *p24;
                            p25 = &p25[2];
                            p26[1] = values43;
                            values43 = p24[1];
                            v267--;
                            *p25 = p242;
                        } while (v267 != 0);
                        v268 = currentProgram->mIsReflectionLutDisabled;
                        v269 = v266 * 0xB;
                        currentProgram->mRegisterMasks[v269 + 93] |= 0xF;
                        isUpdateForced = sContextState2->mIsUpdateForced;
                        if (!v268) {
                            f32 values45 = values[2];
                            f32 x102 = values45;
                            if (isUpdateForced) {
                                if (x102 > 1.0f) values45 = 1.0f;
                                f32 x105 = 0.5f + values45 * 255.0f;
                                f32 values48 = values[1];
                                if (values48 > 1.0f) values48 = 1.0f;
                                f32 values49 = *values;
                                s32 v282 = toUInt(x105) | toUInt(0.5f + values48 * 255.0f) << 0xA;
                                if (values49 > 1.0f) values49 = 1.0f;
                                s32 v283 = (s32)((u8*)currentProgram + v269 * 4);
                                field<s32>(v283, 0x628) = v282 | toUInt(0.5f + values49 * 255.0f) << 0x14;
                                s32 v284 = (s32)((u8*)currentProgram + (v269 + 0x5D >> 5) * 4);
                                field<s32>(v284, 0x7A8) = field<s32>(v284, 0x7A8) | lsl(1, v269 + 0x5D & 0x1F);
                                sContextState2->mDirtyFlags |= 0x80000;
                                sProgramState2->mRegisterValues[v269 + 93] = ~field<s32>(v283, 0x628);
                                return;
                            }
                            f32 values46 = values[1];
                            f32 values47 = *values;
                            s32 v278 = toUInt(0.5f + (x102 <= 1.0f ? values45 : 1.0f) * 255.0f) | toUInt(0.5f + (values46 <= 1.0f ? values46 : 1.0f) * 255.0f) << 0xA;
                            f32 x103 = values47 <= 1.0f ? values47 : 1.0f;
                            s32 v279 = (s32)((u8*)currentProgram + v269 * 4);
                            if ((v278 | toUInt(0.5f + x103 * 255.0f) << 0x14) == field<s32>(v279, 0x628)) return;
                            if (values45 > 1.0f) values45 = 1.0f;
                            f32 x104 = 0.5f + values45 * 255.0f;
                            if (values46 > 1.0f) values46 = 1.0f;
                            s32 v280 = toUInt(x104) | toUInt(0.5f + values46 * 255.0f) << 0xA;
                            if (values47 > 1.0f) values47 = 1.0f;
                            field<s32>(v279, 0x628) = v280 | toUInt(0.5f + values47 * 255.0f) << 0x14;
                            s32 v281 = (s32)((u8*)currentProgram + (v269 + 0x5D >> 5) * 4);
                            field<s32>(v281, 0x7A8) = field<s32>(v281, 0x7A8) | lsl(1, v269 + 0x5D & 0x1F);
                            sContextState2->mDirtyFlags |= 0x80000;
                            return;
                        }
                        values44 = values[2];
                        materialSpecular15 = currentProgram->mMaterialSpecular1[2];
                        if (isUpdateForced) {
                            f32 x99 = values44 * materialSpecular15;
                            f32 materialSpecular16 = currentProgram->mMaterialSpecular1[1];
                            if (x99 > 1.0f) x99 = 1.0f;
                            f32 x100 = values[1] * materialSpecular16;
                            s32 v274 = toUInt(0.5f + x99 * 255.0f);
                            if (x100 > 1.0f) x100 = 1.0f;
                            f32 x101 = *values * currentProgram->mMaterialSpecular1[0];
                            s32 v275 = v274 | toUInt(0.5f + x100 * 255.0f) << 0xA;
                            if (x101 > 1.0f) x101 = 1.0f;
                            s32 v276 = (s32)((u8*)currentProgram + v269 * 4);
                            field<s32>(v276, 0x628) = v275 | toUInt(0.5f + x101 * 255.0f) << 0x14;
                            s32 v277 = (s32)((u8*)currentProgram + (v269 + 0x5D >> 5) * 4);
                            field<s32>(v277, 0x7A8) = field<s32>(v277, 0x7A8) | lsl(1, v269 + 0x5D & 0x1F);
                            sContextState2->mDirtyFlags |= 0x80000;
                            sProgramState2->mRegisterValues[v269 + 93] = ~field<s32>(v276, 0x628);
                            return;
                        }
                        x94 = values44 * materialSpecular15;
                        x95 = values[1] * currentProgram->mMaterialSpecular1[1];
                        x96 = *values * currentProgram->mMaterialSpecular1[0];
                        v270 = toUInt(0.5f + (x94 <= 1.0f ? x94 : 1.0f) * 255.0f) | toUInt(0.5f + (x95 <= 1.0f ? x95 : 1.0f) * 255.0f) << 0xA;
                        x97 = x96 <= 1.0f ? x96 : 1.0f;
                        v271 = (s32)((u8*)currentProgram + v269 * 4);
                        if ((v270 | toUInt(0.5f + x97 * 255.0f) << 0x14) == field<s32>(v271, 0x628)) return;
                        if (x94 > 1.0f) x94 = 1.0f;
                        x98 = 0.5f + x94 * 255.0f;
                        if (x95 > 1.0f) x95 = 1.0f;
                        v272 = toUInt(x98) | toUInt(0.5f + x95 * 255.0f) << 0xA;
                        if (x96 > 1.0f) x96 = 1.0f;
                        field<s32>(v271, 0x628) = v272 | toUInt(0.5f + x96 * 255.0f) << 0x14;
                        v273 = (s32)((u8*)currentProgram + (v269 + 0x5D >> 5) * 4);
                        field<s32>(v273, 0x7A8) = field<s32>(v273, 0x7A8) | lsl(1, v269 + 0x5D & 0x1F);
                        sContextState2->mDirtyFlags |= 0x80000;
                        return;
                    case 97: case 98: case 99:
                        goto LDC2;
                    case 0: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 20: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 34: case 36: case 37: case 43: case 45: case 46: case 47: case 48: case 49: case 50: case 57: case 58: case 59: case 60: case 61: case 62: case 63: case 64: default:
                        return;
                    }
                    currentProgram->mRegisterValues[91] = v126;
                    currentProgram->mRegisterDirtyFlags[2] |= 0x8000000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    return;
                L6BF:;
                    x19 = 1.0f;
                L869:;
                    currentProgram->mRegisterValues[180] = v168 | toUInt(x22 + x19 * x16) << 0x14;
                    currentProgram->mRegisterDirtyFlags[5] |= 0x100000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    return;
                }
                if (fixedUniformId != 0xB0) {
                    if (fixedUniformId <= 0xB0) {
                        if (fixedUniformId != 0xA2) {
                            if (fixedUniformId <= 0xA2) {
                                if (fixedUniformId != 0x6B) {
                                    if (fixedUniformId > 0x6B) {
                                        if (fixedUniformId != 0x6F) {
                                            if (fixedUniformId > 0x6F) {
                                                if (fixedUniformId != 0x70) {
                                                    if (fixedUniformId != 0xA1) return;
                                                    goto LF48;
                                                }
                                            } else if (fixedUniformId != 0x6C && fixedUniformId != 0x6D && fixedUniformId != 0x6E) {
                                                return;
                                            }
                                        }
                                    } else {
                                        switch (fixedUniformId - 0x65) {
                                        case 0: case 1: case 2: case 3:
                                            goto LDC2;
                                        case 4: case 5:
                                            break;
                                        default:
                                            return;
                                        }
                                    }
                                }
                                s32 v77 = (s32)((u32)(location << 0xE) >> 16) - 0x69;
                                s32 v78 = (s32)((u8*)currentProgram + v77 * 112 + 0x800);
                                field<f32>(v78, 0x1F4) = *values;
                                field<f32>(v78, 0x1F8) = values[1];
                                field<f32>(v78, 0x1FC) = values[2];
                                f32 x = -(*values);
                                if (x == 0.0f || 0xFF == (s32)((u32)(bits(x) << 1) >> 0x18)) {
                                    v79 = 0;
                                } else {
                                    f32 x2 = (x + 2.0f) * 2048.0f;
                                    if (x2 < 0.0f) {
                                        x2 = 0.0f;
                                    } else if (x2 >= 8192.0f) {
                                        x2 = 8191.0f;
                                    }
                                    v79 = x2 >= 4096.0f ? toUInt(x2 - 4096.0f) : toUInt(x2 + 4096.0f);
                                }
                                f32 x3 = -values[1];
                                if (x3 == 0.0f || 0xFF == (s32)((u32)(bits(x3) << 1) >> 0x18)) {
                                    v80 = 0;
                                } else {
                                    f32 x4 = (x3 + 2.0f) * 2048.0f;
                                    if (x4 < 0.0f) {
                                        x4 = 0.0f;
                                    } else if (x4 >= 8192.0f) {
                                        x4 = 8191.0f;
                                    }
                                    v80 = x4 >= 4096.0f ? toUInt(x4 - 4096.0f) : toUInt(x4 + 4096.0f);
                                }
                                s32 v81 = v77 * 0xB;
                                currentProgram->mRegisterMasks[v81 + 98] |= 0xF;
                                s32 v82 = v81 + 0x62 >> 5;
                                s32 v83 = lsl(1, v81 + 0x62 & 0x1F);
                                nngx::Shader** p6 = &sProgramState->mShaders[v81 + 510];
                                if (!sContextState2->mIsUpdateForced) {
                                    s32 v84 = (s32)((u8*)currentProgram + v81 * 4);
                                    s32 v85 = v79 | v80 << 16;
                                    if (field<s32>(v84, 0x63C) != v85) {
                                        field<s32>(v84, 0x63C) = v85;
                                        s32 v86 = (s32)((u8*)currentProgram + v82 * 4);
                                        field<s32>(v86, 0x7A8) |= v83;
                                        sContextState2->mDirtyFlags |= 0x80000;
                                    }
                                } else {
                                    s32 v87 = (s32)((u8*)currentProgram + v81 * 4);
                                    field<s32>(v87, 0x63C) = v79 | v80 << 16;
                                    s32 v88 = (s32)((u8*)currentProgram + v82 * 4);
                                    field<s32>(v88, 0x7A8) |= v83;
                                    sContextState2->mDirtyFlags |= 0x80000;
                                    p6[101] = (nngx::Shader*)~field<s32>(v87, 0x63C);
                                }
                                f32 x5 = -values[2];
                                if (x5 == 0.0f || 0xFF == (s32)((u32)(bits(x5) << 1) >> 0x18)) {
                                    v89 = 0;
                                } else {
                                    f32 x6 = (x5 + 2.0f) * 2048.0f;
                                    if (x6 < 0.0f) {
                                        x6 = 0.0f;
                                    } else if (x6 >= 8192.0f) {
                                        x6 = 8191.0f;
                                    }
                                    v89 = x6 >= 4096.0f ? toUInt(x6 - 4096.0f) : toUInt(x6 + 4096.0f);
                                }
                                s32 v90 = (s32)((u8*)currentProgram + v81 * 4);
                                currentProgram->mRegisterMasks[v81 + 99] |= 0xF;
                                s32 v91 = (s32)((u32)(location << 0xE) >> 16) - 0x69;
                                s32 v92 = v91 * 0xB + 0x63;
                                s32 v93 = lsl(1, v92 & 0x1F);
                                if (sContextState2->mIsUpdateForced) {
                                    s32 v95 = (s32)((u8*)currentProgram + (v92 >> 5) * 4);
                                    field<s32>(v90, 0x640) = v89;
                                    field<s32>(v95, 0x7A8) |= v93;
                                    sContextState2->mDirtyFlags |= 0x80000;
                                    p6[102] = (nngx::Shader*)~field<s32>(v90, 0x640);
                                    return;
                                }
                                if (field<s32>(v90, 0x640) == v89) return;
                                s32 v94 = (s32)((u8*)currentProgram + (v92 >> 5) * 4);
                                field<s32>(v90, 0x640) = v89;
                                field<s32>(v94, 0x7A8) |= v93;
                                sContextState2->mDirtyFlags |= 0x80000;
                                return;
                            }
                            switch (fixedUniformId - 0xA3) {
                            case 0: case 1: case 2: case 3: case 4: case 5:
                                break;
                            case 6: case 7: case 8: case 9: case 10: case 11: case 12:
                                goto LF99;
                            default:
                                return;
                            }
                        }
                    LF48:;
                        s32 v66 = (s32)((u32)(location << 0xE) >> 16) - 0xA1;
                        currentProgram->mLights[v66].mDistanceAttenuationBias = *values;
                        s32 v67 = bits(*values);
                        s32 v68 = v67 & 0x7FFFFFFF;
                        if (v68 != 0) v68 = (s32)((u32)(v67 << 1) >> 0x18) - 64;
                        s32 v69 = v68 < 0 ? (s32)((u32)v67 >> 0x1F << 0x13) : (s32)((u32)(v67 << 9) >> 0x14 | v68 << 0xC | (u32)v67 >> 0x1F << 0x13);
                        s32 v70 = v66 * 0xB;
                        currentProgram->mRegisterMasks[v70 + 101] |= 7;
                        s32 v71 = v70 + 0x65 >> 5;
                        s32 v72 = lsl(1, v70 + 0x65 & 0x1F);
                        s32 v73 = (s32)((u8*)currentProgram + v70 * 4);
                        if (sContextState2->mIsUpdateForced) {
                            field<s32>(v73, 0x648) = v69 & 0xFFFFF | (u32)field<s32>(v73, 0x648) >> 0x14 << 0x14;
                            s32 v76 = (s32)((u8*)currentProgram + v71 * 4);
                            field<s32>(v76, 0x7A8) |= v72;
                            sContextState2->mDirtyFlags |= 0x80000;
                            sProgramState2->mRegisterValues[v70 + 101] = ~field<s32>(v73, 0x648);
                            return;
                        }
                        s32 v74 = field<s32>(v73, 0x648);
                        if ((v74 & 0xFFFFF) == (v69 & 0xFFFFF)) return;
                        field<s32>(v73, 0x648) = v69 & 0xFFFFF | (u32)v74 >> 0x14 << 0x14;
                        s32 v75 = (s32)((u8*)currentProgram + v71 * 4);
                        field<s32>(v75, 0x7A8) |= v72;
                        sContextState2->mDirtyFlags |= 0x80000;
                        return;
                    }
                    if (fixedUniformId != 0x114) {
                        if (fixedUniformId <= 0x114) {
                            if (fixedUniformId != 0xD5) {
                                if (fixedUniformId > 0xD5) {
                                    if ((u32)(fixedUniformId - 0x10E) > 5) return;
                                    s32 v32 = (s32)((u32)(location << 0xE) >> 16) - 0x10E;
                                    s32 v33 = toInt(*values);
                                    if (v33 == 1) {
                                        v34 = 0;
                                    } else if (v33 == 2) {
                                        v34 = 1;
                                    } else {
                                        if (v33 != 4) return;
                                        v34 = 2;
                                    }
                                    s32 v35 = v32 * 5;
                                    currentProgram->mRegisterMasks[v35 + 54] |= 1;
                                    s32 v36 = v35 + 0x36 >> 5;
                                    s32 v37 = lsl(1, v35 + 0x36 & 0x1F);
                                    s32 v38 = (s32)((u8*)currentProgram + v35 * 4);
                                    if (sContextState2->mIsUpdateForced) {
                                        field<s32>(v38, 0x58C) = field<s32>(v38, 0x58C) & ~3 | v34 & 3;
                                        s32 v42 = (s32)((u8*)currentProgram + v36 * 4);
                                        field<s32>(v42, 0x7A8) |= v37;
                                        sContextState2->mDirtyFlags |= 0x80000;
                                        sProgramState2->mRegisterValues[v35 + 54] = ~field<s32>(v38, 0x58C);
                                        return;
                                    }
                                    s32 v39 = field<s32>(v38, 0x58C);
                                    s32 v40 = v34 & 3;
                                    if ((v39 & 3) == v40) return;
                                    field<s32>(v38, 0x58C) = v40 | v39 & ~3;
                                    s32 v41 = (s32)((u8*)currentProgram + v36 * 4);
                                    field<s32>(v41, 0x7A8) |= v37;
                                    sContextState2->mDirtyFlags |= 0x80000;
                                    return;
                                }
                                if ((u32)(fixedUniformId - 0xCF) > 5) return;
                            }
                            s32 v43 = toInt(*values * 4.0f);
                            s32 v44 = v43;
                            s32 v45 = 8;
                            if (v44 == v45) {
                                v46 = 1;
                            } else if (v44 > v45) {
                                v44 = v43;
                                v45 = 16;
                                if (v44 == v45) {
                                    v46 = 2;
                                } else {
                                    v44 = v43;
                                    v45 = 32;
                                    if (v44 != v45) return;
                                    v46 = 3;
                                }
                            } else {
                                v44 = v43;
                                v45 = 1;
                                if (v44 == v45) {
                                    v46 = 6;
                                } else {
                                    v44 = v43;
                                    v45 = 2;
                                    if (v44 == v45) {
                                        v46 = 7;
                                    } else {
                                        v44 = v43;
                                        v45 = 4;
                                        if (v44 != v45) return;
                                        v46 = 0;
                                    }
                                }
                            }
                            s32 v47 = (fixedUniformId << 2) - 0x33C;
                            s32 v48 = (u8)lsl(0xF, v47);
                            if (v48 != 0) v48 = 1;
                            s32 v49 = lsl(0xF, v47) & 0xFF00;
                            if (v49 != 0) v49 = 2;
                            s32 v50 = v49 | v48;
                            s32 v51 = lsl(0xF, v47) & 0xFF0000;
                            if (v51 != 0) v51 = 4;
                            s32 v52 = v50 | v51;
                            s32 v53 = lsl(0xF, v47) & (s32)0xFF000000;
                            if (v53 != 0) v53 = 8;
                            currentProgram->mRegisterMasks[187] = v53 | v52 | currentProgram->mRegisterMasks[187];
                            s32 registerValues = currentProgram->mRegisterValues[187];
                            s32 v54 = lsl(v46 & 0xF, v47);
                            if (sContextState2->mIsUpdateForced) {
                                currentProgram->mRegisterValues[187] = v54 | registerValues & ~lsl(0xF, v47);
                                currentProgram->mRegisterDirtyFlags[5] |= 0x8000000;
                                sContextState2->mDirtyFlags |= 0x80000;
                                p[190] = (nngx::Shader*)~currentProgram->mRegisterValues[187];
                                return;
                            }
                            if ((registerValues & lsl(0xF, v47)) == v54) return;
                            currentProgram->mRegisterValues[187] = v54 | registerValues & ~lsl(0xF, v47);
                            currentProgram->mRegisterDirtyFlags[5] |= 0x8000000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            return;
                        }
                        switch (fixedUniformId - 0x115) {
                        case 0: case 1: case 2: case 3: case 4:
                            break;
                        case 5: case 6: case 7: case 8: case 9: case 10:
                            values2 = *values;
                            i = 2;
                            v13 = (s32)((u32)(location << 0xE) >> 16) - 0x11A;
                            p2 = &values[-1];
                            v14 = (s32)((u8*)currentProgram + v13 * 16 + 0xE28);
                            do {
                                p2 = &p2[2];
                                s32 v15 = v14;
                                f32 p22 = *p2;
                                v14 += 8;
                                field<f32>(v15, 0x4) = values2;
                                values2 = p2[1];
                                i--;
                                field<f32>(v14, 0x0) = p22;
                            } while (i != 0);
                            v16 = v13 * 5;
                            currentProgram->mRegisterMasks[v16 + 53] |= 0xF;
                            if (sContextState2->mIsUpdateForced) {
                                s32 v23 = (s32)((u8*)currentProgram + v16 * 4);
                                field<s32>(v23, 0x588) = toUInt(0.5f + *values * 255.0f) | toUInt(0.5f + values[1] * 255.0f) << 8 | toUInt(0.5f + values[2] * 255.0f) << 16 | toUInt(0.5f + values[3] * 255.0f) << 0x18;
                                s32 v24 = (s32)((u8*)currentProgram + (v16 + 0x35 >> 5) * 4);
                                field<s32>(v24, 0x7A8) = field<s32>(v24, 0x7A8) | lsl(1, v16 + 0x35 & 0x1F);
                                sContextState2->mDirtyFlags |= 0x80000;
                                sProgramState2->mRegisterValues[v16 + 53] = ~field<s32>(v23, 0x588);
                                return;
                            }
                            v17 = toUInt(0.5f + *values * 255.0f);
                            v18 = toUInt(0.5f + values[1] * 255.0f);
                            v19 = toUInt(0.5f + values[2] * 255.0f);
                            v20 = toUInt(0.5f + values[3] * 255.0f);
                            v21 = (s32)((u8*)currentProgram + v16 * 4);
                            if ((v17 | v18 << 8 | v19 << 16 | v20 << 0x18) == field<s32>(v21, 0x588)) return;
                            field<s32>(v21, 0x588) = v17 | v18 << 8 | v19 << 16 | v20 << 0x18;
                            v22 = (s32)((u8*)currentProgram + (v16 + 0x35 >> 5) * 4);
                            field<s32>(v22, 0x7A8) = field<s32>(v22, 0x7A8) | lsl(1, v16 + 0x35 & 0x1F);
                            sContextState2->mDirtyFlags |= 0x80000;
                            return;
                        case 11:
                            values3 = *values;
                            p3 = &values[-1];
                            p4 = &currentProgram->mTexEnvConstColors[23];
                            j = 2;
                            do {
                                p3 = &p3[2];
                                f32* p5 = p4;
                                f32 p32 = *p3;
                                p4 = &p4[2];
                                p5[1] = values3;
                                values3 = p3[1];
                                j--;
                                *p4 = p32;
                            } while (j != 0);
                            currentProgram->mRegisterMasks[84] |= 0xF;
                            if (sContextState2->mIsUpdateForced) {
                                currentProgram->mRegisterValues[84] = toUInt(0.5f + *values * 255.0f) | toUInt(0.5f + values[1] * 255.0f) << 8 | toUInt(0.5f + values[2] * 255.0f) << 16 | toUInt(0.5f + values[3] * 255.0f) << 0x18;
                                currentProgram->mRegisterDirtyFlags[2] |= 0x100000;
                                sContextState2->mDirtyFlags |= 0x80000;
                                p[87] = (nngx::Shader*)~currentProgram->mRegisterValues[84];
                                return;
                            }
                            v25 = toUInt(0.5f + *values * 255.0f);
                            v26 = toUInt(0.5f + values[1] * 255.0f);
                            v27 = toUInt(0.5f + values[2] * 255.0f);
                            v28 = toUInt(0.5f + values[3] * 255.0f);
                            if ((v25 | v26 << 8 | v27 << 16 | v28 << 0x18) == currentProgram->mRegisterValues[84]) return;
                            currentProgram->mRegisterValues[84] = v25 | v26 << 8 | v27 << 16 | v28 << 0x18;
                            currentProgram->mRegisterDirtyFlags[2] |= 0x100000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            return;
                        case 17:
                            currentProgram->mFogColor[0] = *values;
                            currentProgram->mFogColor[1] = values[1];
                            currentProgram->mFogColor[2] = values[2];
                            currentProgram->mRegisterMasks[81] |= 0xF;
                            values4 = *values;
                            if (sContextState2->mIsUpdateForced) {
                                currentProgram->mRegisterValues[81] = toUInt(0.5f + values4 * 255.0f) | toUInt(0.5f + values[1] * 255.0f) << 8 | toUInt(0.5f + values[2] * 255.0f) << 16;
                                currentProgram->mRegisterDirtyFlags[2] |= 0x20000;
                                sContextState2->mDirtyFlags |= 0x80000;
                                p[84] = (nngx::Shader*)~currentProgram->mRegisterValues[81];
                                return;
                            }
                            v29 = toUInt(0.5f + values4 * 255.0f);
                            v30 = toUInt(0.5f + values[1] * 255.0f);
                            v31 = toUInt(0.5f + values[2] * 255.0f);
                            if ((v29 | v30 << 8 | v31 << 16) == currentProgram->mRegisterValues[81]) return;
                            currentProgram->mRegisterValues[81] = v29 | v30 << 8 | v31 << 16;
                            currentProgram->mRegisterDirtyFlags[2] |= 0x20000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            return;
                        case 12: case 13: case 14: case 15: case 16: default:
                            return;
                        }
                    }
                    s32 v2 = (s32)((u32)(location << 0xE) >> 16) - 0x114;
                    s32 v3 = toInt(*values);
                    if (v3 == 1) {
                        v4 = 0;
                    } else if (v3 == 2) {
                        v4 = 1;
                    } else {
                        if (v3 != 4) return;
                        v4 = 2;
                    }
                    s32 v5 = v2 * 5;
                    currentProgram->mRegisterMasks[v5 + 54] |= 4;
                    s32 v6 = v5 + 0x36 >> 5;
                    s32 v7 = lsl(1, v5 + 0x36 & 0x1F);
                    s32 v8 = (s32)((u8*)currentProgram + v5 * 4);
                    if (sContextState2->mIsUpdateForced) {
                        field<s32>(v8, 0x58C) = 0x30000 & v4 << 16 | field<s32>(v8, 0x58C) & ~0x30000;
                        s32 v12 = (s32)((u8*)currentProgram + v6 * 4);
                        field<s32>(v12, 0x7A8) |= v7;
                        sContextState2->mDirtyFlags |= 0x80000;
                        sProgramState2->mRegisterValues[v5 + 54] = ~field<s32>(v8, 0x58C);
                        return;
                    }
                    s32 v9 = field<s32>(v8, 0x58C);
                    s32 v10 = 0x30000 & v4 << 16;
                    if ((v9 & 0x30000) == v10) return;
                    field<s32>(v8, 0x58C) = v10 | v9 & ~0x30000;
                    s32 v11 = (s32)((u8*)currentProgram + v6 * 4);
                    field<s32>(v11, 0x7A8) |= v7;
                    sContextState2->mDirtyFlags |= 0x80000;
                    return;
                }
            LF99:;
                s32 v55 = (s32)((u32)(location << 0xE) >> 16) - 0xA9;
                currentProgram->mLights[v55].mDistanceAttenuationScale = *values;
                s32 v56 = bits(*values);
                s32 v57 = v56 & 0x7FFFFFFF;
                if (v57 != 0) v57 = (s32)((u32)(v56 << 1) >> 0x18) - 64;
                s32 v58 = v57 >= 0 ? (s32)((u32)(v56 << 9) >> 0x14 | v57 << 0xC | (u32)v56 >> 0x1F << 0x13) : (s32)((u32)v56 >> 0x1F << 0x13);
                s32 v59 = v55 * 0xB;
                currentProgram->mRegisterMasks[v59 + 102] |= 7;
                s32 v60 = v59 + 0x66 >> 5;
                s32 v61 = lsl(1, v59 + 0x66 & 0x1F);
                s32 v62 = (s32)((u8*)currentProgram + v59 * 4);
                if (sContextState2->mIsUpdateForced) {
                    field<s32>(v62, 0x64C) = v58 & 0xFFFFF | (u32)field<s32>(v62, 0x64C) >> 0x14 << 0x14;
                    s32 v65 = (s32)((u8*)currentProgram + v60 * 4);
                    field<s32>(v65, 0x7A8) |= v61;
                    sContextState2->mDirtyFlags |= 0x80000;
                    sProgramState2->mRegisterValues[v59 + 102] = ~field<s32>(v62, 0x64C);
                    return;
                }
                s32 v63 = field<s32>(v62, 0x64C);
                if ((v63 & 0xFFFFF) == (v58 & 0xFFFFF)) return;
                field<s32>(v62, 0x64C) = (u32)v63 >> 0x14 << 0x14 | v58 & 0xFFFFF;
                s32 v64 = (s32)((u8*)currentProgram + v60 * 4);
                field<s32>(v64, 0x7A8) |= v61;
                sContextState2->mDirtyFlags |= 0x80000;
                return;
            }
        LDC2:;
            s32 v285 = (s32)((u32)(location << 0xE) >> 16) - 0x61;
            f32 values50 = *values;
            f32* p27 = &values[-1];
            f32* p28 = &currentProgram->mLights[v285].mSpecular1[3];
            s32 v286 = 2;
            do {
                p27 = &p27[2];
                f32* p29 = p28;
                f32 p272 = *p27;
                p28 = &p28[2];
                p29[1] = values50;
                values50 = p27[1];
                v286--;
                *p28 = p272;
            } while (v286 != 0);
            s32 v287 = bits(*values);
            s32 values51 = bits(values[1]);
            s32 v288 = v287 & 0x7FFFFFFF;
            if (v288 != 0) v288 = (s32)((u32)(v287 << 1) >> 0x18) - 0x70;
            s32 v289 = v288 >= 0 ? (s32)((u32)(v287 << 9) >> 0x16 | v288 << 0xA | (u32)v287 >> 0x1F << 0xF) : (s32)((u32)v287 >> 0x1F << 0xF);
            s32 v290 = values51 & 0x7FFFFFFF;
            if (v290 != 0) v290 = (s32)((u32)(values51 << 1) >> 0x18) - 0x70;
            s32 v291 = v290 >= 0 ? (s32)((u32)(values51 << 9) >> 0x16 | v290 << 0xA | (u32)values51 >> 0x1F << 0xF) : (s32)((u32)values51 >> 0x1F << 0xF);
            s32 v292 = v285 * 0xB;
            currentProgram->mRegisterMasks[v292 + 96] |= 0xF;
            if (!sContextState2->mIsUpdateForced) {
                s32 v293 = (s32)((u8*)currentProgram + v292 * 4);
                s32 v294 = v289 | v291 << 16;
                if (field<s32>(v293, 0x634) != v294) {
                    field<s32>(v293, 0x634) = v294;
                    s32 v295 = (s32)((u8*)currentProgram + (v292 + 0x60 >> 5) * 4);
                    field<s32>(v295, 0x7A8) = field<s32>(v295, 0x7A8) | lsl(1, v292 + 0x60 & 0x1F);
                    sContextState2->mDirtyFlags |= 0x80000;
                }
            } else {
                s32 v296 = (s32)((u8*)currentProgram + v292 * 4);
                field<s32>(v296, 0x634) = v289 | v291 << 16;
                s32 v297 = (s32)((u8*)currentProgram + (v292 + 0x60 >> 5) * 4);
                field<s32>(v297, 0x7A8) = field<s32>(v297, 0x7A8) | lsl(1, v292 + 0x60 & 0x1F);
                sContextState2->mDirtyFlags |= 0x80000;
                sProgramState2->mRegisterValues[v292 + 96] = ~field<s32>(v296, 0x634);
            }
            s32 v298 = bits(values[2]);
            s32 v299 = v298 & 0x7FFFFFFF;
            if (v299 != 0) v299 = (s32)((u32)(v298 << 1) >> 0x18) - 0x70;
            s32 v300 = v299 < 0 ? (s32)((u32)v298 >> 0x1F << 0xF) : (s32)((u32)(v298 << 9) >> 0x16 | v299 << 0xA | (u32)v298 >> 0x1F << 0xF);
            currentProgram->mRegisterMasks[v292 + 97] |= 0xF;
            s32 v301 = (s32)((u8*)currentProgram + v292 * 4);
            if (!sContextState2->mIsUpdateForced) {
                if (field<s32>(v301, 0x638) != v300) {
                    field<s32>(v301, 0x638) = v300;
                    s32 v302 = (s32)((u8*)currentProgram + (v292 + 0x61 >> 5) * 4);
                    field<s32>(v302, 0x7A8) = field<s32>(v302, 0x7A8) | lsl(1, v292 + 0x61 & 0x1F);
                    sContextState2->mDirtyFlags |= 0x80000;
                }
            } else {
                field<s32>(v301, 0x638) = v300;
                s32 v303 = (s32)((u8*)currentProgram + (v292 + 0x61 >> 5) * 4);
                field<s32>(v303, 0x7A8) = field<s32>(v303, 0x7A8) | lsl(1, v292 + 0x61 & 0x1F);
                sContextState2->mDirtyFlags |= 0x80000;
                sProgramState2->mRegisterValues[v292 + 97] = ~field<s32>(v301, 0x638);
            }
            currentProgram->mRegisterMasks[v292 + 100] |= 1;
            if (sContextState2->mIsUpdateForced) {
                s32 v308 = (s32)((u8*)currentProgram + v292 * 4);
                field<s32>(v308, 0x644) = (values[3] != 0.0f ? 0 : 1) | field<s32>(v308, 0x644) & ~1;
                s32 v309 = (s32)((u8*)currentProgram + (v292 + 0x64 >> 5) * 4);
                field<s32>(v309, 0x7A8) = field<s32>(v309, 0x7A8) | lsl(1, v292 + 0x64 & 0x1F);
                sContextState2->mDirtyFlags |= 0x80000;
                sProgramState2->mRegisterValues[v292 + 100] = ~field<s32>(v308, 0x644);
                return;
            }
            f32 values52 = values[3];
            s32 v304 = (s32)((u8*)currentProgram + v292 * 4);
            s32 v305 = field<s32>(v304, 0x644);
            s32 v306 = values52 != 0.0f ? 0 : 1;
            if ((v305 & 1) != v306) {
                field<s32>(v304, 0x644) = (values52 != 0.0f ? 0 : 1) | v305 & ~1;
                s32 v307 = (s32)((u8*)currentProgram + (v292 + 0x64 >> 5) * 4);
                field<s32>(v307, 0x7A8) = field<s32>(v307, 0x7A8) | lsl(1, v292 + 0x64 & 0x1F);
                sContextState2->mDirtyFlags |= 0x80000;
            }
        } else {
            s32 v310 = (u32)(location << 0xE) >> 0x15;
            s32 v311 = 1;
            s32 v312 = currentProgram->mUniforms[v310].mInfo;
            if (isMatrix) v311 = (s32)((u32)(v312 << 0x11) >> 0x1E) + 1;
            sContextState2->mDirtyFlags |= 0x10000;
            s32 v313 = v311 * count;
            if ((v312 & 0x400) == 0) {
                vertexUniformValues = currentProgram->mVertexUniformValues;
                p30 = &currentProgram->mVertexUniformDirtyBits[0];
            } else {
                vertexUniformValues = currentProgram->mGeometryUniformValues;
                p30 = &currentProgram->mGeometryUniformDirtyBits[0];
            }
            if (v313 > 0) {
                s32 v314 = count & v311 & 1;
                s32 v315 = 0;
                if (v314 == 1) {
                    s32 v316 = v311 * (location & 0x7F) + (v315 + ((u32)v312 >> 0x18));
                    p30[((u32)v316 >> 5)] = p30[((u32)v316 >> 5)] | lsl(1, v316 & 0x1F);
                    v315 = 1;
                }
                while (v313 > v314) {
                    v314 += 2;
                    s32 v317 = v311 * (location & 0x7F) + (v315 + ((u32)v312 >> 0x18));
                    p30[((u32)v317 >> 5)] = p30[((u32)v317 >> 5)] | lsl(1, v317 & 0x1F);
                    s32 v318 = (s32)(v311 * (location & 0x7F) + (v315 + ((u32)v312 >> 0x18))) + 1;
                    v315 += 2;
                    p30[((u32)v318 >> 5)] = p30[((u32)v318 >> 5)] | lsl(1, v318 & 0x1F);
                }
            }
            if (!isMatrix) {
                s32 v319 = 0;
                s32 v320 = v319;
                if (count > 0) {
                    do {
                        if (componentNum > 0) {
                            f32* p31 = &values[v319 - 1];
                            f32* p33 = &vertexUniformValues[(location & 0x7F) * 4 + ((u32)v312 >> 0x18) * 4 + v320 * 4 + ((u32)(v312 << 0x13) >> 0x1E) * -1 + 4];
                            if ((componentNum & 1) != 0) {
                                p31 = &p31[1];
                                p33[-1] = *p31;
                                p33 = &p33[-1];
                            }
                            f32 p312 = p31[1];
                            s32 v321 = componentNum >> 1;
                            if (v321 != 0) {
                                do {
                                    p31 = &p31[2];
                                    f32 p313 = *p31;
                                    v321--;
                                    p33[-1] = p312;
                                    p312 = p31[1];
                                    p33[-2] = p313;
                                    p33 = &p33[-2];
                                } while (v321 != 0);
                            }
                        }
                        v320++;
                        v319 += componentNum;
                    } while (v320 < count);
                }
            } else {
                for (s32 v322 = 0; v322 < count; v322++) {
                    s32 v323 = 0;
                    if (componentNum > 0) {
                        s32 v324 = (location & 0x7F) + v322;
                        s32 v325 = v324 * v311;
                        do {
                            s32 v326 = (v322 * componentNum + v323) * componentNum;
                            if (!isTransposed) {
                                f32* p34 = &values[v326 - 1];
                                f32* p35 = &vertexUniformValues[v311 * v324 * 4 + v323 * 4 + ((u32)v312 >> 0x18) * 4 + ((u32)(v312 << 0x13) >> 0x1E) * -1 + 4];
                                if ((componentNum & 1) != 0) {
                                    p34 = &p34[1];
                                    p35[-1] = *p34;
                                    p35 = &p35[-1];
                                }
                                f32 p342 = p34[1];
                                s32 v327 = componentNum >> 1;
                                while (v327 > 0) {
                                    p34 = &p34[2];
                                    f32 p343 = *p34;
                                    v327--;
                                    p35[-1] = p342;
                                    p342 = p34[1];
                                    p35[-2] = p343;
                                    p35 = &p35[-2];
                                }
                            } else {
                                f32* p36 = &values[v326 - 1];
                                f32* p37 = &vertexUniformValues[v325 * 4 + ((u32)v312 >> 0x18) * 4 + v323 * -1 + ((u32)(v312 << 0x13) >> 0x1E) * -1 - 1];
                                if ((componentNum & 1) != 0) {
                                    p36 = &p36[1];
                                    p37[4] = *p36;
                                    p37 = &p37[4];
                                }
                                f32 p362 = p36[1];
                                s32 v328 = componentNum >> 1;
                                while (v328 > 0) {
                                    p36 = &p36[2];
                                    f32 p363 = *p36;
                                    v328--;
                                    p37[4] = p362;
                                    p362 = p36[1];
                                    p37[8] = p363;
                                    p37 = &p37[8];
                                }
                            }
                            v323++;
                        } while (v323 < componentNum);
                    }
                }
            }
        }
    }
}
