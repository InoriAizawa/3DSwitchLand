#include "Library/Sead/PrimitiveRendererCtr.hpp"

#include "Library/Cfl/AuthorID.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Eft/EmitterCompactCalc.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nn/CombinerUnit.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/JpegDecodeWriteMcu.hpp"
#include "Library/Nn/TextureSubUnit.hpp"
#include "Library/Nn/TextureUnit.hpp"
#include "Library/Nn/UnitHeapParts.hpp"
#include "Library/Nn/VertexConstant.hpp"
#include "Library/Nn/VertexStream.hpp"
#include "Library/Nw/BlendOperationRgbaColor.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Resource/ByamlStringTableIter.hpp"
#include "Library/Resource/Resource.hpp"
#include "Library/Sead/FrameBufferCtr.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/GraphicsCtr.hpp"
#include "Library/Sead/GraphicsCtrDrawContext.hpp"
#include "Library/Sead/PrimitiveDrawMode.hpp"
#include "Library/Sead/PrimitiveRendererCtrTypes.hpp"
#include "Library/Sead/PrimitiveVertex.hpp"
#include "Library/Sead/Projection.hpp"
#include "Library/Sead/TextureCtr.hpp"
#include "Library/Sead/VectorConstruct.hpp"
#include "Library/Sead/Viewport.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Save/GameDataHolderGet.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersPackunFire.hpp"
#include "Types.hpp"

void* constructArray(void*, void*, s32, s32);
extern u16 sQuadIndices[6];
extern u16 sCubeIndices[36];
extern s32 sQuadVerticesGuard;
extern s32 sCubeVerticesGuard;
extern sead::PrimitiveVertex sQuadVertices[4];
extern sead::PrimitiveVertex sCubeVertices[8];

sead::PrimitiveRendererCtr::PrimitiveRendererCtr()
{
    mShaderCommand = NULL;
    mShaderCommandNum = 0;
    mWvpSymbol.mShaderType = 0;
    mWvpSymbol.mSymbolType = 2;
    mWvpSymbol.mStart = 0xFF;
    mWvpSymbol.mEnd = 0xFF;
    mWvpSymbol.mName = NULL;
    mUserSymbol.mShaderType = 0;
    mUserSymbol.mSymbolType = 2;
    mUserSymbol.mStart = 0xFF;
    mUserSymbol.mEnd = 0xFF;
    mUserSymbol.mName = NULL;
    mColor0Symbol.mShaderType = 0;
    mColor0Symbol.mSymbolType = 2;
    mColor0Symbol.mStart = 0xFF;
    mColor0Symbol.mEnd = 0xFF;
    mColor0Symbol.mName = NULL;
    mColor1Symbol.mShaderType = 0;
    mColor1Symbol.mSymbolType = 2;
    mColor1Symbol.mStart = 0xFF;
    mColor1Symbol.mEnd = 0xFF;
    mColor1Symbol.mName = NULL;
    mUvSrcSymbol.mShaderType = 0;
    mUvSrcSymbol.mSymbolType = 2;
    mUvSrcSymbol.mStart = 0xFF;
    mUvSrcSymbol.mEnd = 0xFF;
    mUvSrcSymbol.mName = NULL;
    mUvSizeSymbol.mShaderType = 0;
    mUvSizeSymbol.mSymbolType = 2;
    mUvSizeSymbol.mStart = 0xFF;
    mUvSizeSymbol.mEnd = 0xFF;
    mUvSizeSymbol.mName = NULL;
    mVertexSymbol.mShaderType = 0;
    mVertexSymbol.mSymbolType = 1;
    mVertexSymbol.mStart = 0xFF;
    mVertexSymbol.mEnd = 0xFF;
    mVertexSymbol.mName = NULL;
    mTexCoordSymbol.mShaderType = 0;
    mTexCoordSymbol.mSymbolType = 1;
    mTexCoordSymbol.mStart = 0xFF;
    mTexCoordSymbol.mEnd = 0xFF;
    mTexCoordSymbol.mName = NULL;
    mColorRateSymbol.mShaderType = 0;
    mColorRateSymbol.mSymbolType = 1;
    mColorRateSymbol.mStart = 0xFF;
    mColorRateSymbol.mEnd = 0xFF;
    mColorRateSymbol.mName = NULL;
    mLineShaderCommand = NULL;
    mLineShaderCommandNum = 0;
    mLineWvpSymbol.mShaderType = 0;
    mLineWvpSymbol.mSymbolType = 2;
    mLineWvpSymbol.mStart = 0xFF;
    mLineWvpSymbol.mEnd = 0xFF;
    mLineWvpSymbol.mName = NULL;
    mLineUserSymbol.mShaderType = 0;
    mLineUserSymbol.mSymbolType = 2;
    mLineUserSymbol.mStart = 0xFF;
    mLineUserSymbol.mEnd = 0xFF;
    mLineUserSymbol.mName = NULL;
    mLineColor0Symbol.mShaderType = 0;
    mLineColor0Symbol.mSymbolType = 2;
    mLineColor0Symbol.mStart = 0xFF;
    mLineColor0Symbol.mEnd = 0xFF;
    mLineColor0Symbol.mName = NULL;
    mLineColor1Symbol.mShaderType = 0;
    mLineColor1Symbol.mSymbolType = 2;
    mLineColor1Symbol.mStart = 0xFF;
    mLineColor1Symbol.mEnd = 0xFF;
    mLineColor1Symbol.mName = NULL;
    mLineUvSrcSymbol.mShaderType = 0;
    mLineUvSrcSymbol.mSymbolType = 2;
    mLineUvSrcSymbol.mStart = 0xFF;
    mLineUvSrcSymbol.mEnd = 0xFF;
    mLineUvSrcSymbol.mName = NULL;
    mLineUvSizeSymbol.mShaderType = 0;
    mLineUvSizeSymbol.mSymbolType = 2;
    mLineUvSizeSymbol.mStart = 0xFF;
    mLineUvSizeSymbol.mEnd = 0xFF;
    mLineUvSizeSymbol.mName = NULL;
    mLineVertexSymbol.mShaderType = 0;
    mLineVertexSymbol.mSymbolType = 1;
    mLineVertexSymbol.mStart = 0xFF;
    mLineVertexSymbol.mEnd = 0xFF;
    mLineVertexSymbol.mName = NULL;
    mLineTexCoordSymbol.mShaderType = 0;
    mLineTexCoordSymbol.mSymbolType = 1;
    mLineTexCoordSymbol.mStart = 0xFF;
    mLineTexCoordSymbol.mEnd = 0xFF;
    mLineTexCoordSymbol.mName = NULL;
    mLineColorRateSymbol.mShaderType = 0;
    mLineColorRateSymbol.mSymbolType = 1;
    mLineColorRateSymbol.mStart = 0xFF;
    mLineColorRateSymbol.mEnd = 0xFF;
    mLineColorRateSymbol.mName = NULL;
    mLineWidthSymbol.mShaderType = 1;
    mLineWidthSymbol.mSymbolType = 2;
    mLineWidthSymbol.mStart = 0xFF;
    mLineWidthSymbol.mEnd = 0xFF;
    mLineWidthSymbol.mName = NULL;
    mDrawMode = cPrimitiveDrawMode_None;
    mBoxIndexStream.mAddress = 0;
    mBoxIndexStream.mCount = 0;
    mBoxIndexStream.mIsByte = false;
    mCircleSmallIndexStream.mAddress = 0;
    mCircleSmallIndexStream.mCount = 0;
    mCircleSmallIndexStream.mIsByte = false;
    mCircleLargeIndexStream.mAddress = 0;
    mCircleLargeIndexStream.mCount = 0;
    mCircleLargeIndexStream.mIsByte = false;
}

