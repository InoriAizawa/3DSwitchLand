#include "Library/Nw/GlTexParameter.hpp"

#include "Library/Cfl/CflMaskPart.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/CommandRequest.hpp"
#include "Library/Nn/CommandRequestType.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxProgram.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/NngxTextureCube.hpp"
#include "Library/Nn/NngxTextureUnit.hpp"
#include "Library/Nn/NngxUniform.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/TextureCollection.hpp"
#include "Library/Nn/VertexAttributeArray.hpp"
#include "Library/Nw/GlGetFramebuffer.hpp"
#include "Library/Nw/TextWriterResource.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

void glGetIntegerv(s32 name, s32* params)
{
    s32 value;
    s32 lastValue;
    nngx::ContextState* state = sContextState;
    nngx::VertexAttributeArray* vertexAttributeArray = &sContextState->mAttributeArrays[1];
    if (name != 0x668D) {
        if (name > 0x668D) {
            if (name - 0x668D == 0x19AB) {
                value = toInt(state->mPolygonOffsetFactor);
                goto L1AF;
            }
            if (name - 0x668D > 0x19AB) {
                if (name - 0x8038 == 0x831) {
                    value = 0xC;
                    goto L1AF;
                }
                if (name - 0x8038 > 0x831) {
                    if (name - 0x8869 == 0x332) {
                        value = 0x1908;
                        goto L1AF;
                    }
                    if (name - 0x8869 <= 0x332) {
                        if (name - 0x8869 == 0x2E4) {
                            value = 4;
                            goto L1AF;
                        }
                        if (name - 0x8869 > 0x2E4) {
                            if (name - 0x8869 == 0x324) {
                                value = state->mCurrentProgram;
                                goto L1AF;
                            }
                            if (name - 0x8B69 != 0x31) return;
                            value = 0x1401;
                            goto L1AF;
                        }
                        if (name - 0x8869 == 0x2B) {
                            value = state->mArrayBufferBinding;
                            goto L1AF;
                        }
                        if (name - 0x8869 != 0x2C) return;
                        value = state->mElementArrayBufferBinding;
                        goto L1AF;
                    }
                    if (name - 0x8B9B == 0x25D) {
                        value = 0x6000;
                        goto L1AF;
                    }
                    if (name - 0x8B9B <= 0x25D) {
                        if (name - 0x8C9B != 0xB && name - 0x8CA6 != 1) return;
                        goto L18B;
                    }
                    if (name - 0x8DF8 != 1) {
                        if (name - 0x8DF8 != 2) return;
                        goto L191;
                    }
                } else {
                    if (name - 0x8038 == 0x4B0) goto L15B;
                    if (name - 0x8038 <= 0x4B0) {
                        if (name - 0x8038 == 0x92) {
                            value = state->mBlendDstAlpha;
                            goto L1AF;
                        }
                        if (name - 0x8038 > 0x92) {
                            if (name - 0x8038 == 0x93) {
                                value = state->mBlendSrcAlpha;
                                goto L1AF;
                            }
                            if (name - 0x8438 != 0xA8) return;
                            value = state->mActiveTexture + 0x84C0;
                            goto L1AF;
                        }
                        if (name - 0x8038 == 0x31) {
                            value = state->mTextureBindings2D[state->mActiveTexture];
                            goto L1AF;
                        }
                        if (name - 0x8038 == 0x90) {
                            value = state->mBlendDstRgb;
                            goto L1AF;
                        }
                        if (name - 0x8038 != 0x91) return;
                        value = state->mBlendSrcRgb;
                        goto L1AF;
                    }
                    if (name - 0x8038 != 0x66A) {
                        if (name - 0x8038 <= 0x66A) {
                            if (name - 0x8438 == 0xDC) {
                                value = state->mTextureBindingsCube[state->mActiveTexture];
                                goto L1AF;
                            }
                            if (name - 0x8514 != 8) return;
                            goto L15B;
                        }
                        if (name - 0x86A2 == 1) {
                            value = 0x675A;
                            goto L1AF;
                        }
                        if (name - 0x87A2 != 0x9B) return;
                        value = state->mBlendEquationAlpha;
                        goto L1AF;
                    }
                }
                *params = 1;
                return;
            }
            if (name - 0x668D == 0xD) goto L1DF;
            if (name - 0x668D > 0xD) {
                if (name - 0x668D == 0xF5) {
                    value = state->mEarlyDepthFunc;
                    goto L1AF;
                }
                if (name - 0x668D <= 0xF5) {
                    if (name - 0x668D == 0x11) goto L1DF;
                    if (name - 0x668D <= 0x11) {
                        if (name - 0x668D != 0xE && name - 0x668D != 0xF && name - 0x668D != 16) return;
                        goto L1DF;
                    }
                    if (name - 0x668D == 0x12) goto L1DF;
                    if (name - 0x668D != 0xF4) return;
                    value = state->mClearEarlyDepth;
                    goto L1AF;
                }
                if (name - 0x668D == 0x1978) {
                    *params = toInt((field<f32>(vertexAttributeArray, 0x160) * 4294967296.0f - 1.0f) * 0.5f);
                    params[1] = toInt((field<f32>(vertexAttributeArray, 0x164) * 4294967296.0f - 1.0f) * 0.5f);
                    params[2] = toInt((field<f32>(vertexAttributeArray, 0x168) * 4294967296.0f - 1.0f) * 0.5f);
                    params[3] = toInt((field<f32>(vertexAttributeArray, 0x16C) * 4294967296.0f - 1.0f) * 0.5f);
                    return;
                }
                if (name - 0x668D <= 0x1978) {
                    if (name - 0x668D == 0xFB) {
                        value = !state->mIsBlock32Mode ? 0x6789 : 0x678A;
                        goto L1AF;
                    }
                    if (name - 0x668D != 0x174) return;
                    value = state->mVertexStateCollectionBinding;
                    goto L1AF;
                }
                if (name - 0x8005 == 4) {
                    value = state->mBlendEquationRgb;
                    goto L1AF;
                }
                if (name - 0x8005 != 0x32) return;
                value = state->mIsPolygonOffsetFillEnabled;
                if (value != 1) goto L3D;
                goto L1AF;
            }
            switch (name - 0x668D) {
            case 0:
                return;
            case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
                goto L1DF;
            default:
                return;
            }
        } else if (name != 0xD33) {
            if (name <= 0xD33) {
                if (name == 0xB94) {
                    value = state->mStencilFail;
                    goto L1AF;
                }
                if (name <= 0xB94) {
                    if (name == 0xB73) {
                        value = toInt(field<f32>(vertexAttributeArray, 0x1A0));
                        goto L1AF;
                    }
                    if (name > 0xB73) {
                        if (name - 0xB73 == 0x1E) {
                            value = state->mClearStencil;
                            goto L1AF;
                        }
                        if (name - 0xB73 > 0x1E) {
                            if (name - 0xB73 == 0x1F) {
                                value = state->mStencilFunc;
                                goto L1AF;
                            }
                            if (name - 0xB73 != 32) return;
                            value = state->mStencilValueMask;
                            goto L1AF;
                        }
                        if (name - 0xB73 == 1) {
                            value = state->mDepthFunc;
                            goto L1AF;
                        }
                        if (name - 0xB73 != 0x1D) return;
                        value = state->mIsStencilTestEnabled;
                        if (value != 1) goto L3D;
                        goto L1AF;
                    }
                    if (name == 0xB70) {
                        *params = toInt(state->mDepthRangeNear);
                        params[1] = toInt(state->mDepthRangeFar);
                        return;
                    }
                    if (name > 0xB70) {
                        if (name - 0xB00 == 0x71) {
                            value = state->mIsDepthTestEnabled;
                            if (value == 1) goto L1AF;
                            goto L3D;
                        }
                        if (name - 0xB71 != 1) return;
                        value = state->mDepthWriteMask;
                        if (value == 1) goto L1AF;
                        goto L3D;
                    }
                    if (name - 0x800 == 0x344) {
                        value = state->mIsCullFaceEnabled;
                        if (value == 1) goto L1AF;
                        goto L3D;
                    }
                    if (name - 0xB44 == 1) {
                        value = state->mCullFaceMode;
                        goto L1AF;
                    }
                    if (name - 0xB44 != 2) return;
                    value = state->mFrontFace;
                    goto L1AF;
                }
                if (name - 0xB94 == 0x5C) {
                    value = state->mLogicOpMode;
                    goto L1AF;
                }
                if (name - 0xB94 > 0x5C) {
                    if (name - 0xB94 == 0x7D) {
                        value = state->mIsScissorTestEnabled;
                        if (value == 1) goto L1AF;
                        goto L3D;
                    }
                    if (name - 0xB94 > 0x7D) {
                        if (name - 0xB94 == 0x8E) {
                            *params = toInt((field<f32>(vertexAttributeArray, 0x190) * 4294967296.0f - 1.0f) * 0.5f);
                            params[1] = toInt((field<f32>(vertexAttributeArray, 0x194) * 4294967296.0f - 1.0f) * 0.5f);
                            params[2] = toInt((field<f32>(vertexAttributeArray, 0x198) * 4294967296.0f - 1.0f) * 0.5f);
                            params[3] = toInt((field<f32>(vertexAttributeArray, 0x19C) * 4294967296.0f - 1.0f) * 0.5f);
                            return;
                        }
                        if (name - 0xB94 != 0x8F) return;
                        bool colorWriteMask = state->mColorWriteMask[0];
                        if (colorWriteMask != 1) colorWriteMask = false;
                        *params = colorWriteMask;
                        bool colorWriteMask2 = state->mColorWriteMask[1];
                        if (colorWriteMask2 != 1) colorWriteMask2 = false;
                        params[1] = colorWriteMask2;
                        bool colorWriteMask3 = state->mColorWriteMask[2];
                        if (colorWriteMask3 != 1) colorWriteMask3 = false;
                        params[2] = colorWriteMask3;
                        lastValue = state->mColorWriteMask[3];
                        if (lastValue != 1) lastValue = 0;
                    } else {
                        if (name - 0xB94 == 0x5E) {
                            value = state->mIsColorLogicOpEnabled;
                            if (value == 1) goto L1AF;
                            goto L3D;
                        }
                        if (name - 0xB94 != 0x7C) return;
                        *params = state->mScissorX;
                        params[1] = state->mScissorY;
                        params[2] = state->mScissorWidth;
                        lastValue = state->mScissorHeight;
                    }
                } else {
                    if (name - 0xB94 == 4) {
                        value = state->mStencilWriteMask;
                        goto L1AF;
                    }
                    if (name - 0xB94 <= 4) {
                        if (name - 0xB94 == 1) {
                            value = state->mStencilPassDepthFail;
                            goto L1AF;
                        }
                        if (name - 0xB94 == 2) {
                            value = state->mStencilPassDepthPass;
                            goto L1AF;
                        }
                        if (name - 0xB94 != 3) return;
                        value = state->mStencilRef;
                        goto L1AF;
                    }
                    if (name - 0xB94 != 0xE) {
                        if (name - 0xB94 != 0x4E) return;
                        value = state->mIsBlendEnabled;
                        if (value != 1) goto L3D;
                        goto L1AF;
                    }
                    *params = state->mViewportX;
                    params[1] = state->mViewportY;
                    params[2] = state->mViewportWidth;
                    lastValue = state->mViewportHeight;
                }
                params[3] = lastValue;
                return;
            }
            if (name - 0xD33 == 0x594D) goto L1DF;
            if (name - 0xD33 <= 0x594D) {
                if (name - 0xD33 == 0x23) goto L18B;
                if (name - 0xD33 <= 0x23) {
                    if (name - 0xD33 == 32) goto L18B;
                    if (name - 0xD33 > 32) {
                        if (name - 0xD33 != 0x21 && name - 0xD33 != 0x22) return;
                        goto L18B;
                    }
                    if (name - 0xD33 == 7) {
                        *params = 0x400;
                        params[1] = 0x400;
                        return;
                    }
                    if (name - 0xD33 == 0x1D) goto L191;
                    if (name - 0xD33 != 0x1F) return;
                    goto L18B;
                }
                if (name - 0xD33 == 0x58CE) {
                    value = state->mTextureCollectionBinding;
                    goto L1AF;
                }
                if (name - 0xD33 <= 0x58CE) {
                    if (name - 0xD33 == 0x24) goto L18B;
                    if (name - 0x2933 != 0xCD) return;
                    value = toInt(state->mPolygonOffsetUnits);
                    goto L1AF;
                }
                if (name - 0x6601 == 0xD) {
                    value = 32;
                    goto L1AF;
                }
                if (name - 0x6601 != 0xE) return;
                value = 0x200;
                goto L1AF;
            }
            switch (name - 0x6680) {
            case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
                goto L1DF;
            case 0: default:
                return;
            }
        }
    L15B:;
        *params = 0x400;
        return;
    L191:;
        *params = 0;
        return;
    L18B:;
        nngx::getFramebufferIntegerv(name, params);
        return;
    L3D:;
        value = 0;
        goto L1AF;
        return;
    }
L1DF:;
    value = field<s32>(state, name * 4 - 0x1998C);
L1AF:;
    *params = value;
}