u32* nn::gr::Shader::makeOutputMapCommand(u32* command, s32 vertexIndex, s32 geometryIndex)
{
    s32 b27c[146];
    u32* p2;
    u32* p;
    s32 v = vertexIndex;
    s32 i = 0;
    b27c[144] = 0;
    if (mGeometryIndex >= 0) {
        b27c[144] = 1;
        v = geometryIndex;
    }
    s32 v2 = 0;
    s32 v3 = 0;
    b27c[143] = 0;
    b27c[142] = 0;
    u8* infos = mInfos[v];
    s32 v4 = b27c[144];
    b27c[130] = (s32)infos;
    b27c[145] = (s32)((u8*)this + vertexIndex * 4);
    if (v4 == 0 || infos[7] == 0) {
        s32 v5 = b27c[130];
        s32 v6 = field<s32>(v5, 0x28) + v5;
        s32 v7 = field<s32>(v5, 0x2C);
        if (v7 != 0) {
            cfl::AuthorID* authorID = (cfl::AuthorID*)(v6 - 8);
            cfl::AuthorID* authorID2 = (cfl::AuthorID*)b27c;
            if ((v7 & 1) != 0) {
                cfl::AuthorID* authorID3 = (cfl::AuthorID*)((u8*)authorID + 0x8);
                cfl::AuthorID* authorID4 = (cfl::AuthorID*)((u8*)authorID2 + 0x8);
                authorID = authorID3;
                authorID2 = authorID4;
                cfl::copyAuthorID(authorID4, authorID3);
            }
            cfl::copyAuthorID((cfl::AuthorID*)&b27c[133], (cfl::AuthorID*)((u8*)authorID + 0x8));
            s32 v8 = field<s32>(b27c[130], 0x2C);
            s32 v9 = (u32)v8 >> 1;
            if (v9 != 0) {
                do {
                    cfl::AuthorID* authorID5 = (cfl::AuthorID*)((u8*)authorID + 0x10);
                    authorID = authorID5;
                    cfl::copyAuthorID((cfl::AuthorID*)&b27c[131], authorID5);
                    cfl::copyAuthorID((cfl::AuthorID*)((u8*)authorID2 + 0x8), (cfl::AuthorID*)&b27c[133]);
                    cfl::copyAuthorID((cfl::AuthorID*)&b27c[133], (cfl::AuthorID*)((u8*)authorID + 0x8));
                    cfl::AuthorID* authorID6 = (cfl::AuthorID*)((u8*)authorID2 + 0x10);
                    authorID2 = authorID6;
                    cfl::copyAuthorID(authorID6, (cfl::AuthorID*)&b27c[131]);
                    v9--;
                } while (v9 != 0);
            }
        }
        i = field<s32>(b27c[130], 0x2C);
    } else {
        s32 v10 = b27c[130];
        s32 v11 = 0;
        s32 v12 = v11;
        s32 v13 = field<s32>(v10, 0x28);
        s32 v14 = field<s32>(b27c[145], 0xC);
        b27c[0] = v14;
        s32 v15 = field<s32>(v14, 0x28) + v14;
        b27c[1] = v13 + v10;
        s32 v16 = v11;
        if (field<s32>(v10, 0x2C) != 0) {
            do {
                s32 v17 = b27c[1] + (v16 << 3);
                u16 v18 = field<u16>(v17, 0x0);
                if (v18 < 9 && v18 != 7) {
                    s32 v19 = field<s32>(b27c[0], 0x2C);
                    if (v19 != 0) {
                        s32 v20 = v15;
                        s32 j = 0;
                        s32 v21 = lsl(1, v16);
                        s32 v22 = v20 + (v16 << 3);
                        do {
                            u16 v23 = field<u16>(v22, 0x0);
                            if (v23 < 9 && v23 != 7) {
                                u16 v24 = field<u16>(v17, 0x0);
                                if (v24 == field<u16>(v20, 0x0)) {
                                    s32 v25 = (s32)&b27c[i * 2 + 2];
                                    v12 |= lsl(1, j);
                                    field<u16>(v25, 0x0) = v24;
                                    field<u16>(v25, 0x2) = i;
                                    v11 |= v21;
                                    i++;
                                    field<u16>(v25, 0x4) = field<u16>(v17, 0x4);
                                }
                            }
                            v19--;
                            v20 += 8;
                            j++;
                        } while (v19 != 0);
                    }
                }
                v16++;
            } while ((u32)field<s32>(b27c[130], 0x2C) > (u32)v16);
        }
        s32 v26 = field<s32>(b27c[130], 0x2C);
        if (v26 != 0) {
            s32 v27 = b27c[1];
            s32 k = 0;
            s32 v28 = v27 + 4;
            do {
                if ((v11 & lsl(1, k)) == 0) {
                    u16 v29 = field<u16>(v27, 0x0);
                    if (v29 < 9 && v29 != 7) {
                        s32 v30 = (s32)&b27c[i * 2 + 2];
                        field<u16>(v30, 0x0) = v29;
                        field<u16>(v30, 0x2) = i;
                        i++;
                        field<u16>(v30, 0x4) = field<u16>(v28, 0x0);
                    }
                }
                v26--;
                v27 += 8;
                v28 += 8;
                k++;
            } while (v26 != 0);
        }
        s32 v31 = field<s32>(b27c[0], 0x2C);
        if (v31 != 0) {
            s32 v32 = v15;
            s32 m = 0;
            s32 v33 = v32 + 4;
            do {
                if ((v12 & lsl(1, m)) == 0) {
                    u16 v34 = field<u16>(v32, 0x0);
                    if (v34 < 9 && v34 != 7) {
                        s32 v35 = (s32)&b27c[i * 2 + 2];
                        field<u16>(v35, 0x0) = v34;
                        field<u16>(v35, 0x2) = i;
                        i++;
                        field<u16>(v35, 0x4) = field<u16>(v33, 0x0);
                    }
                }
                v31--;
                v32 += 8;
                v33 += 8;
                m++;
            } while (v31 != 0);
        }
    }
    for (s32 n = 0; n < 7; n++) {
        s32 v36 = 0;
        b27c[n + 135] = 0x1F1F1F1F;
        if (i > 0) {
            do {
                s32 v37 = (s32)&b27c[v36 * 2 + 2];
                s32 v38 = 0;
                u16 v39 = field<u16>(v37, 0x2);
                s32 v40 = v38;
                while (v39 == n && v40 < 4) {
                    if ((field<u16>(v37, 0x4) & lsl(1, v40)) != 0) {
                        s32 v41 = 0x1F;
                        switch (field<u16>(v37, 0x0)) {
                        case 0:
                            v41 = v38;
                            v38++;
                            if (v38 == 2) v3 |= 1;
                            break;
                        case 1:
                            v41 = v38 + 4;
                            v38++;
                            v3 |= 0x1000000;
                            break;
                        case 2:
                            v41 = v38 + 8;
                            v38++;
                            v3 |= 2;
                            break;
                        case 3:
                            if ((u32)v38 < 2) {
                                v41 = v38 + 0xC;
                                v38++;
                            }
                            v2 = 1;
                            v3 |= 0x100;
                            break;
                        case 4:
                            v41 = 16;
                            v2 = 1;
                            v3 |= 0x30000;
                            break;
                        case 5:
                            if ((u32)v38 < 2) {
                                v41 = v38 + 0xE;
                                v38++;
                            }
                            v2 = 1;
                            v3 |= 0x200;
                            break;
                        case 6:
                            if ((u32)v38 < 2) {
                                v41 = v38 + 0x16;
                                v38++;
                            }
                            v2 = 1;
                            v3 |= 0x400;
                            break;
                        case 8:
                            if ((u32)v38 < 3) {
                                v41 = v38 + 0x12;
                                v38++;
                            }
                            v3 |= 0x1000000;
                            break;
                        case 7: default:
                            break;
                        }
                        b27c[n + 135] = b27c[n + 135] & ~lsl(0xFF, v40 << 3) | lsl(v41, v40 << 3);
                    }
                    v40++;
                }
                v36++;
            } while (v36 < i);
            if (b27c[n + 135] != 0x1F1F1F1F) {
                b27c[142] |= lsl(1, n);
                b27c[143]++;
            }
        }
    }
    if (b27c[144] == 0) {
        *command = 0;
        command[1] = 0x80229;
        command[2] = 0;
        command[3] = 0x10253;
        command[4] = (s32)(s32)0xA0000000;
        command[5] = 0xB0289;
        command[6] = field<s32>(field<s32>(b27c[145], 0xC), 0x8) | 0x7FFF0000;
        command[7] = 0xF02BA;
        command[8] = b27c[142];
        command[9] = 0xF02BD;
        s32 v42 = b27c[143] - 1;
        command[10] = v42;
        command[11] = 0xF0251;
        command[12] = 0;
        command[14] = v42;
        command[13] = 0xF0252;
        command[15] = 0xF024A;
        p = &command[15];
    } else {
        b27c[130] = 0;
        b27c[129] = 0;
        s32 v44 = field<s32>(b27c[145], 0xC);
        b27c[112] = field<s32>(v44, 0x28) + v44;
        for (s32 v43 = 0; v43 < 16; v43++) {
            s32 v45 = 0;
            b27c[v43 + 113] = 0x1F1F1F1F;
            if (field<s32>(v44, 0x2C) != 0) {
                do {
                    s32 v46 = 0;
                    s32 v47 = v46;
                    s32 v48 = b27c[112] + (v45 << 3);
                    while (field<u16>(v48, 0x2) == v43 && v47 < 4) {
                        if ((field<u16>(v48, 0x4) & lsl(1, v47)) != 0) {
                            s32 v49 = 0x1F;
                            switch (field<u16>(v48, 0x0)) {
                            case 0:
                                v49 = v46;
                                break;
                            case 1:
                                v49 = v46 + 4;
                                break;
                            case 2:
                                v49 = v46 + 8;
                                v46++;
                                goto L163;
                            case 3:
                                if ((u32)v46 >= 2) goto L163;
                                v49 = v46 + 0xC;
                                break;
                            case 4:
                                v49 = 16;
                                goto L163;
                            case 5:
                                if ((u32)v46 >= 2) goto L163;
                                v49 = v46 + 0xE;
                                break;
                            case 6:
                                if ((u32)v46 >= 2) goto L163;
                                v49 = v46 + 0x16;
                                break;
                            case 8:
                                if ((u32)v46 >= 3) goto L163;
                                v49 = v46 + 0x12;
                                break;
                            case 9:
                                v49 = 0xFF;
                                goto L163;
                            case 7: default:
                                goto L163;
                            }
                            v46++;
                        L163:;
                            b27c[v43 + 113] = b27c[v43 + 113] & ~lsl(0xFF, v47 << 3) | lsl(v49, v47 << 3);
                        }
                        v47++;
                    }
                    v45++;
                } while ((u32)field<s32>(v44, 0x2C) > (u32)v45);
                if (b27c[v43 + 113] != 0x1F1F1F1F) {
                    b27c[129] |= lsl(1, v43);
                    b27c[130]++;
                }
            }
        }
        s32 v50 = (s32)((u8*)this + geometryIndex * 4);
        s32 v51 = field<u8>(field<s32>(v50, 0xC), 0x14);
        if (v51 != 1) {
            *command = 0;
            p2 = &command[1];
        } else {
            *command = (s32)(s32)0x80000000;
            p2 = &command[1];
        }
        *p2 = 0xA0229;
        p2[1] = 0;
        p2[2] = 0x30253;
        s32 v52 = b27c[130] - 1;
        p2[3] = (v51 == 0 ? v51 : 0x100) | v52 | 0x8000000;
        p2[4] = 0xB0289;
        p2[5] = field<s32>(field<s32>(v50, 0xC), 0x8) | 0x7FFF0000;
        p2[6] = 0xF028A;
        p2[7] = b27c[142];
        p2[8] = 0xF028D;
        p2[9] = field<s32>(field<s32>(b27c[145], 0xC), 0x8) | 0x7FFF0000;
        p2[10] = 0xF02BA;
        p2[11] = b27c[129];
        u32* p3 = &p2[19];
        p2[12] = 0xF02BD;
        p2[13] = v52;
        p2[14] = 0xF0251;
        p2[15] = 0x76543210;
        p2[16] = 0xF028B;
        p2[17] = (s32)(s32)0xFEDCBA98;
        p2[18] = 0xF028C;
        if (v51 != 1) {
            if (v51 == 2) {
                s32 v53 = field<s32>(v50, 0xC);
                v51 = (field<u8>(v53, 0x17) << 8) - 0x100 | (0x1000002 | field<u8>(v53, 0x15) << 16 | (b27c[130] << 0xC) - 0x1000);
            }
        } else {
            u8 v54 = field<u8>(field<s32>(v50, 0xC), 0x17);
            if (v54 != 0) {
                *p3 = v54 - 1;
                p3[1] = 0x10254;
                p3 = &p3[2];
            }
        }
        *p3 = v51;
        p3[1] = 0xF0252;
        p3[2] = v52;
        p3[3] = 0xF024A;
        p = &p3[3];
    }
    s32 v55 = 0;
    p[1] = b27c[143] - 1;
    p[2] = 0x1025E;
    p[3] = b27c[143];
    p[4] = 0xF004F;
    s32 v56 = b27c[135];
    u32* p4 = &p[5];
    if (v56 != 0x1F1F1F1F) {
        *p4 = v56;
        p4[1] = 0xF0050;
        p4 = &p4[2];
        v55 = 1;
    }
    s32 v57 = (s32)&b27c[135];
    s32 v59 = field<s32>(v57, 0x4);
    for (s32 v58 = 3; v58 != 0; v58--) {
        s32 v60 = field<s32>(v57, 0x8);
        v57 += 8;
        if (v59 != 0x1F1F1F1F) {
            *p4 = v59;
            p4[1] = v55 + 0x50 | 0xF0000;
            v55++;
            p4 = &p4[2];
        }
        v59 = field<s32>(v57, 0x4);
        if (v60 != 0x1F1F1F1F) {
            *p4 = v60;
            p4[1] = v55 + 0x50 | 0xF0000;
            v55++;
            p4 = &p4[2];
        }
    }
    s32 v61 = 7 - v55;
    if (v61 > 0) {
        s32 v62 = (s32)&b27c[v55 + 134];
        u32* p5 = &p4[-2];
        s32 v63 = 0;
        if ((v61 & 1) != 0) {
            s32 v64 = field<s32>(v62, 0x4);
            v62 += 4;
            p5[2] = v64;
            p5 = &p5[2];
            v63 = 1;
            p5[1] = v55 + 0x50 | 0xF0000;
        }
        s32 v65 = v61 >> 1;
        if (v65 != 0) {
            do {
                p5[2] = field<s32>(v62, 0x4);
                p5[3] = v55 + v63 + 0x50 | 0xF0000;
                s32 v66 = field<s32>(v62, 0x8);
                v62 += 8;
                p5[4] = v66;
                p5[5] = v55 + v63 + 0x51 | 0xF0000;
                v65--;
                p5 = &p5[4];
                v63 += 2;
            } while (v65 != 0);
        }
        p4 = &p4[-v55 * 2 + 14];
    }
    *p4 = v2;
    p4[1] = 0xF0064;
    p4[2] = v3;
    p4[3] = 0xF0064 | 0xF0064 >> 16;
    u32* p6 = &p4[4];
    if (b27c[144] != 0) {
        *p6 = 0;
        p6[1] = 0x8025E;
        p6 = &p6[2];
    }
    return p6;
}

u32* nn::gr::makeShaderModeResetCommand(u32* command)
{
    return nn::gr::makeShaderModeCommand(command, false, 3);
}

u32* nn::gr::makeShaderModeCommand(u32* command, bool usesGeometry, u32 primitiveMode)
{
    u32* p;
    if (usesGeometry) primitiveMode = 0x300;
    if (usesGeometry) {
        *command = primitiveMode;
        p = &command[1];
    } else {
        *command = primitiveMode << 8;
        p = &command[1];
    }
    *p = 0x2025E;
    p[1] = 0;
    p[2] = 0x900251;
    u32* p2 = &p[2];
    u32* p3 = &p2[1];
    s32 i = 5;
    do {
        p2[1] = (s32)(s32)0xEAD0FEAD;
        i--;
        p2[2] = (s32)(s32)0xEAD0FEAD;
        p2 = &p2[2];
    } while (i != 0);
    p3[10] = 0;
    s32 j = 0xF;
    p3[11] = 0x1D00200;
    u32* p4 = &p3[11];
    do {
        j--;
        p4[1] = (s32)(s32)0xEAD0FEAD;
        p4[2] = (s32)(s32)0xEAD0FEAD;
        p4 = &p4[2];
    } while (j != 0);
    p3[42] = !usesGeometry ? usesGeometry : 2;
    p3[43] = 0x10229;
    p3[44] = 0;
    s32 k = 0xF;
    p3[45] = 0x1D00200;
    u32* p5 = &p3[45];
    u32* p6 = &p5[1];
    do {
        p5[1] = (s32)(s32)0xEAD0FEAD;
        k--;
        p5[2] = (s32)(s32)0xEAD0FEAD;
        p5 = &p5[2];
    } while (k != 0);
    p6[30] = usesGeometry;
    p6[31] = 0x10244;
    return &p6[32];
}

void nn::gr::Shader::setupConstantCommands()
{
    s32 lastCommand;
    s32 i = 0;
    if (mInfoNum > 0) {
        do {
            s32 v = (s32)((u8*)this + i * 4);
            u32* boolFlags = &mVertexBoolFlags;
            s32 v2 = (s32)((u8*)this + i * 2344);
            s32 info = field<s32>(v, 0xC);
            s32 command = v2 + 0x368;
            s32 floatRegister = 0x2C0;
            s32 intRegister = floatRegister - 0xF;
            s32 isGeometry = field<u8>(info, 0x6);
            s32 constantNum = field<s32>(info, 0x1C);
            if (isGeometry != 0) isGeometry = 1;
            s32 constantOffset = field<s32>(info, 0x18);
            if (isGeometry != 0) {
                floatRegister = 0x290;
                intRegister = floatRegister - 0xF;
                boolFlags = &mGeometryBoolFlags;
            }
            s32 j = 0;
            if (constantNum != 0) {
                s32 floatHeader = floatRegister | (s32)0x803F0000;
                do {
                    s32 constant = constantOffset + info + j * 0x14;
                    u16 constantType = field<u16>(constant, 0x0);
                    if (constantType == 0) {
                        *boolFlags = *boolFlags | lsl(field<s32>(constant, 0x4) & 1, field<u16>(constant, 0x2));
                    } else {
                        if (constantType == 1) {
                            field<s32>(command, 0x0) = field<s32>(constant, 0xC) << 16 | field<s32>(constant, 0x10) << 0x18 | (field<s32>(constant, 0x4) | field<s32>(constant, 0x8) << 8);
                            lastCommand = command + 4;
                            field<s32>(command, 0x4) = field<u16>(constant, 0x2) + intRegister | 0xF0000;
                        } else {
                            if (constantType != 2) goto L47;
                            u16 registerIndex = field<u16>(constant, 0x2);
                            field<s32>(command, 0x4) = floatHeader;
                            field<s32>(command, 0x0) = registerIndex;
                            field<s32>(command, 0x8) = (u32)(field<s32>(constant, 0xC) << 8) >> 0x18 | field<s32>(constant, 0x10) << 8;
                            field<s32>(command, 0xC) = (u16)((u32)field<s32>(constant, 0x8) >> 8) | field<s32>(constant, 0xC) << 16 & (-0x10000);
                            lastCommand = command + 0x14;
                            field<s32>(command, 0x10) = field<s32>(constant, 0x4) & 0xFFFFFF | field<s32>(constant, 0x8) << 0x18;
                            field<s32>(command, 0x14) = (s32)(s32)0xEAD0FEAD;
                        }
                        command = lastCommand + 4;
                    }
                L47:;
                    j++;
                } while ((u32)field<s32>(info, 0x1C) > (u32)j);
            }
            i++;
            field<s32>(v, 0x12868) = command - v2 - 0x368 >> 2;
        } while (mInfoNum > i);
    }
}

void nn::gr::Vertex::disableAttribute(s32 index)
{
    s32 stream;
    s32 isUsed;
    s32 j;
    if (mIsEnabled[index]) {
        s32 constant = (s32)((u8*)this + index * 20);
        mEnableCommandNum = 0;
        if (field<u8>(constant, 0x6A0) == 0) {
            s32 i = 0;
            for (;;) {
                stream = (s32)((u8*)this + i * 112);
                isUsed = field<s32>(stream, 0x160);
                if (isUsed != 0) isUsed = 1;
                if (isUsed != 0) {
                    j = 0;
                    while (field<s32>(stream, j * 4 + 0x1A0) != index) {
                        j++;
                        if ((u32)j >= 0xC) goto L3D;
                    }
                    mStreams[i].mRegisters[j] = -1;
                    mIsEnabled[index] = false;
                    if (field<s32>(stream, 0x160) == 0) return;
                L27:;
                    for (s32 v4 = 0; (u32)v4 < 0xC; v4 += 2) {
                        s32 v5 = stream + (v4 << 2) + 0x160;
                        if (field<s32>(v5, 0x40) != -1 || field<s32>(v5, 0x44) != -1) return;
                    }
                    s32 v6 = stream + 0x16C;
                    s32 k = 6;
                    field<s32>(stream, 0x160) = 0;
                    do {
                        field<s32>(v6, 0x4) = 0;
                        k--;
                        field<s32>(v6, 0x8) = 0;
                        v6 += 8;
                    } while (k != 0);
                    return;
                }
            L3D:;
                i++;
                if ((u32)i >= 0xC) return;
            }
            mStreams[i].mRegisters[j] = -1;
            mIsEnabled[index] = false;
            if (field<s32>(stream, 0x160) != 0) goto L27;
        } else {
            field<u8>(constant, 0x6A0) = 0;
            mIsEnabled[index] = false;
        }
    }
}

nn::gr::Vertex::Vertex()
{
    constructArray((void*)mStreams, (void*)&constructWord70, 0x70, 0xC);
    constructArray((void*)mConstants, (void*)&constructFlag14, 0x14, 0xC);
    mEnableCommandNum = 0;
    __aeabi_memclr((void*)mEnableCommand, 0x150);
    s32 i = 0;
    do {
        mIsEnabled[i] = false;
        mStreams[i].reset();
        s32 v7 = i * 5;
        i++;
        s32 constant = (s32)((u8*)this + v7 * 4);
        field<u8>(constant, 0x6A0) = 0;
        field<f32>(constant, 0x6A4) = 0.0f;
        field<f32>(constant, 0x6A8) = 0.0f;
        field<f32>(constant, 0x6AC) = 0.0f;
        field<f32>(constant, 0x6B0) = 0.0f;
    } while ((u32)i < 0xC);
}

u32* nn::gr::makeTextureOffCommand(u32* command, bool addsDummy)
{
    if (addsDummy) {
        *command = 0;
        command[2] = 0;
        command[1] = 0x200080;
        command[3] = 0;
        command = &command[4];
    }
    *command = 0x13000;
    command[1] = 0xF0080;
    return &command[2];
}

void nn::gr::Combiner::setPassColor()
{
    mUnits[0].mCombineRgb = 0;
    mUnits[0].mOperandsRgb[0] = 0;
    mUnits[0].mOperandsRgb[1] = 0;
    mUnits[0].mOperandsRgb[2] = 0;
    mUnits[0].mSourcesRgb[0] = 0;
    mUnits[0].mSourcesRgb[1] = 0;
    mUnits[0].mSourcesRgb[2] = 0;
    mUnits[0].mScaleRgb = 0;
    mUnits[0].mBufferInputRgb = 0;
    mUnits[0].mCombineAlpha = 0;
    mUnits[0].mOperandsAlpha[0] = 0;
    mUnits[0].mOperandsAlpha[1] = 0;
    mUnits[0].mOperandsAlpha[2] = 0;
    mUnits[0].mSourcesAlpha[0] = 0;
    mUnits[0].mSourcesAlpha[1] = 0;
    mUnits[0].mSourcesAlpha[2] = 0;
    mUnits[0].mScaleAlpha = 0;
    mUnits[0].mBufferInputAlpha = 0;
}

void nn::gr::Combiner::setModulateTexture()
{
    mUnits[0].mCombineRgb = 1;
    mUnits[0].mOperandsRgb[0] = 0;
    mUnits[0].mOperandsRgb[1] = 0;
    mUnits[0].mOperandsRgb[2] = 0;
    mUnits[0].mSourcesRgb[0] = 0;
    mUnits[0].mSourcesRgb[1] = 3;
    mUnits[0].mSourcesRgb[2] = 0xF;
    mUnits[0].mScaleRgb = 0;
    mUnits[0].mBufferInputRgb = 0;
    mUnits[0].mCombineAlpha = 1;
    mUnits[0].mOperandsAlpha[0] = 0;
    mUnits[0].mOperandsAlpha[1] = 0;
    mUnits[0].mOperandsAlpha[2] = 0;
    mUnits[0].mSourcesAlpha[0] = 0;
    mUnits[0].mSourcesAlpha[1] = 3;
    mUnits[0].mSourcesAlpha[2] = 0xF;
    mUnits[0].mScaleAlpha = 0;
    mUnits[0].mBufferInputAlpha = 0;
}

u32* nn::gr::Texture::makeEnableCommand(u32* command, bool addsDummy)
{
    if (addsDummy) {
        *command = 0;
        command[2] = 0;
        command[1] = 0x200080;
        command[3] = 0;
        command = &command[4];
    }
    s32 isEnabled = mUnit1.mIsEnabled;
    u8 isEnabled2 = mUnit3.mIsEnabled;
    s32 isUnit0Enabled = mUnit0Type - 5;
    if (isUnit0Enabled != 0) isUnit0Enabled = 1;
    if (isEnabled != 0) isEnabled = 1;
    s32 enabledBits = isUnit0Enabled | isEnabled << 1;
    s32 isEnabled3 = mUnit2.mIsEnabled;
    if (isEnabled3 != 0) isEnabled3 = 1;
    s32 texCoordSource = mUnit2.mTexCoordSource;
    s32 unitBits = enabledBits | isEnabled3 << 2 | mUnit3.mTexCoordSource << 8;
    if (texCoordSource != 0) texCoordSource = 1;
    *command = unitBits | (isEnabled2 == 0 ? 0 : 1) << 0xA | texCoordSource << 0xD | 0x11000;
    command[1] = 0xF0080;
    return &command[2];
}

u32* nn::gr::Shader::writeBurstCommand(u32* command, u32 reg, u32* data, u32 num)
{
    u32 restNum = num;
    for (;;) {
        *command = *data;
        if (restNum <= 128) break;
        u32* burstCommand = &command[2];
        command[1] = reg | 0x7FF0000;
        memcpy(burstCommand, &data[1], 0x1FC);
        data = &data[128];
        restNum = (s32)restNum - 128;
        command = &burstCommand[128];
        burstCommand[127] = (s32)(s32)0xEAD0FEAD;
    }
    command[1] = (restNum << 0x14) + (s32)(s32)0xFFF00000 | reg | 0xF0000;
    memcpy(&command[2], &data[1], (s32)(restNum << 2) - 4);
    u32* commandEnd = &command[restNum + 1];
    if ((s32)(restNum & 1) == 0) {
        *commandEnd = (s32)(s32)0xEAD0FEAD;
        commandEnd = &commandEnd[1];
    }
    return commandEnd;
}

u32* nn::gr::Combiner::makeCommand(u32* command)
{
    s32 i = 0;
    do {
        s32 v = i * 3;
        i++;
        s32 unit_ = (s32)((u8*)this + v * 8);
        *command = field<u8>(unit_, 0x4) | field<u8>(unit_, 0x5) << 4 | (field<u8>(unit_, 0x6) << 8 | field<u8>(unit_, 0xD) << 16) | field<u8>(unit_, 0xE) << 0x14 | field<u8>(unit_, 0xF) << 0x18;
        command[1] = field<u16>(unit_, 0x16) | (s32)0x804F0000;
        command[2] = field<u8>(unit_, 0x1) | field<u8>(unit_, 0x2) << 4 | (field<u8>(unit_, 0x3) << 8 | field<u8>(unit_, 0xA) << 0xC) | field<u8>(unit_, 0xB) << 16 | field<u8>(unit_, 0xC) << 0x14;
        command[3] = field<u8>(unit_, 0x0) | field<u8>(unit_, 0x9) << 16;
        u32* p = &command[5];
        command[4] = field<s32>(unit_, 0x12) & 0xFFFFFF | field<u8>(unit_, 0x15) << 0x18;
        command = &command[6];
        *p = field<u8>(unit_, 0x7) | field<u8>(unit_, 0x10) << 16;
    } while ((u32)i < 6);
    *command = mUnits[1].mBufferInputRgb << 8 | mUnits[1].mBufferInputAlpha << 0xC | (mUnits[2].mBufferInputRgb << 9 | mUnits[2].mBufferInputAlpha << 0xD) | (mUnits[3].mBufferInputRgb << 0xA | mUnits[3].mBufferInputAlpha << 0xE) | (mUnits[4].mBufferInputRgb << 0xB | mUnits[4].mBufferInputAlpha << 0xF);
    command[1] = 0x200E0;
    command[2] = field<s32>(this, 0x90) & 0xFFFFFF | mBufferAlpha << 0x18;
    command[3] = 0xF00FD;
    return &command[4];
}

void nn::gr::writeUniformMatrix34(u32* command, const sead::Matrix34f& matrix, u32 header)
{
    f32 m = matrix.m[0][0];
    f32 m2 = matrix.m[0][1];
    f32 m5 = matrix.m[0][2];
    f32 m6 = matrix.m[0][3];
    f32 m7 = matrix.m[1][0];
    f32 m8 = matrix.m[1][1];
    f32 m9 = matrix.m[1][2];
    f32 m10 = matrix.m[1][3];
    f32 m11 = matrix.m[2][0];
    f32 m12 = matrix.m[2][1];
    f32 m3 = matrix.m[2][2];
    f32 m4 = matrix.m[2][3];
    command[1] = header;
    (f32&)command[4] = m;
    (f32&)command[3] = m2;
    (f32&)command[2] = m5;
    (f32&)*command = m6;
    (f32&)command[8] = m7;
    (f32&)command[7] = m8;
    (f32&)command[6] = m9;
    (f32&)command[5] = m10;
    (f32&)command[12] = m11;
    (f32&)command[11] = m12;
    (f32&)command[10] = m3;
    (f32&)command[9] = m4;
}

void nn::gr::writeUniformMatrix44(u32* command, const sead::Matrix44f& matrix, u32 header)
{
    f32 m = matrix.m[0];
    f32 m2 = matrix.m[1];
    f32 m9 = matrix.m[2];
    f32 m10 = matrix.m[3];
    f32 m11 = matrix.m[4];
    f32 m12 = matrix.m[5];
    f32 m13 = matrix.m[6];
    f32 m14 = matrix.m[7];
    f32 m15 = matrix.m[8];
    f32 m16 = matrix.m[9];
    f32 m3 = matrix.m[10];
    f32 m4 = matrix.m[11];
    f32 m5 = matrix.m[12];
    f32 m6 = matrix.m[13];
    f32 m7 = matrix.m[14];
    f32 m8 = matrix.m[15];
    command[1] = header;
    (f32&)command[4] = m;
    (f32&)command[3] = m2;
    (f32&)command[2] = m9;
    (f32&)*command = m10;
    (f32&)command[8] = m11;
    (f32&)command[7] = m12;
    (f32&)command[6] = m13;
    (f32&)command[5] = m14;
    (f32&)command[12] = m15;
    (f32&)command[11] = m16;
    (f32&)command[10] = m3;
    (f32&)command[9] = m4;
    (f32&)command[16] = m5;
    (f32&)command[15] = m6;
    (f32&)command[14] = m7;
    (f32&)command[13] = m8;
}

void sead::PrimitiveRendererCtr::setUpMesh_(sead::PrimitiveMesh* mesh, sead::PrimitiveVertex* vertices, u32 vertexNum, u32 indexNum)
{
    s32 i = 0;
    if ((s32)vertexNum != 0) {
        do {
            sead::PrimitiveVertex* primitiveVertex = &vertices[i];
            sead::Vector3f* vector3f = &mesh->mPositions[i];
            vector3f->x = primitiveVertex->mPosition.x;
            vector3f->y = primitiveVertex->mPosition.y;
            vector3f->z = primitiveVertex->mPosition.z;
            sead::Vector2f* texCoords = mesh->mTexCoords;
            texCoords[i].x = primitiveVertex->mTexCoord.x;
            texCoords[i].y = primitiveVertex->mTexCoord.y;
            f32* colorRate = &mesh->mColorRates[i];
            i++;
            *colorRate = primitiveVertex->mColorRate.r;
        } while (vertexNum > (u32)i);
    }
    flushDataCache(mesh->mPositions, vertexNum * 0xC);
    flushDataCache(mesh->mTexCoords, vertexNum << 3);
    flushDataCache(mesh->mColorRates, vertexNum << 4);
    flushDataCache(mesh->mIndices, indexNum << 1);
    mesh->mVertex.enableAttribute(mVertexSymbol, nngxGetPhysicalAddr(mesh->mPositions), 0xB);
    mesh->mVertex.enableAttribute(mTexCoordSymbol, nngxGetPhysicalAddr(mesh->mTexCoords), 7);
    mesh->mVertex.enableAttribute(mColorRateSymbol, nngxGetPhysicalAddr(mesh->mColorRates), 3);
    mesh->mIndexStream.mAddress = nngxGetPhysicalAddr(mesh->mIndices);
    mesh->mIndexStream.mCount = indexNum;
    mesh->mIndexStream.mIsByte = false;
}

u32* nn::gr::Shader::makeFullCommand(u32* command)
{
    u32* p = nn::gr::makeShaderModeCommand(command, (mGeometryIndex >> 0x1F) + 1, mPrimitiveMode);
    if ((mGeometryIndex >> 0x1F) + 1 != 0) {
        *p = 0;
        p[1] = 0xF029B;
        u32* p2 = writeBurstCommand(&p[2], 0x29C, mProgram, mProgramSize);
        *p2 = 1;
        p2[1] = 0xF028F;
        p2[2] = 0;
        p2[3] = 0xF02A5;
        u32* p3 = writeBurstCommand(&p2[4], 0x2A6, &mSwizzles[0], mSwizzleNum);
        s32 geometryIndex = mGeometryIndex;
        u32* p4 = p3;
        memcpy(p4, &mConstantCommands[geometryIndex * 586], mConstantCommandNums[geometryIndex] << 2);
        u32* p6 = &p4[mConstantCommandNums[mGeometryIndex]];
        *p6 = mGeometryBoolFlags | 0x7FFF0000;
        p6[1] = 0xF0280;
        p = &p6[2];
    }
    *p = 0;
    p[1] = 0xF02CB;
    u32 programSize = mProgramSize;
    u32* p7 = &p[2];
    if (programSize >= 0x200) programSize = 0x200;
    u32* p8 = writeBurstCommand(p7, 0x2CC, mProgram, programSize);
    *p8 = 1;
    p8[1] = 0xF02BF;
    p8[2] = 0;
    p8[3] = 0xF02D5;
    u32* p9 = writeBurstCommand(&p8[4], 0x2D6, &mSwizzles[0], mSwizzleNum);
    s32 vertexIndex = mVertexIndex;
    u32* p10 = p9;
    memcpy(p10, &mConstantCommands[vertexIndex * 586], mConstantCommandNums[vertexIndex] << 2);
    u32* p12 = &p10[mConstantCommandNums[mVertexIndex]];
    *p12 = mVertexBoolFlags | 0x7FFF0000;
    p12[1] = 0xF02B0;
    p12[2] = mPrimitiveMode != 3 ? 0 : 0x100;
    p12[3] = 0x20229;
    p12[4] = mPrimitiveMode != 3 ? 0 : 0x100;
    p12[5] = 0x20253;
    memcpy(&p12[6], (void*)mOutputMapCommand, mOutputMapCommandNum << 2);
    return &p12[mOutputMapCommandNum + 6];
}