void glTexParameterfv(s32 target, s32 name, f32* values)
{
    s32 generateMipmap;
    f32 alpha;
    f32 borderAlpha = 1.0f;
    nngx::ContextState* state = sContextState;
    nngx::TextureState* texture = sTextureState;
    if (target - 0xD00 == 0xE1) {
        s32 activeTexture = state->mActiveTexture;
        if (state->mTextureBindings2D[activeTexture] != 0) texture = (nngx::TextureState*)texture->mBoundTextures2D[activeTexture];
        texture = (nngx::TextureState*)texture->mDefaultTexture2D;
        if (name != 0x2803) {
            if (name > 0x2803) {
                if (name - 0x8103 == 0x37) goto LC4;
                if (name - 0x813A == 0x57) {
                    if (*values == 0.0f) goto L75;
                    goto L73;
                }
                if (name - 0x843A != 0xC7) return;
                goto L89;
            }
            if (name - 0x1000 != 4) {
                if (name - 0x2404 == 0x3FC) goto L91;
                if (name - 0x2800 == 1) goto L8C;
                if (name - 0x2800 != 2) return;
                goto L3B;
            }
            f32 red = *values;
            if (red <= 0.0f) {
                red = 0.0f;
            } else if (red > 1.0f) {
                red = borderAlpha;
            }
            (f32&)texture->mNodes[2] = red;
            f32 green = values[1];
            if (green <= 0.0f) {
                green = 0.0f;
            } else if (green > 1.0f) {
                green = borderAlpha;
            }
            (f32&)texture->mNodes[3] = green;
            f32 blue = values[2];
            if (blue <= 0.0f) {
                blue = 0.0f;
            } else if (blue > 1.0f) {
                blue = borderAlpha;
            }
            (f32&)texture->mNodes[4] = blue;
            alpha = values[3];
            if (alpha <= 0.0f) goto L68;
            if (alpha > 1.0f) goto LBD;
            goto L6D;
        }
    } else {
        if (target - 0x84E1 != 0x32) return;
        s32 activeTexture2 = state->mActiveTexture;
        texture = state->mTextureBindingsCube[activeTexture2] != 0 ? (nngx::TextureState*)texture->mBoundTexturesCube[activeTexture2]->mObject : (nngx::TextureState*)texture->mDefaultTextureCube;
        if (name != 0x2803) {
            if (name > 0x2803) {
                if (name - 0x8103 == 0x37) goto LC4;
                if (name - 0x813A == 0x57) {
                    if (*values == 0.0f) goto L75;
                    goto L73;
                }
                if (name - 0x843A != 0xC7) return;
                goto L89;
            }
            if (name - 0x1000 != 4) {
                if (name - 0x2404 == 0x3FC) goto L91;
                if (name - 0x2800 == 1) goto L8C;
                if (name - 0x2800 != 2) return;
                goto L3B;
            }
            f32 red2 = *values;
            if (red2 <= 0.0f) {
                red2 = 0.0f;
            } else if (red2 > 1.0f) {
                red2 = borderAlpha;
            }
            (f32&)texture->mNodes[2] = red2;
            f32 green2 = values[1];
            if (green2 <= 0.0f) {
                green2 = 0.0f;
            } else if (green2 > 1.0f) {
                green2 = borderAlpha;
            }
            (f32&)texture->mNodes[3] = green2;
            f32 blue2 = values[2];
            if (blue2 <= 0.0f) {
                blue2 = 0.0f;
            } else if (blue2 > 1.0f) {
                blue2 = borderAlpha;
            }
            (f32&)texture->mNodes[4] = blue2;
            alpha = values[3];
            if (alpha <= 0.0f) goto L68;
            if (alpha <= 1.0f) goto L6D;
            goto LBD;
        }
    }
    texture->mDeletedCollection = toInt(*values);
    goto L77;
LC4:;
    texture->mNodes[1] = (nngx::TextureNode*)toInt(*values);
    goto L77;
L75:;
    generateMipmap = 0;
    goto L76;
L73:;
    generateMipmap = 1;
L76:;
    field<u8>(texture, 0x30) = generateMipmap;
    goto L77;
L89:;
    (f32&)texture->mNodes[6] = *values;
    goto L77;
L68:;
    borderAlpha = 0.0f;
    goto LBD;
L6D:;
    borderAlpha = alpha;
LBD:;
    (f32&)texture->mNodes[5] = borderAlpha;
    goto L77;
L91:;
    texture->mDefaultTexture2D = (nngx::Texture2D*)toInt(*values);
    goto L77;
L8C:;
    texture->mDefaultTextureCube = (nngx::TextureCube*)toInt(*values);
    goto L77;
L3B:;
    texture->mDefaultCollection = (nngx::TextureCollection*)toInt(*values);
L77:;
    s32 dirtyBit = state->mActiveTexture + 0xA;
    texture = (nngx::TextureState*)((u32)dirtyBit >> 5);
    field<s32>(state, (s32)texture * 4) = field<s32>(state, (s32)texture * 4) | lsl(1, dirtyBit & 0x1F);
}