bool nn::gr::Shader::searchBindSymbol(nn::gr::BindSymbol* symbol, const char* name)
{
    u8* symbolInfo;
    s32 symbolType;
    u8* infos = mInfos[(symbol->mShaderType != 1 ? mVertexIndex : mGeometryIndex)];
    u8* symbols = &infos[field<s32>(infos, 0x30)];
    u8* names = &infos[field<s32>(infos, 0x38)];
    u32 nameLength = strlen(name);
    s32 i = 0;
    if (field<s32>(infos, 0x34) != 0) {
        for (;;) {
            symbolInfo = &symbols[i * 8];
            s32 difference = strncmp(name, (const char*)&names[field<s32>(symbolInfo, 0x0)], nameLength);
            if (difference == 0) {
                s32 nextLetter = (s8)names[field<s32>(symbolInfo, 0x0) + nameLength];
                if (nextLetter == 0 || nextLetter == 0x2E) break;
            }
            i++;
            if ((u32)field<s32>(infos, 0x34) <= (u32)i) return false;
        }
        symbol->mName = (const char*)&names[field<s32>(symbolInfo, 0x0)];
        s32 start = (u8)field<s32>(symbolInfo, 0x4);
        symbol->mStart = start;
        s32 end = (u32)(field<s32>(symbolInfo, 0x4) << 8) >> 0x18;
        symbol->mEnd = end;
        if ((u32)start < 0x88) {
            if ((u32)start < 0x78) {
                if ((u32)start < 0x70) {
                    if ((u32)start < 16) {
                        symbolType = symbol->mSymbolType;
                        if (symbolType == 1) return symbolType;
                        return false;
                    }
                    symbol->mStart = start - 16;
                    symbol->mEnd = end - 16;
                    if (symbol->mSymbolType != 2) return false;
                } else {
                    symbol->mStart = start - 0x70;
                    symbol->mEnd = end - 0x70;
                    if (symbol->mSymbolType != 3) return false;
                }
            } else {
                symbol->mStart = start - 0x78;
                symbol->mEnd = end - 0x78;
                if (symbol->mSymbolType != 4) return false;
            }
            symbolType = 1;
            return symbolType;
        }
    }
    return false;
}

void nn::gr::Shader::setupBinary(nn::gr::ShaderBinary* binary, s32 vertexIndex, s32 geometryIndex)
{
    s32 restInfoNum = (u8)binary->mInfoNum;
    mInfoNum = restInfoNum;
    mVertexBoolFlags = 0;
    s32 header = (s32)((u8*)binary + 0x8);
    mGeometryBoolFlags = 0;
    if (restInfoNum != 0) {
        s32 i = 0;
        do {
            s32 infoOffset = field<s32>(header, 0x0);
            header += 4;
            s32 v4 = (s32)((u8*)this + i * 4);
            restInfoNum--;
            i++;
            field<s32>(v4, 0xC) = (s32)((u8*)binary + infoOffset);
        } while (restInfoNum != 0);
    }
    mProgram = (u32*)(field<s32>(header, 0x8) + header);
    mProgramSize = field<s32>(header, 0xC);
    s32 swizzleWordNum = field<s32>(header, 0x14);
    s32 swizzles = header + field<s32>(header, 0x10);
    mSwizzleNum = swizzleWordNum;
    if (swizzleWordNum != 0) {
        s32 source = swizzles - 8;
        u32* destination = &mProgramSize;
        if ((swizzleWordNum & 1) != 0) {
            s32 v8 = field<s32>(source, 0x8);
            source += 8;
            destination[1] = v8;
            destination = &destination[1];
        }
        u32 swizzleNum = mSwizzleNum;
        s32 v9 = field<s32>(source, 0x8);
        s32 restPairNum = swizzleNum >> 1;
        if (restPairNum != 0) {
            do {
                s32 v11 = field<s32>(source, 0x10);
                source += 16;
                destination[1] = v9;
                v9 = field<s32>(source, 0x8);
                restPairNum--;
                destination[2] = v11;
                destination = &destination[2];
            } while (restPairNum != 0);
        }
    }
    u8 primitiveMode = mPrimitiveMode;
    setupConstantCommands();
    mVertexIndex = vertexIndex;
    mGeometryIndex = geometryIndex;
    if ((geometryIndex >> 0x1F) + 1 != 0) mPrimitiveMode = 3;
    mOutputMapCommandNum = (s32)((u8*)makeOutputMapCommand(&mOutputMapCommand[0], vertexIndex, geometryIndex) + -(s32)this - 0x2A4) >> 2;
    if ((mGeometryIndex >> 0x1F) + 1 == 0) mPrimitiveMode = primitiveMode;
}

nn::gr::Shader::Shader()
{
    mGeometryIndex = -1;
    mVertexIndex = 0;
    mInfoNum = 0;
    mProgramSize = 0;
    mSwizzleNum = 0;
    mPrimitiveMode = 3;
    mVertexBoolFlags = 0;
    mGeometryBoolFlags = 0;
    u32* p = &mConstantCommands[18751];
    s32 i = 16;
    mOutputMapCommandNum = 0;
    do {
        p[1] = 0;
        i--;
        p[2] = 0;
        p = &p[2];
    } while (i != 0);
}

void sead::Viewport::getOnFrameBufferSize(sead::Vector2f* size, const sead::FrameBufferCtr& frameBuffer)
{
    f32 x = mMaxX - mMinX;
    f32 x2 = mMaxY - mMinY;
    size->x = x;
    size->y = x2;
    switch (mDevicePosture) {
    case 1: case 2:
        size->x = x2;
        size->y = x;
        break;
    case 0: default:
        break;
    }
    f32 x3 = size->x / frameBuffer.mVirtualSize.x;
    size->x = x3;
    f32 x4 = size->y / frameBuffer.mVirtualSize.y;
    size->y = x4;
    size->x = (frameBuffer.mMaxX - frameBuffer.mMinX) * x3;
    size->y = (frameBuffer.mMaxY - frameBuffer.mMinY) * x4;
}

void nn::gr::Vertex::enableAttribute(const nn::gr::BindSymbol& symbol, u32 address, s32 format)
{
    s32 v;
    u8 start = symbol.mStart;
    switch (format) {
    case 0: case 1:
        v = 1;
        break;
    case 2: case 4: case 5:
        v = 2;
        break;
    case 3: case 6: case 12: case 13:
        v = 4;
        break;
    case 7: case 14:
        v = 8;
        break;
    case 8: case 9:
        v = 3;
        break;
    case 10:
        v = 6;
        break;
    case 11:
        v = 0xC;
        break;
    case 15:
        v = 16;
        break;
    default:
        v = 0;
        break;
    }
    disableAttribute(start);
    nn::gr::VertexStream* vertexStream = NULL;
    s32 v4 = (s32)vertexStream;
    do {
        u32 address2 = mStreams[v4].mAddress;
        if ((s32)address2 != 0) address2 = 1;
        if ((s32)address2 == 0) {
            vertexStream = &mStreams[v4];
            break;
        }
        v4++;
    } while (v4 < 0xC);
    mIsEnabled[start] = true;
    vertexStream->mAddress = address;
    vertexStream->mFormats[0] = format;
    vertexStream->mRegisters[1] = -1;
    vertexStream->mSizes[0] = v;
    vertexStream->mRegisters[0] = start;
    s32* p = &vertexStream->mRegisters[1];
    s32* p2 = &vertexStream->mSizes[1];
    vertexStream->mSizes[1] = 0;
    s32 i = 5;
    do {
        p[1] = -1;
        p2[1] = 0;
        p[2] = -1;
        p = &p[2];
        i--;
        p2[2] = 0;
        p2 = &p2[2];
    } while (i != 0);
    mEnableCommandNum = 0;
}

void sead::PrimitiveRendererCtr::allocMesh_(sead::Heap* heap, sead::PrimitiveMesh* mesh, u32 vertexNum, u32 indexNum)
{
    void* positions = allocFromHeap(vertexNum * 0xC, heap, 4);
    if (positions) constructArray(positions, (void*)&constructVector3f, 0xC, vertexNum);
    mesh->mPositions = (sead::Vector3f*)positions;
    void* texCoords = allocFromHeap(vertexNum << 3, heap, 4);
    if (texCoords) constructArray(texCoords, (void*)&constructVector2f, 8, vertexNum);
    mesh->mTexCoords = (sead::Vector2f*)texCoords;
    mesh->mColorRates = (f32*)allocFromHeap(vertexNum << 2, heap, 4);
    mesh->mIndices = (u16*)allocFromHeap(indexNum << 1, heap, 4);
}

void sead::PrimitiveRendererCtr::drawMesh_(sead::PrimitiveMesh* mesh, const nn::gr::IndexStream& indexStream, s32 a3)
{
    sead::PrimitiveMesh* currentMesh = mCurrentMesh;
    if (currentMesh != mesh) {
        if (currentMesh) mCommand = currentMesh->mVertex.makeDisableCommand(mCommand);
        u32* command = mCommand;
        if (mesh->mVertex.mEnableCommandNum == 0) mesh->mVertex.mEnableCommandNum = (s32)((u8*)mesh->mVertex.makeEnableCommand(&mesh->mVertex.mEnableCommand[0]) + -(s32)mesh - 0x4) >> 2;
        memcpy(command, (void*)mesh->mVertex.mEnableCommand, mesh->mVertex.mEnableCommandNum << 2);
        mCommand = &command[mesh->mVertex.mEnableCommandNum];
    }
    mCommand = mesh->mVertex.makeDrawCommand(mCommand, indexStream);
    mCurrentMesh = mesh;
}

u32* nn::gr::makeUniformColorCommand(u32* command, u8 reg, const sead::Color4f& color)
{
    *command = reg | (s32)0x80000000;
    command[1] = (s32)(s32)0x804F02C0;
    command[2] = bits(color.a);
    command[3] = bits(color.b);
    command[4] = bits(color.g);
    command[5] = bits(color.r);
    return &command[6];
}

void sead::PrimitiveRendererCtr::changeDrawMode_(PrimitiveDrawMode mode, sead::TextureCtr* texture)
{
    sead::Matrix44f lineViewProjection;
    sead::Matrix44f lineViewMatrix44;
    sead::Matrix44f viewMatrix44;
    sead::Matrix44f viewProjection;
    PrimitiveDrawMode drawMode2;
    u32* p7;
    u32* combinerEnd;
    u32* uvCommand;
    PrimitiveDrawMode drawMode;
    sead::PrimitiveMesh* oldMesh;
    u32* p22;
    u32* uniformCommand;
    u32* uniformEnd;
    s32 v;
    sead::Matrix34f* viewMatrix;
    sead::Matrix44f* projectionMatrix;
    sead::PrimitiveMesh** currentMesh;
    u32** command;
    sead::PrimitiveMesh* oldMesh2;
    u32* p26;
    u32* lineUniformCommand;
    u8 widthRegister;
    f32 width_;
    f32 height_;
    if (mode != cPrimitiveDrawMode_Color) {
        v = 0;
        viewMatrix = &mViewMatrix;
        projectionMatrix = &mProjectionMatrix;
        currentMesh = &mCurrentMesh;
        command = &mCommand;
        if (mode != cPrimitiveDrawMode_Texture) goto L10;
    } else {
        v = 0;
        viewMatrix = &mViewMatrix;
        projectionMatrix = &mProjectionMatrix;
        currentMesh = &mCurrentMesh;
        command = &mCommand;
        if (mode != cPrimitiveDrawMode_Color) goto L10;
    }
    drawMode = mDrawMode;
    if (drawMode == cPrimitiveDrawMode_Color || drawMode == cPrimitiveDrawMode_Texture) goto L8F;
    oldMesh = *currentMesh;
    if (oldMesh) {
        *command = oldMesh->mVertex.makeDisableCommand(*command);
        *currentMesh = (sead::PrimitiveMesh*)v;
    }
    p22 = *command;
    memcpy(p22, mShaderCommand, mShaderCommandNum << 2);
    *command = &p22[mShaderCommandNum];
    viewMatrix44.setFromMatrix34(*viewMatrix, sUnitW);
    viewProjection.setMultiply(*projectionMatrix, viewMatrix44);
    uniformCommand = *command;
    *uniformCommand = mWvpSymbol.mStart | (s32)0x80000000;
    uniformCommand[1] = 0xF02C0;
    nn::gr::writeUniformMatrix44(&uniformCommand[2], viewProjection, 0xFF02C1);
    *command = &uniformCommand[20];
    uniformCommand[20] = mUserSymbol.mStart | (s32)0x80000000;
    uniformCommand[21] = 0xF02C0;
    nn::gr::writeUniformMatrix44(&uniformCommand[22], sIdentityMatrix44, 0xFF02C1);
    uniformEnd = &uniformCommand[40];
    goto L84;
L10:;
    if (mode != cPrimitiveDrawMode_Line) goto L8F;
    if (mDrawMode == cPrimitiveDrawMode_Line) {
        u32* p24 = *command;
        *command = &p24[1];
        *p24 = v;
        u32* p25 = *command;
        *command = &p25[1];
        *p25 = 0x30280;
        goto L8F;
    }
    oldMesh2 = *currentMesh;
    if (oldMesh2) {
        *command = oldMesh2->mVertex.makeDisableCommand(*command);
        *currentMesh = (sead::PrimitiveMesh*)v;
    }
    p26 = *command;
    memcpy(p26, mLineShaderCommand, mLineShaderCommandNum << 2);
    *command = &p26[mLineShaderCommandNum];
    lineViewMatrix44.setFromMatrix34(*viewMatrix, sUnitW);
    lineViewProjection.setMultiply(*projectionMatrix, lineViewMatrix44);
    lineUniformCommand = *command;
    *lineUniformCommand = mLineWvpSymbol.mStart | (s32)0x80000000;
    lineUniformCommand[1] = 0xF02C0;
    nn::gr::writeUniformMatrix44(&lineUniformCommand[2], lineViewProjection, 0xFF02C1);
    *command = &lineUniformCommand[20];
    lineUniformCommand[20] = mLineUserSymbol.mStart | (s32)0x80000000;
    lineUniformCommand[21] = 0xF02C0;
    nn::gr::writeUniformMatrix44(&lineUniformCommand[22], sIdentityMatrix44, 0xFF02C1);
    *command = &lineUniformCommand[40];
    widthRegister = mLineWidthSymbol.mStart;
    uniformEnd = &lineUniformCommand[46];
    width_ = mViewportSize.x;
    height_ = mViewportSize.y;
    lineUniformCommand[42] = 0x40000000;
    lineUniformCommand[41] = (s32)(s32)0x804F0290;
    lineUniformCommand[40] = widthRegister | (s32)0x80000000;
    (f32&)lineUniformCommand[43] = width_ * height_;
    (f32&)lineUniformCommand[44] = height_;
    (f32&)lineUniformCommand[45] = width_;
L84:;
    *command = uniformEnd;
L8F:;
    if (mode != cPrimitiveDrawMode_Color) {
        if (mode == cPrimitiveDrawMode_Texture) {
            if (mCurrentTexture != texture) {
                mTexture.mUnit0.mAddress = texture->getAddress();
                mTexture.mUnit0.mWidth = texture->getWidth();
                mTexture.mUnit0.mHeight = texture->getHeight();
                mTexture.mUnit0.mFormat = texture->getFormat();
                mTexture.mUnit0.mMaxLevel = texture->getMaxLevel();
                *command = mTexture.makeCommand(*command, true);
            }
            if (mDrawMode == cPrimitiveDrawMode_Texture) goto LE8;
            combinerEnd = mTextureCombiner.makeCommand(*command);
            goto LE7;
        }
        if (mode != cPrimitiveDrawMode_Line) goto LE8;
    }
    drawMode2 = mDrawMode;
    if (drawMode2 == cPrimitiveDrawMode_Color || drawMode2 == cPrimitiveDrawMode_Line) goto LE8;
    p7 = mNoTexture.makeCommand(*command, true);
    *command = p7;
    uvCommand = mColorCombiner.makeCommand(p7);
    *command = uvCommand;
    *uvCommand = mLineUvSrcSymbol.mStart | (s32)0x80000000;
    uvCommand[1] = (s32)(s32)0x804F02C0;
    uvCommand[2] = bits(sDefaultUvSource.w);
    uvCommand[3] = bits(sDefaultUvSource.z);
    uvCommand[4] = bits(sDefaultUvSource.y);
    uvCommand[5] = bits(sDefaultUvSource.x);
    *command = &uvCommand[6];
    uvCommand[6] = mLineUvSizeSymbol.mStart | (s32)0x80000000;
    uvCommand[7] = (s32)(s32)0x804F02C0;
    uvCommand[8] = bits(sDefaultUvSize.w);
    uvCommand[9] = bits(sDefaultUvSize.z);
    uvCommand[10] = bits(sDefaultUvSize.y);
    uvCommand[11] = bits(sDefaultUvSize.x);
    combinerEnd = &uvCommand[12];
LE7:;
    *command = combinerEnd;
LE8:;
    mDrawMode = mode;
    mCurrentTexture = texture;
}

u32* nn::gr::Vertex::makeDrawCommand(u32* command, const nn::gr::IndexStream& indexStream)
{
    bool isByte = indexStream.mIsByte;
    s32 addressOffset = indexStream.mAddress + (-sVertexBufferBase << 3);
    *command = 1;
    command[1] = 0xF025F;
    command[2] = (s32)(!isByte ? (void*)(s32)0x80000000 : NULL) | addressOffset;
    command[3] = 0xF0227;
    command[4] = indexStream.mCount;
    command[5] = 0xF0228;
    command[6] = 0;
    command[7] = 0x10245;
    command[8] = 1;
    command[11] = 0x10245;
    command[10] = 1;
    command[9] = 0xF022F;
    command[13] = (0x10245 >> 0xF) + 0xF022F;
    command[14] = 0;
    command[12] = 1;
    command[16] = 0;
    command[15] = 0x8025E;
    command[17] = 0x8025E;
    return &command[18];
}

// The GPU's own floats: a sign, seven bits of exponent and sixteen of the number.
static u32 toFloat24(f32 value)
{
    const u32 word = bits(value);
    const u32 sign = word >> 31 << 23;
    s32 exponent = word & 0x7FFFFFFF;
    if (exponent != 0) exponent = (word << 1 >> 24) - 64;
    if (exponent < 0) return sign;
    return sign | exponent << 16 | word << 9 >> 16;
}

// Makes the commands for all attributes of a vertex: first those that come from streams, then those that are the same for all vertices.
u32* nn::gr::Vertex::makeEnableCommand(u32* command)
{
    enum {
        cCommand_InputNum = 0,
        cCommand_AttributeNum = 2,
        cCommand_Registers = 4,                                             // eight attributes in the first word, the others two words on
        cCommand_Base = 8,
        cCommand_StreamHeader = 9,
        cCommand_Formats = 10,
        cCommand_FormatsHigh = 11,
        cCommand_Streams = 12,
    };

    s32 attributeNum = 0;
    command[1] = 0x000B02B9;
    command[3] = 0x00010242;
    command[cCommand_Registers] = 0;
    command[5] = 0x000F02BB;
    command[cCommand_Registers + 2] = 0;
    command[7] = 0x000F02BC;
    const u32 base = sVertexBufferBase;
    command[cCommand_Base] = base;
    command[cCommand_Formats] = 0;                                          // the second word stays: what is added has to find it empty

    u32* out = &command[cCommand_Streams];
    s32 streamNum = 0;
    for (s32 i = 0; i < 12; i++) {
        const nn::gr::VertexStream& stream = mStreams[i];
        if (stream.mAddress == 0) continue;

        streamNum++;
        u32 components[2] = { 0, 0 };
        s32 stride = 0;
        s32 elementNum = 0;
        for (; elementNum < 12 && stream.mSizes[elementNum] != 0; elementNum++) {
            const s32 size = stream.mSizes[elementNum];
            const s32 elementShift = elementNum % 8 * 4;
            stride += size;
            if (stream.mRegisters[elementNum] < 0) {                        // a gap of so many words
                components[elementNum / 8] |= ((u32)size / 4 + 11) << elementShift;
                continue;
            }
            components[elementNum / 8] |= attributeNum << elementShift;
            const s32 shift = attributeNum % 8 * 4;
            command[cCommand_Formats + attributeNum / 8] |= stream.mFormats[elementNum] << shift;
            u32& registers = command[cCommand_Registers + attributeNum / 8 * 2];
            registers = registers & ~(0xF << shift) | stream.mRegisters[elementNum] << shift;
            attributeNum++;
        }
        *out++ = stream.mAddress - base * 8;
        *out++ = components[0];
        *out++ = components[1] | stride << 16 | elementNum << 28;
    }
    command[cCommand_StreamHeader] = 0x800F0200 | (streamNum * 3 + 2) << 20;
    if (streamNum % 2 != 0) *out++ = 0;

    for (s32 i = 11; i >= 0; i--) {
        const nn::gr::VertexConstant& constant = mConstants[i];
        if (!constant.mIsEnabled) continue;

        *out++ = attributeNum;
        *out++ = 0x803F0232;
        *out++ = toFloat24(constant.mValues[3]) << 8 | toFloat24(constant.mValues[2]) >> 16;
        *out++ = toFloat24(constant.mValues[2]) << 16 | toFloat24(constant.mValues[1]) >> 8;
        *out++ = toFloat24(constant.mValues[1]) << 24 | toFloat24(constant.mValues[0]);
        *out++ = 0;

        const s32 shift = attributeNum % 8 * 4;
        u32& registers = command[cCommand_Registers + attributeNum / 8 * 2];
        registers = registers & ~(0xF << shift) | i << shift;
        command[cCommand_FormatsHigh] |= 1 << (attributeNum + 16);
        attributeNum++;
    }

    command[cCommand_InputNum] = 0xA0000000 | attributeNum - 1;
    command[cCommand_AttributeNum] = attributeNum - 1;
    command[cCommand_FormatsHigh] |= attributeNum - 1 << 28;
    return out;
}

u32* nn::gr::Vertex::makeDisableCommand(u32* command)
{
    u32* p2;
    u32* p = command;
    s32 i = 0;
    s32 v = i;
    do {
        s32 v2 = i * 3;
        if ((s32)mStreams[i].mAddress == 0) {
            *p = v;
            p[1] = v2 + 0x205 | 0xF0000;
            p2 = &p[1];
        } else {
            *p = v;
            p[1] = v2 + 0x203 | (s32)0x802F0000;
            p[2] = v;
            p2 = &p[3];
            *p2 = v;
        }
        p = &p2[1];
        if (mConstants[i].mIsEnabled) {
            *p = i;
            p[1] = (s32)(s32)0x803F0232;
            p[2] = v;
            p[3] = v;
            p[4] = v;
            p[5] = v;
            p = &p[6];
        }
        i++;
    } while (i < 0xC);
    return p;
}

void sead::Matrix44f::copy(const sead::Matrix44f& other)
{
    f32 m2 = other.m[1];
    f32 m5 = other.m[2];
    f32 m6 = other.m[3];
    f32 m7 = other.m[4];
    f32 m8 = other.m[5];
    f32 m9 = other.m[6];
    f32 m10 = other.m[7];
    f32 m11 = other.m[8];
    f32 m12 = other.m[9];
    f32 m3 = other.m[10];
    f32 m4 = other.m[11];
    f32 m13 = other.m[12];
    f32 m14 = other.m[13];
    f32 m15 = other.m[14];
    f32 m16 = other.m[15];
    m[0] = other.m[0];
    m[1] = m2;
    m[2] = m5;
    m[3] = m6;
    m[4] = m7;
    m[5] = m8;
    m[6] = m9;
    m[7] = m10;
    m[8] = m11;
    m[9] = m12;
    m[10] = m3;
    m[11] = m4;
    m[12] = m13;
    m[13] = m14;
    m[14] = m15;
    m[15] = m16;
}

void sead::Matrix44f::setFromMatrix34(const sead::Matrix34f& matrix, const sead::Vector4f& lastRow)
{
    f32 m2 = matrix.m[0][1];
    f32 m5 = matrix.m[0][2];
    f32 m6 = matrix.m[0][3];
    f32 m7 = matrix.m[1][0];
    f32 m8 = matrix.m[1][1];
    f32 m9 = matrix.m[1][2];
    f32 m10 = matrix.m[1][3];
    f32 m11 = matrix.m[2][0];
    f32 m12 = matrix.m[2][1];
    f32 m3 = matrix.m[2][2];
    f32 m4 = matrix.m[2][3];
    f32 x = lastRow.x;
    f32 y = lastRow.y;
    f32 z = lastRow.z;
    f32 w = lastRow.w;
    m[0] = matrix.m[0][0];
    m[1] = m2;
    m[2] = m5;
    m[3] = m6;
    m[4] = m7;
    m[5] = m8;
    m[6] = m9;
    m[7] = m10;
    m[8] = m11;
    m[9] = m12;
    m[10] = m3;
    m[11] = m4;
    m[12] = x;
    m[13] = y;
    m[14] = z;
    m[15] = w;
}

void sead::Matrix44f::setMultiply(const sead::Matrix44f& a, const sead::Matrix44f& b)
{
    f32 m16 = b.m[0];
    f32 m17 = b.m[1];
    f32 m2 = b.m[2];
    f32 m3 = b.m[3];
    f32 m4 = b.m[4];
    f32 m5 = b.m[5];
    f32 m6 = b.m[6];
    f32 m7 = b.m[7];
    f32 m8 = b.m[8];
    f32 m9 = b.m[9];
    f32 m10 = b.m[10];
    f32 m11 = b.m[11];
    f32 m12 = b.m[12];
    f32 m13 = b.m[13];
    f32 m14 = b.m[14];
    f32 m15 = b.m[15];
    f32 m18 = a.m[0];
    f32 m19 = a.m[1];
    f32 m20 = a.m[2];
    f32 m21 = a.m[3];
    f32 m22 = a.m[4];
    f32 m23 = a.m[5];
    f32 m24 = a.m[6];
    f32 m25 = a.m[7];
    f32 m26 = a.m[8];
    f32 m27 = a.m[9];
    f32 m28 = a.m[10];
    f32 m29 = a.m[11];
    f32 m30 = a.m[12];
    f32 m31 = a.m[13];
    f32 m32 = a.m[14];
    f32 m33 = a.m[15];
    m[0] = m16 * m18 + m4 * m19 + m8 * m20 + m12 * m21;
    m[1] = m17 * m18 + m5 * m19 + m9 * m20 + m13 * m21;
    m[2] = m2 * m18 + m6 * m19 + m10 * m20 + m14 * m21;
    m[3] = m3 * m18 + m7 * m19 + m11 * m20 + m15 * m21;
    m[4] = m16 * m22 + m4 * m23 + m8 * m24 + m12 * m25;
    m[5] = m17 * m22 + m5 * m23 + m9 * m24 + m13 * m25;
    m[6] = m2 * m22 + m6 * m23 + m10 * m24 + m14 * m25;
    m[7] = m3 * m22 + m7 * m23 + m11 * m24 + m15 * m25;
    m[8] = m16 * m26 + m4 * m27 + m8 * m28 + m12 * m29;
    m[9] = m17 * m26 + m5 * m27 + m9 * m28 + m13 * m29;
    m[10] = m2 * m26 + m6 * m27 + m10 * m28 + m14 * m29;
    m[11] = m3 * m26 + m7 * m27 + m11 * m28 + m15 * m29;
    m[12] = m16 * m30 + m4 * m31 + m8 * m32 + m12 * m33;
    m[13] = m17 * m30 + m5 * m31 + m9 * m32 + m13 * m33;
    m[14] = m2 * m30 + m6 * m31 + m10 * m32 + m14 * m33;
    m[15] = m3 * m30 + m7 * m31 + m11 * m32 + m15 * m33;
}

void sead::PrimitiveRendererCtr::end()
{
    nngxMoveCommandbufferPointer((s32)((u8*)mCommand + -(s32)mCommandStart) & ~3);
}

void nn::gr::TextureUnit::initialize()
{
    mAddress = 0;
    mWidth = 0;
    mHeight = 0;
    mFormat = 0xC;
    mWrapT = 2;
    mWrapS = 2;
    mMagFilter = 0;
    mMinFilter = 0;
    mLodBias = 0.0f;
    mMinLevel = 0;
    mMaxLevel = 0;
    mBorderRed = 0;
    mBorderGreen = 0;
    mBorderBlue = 0;
    mBorderAlpha = 0;
}

sead::PrimitiveMesh::PrimitiveMesh()
{
    constructArray((void*)mVertex.mStreams, (void*)&constructWord70, 0x70, 0xC);
    constructArray((void*)mVertex.mConstants, (void*)&constructFlag14, 0x14, 0xC);
    mVertex.mEnableCommandNum = 0;
    __aeabi_memclr((void*)mVertex.mEnableCommand, 0x150);
    s32 i = 0;
    do {
        mVertex.mIsEnabled[i] = false;
        mVertex.mStreams[i].reset();
        s32 v7 = i * 5;
        i++;
        s32 v8 = (s32)((u8*)this + v7 * 4);
        field<u8>(v8, 0x6A0) = 0;
        field<f32>(v8, 0x6A4) = 0.0f;
        field<f32>(v8, 0x6A8) = 0.0f;
        field<f32>(v8, 0x6AC) = 0.0f;
        field<f32>(v8, 0x6B0) = 0.0f;
    } while ((u32)i < 0xC);
    mIndexStream.mAddress = 0;
    mIndexStream.mCount = 0;
    mIndexStream.mIsByte = false;
}