void glTexParameteriv(s32 target, s32 name, s32* values)
{
    s32 alpha;
    f32 borderAlpha = 0.0f;
    nngx::ContextState* state = sContextState;
    nngx::TextureState* texture = sTextureState;
    if (target - 0xD00 == 0xE1) {
        s32 activeTexture = state->mActiveTexture;
        if (state->mTextureBindings2D[activeTexture] != 0) texture = (nngx::TextureState*)texture->mBoundTextures2D[activeTexture];
        texture = (nngx::TextureState*)texture->mDefaultTexture2D;
        if (name != 0x2803) {
            if (name > 0x2803) {
                if (name - 0x8103 == 0x37) goto LA5;
                if (name - 0x813A == 0x57) goto LA8;
                if (name - 0x843A != 0xC7) return;
                goto L74;
            }
            if (name - 0x1000 != 4) {
                if (name - 0x2404 == 0x3FC) goto L7C;
                if (name - 0x2800 == 1) goto L79;
                if (name - 0x2800 != 2) return;
                goto L3B;
            }
            s32 red = *values;
            (f32&)texture->mNodes[2] = red <= 0 ? borderAlpha : (red <= 1 ? (f32)red : 1.0f);
            s32 green = values[1];
            (f32&)texture->mNodes[3] = green <= 0 ? borderAlpha : (green <= 1 ? (f32)green : 1.0f);
            s32 blue = values[2];
            (f32&)texture->mNodes[4] = blue <= 0 ? borderAlpha : (blue <= 1 ? (f32)blue : 1.0f);
            alpha = values[3];
            if (alpha <= 0) goto LA3;
            if (alpha <= 1) goto L69;
            goto L67;
        }
    } else {
        if (target - 0x84E1 != 0x32) return;
        s32 activeTexture2 = state->mActiveTexture;
        texture = state->mTextureBindingsCube[activeTexture2] != 0 ? (nngx::TextureState*)texture->mBoundTexturesCube[activeTexture2]->mObject : (nngx::TextureState*)texture->mDefaultTextureCube;
        if (name != 0x2803) {
            if (name > 0x2803) {
                if (name - 0x8103 == 0x37) goto LA5;
                if (name - 0x813A == 0x57) goto LA8;
                if (name - 0x843A != 0xC7) return;
                goto L74;
            }
            if (name - 0x1000 != 4) {
                if (name - 0x2404 == 0x3FC) goto L7C;
                if (name - 0x2800 == 1) goto L79;
                if (name - 0x2800 != 2) return;
                goto L3B;
            }
            s32 red2 = *values;
            (f32&)texture->mNodes[2] = red2 <= 0 ? borderAlpha : (red2 <= 1 ? (f32)red2 : 1.0f);
            s32 green2 = values[1];
            (f32&)texture->mNodes[3] = green2 <= 0 ? borderAlpha : (green2 <= 1 ? (f32)green2 : 1.0f);
            s32 blue2 = values[2];
            (f32&)texture->mNodes[4] = blue2 <= 0 ? borderAlpha : (blue2 <= 1 ? (f32)blue2 : 1.0f);
            alpha = values[3];
            if (alpha <= 0) goto LA3;
            if (alpha <= 1) goto L69;
            goto L67;
        }
    }
    texture->mDeletedCollection = *values;
    goto LAA;
LA5:;
    texture->mNodes[1] = (nngx::TextureNode*)*values;
    goto LAA;
LA8:;
    field<u8>(texture, 0x30) = *values;
    goto LAA;
L74:;
    (f32&)texture->mNodes[6] = (f32)*values;
    goto LAA;
L69:;
    borderAlpha = (f32)alpha;
    goto LA3;
L67:;
    borderAlpha = 1.0f;
LA3:;
    (f32&)texture->mNodes[5] = borderAlpha;
    goto LAA;
L7C:;
    texture->mDefaultTexture2D = (nngx::Texture2D*)*values;
    goto LAA;
L79:;
    texture->mDefaultTextureCube = (nngx::TextureCube*)*values;
    goto LAA;
L3B:;
    texture->mDefaultCollection = (nngx::TextureCollection*)*values;
LAA:;
    s32 dirtyBit = state->mActiveTexture + 0xA;
    texture = (nngx::TextureState*)((u32)dirtyBit >> 5);
    field<s32>(state, (s32)texture * 4) = field<s32>(state, (s32)texture * 4) | lsl(1, dirtyBit & 0x1F);
}