nn::gr::Combiner::Combiner()
{
    mBufferRed = 0;
    mBufferGreen = 0;
    mBufferBlue = 0;
    mBufferAlpha = 0;
    for (s32 v2 = 0; (u32)v2 < 6; v2++) {
        nn::gr::CombinerUnit* combinerUnit = &mUnits[v2];
        combinerUnit->mCombineRgb = 0;
        combinerUnit->mScaleRgb = 0;
        combinerUnit->mBufferInputRgb = 0;
        combinerUnit->mOperandsRgb[2] = 0;
        s32 v3 = (u8)v2 != 0 ? 0xF : 0xE;
        combinerUnit->mOperandsRgb[1] = 0;
        combinerUnit->mOperandsRgb[0] = 0;
        combinerUnit->mSourcesRgb[2] = v3;
        combinerUnit->mSourcesRgb[1] = v3;
        combinerUnit->mSourcesRgb[0] = v3;
        combinerUnit->mCombineAlpha = 0;
        combinerUnit->mScaleAlpha = 0;
        combinerUnit->mBufferInputAlpha = 0;
        combinerUnit->mOperandsAlpha[2] = 0;
        s32 v4 = (u8)v2 != 0 ? 0xF : 0xE;
        combinerUnit->mOperandsAlpha[1] = 0;
        combinerUnit->mOperandsAlpha[0] = 0;
        combinerUnit->mSourcesAlpha[2] = v4;
        combinerUnit->mSourcesAlpha[1] = v4;
        combinerUnit->mSourcesAlpha[0] = v4;
        combinerUnit->mConstantRed = 0;
        combinerUnit->mConstantGreen = 0;
        combinerUnit->mConstantBlue = 0;
        combinerUnit->mConstantAlpha = 0;
        switch (v2) {
        case 0:
            combinerUnit->mRegister = 0xC0;
            break;
        case 1:
            combinerUnit->mRegister = 0xC8;
            break;
        case 2:
            combinerUnit->mRegister = 0xD0;
            break;
        case 3:
            combinerUnit->mRegister = 0xD8;
            break;
        case 4:
            combinerUnit->mRegister = 0xF0;
            break;
        case 5:
            combinerUnit->mRegister = 0xF8;
            break;
        default:
            break;
        }
    }
}

nn::gr::Texture::Texture()
{
    ((nn::gr::TextureUnit*)this)->initialize();
    mUnit0Type = 5;
    mCubeFaceAddresses[0] = 0;
    mCubeFaceAddresses[1] = 0;
    mCubeFaceAddresses[2] = 0;
    mCubeFaceAddresses[3] = 0;
    mCubeFaceAddresses[4] = 0;
    unk34 = 0;
    mTexture = this;
    mUnit1.mUnit.initialize();
    mUnit1.mIsEnabled = 0;
    mUnit1.mTexture = this;
    mUnit2.mUnit.initialize();
    mUnit2.mIsEnabled = 0;
    mUnit2.mTexCoordSource = 0;
    mUnit2.mTexture = this;
    mUnit3.mUnit.initialize();
    mUnit3.mIsEnabled = 0;
    mUnit3.mTexCoordSource = 0;
    mUnit3.mTexture = this;
}

void sead::PrimitiveRendererCtr::drawQuad(const sead::Matrix34f& model, const sead::Color4f& color0, const sead::Color4f& color1)
{
    changeDrawMode_(cPrimitiveDrawMode_Color, NULL);
    u32* command = mCommand;
    *command = mUserSymbol.mStart | (s32)0x80000000;
    command[1] = 0xF02C0;
    nn::gr::writeUniformMatrix34(&command[2], model, 0xBF02C1);
    mCommand = &command[16];
    u32* colorCommand = nn::gr::makeUniformColorCommand(&command[16], mColor0Symbol.mStart, color0);
    mCommand = colorCommand;
    mCommand = nn::gr::makeUniformColorCommand(colorCommand, mColor1Symbol.mStart, color1);
    drawMesh_(&mQuadMesh, mQuadMesh.mIndexStream, 0);
}

void sead::PrimitiveRendererCtr::drawTexturedQuad(const sead::Matrix34f& model, sead::TextureCtr* texture, const sead::Color4f& color0, const sead::Color4f& color1, const sead::Vector2f& uvSrc, const sead::Vector2f& uvSize)
{
    sead::TextureCtr* textureCtr = sead::DynamicCast<sead::TextureCtr>(texture);
    changeDrawMode_(cPrimitiveDrawMode_Texture, textureCtr);
    u32* command = mCommand;
    *command = mUserSymbol.mStart | (s32)0x80000000;
    command[1] = 0xF02C0;
    nn::gr::writeUniformMatrix34(&command[2], model, 0xBF02C1);
    mCommand = &command[16];
    u32* p = nn::gr::makeUniformColorCommand(&command[16], mColor0Symbol.mStart, color0);
    mCommand = p;
    u32* p2 = nn::gr::makeUniformColorCommand(p, mColor1Symbol.mStart, color1);
    mCommand = p2;
    s32 x9 = bits(uvSrc.x);
    s32 y = bits(uvSrc.y);
    *p2 = mUvSrcSymbol.mStart | (s32)0x80000000;
    p2[1] = (s32)(s32)0x804F02C0;
    (f32&)p2[2] = 0.0f;
    (f32&)p2[3] = 0.0f;
    p2[4] = y;
    p2[5] = x9;
    mCommand = &p2[6];
    s32 x10 = bits(uvSize.x);
    s32 y2 = bits(uvSize.y);
    p2[6] = mUvSizeSymbol.mStart | (s32)0x80000000;
    p2[7] = (s32)(s32)0x804F02C0;
    (f32&)p2[8] = 0.0f;
    (f32&)p2[9] = 0.0f;
    p2[10] = y2;
    p2[11] = x10;
    mCommand = &p2[12];
    drawMesh_(&mQuadMesh, mQuadMesh.mIndexStream, y2);
}

void sead::PrimitiveRendererCtr::setCamera(const sead::Camera& camera)
{
    copyMatrix(&mViewMatrix, (sead::Matrix34f*)&camera.mMatrix);
}

void sead::PrimitiveRendererCtr::createLine(sead::Heap* heap)
{
    allocMesh_(heap, &mLineMesh, 2, 2);
    sead::Vector3f* positions = mLineMesh.mPositions;
    positions->x = -0.5f;
    positions->y = 0.0f;
    positions->z = 0.0f;
    s32 position1 = (s32)((u8*)mLineMesh.mPositions + 0xC);
    field<f32>(position1, 0x0) = 0.5f;
    field<f32>(position1, 0x4) = 0.0f;
    field<f32>(position1, 0x8) = 0.0f;
    sead::Vector2f* texCoords = mLineMesh.mTexCoords;
    texCoords->x = 0.0f;
    texCoords->y = 0.5f;
    s32 texCoord1 = (s32)((u8*)mLineMesh.mTexCoords + 0x8);
    field<f32>(texCoord1, 0x0) = 1.0f;
    field<f32>(texCoord1, 0x4) = 0.5f;
    *mLineMesh.mColorRates = 0.0f;
    mLineMesh.mColorRates[1] = 1.0f;
    *mLineMesh.mIndices = 0;
    mLineMesh.mIndices[1] = 1;
    mLineMesh.mVertex.enableAttribute(mLineVertexSymbol, nngxGetPhysicalAddr(mLineMesh.mPositions), 0xB);
    mLineMesh.mVertex.enableAttribute(mLineTexCoordSymbol, nngxGetPhysicalAddr(mLineMesh.mTexCoords), 7);
    mLineMesh.mVertex.enableAttribute(mLineColorRateSymbol, nngxGetPhysicalAddr(mLineMesh.mColorRates), 3);
    mLineMesh.mIndexStream.mAddress = nngxGetPhysicalAddr(mLineMesh.mIndices);
    mLineMesh.mIndexStream.mCount = 2;
    mLineMesh.mIndexStream.mIsByte = false;
}

void sead::PrimitiveRendererCtr::setViewport(const sead::Viewport& viewport)
{
    ((sead::Viewport&)viewport).apply();
    ((sead::Viewport&)viewport).getOnFrameBufferSize(&mViewportSize, *sBoundFrameBuffer);
}

void sead::PrimitiveRendererCtr::setProjection(sead::Projection& projection)
{
    mProjectionMatrix.copy(*projection.getDeviceProjectionMatrix());
}

void sead::PrimitiveRendererCtr::prepare(sead::Heap* heap, void* shaderBinary, u32 shaderBinarySize)
{
    s32 vertices[1171];
    void* shader = newFromHeap(0x128E8, heap, -0x20);
    if (shader) new (shader) nn::gr::Shader();
    ((nn::gr::Shader*)shader)->setupBinary((nn::gr::ShaderBinary*)shaderBinary, 0, -1);
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mWvpSymbol, "wvp");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mUserSymbol, "user");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mColor0Symbol, "color0");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mColor1Symbol, "color1");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mUvSrcSymbol, "uv_src");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mUvSizeSymbol, "uv_size");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mVertexSymbol, "Vertex");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mTexCoordSymbol, "TexCoord0");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mColorRateSymbol, "ColorRate");
    sead::Heap* heap2 = heap;
    if (!heap2) heap2 = sead::Heap::getCurrent();
    s32 freeSize = vcall<s32>(heap2, 0x38, 4);
    u32* commandBuffer = (u32*)vcall<s32>(heap2, 0x14, freeSize, 4);
    mShaderCommand = commandBuffer;
    u32* commandEnd = ((nn::gr::Shader*)shader)->makeFullCommand(commandBuffer);
    sead::Heap* current2 = heap;
    if (!current2) current2 = sead::Heap::getCurrent();
    u32* shaderCommand = mShaderCommand;
    s32 commandNum = (s32)((u8*)commandEnd + -(s32)shaderCommand) >> 2;
    mShaderCommandNum = commandNum;
    mShaderCommand = (u32*)vcall<s32>(current2, 0x20, (s32)shaderCommand, commandNum << 2);
    ((nn::gr::Shader*)shader)->setupBinary((nn::gr::ShaderBinary*)shaderBinary, 0, 1);
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mLineWvpSymbol, "wvp");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mLineUserSymbol, "user");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mLineColor0Symbol, "color0");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mLineColor1Symbol, "color1");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mLineUvSrcSymbol, "uv_src");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mLineUvSizeSymbol, "uv_size");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mLineVertexSymbol, "Vertex");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mLineTexCoordSymbol, "TexCoord0");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mLineColorRateSymbol, "ColorRate");
    ((nn::gr::Shader*)shader)->searchBindSymbol(&mLineWidthSymbol, "dmp_Line.width");
    sead::Heap* heap3 = heap;
    if (!heap3) heap3 = sead::Heap::getCurrent();
    s32 lineFreeSize = vcall<s32>(heap3, 0x38, 4);
    u32* lineCommandBuffer = (u32*)vcall<s32>(heap3, 0x14, lineFreeSize, 4);
    mLineShaderCommand = lineCommandBuffer;
    u32* lineCommandEnd = ((nn::gr::Shader*)shader)->makeFullCommand(lineCommandBuffer);
    sead::Heap* current5 = heap;
    if (!current5) current5 = sead::Heap::getCurrent();
    u32* lineShaderCommand = mLineShaderCommand;
    s32 lineCommandNum = (s32)((u8*)lineCommandEnd + -(s32)lineShaderCommand) >> 2;
    mLineShaderCommandNum = lineCommandNum;
    mLineShaderCommand = (u32*)vcall<s32>(current5, 0x20, (s32)lineShaderCommand, lineCommandNum << 2);
    allocMesh_(heap, &mQuadMesh, 4, 6);
    constructArray(&vertices[1], (void*)&construct<sead::PrimitiveVertex>, 0x24, 4);
    sead::setQuadVertex((sead::PrimitiveVertex*)&vertices[1], mQuadMesh.mIndices);
    setUpMesh_(&mQuadMesh, (sead::PrimitiveVertex*)&vertices[1], 4, 6);
    createLine(heap);
    void* boxIndices = allocFromHeap(0xA, heap, 4);
    mBoxIndices = (u16*)boxIndices;
    field<u16>(boxIndices, 0x0) = 0;
    mBoxIndices[1] = 1;
    mBoxIndices[2] = 3;
    mBoxIndices[3] = 2;
    mBoxIndices[4] = 0;
    mBoxIndexStream.mAddress = nngxGetPhysicalAddr(mBoxIndices);
    mBoxIndexStream.mCount = 5;
    mBoxIndexStream.mIsByte = false;
    allocMesh_(heap, &mCubeMesh, 8, 0x24);
    constructArray(&vertices[1], (void*)&construct<sead::PrimitiveVertex>, 0x24, 8);
    sead::setCubeVertex((sead::PrimitiveVertex*)&vertices[1], mCubeMesh.mIndices);
    setUpMesh_(&mCubeMesh, (sead::PrimitiveVertex*)&vertices[1], 8, 0x24);
    allocMesh_(heap, &mSphereSmallMesh, 0x22, 0xC0);
    constructArray(&vertices[1], (void*)&construct<sead::PrimitiveVertex>, 0x24, 0x82);
    sead::setSphereVertex((sead::PrimitiveVertex*)&vertices[1], mSphereSmallMesh.mIndices, 8, 4);
    setUpMesh_(&mSphereSmallMesh, (sead::PrimitiveVertex*)&vertices[1], 0x22, 0xC0);
    allocMesh_(heap, &mSphereLargeMesh, 0x82, 0x300);
    constructArray(&vertices[1], (void*)&construct<sead::PrimitiveVertex>, 0x24, 0x82);
    sead::setSphereVertex((sead::PrimitiveVertex*)&vertices[1], mSphereLargeMesh.mIndices, 16, 8);
    setUpMesh_(&mSphereLargeMesh, (sead::PrimitiveVertex*)&vertices[1], 0x82, 0x300);
    allocMesh_(heap, &mDiskSmallMesh, 0x11, 0x30);
    constructArray(vertices, (void*)&construct<sead::PrimitiveVertex>, 0x24, 0x21);
    sead::setDiskVertex((sead::PrimitiveVertex*)vertices, mDiskSmallMesh.mIndices, 16);
    setUpMesh_(&mDiskSmallMesh, (sead::PrimitiveVertex*)vertices, 0x11, 0x30);
    allocMesh_(heap, &mDiskLargeMesh, 0x21, 0x60);
    constructArray(vertices, (void*)&construct<sead::PrimitiveVertex>, 0x24, 0x21);
    sead::setDiskVertex((sead::PrimitiveVertex*)vertices, mDiskLargeMesh.mIndices, 32);
    setUpMesh_(&mDiskLargeMesh, (sead::PrimitiveVertex*)vertices, 0x21, 0x60);
    mCircleSmallIndices = (u16*)allocFromHeap(0x22, heap, 4);
    s32 smallIndex = 0;
    s32 smallCount = 0;
    do {
        smallCount += 2;
        s32 v106 = smallIndex + 1;
        mCircleSmallIndices[smallIndex] = smallIndex;
        smallIndex = v106 + 1;
        mCircleSmallIndices[v106] = v106;
    } while (smallCount < 16);
    mCircleSmallIndices[16] = 0;
    mCircleSmallIndexStream.mAddress = nngxGetPhysicalAddr(mCircleSmallIndices);
    mCircleSmallIndexStream.mCount = 0x11;
    mCircleSmallIndexStream.mIsByte = false;
    mCircleLargeIndices = (u16*)allocFromHeap(0x42, heap, 4);
    s32 largeIndex = 0;
    s32 largeCount = 0;
    do {
        largeCount += 2;
        s32 v111 = largeIndex + 1;
        mCircleLargeIndices[largeIndex] = largeIndex;
        largeIndex = v111 + 1;
        mCircleLargeIndices[v111] = v111;
    } while (largeCount < 32);
    mCircleLargeIndices[32] = 0;
    mCircleLargeIndexStream.mAddress = nngxGetPhysicalAddr(mCircleLargeIndices);
    mCircleLargeIndexStream.mCount = 0x21;
    mCircleLargeIndexStream.mIsByte = false;
    allocMesh_(heap, &mCylinderSmallMesh, 0x22, 0xC0);
    constructArray(&vertices[1], (void*)&construct<sead::PrimitiveVertex>, 0x24, 0x42);
    sead::setCylinderVertex((sead::PrimitiveVertex*)&vertices[1], mCylinderSmallMesh.mIndices, 16);
    setUpMesh_(&mCylinderSmallMesh, (sead::PrimitiveVertex*)&vertices[1], 0x22, 0xC0);
    allocMesh_(heap, &mCylinderLargeMesh, 0x42, 0x180);
    constructArray(&vertices[1], (void*)&construct<sead::PrimitiveVertex>, 0x24, 0x42);
    sead::setCylinderVertex((sead::PrimitiveVertex*)&vertices[1], mCylinderLargeMesh.mIndices, 32);
    setUpMesh_(&mCylinderLargeMesh, (sead::PrimitiveVertex*)&vertices[1], 0x42, 0x180);
    mNoTexture.mUnit0Type = 5;
    mTexture.mUnit0.mMinFilter = 3;
    mTexture.mUnit0.mMagFilter = 1;
    mTexture.mUnit0Type = 0;
    mColorCombiner.setPassColor();
    mTextureCombiner.setModulateTexture();
    operator delete(shader);
}

void sead::PrimitiveRendererCtr::begin()
{
    mDrawMode = cPrimitiveDrawMode_None;
    mCurrentMesh = NULL;
    mCurrentTexture = NULL;
    nngxGetCmdlistParameteri(0x208, (s32*)&mCommand);
    u32* command = mCommand;
    mCommandStart = command;
    *command = 0;
    command[1] = 0xF0201;
    command[2] = 0;
    command[3] = 0xF0202;
    __aeabi_memclr(&command[4], 0x98);
    command[5] = (s32)(s32)0x823F0203;
    u32* p = &command[42];
    s32 i = 0;
    s32 j = 0xC;
    do {
        j--;
        p[1] = (s32)(s32)0x803F0232;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        *p = i;
        i++;
        p[5] = 0;
        p = &p[6];
    } while (j != 0);
    mCommand = &command[114];
}

void sead::setCubeVertex(sead::PrimitiveVertex* vertices, u16* indices)
{
    s32* sCubeVerticesGuard2 = (s32*)sCubeVerticesGuard;
    if (((s32)sCubeVerticesGuard2 & 1) == 0) {
        sCubeVerticesGuard2 = (s32*)__cxa_guard_acquire(&sCubeVerticesGuard);
        if (sCubeVerticesGuard2) {
            sCubeVertices[0].mPosition.x = -0.5f;
            sCubeVertices[0].mPosition.y = -0.5f;
            sCubeVertices[0].mPosition.z = -0.5f;
            sCubeVertices[0].mTexCoord.x = 0.0f;
            sCubeVertices[0].mTexCoord.y = 0.0f;
            sCubeVertices[0].mColorRate.r = 0.33333334f;
            sCubeVertices[0].mColorRate.g = 0.0f;
            sCubeVertices[0].mColorRate.b = 0.0f;
            sCubeVertices[0].mColorRate.a = 0.0f;
            sCubeVertices[0].mColorRate.clamp();
            sCubeVertices[1].mPosition.x = -0.5f;
            sCubeVertices[1].mPosition.y = 0.5f;
            sCubeVertices[1].mPosition.z = -0.5f;
            sCubeVertices[1].mTexCoord.x = 0.0f;
            sCubeVertices[1].mTexCoord.y = 1.0f;
            sCubeVertices[1].mColorRate.r = 0.0f;
            sCubeVertices[1].mColorRate.g = 0.0f;
            sCubeVertices[1].mColorRate.b = 0.0f;
            sCubeVertices[1].mColorRate.a = 0.0f;
            sCubeVertices[1].mColorRate.clamp();
            sCubeVertices[2].mPosition.x = -0.5f;
            sCubeVertices[2].mPosition.y = 0.5f;
            sCubeVertices[2].mPosition.z = 0.5f;
            sCubeVertices[2].mTexCoord.x = 1.0f;
            sCubeVertices[2].mTexCoord.y = 1.0f;
            sCubeVertices[2].mColorRate.r = 0.33333334f;
            sCubeVertices[2].mColorRate.g = 0.0f;
            sCubeVertices[2].mColorRate.b = 0.0f;
            sCubeVertices[2].mColorRate.a = 0.0f;
            sCubeVertices[2].mColorRate.clamp();
            sCubeVertices[3].mPosition.x = -0.5f;
            sCubeVertices[3].mPosition.y = -0.5f;
            sCubeVertices[3].mPosition.z = 0.5f;
            sCubeVertices[3].mTexCoord.x = 1.0f;
            sCubeVertices[3].mTexCoord.y = 0.0f;
            sCubeVertices[3].mColorRate.r = 0.6666667f;
            sCubeVertices[3].mColorRate.g = 0.0f;
            sCubeVertices[3].mColorRate.b = 0.0f;
            sCubeVertices[3].mColorRate.a = 0.0f;
            sCubeVertices[3].mColorRate.clamp();
            sCubeVertices[4].mPosition.x = 0.5f;
            sCubeVertices[4].mPosition.y = -0.5f;
            sCubeVertices[4].mPosition.z = 0.5f;
            sCubeVertices[4].mTexCoord.x = 0.0f;
            sCubeVertices[4].mTexCoord.y = 0.0f;
            sCubeVertices[4].mColorRate.r = 1.0f;
            sCubeVertices[4].mColorRate.g = 0.0f;
            sCubeVertices[4].mColorRate.b = 0.0f;
            sCubeVertices[4].mColorRate.a = 0.0f;
            sCubeVertices[4].mColorRate.clamp();
            sCubeVertices[5].mPosition.x = 0.5f;
            sCubeVertices[5].mPosition.y = 0.5f;
            sCubeVertices[5].mPosition.z = 0.5f;
            sCubeVertices[5].mTexCoord.x = 0.0f;
            sCubeVertices[5].mTexCoord.y = 1.0f;
            sCubeVertices[5].mColorRate.r = 0.6666667f;
            sCubeVertices[5].mColorRate.g = 0.0f;
            sCubeVertices[5].mColorRate.b = 0.0f;
            sCubeVertices[5].mColorRate.a = 0.0f;
            sCubeVertices[5].mColorRate.clamp();
            sCubeVertices[6].mPosition.x = 0.5f;
            sCubeVertices[6].mPosition.y = 0.5f;
            sCubeVertices[6].mPosition.z = -0.5f;
            sCubeVertices[6].mTexCoord.x = 1.0f;
            sCubeVertices[6].mTexCoord.y = 1.0f;
            sCubeVertices[6].mColorRate.r = 0.33333334f;
            sCubeVertices[6].mColorRate.g = 0.0f;
            sCubeVertices[6].mColorRate.b = 0.0f;
            sCubeVertices[6].mColorRate.a = 0.0f;
            sCubeVertices[6].mColorRate.clamp();
            sCubeVertices[7].mPosition.x = 0.5f;
            sCubeVertices[7].mPosition.y = -0.5f;
            sCubeVertices[7].mPosition.z = -0.5f;
            sCubeVertices[7].mTexCoord.x = 1.0f;
            sCubeVertices[7].mTexCoord.y = 0.0f;
            sCubeVertices[7].mColorRate.r = 0.6666667f;
            sCubeVertices[7].mColorRate.g = 0.0f;
            sCubeVertices[7].mColorRate.b = 0.0f;
            sCubeVertices[7].mColorRate.a = 0.0f;
            sCubeVertices[7].mColorRate.clamp();
            sCubeVerticesGuard2 = &sCubeVerticesGuard;
        }
    }
    if (vertices) memcpy(vertices, (void*)sCubeVertices, 0x120);
    if (!indices) return;
    memcpy(indices, (void*)sCubeIndices, 0x48);
}

void sead::setDiskVertex(sead::PrimitiveVertex* vertices, u16* indices, s32 division)
{
    f32 x;
    u16* p = indices;
    if (vertices) {
        s32 i = 0;
        if (division > 0) {
            do {
                x = (f32)i * 6.2831855f / (f32)division;
                sead::PrimitiveVertex* primitiveVertex = &vertices[i];
                primitiveVertex->mPosition.x = cosF(x) * 0.5f;
                f32 x8 = sinF(x) * 0.5f;
                f32 x9 = primitiveVertex->mPosition.x;
                primitiveVertex->mPosition.z = 0.0f;
                i++;
                primitiveVertex->mPosition.y = x8;
                primitiveVertex->mTexCoord.x = x9;
                primitiveVertex->mColorRate.r = 1.0f;
                primitiveVertex->mTexCoord.y = 1.0f - x8;
            } while (division > i);
        }
        sead::PrimitiveVertex* primitiveVertex2 = &vertices[division];
        primitiveVertex2->mPosition.x = 0.0f;
        primitiveVertex2->mPosition.y = 0.0f;
        primitiveVertex2->mPosition.z = 0.0f;
        primitiveVertex2->mTexCoord.x = 0.5f;
        primitiveVertex2->mTexCoord.y = 0.5f;
        primitiveVertex2->mColorRate.r = 0.0f;
    }
    if (p && division > 0) {
        s32 v5 = division;
        s32 j = 1;
        s32 k = 0;
        do {
            *p = k;
            p[2] = division;
            p[1] = j % division;
            v5--;
            j++;
            p = &p[3];
            k++;
        } while (v5 != 0);
    }
}

void sead::setQuadVertex(sead::PrimitiveVertex* vertices, u16* indices)
{
    s32* sQuadVerticesGuard2 = (s32*)sQuadVerticesGuard;
    if (((s32)sQuadVerticesGuard2 & 1) == 0) {
        sQuadVerticesGuard2 = (s32*)__cxa_guard_acquire(&sQuadVerticesGuard);
        if (sQuadVerticesGuard2) {
            sQuadVertices[0].mPosition.z = 0.0f;
            sQuadVertices[0].mPosition.x = -0.5f;
            sQuadVertices[0].mPosition.y = 0.5f;
            sQuadVertices[0].mTexCoord.x = 0.0f;
            sQuadVertices[0].mTexCoord.y = 1.0f;
            sQuadVertices[0].mColorRate.r = 0.0f;
            sQuadVertices[0].mColorRate.g = 0.0f;
            sQuadVertices[0].mColorRate.b = 0.0f;
            sQuadVertices[0].mColorRate.a = 0.0f;
            sQuadVertices[0].mColorRate.clamp();
            sQuadVertices[1].mPosition.x = 0.5f;
            sQuadVertices[1].mPosition.y = 0.5f;
            sQuadVertices[1].mPosition.z = 0.0f;
            sQuadVertices[1].mTexCoord.x = 1.0f;
            sQuadVertices[1].mTexCoord.y = 1.0f;
            sQuadVertices[1].mColorRate.r = 0.0f;
            sQuadVertices[1].mColorRate.g = 0.0f;
            sQuadVertices[1].mColorRate.b = 0.0f;
            sQuadVertices[1].mColorRate.a = 0.0f;
            sQuadVertices[1].mColorRate.clamp();
            sQuadVertices[2].mPosition.x = -0.5f;
            sQuadVertices[2].mPosition.y = -0.5f;
            sQuadVertices[2].mPosition.z = 0.0f;
            sQuadVertices[2].mTexCoord.x = 0.0f;
            sQuadVertices[2].mTexCoord.y = 0.0f;
            sQuadVertices[2].mColorRate.r = 1.0f;
            sQuadVertices[2].mColorRate.g = 0.0f;
            sQuadVertices[2].mColorRate.b = 0.0f;
            sQuadVertices[2].mColorRate.a = 0.0f;
            sQuadVertices[2].mColorRate.clamp();
            sQuadVertices[3].mPosition.x = 0.5f;
            sQuadVertices[3].mPosition.y = -0.5f;
            sQuadVertices[3].mPosition.z = 0.0f;
            sQuadVertices[3].mTexCoord.x = 1.0f;
            sQuadVertices[3].mTexCoord.y = 0.0f;
            sQuadVertices[3].mColorRate.r = 1.0f;
            sQuadVertices[3].mColorRate.g = 0.0f;
            sQuadVertices[3].mColorRate.b = 0.0f;
            sQuadVertices[3].mColorRate.a = 0.0f;
            sQuadVertices[3].mColorRate.clamp();
            sQuadVerticesGuard2 = &sQuadVerticesGuard;
        }
    }
    if (vertices) memcpy(vertices, (void*)sQuadVertices, 0x90);
    if (!indices) return;
    memcpy(indices, (void*)sQuadIndices, 0xC);
}