void glUniform1f(s32 location, f32 x)
{
    s32 values[2];
    field<f32>(values, 0x0) = x;
    nngx::setUniformFloats(location, (f32*)values, 1, 1, false, false);
}

void glUniform2i(s32 location, s32 x, s32 y)
{
    s32 values[2];
    values[0] = x;
    values[1] = y;
    nngx::setUniformInts(location, values, 2, 1);
}

// All letters lie at the same depth, so it is one value for the whole second vertex attribute.
void nw::font::TextWriterResource::setPositionZ(f32 z)
{
    f32 position[4];
    mPositionZ = z;
    position[0] = z;
    position[1] = 0.0f;
    position[2] = 0.0f;
    position[3] = 1.0f;
    glVertexAttrib4fv(1, (f32*)position);
}

void glViewport(s32 x, s32 y, s32 width, s32 height)
{
    s32 inverseSizes[2];
    s32 knownInverse;
    s32 i;
    nngx::ContextState* state = sContextState;
    s32 halfWidthBits = bits((f32)width * 0.5f);
    s32 halfWidthPacked = halfWidthBits & 0x7FFFFFFF;
    if (halfWidthPacked != 0) halfWidthPacked = (s32)((u32)(halfWidthBits << 1) >> 0x18) - 64;
    s32 halfWidthExponent = halfWidthPacked;
    if (halfWidthExponent >= 0) halfWidthPacked = (u32)(halfWidthBits << 9) >> 16 | halfWidthPacked << 16;
    u32* commandEnd = sCommandBufferEnd;
    s32 halfWidthFloat24 = halfWidthExponent < 0 ? (s32)((u32)halfWidthBits >> 0x1F << 0x17) : (s32)(halfWidthPacked | (u32)halfWidthBits >> 0x1F << 0x17);
    u32* widthCommand = sCommandPointer;
    if (widthCommand < commandEnd) {
        *widthCommand = halfWidthFloat24;
        widthCommand[1] = 0xF0041;
        sCommandPointer = &widthCommand[2];
    }
    s32 halfHeightBits = bits((f32)height * 0.5f);
    s32 halfHeightPacked = halfHeightBits & 0x7FFFFFFF;
    if (halfHeightPacked != 0) halfHeightPacked = (s32)((u32)(halfHeightBits << 1) >> 0x18) - 64;
    s32 halfHeightExponent = halfHeightPacked;
    if (halfHeightExponent >= 0) halfHeightPacked = (u32)(halfHeightBits << 9) >> 16 | halfHeightPacked << 16;
    u32* commandEnd2 = sCommandBufferEnd;
    s32 halfHeightFloat24 = halfHeightExponent < 0 ? (s32)((u32)halfHeightBits >> 0x1F << 0x17) : (s32)(halfHeightPacked | (u32)halfHeightBits >> 0x1F << 0x17);
    u32* heightCommand = sCommandPointer;
    if (heightCommand < commandEnd2) {
        *heightCommand = halfHeightFloat24;
        heightCommand[1] = 0xF0043;
        sCommandPointer = &heightCommand[2];
    }
    if (width != 0 && height != 0) {
        inverseSizes[0] = width;
        inverseSizes[1] = height;
        for (i = 0; i < 2; i++) {
            s32 size = inverseSizes[i];
            if (size != 0x280) {
                if (size > 0x280) {
                    if (size == 0x320) {
                        knownInverse = 0x3647AE14;
                        goto L67;
                    }
                    if (size == 0x400) {
                        knownInverse = 0x36000000;
                        goto L67;
                    }
                    if (size == 0x4B0) {
                        knownInverse = 0x35B4E81B;
                        goto L67;
                    }
                    if (size == 0x500) {
                        knownInverse = 0x35999999;
                        goto L67;
                    }
                } else {
                    if (size == 0x190) {
                        inverseSizes[i] = 0x3747AE14;
                        goto L7B;
                    }
                    if (size > 0x190) {
                        if (size == 0x1E0) {
                            inverseSizes[i] = 0x37111111;
                            goto L7B;
                        }
                        if (size == 0x258) {
                            knownInverse = 0x36B4E81B;
                            goto L67;
                        }
                    } else {
                        if (size == 0xF0) {
                            inverseSizes[i] = 0x38111111;
                            goto L7B;
                        }
                        if (size == 0x140) {
                            inverseSizes[i] = 0x37999999;
                            goto L7B;
                        }
                    }
                }
                s32 inverseBits = bits(2.0f / (f32)(u32)size);
                s32 inverseExponent = inverseBits & 0x7FFFFFFF;
                if (inverseExponent != 0) inverseExponent = (s32)((u32)(inverseBits << 1) >> 0x18) - 64;
                s32 inverseFloat31 = inverseExponent < 0 ? (s32)((u32)inverseBits >> 0x1F << 0x1E) : (s32)(inverseBits & 0x7FFFFF | inverseExponent << 0x17 | (u32)inverseBits >> 0x1F << 0x1E);
                inverseSizes[i] = inverseFloat31;
                inverseSizes[i] = inverseFloat31 << 1;
                goto L7B;
            }
            knownInverse = 0x36999999;
        L67:;
            inverseSizes[i] = knownInverse;
        L7B:;
            u32* inverseCommand = sCommandPointer;
            if (inverseCommand < sCommandBufferEnd) {
                *inverseCommand = inverseSizes[i];
                inverseCommand[1] = (i << 1) + 0x42 | 0xF0000;
                sCommandPointer = &inverseCommand[2];
            }
        }
    }
    u32* offsetCommand = sCommandPointer;
    if (offsetCommand < sCommandBufferEnd) {
        *offsetCommand = x | y << 16;
        offsetCommand[1] = 0xF0068;
        sCommandPointer = &offsetCommand[2];
    }
    state->mViewportX = x;
    state->mViewportY = y;
    state->mViewportWidth = width;
    state->mViewportHeight = height;
    bool isViewportSet = state->mIsViewportSet;
    if (!isViewportSet) {
        isViewportSet = true;
        state->mIsViewportSet = isViewportSet;
    }
}

void nngxAdd3DCommandNoCacheFlush(void* buffer, s32 size)
{
    nngx::CommandList* commandList = sBoundCommandList;
    s32 usedSize = (s32)((u8*)sCommandPointer + -(s32)commandList->mBuffer);
    commandList->mUsedBufferSize = usedSize;
    if (commandList->mSplitOffset != usedSize) nngxSplitDrawCmdlist();
    if (commandList->mSplitOffset != commandList->mUsedBufferSize) return;
    nngx::CommandRequest* request = &commandList->mRequests[commandList->mRequestNum];
    request->mType = cCommandRequestType_Draw;
    request->mArgs[0] = (s32)buffer;
    request->mArgs[1] = size;
    request->mArgs[2] |= 6;
    nn::gxlow::disableInterrupts();
    commandList->mRequestNum++;
    if (sRunningCommandList == commandList && sIsCommandListRunning && !sIsCommandListBusy) {
        sIsCommandListBusy = true;
        nngx::runNextRequest();
    }
    nn::gxlow::enableInterrupts();
}