void sead::setSphereVertex(sead::PrimitiveVertex* vertices, u16* indices, s32 xDivision, s32 yDivision)
{
    if (vertices) {
        for (s32 i = 0; i < yDivision; i++) {
            f32 latitude = ((f32)(i + 1) / ((f32)yDivision + 1.0f) - 0.5f) * 3.1415927f;
            f32 height = sinF(latitude) * 0.5f;
            f32 ringRadius = cosF(latitude) * 0.5f;
            s32 j = 0;
            if (xDivision > 0) {
                do {
                    s32 vertexIndex = i * xDivision + j;
                    f32 longitude = (f32)j * 6.2831855f / (f32)xDivision;
                    if ((i & 1) == 0) longitude = longitude - 6.2831855f / (f32)xDivision * 0.5f;
                    f32 positionX = cosF(longitude) * ringRadius;
                    s32 column0 = j;
                    f32 positionZ = sinF(longitude) * ringRadius;
                    j++;
                    sead::PrimitiveVertex* primitiveVertex = &vertices[vertexIndex];
                    primitiveVertex->mPosition.x = positionX;
                    primitiveVertex->mPosition.y = height;
                    primitiveVertex->mPosition.z = positionZ;
                    primitiveVertex->mTexCoord.x = height + 0.5f;
                    primitiveVertex->mTexCoord.y = (f32)column0 / (f32)xDivision;
                    primitiveVertex->mColorRate.r = 0.5f - height;
                } while (j < xDivision);
            }
        }
        sead::PrimitiveVertex* primitiveVertex2 = &vertices[xDivision * yDivision];
        primitiveVertex2->mPosition.x = 0.0f;
        primitiveVertex2->mPosition.y = -0.5f;
        primitiveVertex2->mPosition.z = 0.0f;
        primitiveVertex2->mTexCoord.x = 0.0f;
        primitiveVertex2->mTexCoord.y = 0.5f;
        primitiveVertex2->mColorRate.r = 1.0f;
        s32 topIndex = xDivision * yDivision + 1;
        sead::PrimitiveVertex* primitiveVertex3 = &vertices[topIndex];
        primitiveVertex3->mPosition.x = 0.0f;
        primitiveVertex3->mPosition.y = 0.5f;
        primitiveVertex3->mPosition.z = 0.0f;
        primitiveVertex3->mTexCoord.x = 1.0f;
        primitiveVertex3->mTexCoord.y = 0.5f;
        primitiveVertex3->mColorRate.r = 0.0f;
    }
    if (indices) {
        if (xDivision > 0) {
            u16* bottomIndices = indices;
            s32 restNum = xDivision;
            s32 k = 1;
            s32 m = 0;
            do {
                *bottomIndices = xDivision * yDivision;
                bottomIndices[1] = m;
                bottomIndices[2] = k % xDivision;
                restNum--;
                k++;
                m++;
                bottomIndices = &bottomIndices[3];
            } while (restNum != 0);
        }
        s32 ringNum = yDivision - 1;
        s32 v14 = ringNum;
        for (s32 n = 0; ringNum > n; n++) {
            s32 isOddRing = n - (n + ((u32)n >> 0x1F) & ~1);
            if (xDivision > 0) {
                s32 nextColumn = 1;
                s32 column = 0;
                s32 restNum2 = xDivision;
                u16* ringIndices = &indices[(n * 6 + 3) * xDivision];
                s32 nextRing = n + 1;
                do {
                    *ringIndices = n * xDivision + column;
                    s32 upperIndex = nextRing * xDivision + (column + isOddRing) % xDivision;
                    ringIndices[1] = upperIndex;
                    s32 lowerIndex = n * xDivision + nextColumn % xDivision;
                    ringIndices[2] = lowerIndex;
                    ringIndices[3] = upperIndex;
                    ringIndices[5] = lowerIndex;
                    restNum2--;
                    ringIndices[4] = nextRing * xDivision + (nextColumn + isOddRing) % xDivision;
                    nextColumn++;
                    column++;
                    ringIndices = &ringIndices[6];
                } while (restNum2 != 0);
            }
            ringNum = v14;
        }
        if (xDivision > 0) {
            s32 restNum3 = xDivision;
            s32 nextColumn2 = 1;
            s32 column2 = 0;
            u16* topIndices = &indices[xDivision * 3 + xDivision * ringNum * 6];
            do {
                *topIndices = xDivision * yDivision + 1;
                s32 v25 = nextColumn2 % xDivision;
                restNum3--;
                nextColumn2++;
                topIndices[1] = xDivision * v14 + v25;
                s32 v26 = xDivision * v14 + column2;
                column2++;
                topIndices[2] = v26;
                topIndices = &topIndices[3];
            } while (restNum3 != 0);
        }
    }
}

void sead::setCylinderVertex(sead::PrimitiveVertex* vertices, u16* indices, s32 division)
{
    s32 capIndexNum = division * 3;
    if (vertices) {
        s32 i = 0;
        if (division > 0) {
            do {
                f32 angle = (f32)i * 6.2831855f / (f32)division;
                sead::PrimitiveVertex* primitiveVertex = &vertices[i];
                primitiveVertex->mPosition.x = cosF(angle) * 0.5f;
                f32 positionZ = sinF(angle) * -0.5f;
                primitiveVertex->mPosition.z = positionZ;
                primitiveVertex->mPosition.y = 0.5f;
                primitiveVertex->mTexCoord.x = primitiveVertex->mPosition.x;
                primitiveVertex->mTexCoord.y = 1.0f - positionZ;
                primitiveVertex->mColorRate.r = 0.0f;
                s32 bottomIndex = i + division + 1;
                sead::PrimitiveVertex* primitiveVertex2 = &vertices[bottomIndex];
                primitiveVertex2->mPosition.x = cosF(angle) * 0.5f;
                i++;
                primitiveVertex2->mPosition.z = sinF(angle) * -0.5f;
                primitiveVertex2->mPosition.y = -0.5f;
                primitiveVertex2->mTexCoord.x = primitiveVertex->mPosition.x;
                primitiveVertex2->mTexCoord.y = 1.0f - primitiveVertex->mPosition.z;
                primitiveVertex2->mColorRate.r = 1.0f;
            } while (division > i);
        }
        sead::PrimitiveVertex* primitiveVertex3 = &vertices[division];
        primitiveVertex3->mPosition.x = 0.0f;
        primitiveVertex3->mPosition.y = 0.5f;
        primitiveVertex3->mPosition.z = 0.0f;
        primitiveVertex3->mTexCoord.x = 0.5f;
        primitiveVertex3->mTexCoord.y = 0.5f;
        primitiveVertex3->mColorRate.r = 0.0f;
        s32 bottomCenter = division * 2 + 1;
        sead::PrimitiveVertex* primitiveVertex4 = &vertices[bottomCenter];
        primitiveVertex4->mPosition.x = 0.0f;
        primitiveVertex4->mPosition.y = -0.5f;
        primitiveVertex4->mPosition.z = 0.0f;
        primitiveVertex4->mTexCoord.x = 0.5f;
        primitiveVertex4->mTexCoord.y = 0.5f;
        primitiveVertex4->mColorRate.r = 1.0f;
    }
    if (indices) {
        if (division > 0) {
            u16* topIndices = indices;
            s32 restNum = division;
            s32 j = 1;
            u16* bottomIndices = &topIndices[capIndexNum];
            s32 k = 0;
            do {
                *topIndices = k;
                s32 nextIndex = j % division;
                topIndices[1] = nextIndex;
                topIndices[2] = division;
                *bottomIndices = k + division + 1;
                restNum--;
                j++;
                bottomIndices[1] = division * 2 + 1;
                bottomIndices[2] = nextIndex + division + 1;
                topIndices = &topIndices[3];
                k++;
                bottomIndices = &bottomIndices[3];
            } while (restNum != 0);
        }
        if (division > 0) {
            s32 restNum2 = division;
            s32 m = 1;
            s32 n = 0;
            u16* sideIndices = &indices[capIndexNum * 2];
            do {
                s32 lowerIndex = n + division + 1;
                *sideIndices = n;
                sideIndices[1] = lowerIndex;
                s32 nextIndex2 = m % division;
                sideIndices[4] = lowerIndex;
                sideIndices[2] = nextIndex2;
                sideIndices[3] = nextIndex2;
                sideIndices[5] = nextIndex2 + division + 1;
                restNum2--;
                m++;
                n++;
                sideIndices = &sideIndices[6];
            } while (restNum2 != 0);
        }
    }
}

u32* nn::gr::Texture::makeUnit0Command(u32* command, bool addsDummy)
{
    u32* nextCommand;
    if (addsDummy) command = mTexture->makeEnableCommand(command, true);
    *command = field<s32>(this, 0x16) & 0xFFFFFF | mUnit0.mBorderAlpha << 0x18;
    command[1] = 0xF0081;
    command[2] = ror(field<s32>(this, 0x4), 16);
    command[3] = 0xF0082;
    u8 unit0Type = mUnit0Type;
    u8 minFilter = mUnit0.mMinFilter;
    u32* samplerCommand = &command[4];
    s32 v2 = unit0Type;
    s32 v3 = 2;
    if (v2 != v3) {
        v2 = unit0Type;
        v3 = 4;
    }
    s32 isShadow = v2 == v3 ? 1 : 0;
    s32 v5 = minFilter;
    s32 v6 = 3;
    if (v5 != v6) {
        v5 = minFilter;
        v6 = 4;
        if (v5 != v6) {
            v5 = minFilter;
            v6 = 5;
        }
    }
    u8 format = mUnit0.mFormat;
    u8 wrapS = mUnit0.mWrapS;
    s32 samplerBits = (v5 == v6 ? 1 : 0) << 2 | mUnit0.mMagFilter << 1 | (format != 0xC ? 0 : 2) << 4;
    u8 wrapT = mUnit0.mWrapT;
    s32 v8 = minFilter;
    s32 v9 = 2;
    if (v8 != v9) {
        v8 = minFilter;
        v9 = 5;
    }
    *samplerCommand = samplerBits | wrapT << 8 | wrapS << 0xC | isShadow << 0x14 | (v8 == v9 ? 1 : 0) << 0x18 | unit0Type << 0x1C;
    samplerCommand[1] = 0xF0083;
    u8 minFilter2 = mUnit0.mMinFilter;
    s32 v10 = minFilter2;
    s32 v11 = 3;
    if (v10 != v11) {
        v10 = minFilter2;
        v11 = 0;
    }
    s32 fixedLodBias = 0;
    if (v10 == v11) {
        samplerCommand[2] = fixedLodBias;
        samplerCommand[3] = 0xF0084;
        nextCommand = &samplerCommand[4];
    } else {
        f32 lodBias = mUnit0.mLodBias;
        if (lodBias != 0.0f && 0xFF != (s32)((u32)(bits(lodBias) << 1) >> 0x18)) {
            f32 scaledLodBias = (lodBias + 16.0f) * 256.0f;
            if (scaledLodBias < 0.0f) {
                scaledLodBias = 0.0f;
            } else if (scaledLodBias >= 8192.0f) {
                scaledLodBias = 8191.0f;
            }
            fixedLodBias = scaledLodBias >= 4096.0f ? toUInt(scaledLodBias - 4096.0f) : toUInt(scaledLodBias + 4096.0f);
        }
        samplerCommand[2] = fixedLodBias | mUnit0.mMaxLevel << 16 | mUnit0.mMinLevel << 0x18;
        samplerCommand[3] = 0xF0084;
        nextCommand = &samplerCommand[4];
    }
    u8 unit0Type2 = mUnit0Type;
    if (unit0Type2 != 0 && unit0Type2 != 3 && unit0Type2 != 2) {
        if (unit0Type2 == 1 || unit0Type2 == 4) {
            *nextCommand = mCubeFaceAddresses[0] >> 3;
            nextCommand[1] = 0xF0085;
            nextCommand[2] = (s32)0xE03FFFFF & mCubeFaceAddresses[1] >> 3;
            nextCommand[3] = 0xF0086;
            nextCommand[4] = (s32)0xE03FFFFF & mCubeFaceAddresses[2] >> 3;
            nextCommand[5] = 0xF0087;
            s32 v13 = 0xF0087 - ((s32)0xE03FFFFF >> 0x1D);
            nextCommand[6] = (s32)0xE03FFFFF & mCubeFaceAddresses[3] >> 3;
            nextCommand[7] = v13;
            s32 v14 = v13 - ((s32)0xE03FFFFF >> 0x1D);
            nextCommand[8] = (s32)0xE03FFFFF & mCubeFaceAddresses[4] >> 3;
            nextCommand[9] = v14;
            u32* p3 = &nextCommand[10];
            nextCommand = &p3[2];
            *p3 = (s32)0xE03FFFFF & (u32)unk34 >> 3;
            p3[1] = v14 - ((s32)0xE03FFFFF >> 0x1D);
        }
    } else {
        *nextCommand = mUnit0.mAddress >> 3;
        nextCommand[1] = 0xF0085;
        nextCommand = &nextCommand[2];
    }
    *nextCommand = mUnit0.mFormat;
    nextCommand[1] = 0xF008E;
    return &nextCommand[2];
}

u32* nn::gr::TextureSubUnit::makeUnit1Command(u32* command, bool addsDummy)
{
    u32* nextCommand;
    if (addsDummy) command = mTexture->makeEnableCommand(command, true);
    *command = field<s32>(this, 0x16) & 0xFFFFFF | mUnit.mBorderAlpha << 0x18;
    command[1] = 0xF0091;
    command[2] = ror(field<s32>(this, 0x4), 16);
    command[3] = 0xF0092;
    u32* samplerCommand = &command[3];
    u8 minFilter = mUnit.mMinFilter;
    u8 format = mUnit.mFormat;
    u8 wrapS = mUnit.mWrapS;
    s32 samplerBits = (minFilter == 3 || minFilter == 4 || minFilter == 5 ? 1 : 0) << 2 | mUnit.mMagFilter << 1 | (format != 0xC ? 0 : 2) << 4;
    u8 wrapT = mUnit.mWrapT;
    s32 v3 = minFilter;
    s32 v4 = 2;
    if (v3 != v4) {
        v3 = minFilter;
        v4 = 5;
    }
    samplerCommand[1] = samplerBits | wrapT << 8 | wrapS << 0xC | (v3 == v4 ? 1 : 0) << 0x18 | mIsEnabled << 0x1C;
    samplerCommand[2] = 0xF0093;
    u8 minFilter2 = mUnit.mMinFilter;
    s32 fixedLodBias = 0;
    if (minFilter2 == 3 || minFilter2 == 0) {
        samplerCommand[3] = fixedLodBias;
        samplerCommand[4] = 0xF0094;
        nextCommand = &samplerCommand[5];
    } else {
        f32 lodBias = mUnit.mLodBias;
        if (lodBias != 0.0f && 0xFF != (s32)((u32)(bits(lodBias) << 1) >> 0x18)) {
            f32 scaledLodBias = (lodBias + 16.0f) * 256.0f;
            if (scaledLodBias < 0.0f) {
                scaledLodBias = 0.0f;
            } else if (scaledLodBias >= 8192.0f) {
                scaledLodBias = 8191.0f;
            }
            fixedLodBias = scaledLodBias >= 4096.0f ? toUInt(scaledLodBias - 4096.0f) : toUInt(scaledLodBias + 4096.0f);
        }
        samplerCommand[3] = fixedLodBias | mUnit.mMaxLevel << 16 | mUnit.mMinLevel << 0x18;
        samplerCommand[4] = 0xF0094;
        nextCommand = &samplerCommand[5];
    }
    *nextCommand = mUnit.mAddress >> 3;
    nextCommand[1] = 0xF0095;
    nextCommand[2] = mUnit.mFormat;
    nextCommand[3] = 0xF0096;
    return &nextCommand[4];
}

u32* nn::gr::Texture::makeCommand(u32* command, bool addsDummy)
{
    return mUnit2.makeUnit2Command(mUnit1.makeUnit1Command(makeUnit0Command(makeEnableCommand(command, addsDummy), false), false), false);
}

void sead::Viewport::apply()
{
    const sead::FrameBufferCtr& frameBuffer = *sBoundFrameBuffer;
    sead::Vector2f position;
    sead::Vector2f size;
    getOnFrameBufferPos(&position, frameBuffer);
    getOnFrameBufferSize(&size, frameBuffer);
    sGraphics->setViewportImpl_(position.x, position.y, size.x, size.y);
    sGraphics->setScissorImpl_(position.x, position.y, size.x, size.y);
}
