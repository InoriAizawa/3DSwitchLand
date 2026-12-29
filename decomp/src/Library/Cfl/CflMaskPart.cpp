#include "Library/Cfl/CflMaskPart.hpp"

#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/Cfl/CflCharInfoGet.hpp"
#include "Library/Cfl/CflCombiner.hpp"
#include "Library/Cfl/CflDatabaseSave.hpp"
#include "Library/Cfl/CflHiddenDatabase.hpp"
#include "Library/Cfl/CflMatrix.hpp"
#include "Library/Cfl/CflMatrixTranslation.hpp"
#include "Library/Cfl/CflResourceKind.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Cfl/CflTextureFormat.hpp"
#include "Library/Cfl/Manager.hpp"
#include "Library/Cfl/MiiIcon.hpp"
#include "Library/Crt/MemoryClear.hpp"
#include "Library/Message/LmsBinary.hpp"
#include "Library/Nn/DateTime.hpp"
#include "Library/Nn/ExpHeap.hpp"
#include "Library/Nn/FndExpHeap.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/GxlowVram.hpp"
#include "Library/Nn/NngxAddCmdlist.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/NngxTextureCube.hpp"
#include "Library/Nn/NngxTextureObject.hpp"
#include "Library/Nn/NngxUniform.hpp"
#include "Library/Nn/Texture.hpp"
#include "Library/Nn/TextureCollection.hpp"
#include "Library/Nn/TextureNodeType.hpp"
#include "Library/Nw/Matrix44f.hpp"
#include "Library/Nw/TextureImage.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Library/Sead/ListNode.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "System/PhotoWriterThread.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

extern u8 cCflMaskPartIndices[4];
extern s32 cCflConstantCombinerCommand[4];
extern s32 cCflTextureAlphaCombinerCommand[4];
extern s32 cCflTextureCombinerCommand[4];
extern s32 cCflPassCombinerCommand[20];
extern u8 data_003A8114[];

void glCopyTexImage2D(s32 target, s32 level, s32 internalFormat, s32 x, s32 y, s32 width, s32 height)
{
    s32 activeTexture2;
    void* textureCube;
    s32 v = y;
    nngx::ContextState* sContextState2 = sContextState;
    s32 memoryArea = 0x1010000;
    s32 v3 = (u32)target >> 16 << 16;
    if (v3 != 0 && v3 != 0x10000) {
        if (v3 == 0x20000) {
            memoryArea = 0x2020000;
        } else {
            if (v3 != 0x30000) return;
            memoryArea = 0x2030000;
        }
    }
    nngx::TextureState* sTextureState2 = sTextureState;
    s32 v4 = (u16)target - 0x8517;
    if ((u16)target != 0x8517) {
        if ((u16)target > 0x8517) {
            if (v4 != 1 && v4 != 2 && v4 != 3) return;
        } else {
            s32 v5 = (u16)target - 0xDE1;
            if (v5 == 0) {
                s32 activeTexture = sContextState2->mActiveTexture;
                void* texture2D = sContextState2->mTextureBindings2D[activeTexture] != 0 ? (void*)sTextureState2->mBoundTextures2D[activeTexture]->mObject : (void*)sTextureState2->mDefaultTexture2D;
                nngx::copyTexImage((nngx::Texture*)texture2D, (nngx::TextureImage*)((u8*)texture2D + 0x34), level == 0 ? 1 : -level, internalFormat, x, v, width, height, memoryArea);
                goto L41;
            }
            if (v5 - 0x7400 != 0x334 && v5 - 0x7734 != 1) return;
        }
    }
    activeTexture2 = sContextState2->mActiveTexture;
    textureCube = sContextState2->mTextureBindingsCube[activeTexture2] != 0 ? (void*)sTextureState2->mBoundTexturesCube[activeTexture2]->mObject : (void*)sTextureState2->mDefaultTextureCube;
    nngx::copyTexImage((nngx::Texture*)textureCube, (nngx::TextureImage*)((u8*)textureCube + (u16)target * 68 - 0x235960), level == 0 ? 1 : -level, internalFormat, x, v, width, height, memoryArea);
L41:;
    s32 dirtyBit = sContextState2->mActiveTexture + 0xA;
    v = (u32)dirtyBit >> 5;
    field<s32>(sContextState2, v * 4) = field<s32>(sContextState2, v * 4) | lsl(1, dirtyBit & 0x1F);
}

void glBindTexture(s32 target, s32 texture)
{
    s32 b28;
    s32 id2;
    s32 v8;
    s32 id;
    s32 v3;
    s32 id3;
    s32 v16;
    s32 v18;
    s32 v12;
    s32 textures2D;
    s32 texturesCube;
    s32 id4;
    s32 v35;
    s32 v37;
    s32 v31;
    nngx::TextureNode* next = NULL;
    nngx::TextureNode* textureNode = next;
    nngx::ContextState* sContextState2 = sContextState;
    s32 v = (s32)((u8*)sTextureState + (texture & 0x1FF) * 4);
    void* sNngxAllocator2 = sNngxAllocator;
    if (target != 0x661F) {
        if (target > 0x661F) {
            if (target - 0x661F != 9) {
                if (target - 0x661F > 9) {
                    if (target - 0x661F != 0xE) {
                        if (target - 0x661F > 0xE) {
                            if (target - 0x661F != 0xF && target - 0x661F != 16) {
                                if (target - 0x821F != 0x2F4 || sContextState2->mTextureBindingsCube[sContextState2->mActiveTexture] == texture) return;
                                if (texture != 0) {
                                    next = (nngx::TextureNode*)field<s32>(v, 0x10);
                                    if (next) {
                                        for (;;) {
                                            id = next->mId;
                                            if (id == texture) break;
                                            next = next->mNext;
                                            if (!next) goto LBD;
                                        }
                                        if (next && id == texture) {
                                            if (next->mObject) goto LD7;
                                            next->mObject = nngx::createTextureCube(texture);
                                            next->mType = cTextureNodeType_Cube;
                                            goto LD7;
                                        }
                                    }
                                LBD:;
                                    if (!sNngxAllocator2) {
                                        v3 = 0;
                                    } else {
                                        v3 = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 16);
                                    }
                                    next = (nngx::TextureNode*)v3;
                                    nngx::TextureCube* textureCube = nngx::createTextureCube(texture);
                                    next->mId = texture;
                                    next->mNext = textureNode;
                                    next->mObject = textureCube;
                                    next->mType = cTextureNodeType_Cube;
                                    nngx::addTextureNode(next, texture);
                                }
                            LD7:;
                                nngx::TextureState* sTextureState2 = sTextureState;
                                nngx::TextureNode* boundCollection = sTextureState2->mBoundCollection;
                                if (!boundCollection) {
                                    sTextureState2->mDefaultCollection->mTexturesCube[sContextState2->mActiveTexture] = texture;
                                } else {
                                    field<s32>(boundCollection->mObject, sContextState2->mActiveTexture * 4 + 0x10) = texture;
                                }
                                sContextState2->mTextureBindingsCube[sContextState2->mActiveTexture] = texture;
                                sTextureState2->mBoundTexturesCube[sContextState2->mActiveTexture] = next;
                                s32 v6 = sContextState2->mActiveTexture + 0xA;
                                field<s32>(sContextState2, ((u32)v6 >> 5) * 4) = field<s32>(sContextState2, ((u32)v6 >> 5) * 4) | lsl(1, v6 & 0x1F);
                                return;
                            }
                        } else if (target - 0x661F != 0xA && target - 0x661F != 0xB && target - 0x661F != 0xC && target - 0x661F != 0xD) {
                            return;
                        }
                    }
                } else {
                    switch (target - 0x661F) {
                    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
                        break;
                    case 0: default:
                        return;
                    }
                }
            }
        } else if (target != 0x6616) {
            if (target > 0x6616) {
                switch (target - 0x6616) {
                case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
                    break;
                case 0: default:
                    return;
                }
            } else if (target != 0x6612) {
                if (target > 0x6612) {
                    if (target - 0x6612 != 1 && target - 0x6612 != 2 && target - 0x6612 != 3) return;
                } else {
                    if (target - 0xD00 == 0xE1) {
                        if (sContextState2->mTextureBindings2D[sContextState2->mActiveTexture] == texture) return;
                        if (texture != 0) {
                            next = (nngx::TextureNode*)field<s32>(v, 0x10);
                            if (next) {
                                for (;;) {
                                    id2 = next->mId;
                                    if (id2 == texture) break;
                                    next = next->mNext;
                                    if (!next) goto L7D;
                                }
                                if (next && id2 == texture) {
                                    if (next->mObject) goto L97;
                                    next->mObject = nngx::createTexture2D(texture);
                                    next->mType = (TextureNodeType)(s32)textureNode;
                                    goto L97;
                                }
                            }
                        L7D:;
                            if (!sNngxAllocator2) {
                                v8 = 0;
                            } else {
                                v8 = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 16);
                            }
                            next = (nngx::TextureNode*)v8;
                            next->mObject = nngx::createTexture2D(texture);
                            next->mType = (TextureNodeType)(s32)textureNode;
                            next->mId = texture;
                            next->mNext = textureNode;
                            nngx::addTextureNode(next, texture);
                        }
                    L97:;
                        nngx::TextureState* sTextureState3 = sTextureState;
                        nngx::TextureNode* boundCollection2 = sTextureState3->mBoundCollection;
                        if (!boundCollection2) {
                            sTextureState3->mDefaultCollection->mTextures2D[sContextState2->mActiveTexture] = texture;
                        } else {
                            field<s32>(boundCollection2->mObject, sContextState2->mActiveTexture * 4 + 0x4) = texture;
                        }
                        sContextState2->mTextureBindings2D[sContextState2->mActiveTexture] = texture;
                        sTextureState3->mBoundTextures2D[sContextState2->mActiveTexture] = next;
                        s32 v11 = sContextState2->mActiveTexture + 0xA;
                        field<s32>(sContextState2, ((u32)v11 >> 5) * 4) = field<s32>(sContextState2, ((u32)v11 >> 5) * 4) | lsl(1, v11 & 0x1F);
                        return;
                    }
                    if (target - 0x65E1 == 0x1F) {
                        if (sContextState2->mTextureCollectionBinding == texture) return;
                        if (texture != 0) {
                            next = (nngx::TextureNode*)field<s32>(v, 0x10);
                            if (next) {
                                for (;;) {
                                    id3 = next->mId;
                                    if (id3 == texture) break;
                                    next = next->mNext;
                                    if (!next) goto L107;
                                }
                                if (next && id3 == texture) {
                                    if (next->mObject) goto L13D;
                                    if (!sNngxAllocator2) {
                                        v12 = 0;
                                    } else {
                                        v12 = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 0x9C);
                                    }
                                    void* collection = (void*)v12;
                                    if (collection) {
                                        __aeabi_memclr(collection, 0x9C);
                                        field<s32>(collection, 0x0) = texture;
                                    }
                                    next->mType = cTextureNodeType_Collection;
                                    next->mObject = collection;
                                    goto L13D;
                                }
                            }
                        L107:;
                            if (!sNngxAllocator2) {
                                v16 = 0;
                            } else {
                                v16 = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 16);
                            }
                            void* sNngxAllocator3 = sNngxAllocator;
                            next = (nngx::TextureNode*)v16;
                            if (!sNngxAllocator3) {
                                v18 = 0;
                            } else {
                                v18 = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator3)(0x10000, 0x100, 0, 0x9C);
                            }
                            void* newCollection = (void*)v18;
                            if (newCollection) {
                                __aeabi_memclr(newCollection, 0x9C);
                                field<s32>(newCollection, 0x0) = texture;
                            }
                            next->mType = cTextureNodeType_Collection;
                            next->mId = texture;
                            next->mNext = textureNode;
                            next->mObject = newCollection;
                            nngx::addTextureNode(next, texture);
                        }
                    L13D:;
                        nngx::TextureState* sTextureState4 = sTextureState;
                        s32 isLutChanged = 0;
                        s32 lutIndex = isLutChanged;
                        do {
                            s32 lut = texture != 0 ? field<s32>(next->mObject, lutIndex * 4 + 0x1C) : sTextureState4->mDefaultCollection->mLuts[lutIndex];
                            s32 v25 = (s32)((u8*)sContextState2 + lutIndex * 4);
                            if (field<s32>(v25, 0x74) != lut) {
                                field<s32>(v25, 0x74) = lut;
                                if (lut == 0) {
                                    sTextureState4->mBoundLuts[lutIndex] = textureNode;
                                } else {
                                    nngx::TextureNode* nodes = sTextureState4->mNodes[(lut & 0x1FF)];
                                    if (nodes) {
                                        while (nodes->mId != lut) {
                                            nodes = nodes->mNext;
                                            if (!nodes) break;
                                        }
                                    }
                                    sTextureState4->mBoundLuts[lutIndex] = nodes;
                                }
                                isLutChanged = 1;
                            }
                            lutIndex++;
                        } while (lutIndex < 32);
                        s32 i = 0;
                        if (isLutChanged != 0) sContextState2->mDirtyFlags |= 0x4000;
                        do {
                            if (texture == 0) {
                                nngx::TextureCollection* defaultCollection = sTextureState4->mDefaultCollection;
                                textures2D = defaultCollection->mTextures2D[i];
                                texturesCube = defaultCollection->mTexturesCube[i];
                            } else {
                                void* object = next->mObject;
                                textures2D = field<s32>(object, i * 4 + 0x4);
                                texturesCube = field<s32>(object, i * 4 + 0x10);
                            }
                            s32 v26 = (s32)((u8*)sContextState2 + i * 4);
                            if (field<s32>(v26, 0x5C) != textures2D || field<s32>(v26, 0x68) != texturesCube) {
                                field<s32>(v26, 0x5C) = textures2D;
                                if (textures2D == 0) {
                                    sTextureState4->mBoundTextures2D[i] = textureNode;
                                } else {
                                    nngx::TextureNode* nodes2 = sTextureState4->mNodes[(textures2D & 0x1FF)];
                                    if (nodes2) {
                                        while (nodes2->mId != textures2D) {
                                            nodes2 = nodes2->mNext;
                                            if (!nodes2) break;
                                        }
                                    }
                                    sTextureState4->mBoundTextures2D[i] = nodes2;
                                }
                                field<s32>(v26, 0x68) = texturesCube;
                                if (texturesCube == 0) {
                                    sTextureState4->mBoundTexturesCube[i] = textureNode;
                                } else {
                                    nngx::TextureNode* nodes3 = sTextureState4->mNodes[(texturesCube & 0x1FF)];
                                    if (nodes3) {
                                        while (nodes3->mId != texturesCube) {
                                            nodes3 = nodes3->mNext;
                                            if (!nodes3) break;
                                        }
                                    }
                                    sTextureState4->mBoundTexturesCube[i] = nodes3;
                                }
                                s32 v27 = i + 0xA >> 5;
                                field<s32>(sContextState2, v27 * 4) = field<s32>(sContextState2, v27 * 4) | lsl(1, i + 0xA & 0x1F);
                            }
                            i++;
                        } while (i < 3);
                        sContextState2->mTextureCollectionBinding = texture;
                        sTextureState4->mBoundCollection = next;
                        s32 deletedCollection = sTextureState4->mDeletedCollection;
                        if (deletedCollection == 0) return;
                        b28 = deletedCollection;
                        glDeleteTextures(1, &b28);
                        sTextureState->mDeletedCollection = (s32)textureNode;
                        return;
                    }
                    if (target - 0x6600 != 16 && target - 0x6600 != 0x11) return;
                }
            }
        }
    }
    s32 v30 = (s32)((u8*)sContextState2 + target * 4 - 0x1A000);
    if (field<s32>(v30, 0x834) != texture) {
        if (texture != 0) {
            next = (nngx::TextureNode*)field<s32>(v, 0x10);
            if (next) {
                for (;;) {
                    id4 = next->mId;
                    if (id4 == texture) break;
                    next = next->mNext;
                    if (!next) goto L1CC;
                }
                if (next && id4 == texture) {
                    if (next->mObject) goto L206;
                    if (!sNngxAllocator2) {
                        v31 = 0;
                    } else {
                        v31 = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 0x820);
                    }
                    void* lutObject = (void*)v31;
                    if (lutObject) {
                        __aeabi_memclr(lutObject, 0x820);
                        field<s32>(lutObject, 0x81C) = -1;
                        field<s32>(lutObject, 0x0) = texture;
                    }
                    next->mType = cTextureNodeType_Lut;
                    next->mObject = lutObject;
                    goto L206;
                }
            }
        L1CC:;
            if (!sNngxAllocator2) {
                v35 = 0;
            } else {
                v35 = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 16);
            }
            void* sNngxAllocator4 = sNngxAllocator;
            next = (nngx::TextureNode*)v35;
            if (!sNngxAllocator4) {
                v37 = 0;
            } else {
                v37 = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator4)(0x10000, 0x100, 0, 0x820);
            }
            void* newLutObject = (void*)v37;
            if (newLutObject) {
                __aeabi_memclr(newLutObject, 0x820);
                field<s32>(newLutObject, 0x81C) = -1;
                field<s32>(newLutObject, 0x0) = texture;
            }
            next->mType = cTextureNodeType_Lut;
            next->mId = texture;
            next->mNext = textureNode;
            next->mObject = newLutObject;
            nngx::addTextureNode(next, texture);
        }
    L206:;
        nngx::TextureState* sTextureState5 = sTextureState;
        nngx::TextureNode* boundCollection3 = sTextureState5->mBoundCollection;
        field<s32>(!boundCollection3 ? sTextureState5->mDefaultCollection : (nngx::TextureCollection*)boundCollection3->mObject, target * 4 - 0x19824) = texture;
        field<s32>(v30, 0x834) = texture;
        field<s32>(sTextureState5, target * 4 - 0x19018) = (s32)next;
        sContextState2->mDirtyFlags |= 0x4000;
    }
}

void glGenTextures(s32 num, s32* textures)
{
    s32 node;
    s32 bucket;
    s32 prevNode;
    s32 prevId;
    s32 v6;
    s32 nextNode;
    s32 isUsed;
    s32 i = 0;
    if (num > 0) {
    L7:;
        for (;;) {
            void* sNngxAllocator2 = sNngxAllocator;
            if (!sNngxAllocator2) {
                node = 0;
            } else {
                node = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x100, 0, 16);
            }
            field<s32>(node, 0x0) = 0;
            field<s32>(node, 0x4) = 0;
            field<s32>(node, 0x8) = 0;
            field<s32>(node, 0xC) = 0;
            s32 sNextTextureId2 = sNextTextureId;
            nngx::TextureState* sTextureState2 = sTextureState;
            for (;;) {
                bucket = (s32)((u8*)sTextureState2 + (sNextTextureId2 & 0x1FF) * 4);
                prevNode = field<s32>(bucket, 0x10);
                if (prevNode != 0) {
                    prevId = field<s32>(prevNode, 0x8);
                    v6 = sNextTextureId2;
                    if (prevId != v6) {
                        if ((u32)prevId > (u32)v6) {
                            textures[i] = sNextTextureId2;
                            field<s32>(node, 0x8) = sNextTextureId2;
                            field<s32>(node, 0xC) = (s32)sTextureState2->mNodes[(sNextTextureId2 & 0x1FF)];
                            goto L31;
                        }
                        nextNode = field<s32>(prevNode, 0xC);
                        isUsed = 0;
                        if (nextNode != 0) {
                            do {
                                s32 v9 = field<s32>(nextNode, 0x8);
                                s32 v10 = sNextTextureId2;
                                if (v9 == v10) {
                                    isUsed = 1;
                                    break;
                                }
                                if ((u32)v9 > (u32)v10) {
                                    textures[i] = sNextTextureId2;
                                    field<s32>(node, 0x8) = sNextTextureId2;
                                    field<s32>(prevNode, 0xC) = node;
                                    field<s32>(node, 0xC) = nextNode;
                                    goto L51;
                                }
                                prevNode = nextNode;
                                nextNode = field<s32>(nextNode, 0xC);
                            } while (nextNode != 0);
                            if (0 != 0) goto L51;
                            if (isUsed != 0) goto L57;
                            break;
                        }
                    L4D:;
                        field<s32>(prevNode, 0xC) = node;
                        field<s32>(node, 0x8) = sNextTextureId2;
                        field<s32>(node, 0xC) = 0;
                        textures[i] = sNextTextureId2;
                        goto L51;
                    }
                L57:;
                    sNextTextureId2++;
                    continue;
                }
                textures[i] = sNextTextureId2;
                field<s32>(node, 0x8) = sNextTextureId2;
                bucket = (s32)((u8*)sTextureState2 + (sNextTextureId2 & 0x1FF) * 4);
                field<s32>(node, 0xC) = 0;
            L31:;
                field<s32>(bucket, 0x10) = node;
            L51:;
                i++;
                sNextTextureId = sNextTextureId2 + 1;
                if (i < num) goto L7;
                return;
            }
            if (nextNode == 0) goto L4D;
            node = ((s64 (*)())&abort)();
            goto L4D;
        }
    }
}

void cfl::drawMaskPart(cfl::MaskPart* part)
{
    sead::Matrix34f translationMtx;
    sead::Matrix34f aspectMtx;
    sead::Matrix34f rotationMtx;
    f32 texCoords[8];
    f32 positions[12];
    sead::Matrix34f modelMtx;
    f32 posX = part->mX;
    f32 posY = part->mY;
    s32 origin = part->mOrigin;
    f32 rotation = part->mRotation;
    cfl::makeScaleMatrix(&modelMtx, part->mWidth, part->mHeight, 1.0f);
    cfl::makeRotationMatrix(&rotationMtx, 0x7A, rotation * 2.0f * 3.1415927f * 0.0027777778f);
    nn::math::MTX34Mult(&modelMtx, &rotationMtx, &modelMtx);
    cfl::makeScaleMatrix(&aspectMtx, 0.88961464f, 0.9276675f, 1.0f);
    nn::math::MTX34Mult(&modelMtx, &aspectMtx, &modelMtx);
    cfl::makeTranslationMatrix(&translationMtx, posX, posY, 0.0f);
    nn::math::MTX34Mult(&modelMtx, &translationMtx, &modelMtx);
    cfl::setModelViewMatrix(&modelMtx, NULL, true);
    f32 left = 0.0f;
    f32 texRight = 0.0f;
    f32 texLeft = 0.0f;
    if (origin == 0) {
        left = -0.5f;
    } else {
        if (origin == 1) {
            texLeft = 1.0f;
            goto L43;
        }
        if (origin != 2) goto L43;
        left = -1.0f;
    }
    texRight = 1.0f;
L43:;
    f32 right = left + 1.0f;
    positions[0] = right;
    positions[1] = -0.5f;
    positions[2] = 0.0f;
    texCoords[0] = texRight;
    texCoords[1] = 1.0f;
    positions[3] = right;
    positions[4] = 0.5f;
    positions[5] = 0.0f;
    texCoords[2] = texRight;
    texCoords[3] = 0.0f;
    positions[6] = left;
    positions[7] = 0.5f;
    positions[8] = 0.0f;
    texCoords[4] = texLeft;
    texCoords[5] = 0.0f;
    positions[9] = left;
    positions[10] = -0.5f;
    positions[11] = 0.0f;
    texCoords[6] = texLeft;
    texCoords[7] = 1.0f;
    f32 widthRate = (f32)part->mTexture.mWidth / (f32)part->mTexture.mTextureWidth;
    f32 heightRate = (f32)part->mTexture.mHeight / (f32)part->mTexture.mTextureHeight;
    f32 x32 = 1.0f * heightRate;
    f32 x33 = 0.0f * heightRate;
    texCoords[0] = texRight * widthRate;
    texCoords[1] = x32;
    texCoords[2] = texRight * widthRate;
    texCoords[3] = x33;
    texCoords[4] = texLeft * widthRate;
    texCoords[5] = x33;
    texCoords[6] = texLeft * widthRate;
    texCoords[7] = x32;
    cfl::setTexture(&part->mTexture, &sCflShader, 0x2701, NULL, NULL, NULL);
    cfl::drawPrimitive(&sCflShader, 5, 4, &cCflMaskPartIndices[0], (f32*)positions, NULL, (f32*)texCoords);
    glGetError();
}

void cfl::setCombiner(cfl::Shader* shader, CflCombiner combiner, bool isResetOthers)
{
    s32 command[4];
    s32 v2;
    s32 v;
    if (combiner == cCflCombiner_Constant) shader = (cfl::Shader*)cCflConstantCombinerCommand;
    if (combiner == cCflCombiner_Constant) {
        v = 1;
        v2 = 16;
    } else {
        if (combiner != cCflCombiner_TextureAlpha) {
            s32 v3 = combiner != cCflCombiner_TextureModulate ? 0 : 1;
            copy<4>(command, (void*)cCflTextureCombinerCommand);
            s32 combinerSource = shader->mCombinerSource;
            field<s32>(command, 0x0) = combinerSource | (0xEE00EE0 | combinerSource << 16);
            field<s32>(command, 0xC) = v3 | v3 << 16;
            nngxAddCmdlist(command, 16, true);
            goto L29;
        }
        copy<4>(command, (void*)cCflTextureAlphaCombinerCommand);
        v = 1;
        field<s32>(command, 0x0) = 0xEE00EEE | shader->mCombinerSource << 16;
        v2 = 16;
        shader = (cfl::Shader*)command;
    }
    nngxAddCmdlist(shader, v2, v);
L29:;
    if (!isResetOthers) return;
    nngxAddCmdlist((void*)cCflPassCombinerCommand, 0x50, true);
}

// The two flags pass on to drawBackground.
void cfl::setRenderTarget(cfl::Texture** target, s32 width, s32 height, bool isClear, u32 clearColor, bool isClearBehind)
{
    sead::Matrix44f matrix44f;
    cfl::Texture* texture = *target;
    s32 data = texture->mData;
    u32 v = nn::gxlow::getVramStartAddress(0x20000);
    if ((v > (u32)data || nn::gxlow::getVramEndAddress(0x20000) < (u32)data) && (nn::gxlow::getVramStartAddress(0x30000) > (u32)data || nn::gxlow::getVramEndAddress(0x30000) < (u32)data)) {
        s32 mipNum = texture->mMipNum;
        s32 textureWidth = texture->mTextureWidth;
        s32 textureHeight = texture->mTextureHeight;
        s32 cCflBitsPerPixel2 = cCflBitsPerPixel[texture->mFormat];
        s32 dataSize = 0;
        if (mipNum > 0) {
            if ((mipNum & 1) != 0) {
                s32 v3 = textureWidth * textureHeight;
                textureWidth >>= 1;
                textureHeight >>= 1;
                dataSize = dataSize + ((s32)(v3 * cCflBitsPerPixel2 + ((u32)(v3 * cCflBitsPerPixel2 >> 0x1F) >> 0x1D)) >> 3);
            }
            s32 v4 = mipNum >> 1;
            s32 v5 = 0;
            if (v4 != 0) {
                do {
                    v4--;
                    s32 v6 = textureWidth * textureHeight * cCflBitsPerPixel2;
                    dataSize = dataSize + ((s32)(v6 + ((u32)(v6 >> 0x1F) >> 0x1D)) >> 3);
                    s32 v7 = (textureWidth >> 1) * (textureHeight >> 1);
                    textureWidth = textureWidth >> 1 >> 1;
                    textureHeight = textureHeight >> 1 >> 1;
                    v5 = v5 + ((s32)(v7 * cCflBitsPerPixel2 + ((u32)(v7 * cCflBitsPerPixel2 >> 0x1F) >> 0x1D)) >> 3);
                } while (v4 != 0);
            }
            dataSize += v5;
        }
        flushDataCache((void*)texture->mData, dataSize);
    }
    cfl::Texture* target3 = *target;
    CflTextureFormat format = target3->mFormat;
    s32 data2 = target3->mData;
    s32 glFormat = 0x8D62;
    if (format != cCflTextureFormat_RGB565) {
        if (format == cCflTextureFormat_RGB5A1) {
            glFormat = 0x8058 - (glFormat >> 0xF);
        } else if (format == cCflTextureFormat_RGBA4) {
            glFormat = 0x8056;
        } else if (format == cCflTextureFormat_RGBA8) {
            glFormat = 0x8058;
        }
    }
    s32 physicalAddress = (u32)nngxGetPhysicalAddr((void*)data2) >> 3;
    copy<5>(&matrix44f.m[8], (void*)cCflRenderTargetCommand);
    copy<3>(&matrix44f.m[13], (void*)data_003A8114);
    matrix44f.m[10] = flt(physicalAddress);
    matrix44f.m[8] = flt((glFormat != 0x8058 ? 0 : 2) | (glFormat - 0x8000 == 0x56 ? 4 : (glFormat - 0x8056 == 1 ? 2 : (glFormat - 0x8056 == 2 ? 0 : 3))) << 16);
    s32 sizeWord = (height << 0xC) - 0x1000 | width | 0x1000000;
    matrix44f.m[12] = flt(sizeWord);
    matrix44f.m[14] = flt(sizeWord);
    nngxAddCmdlist(&matrix44f.m[8], 32, true);
    cfl::setViewport(width, height);
    if (isClear) {
        cfl::drawBackground(width, height, clearColor, isClearBehind);
        return;
    }
    cfl::makeOrthoMatrix(&matrix44f, 0.0f, (f32)width, 0.0f, (f32)height, -200.0f, 200.0f);
    cfl::setProjectionMatrix(&matrix44f);
    cfl::setIdentityModelMatrix(true);
}

void cfl::initTextureFromData(cfl::Texture* texture, cfl::TextureHead* data, s32 memoryArea)
{
    if (!data) {
        texture->mId = 0;
    } else {
        cfl::initTexture(texture, data->mWidth, data->mHeight, data->mMipNum, data->mWrapS, data->mWrapT, data->mFormat, (u8*)data + 0x8, memoryArea, false);
    }
}

s32 cfl::readResource(void* buffer, CflResourceKind kind, s32 index)
{
    cfl::ResourceInfo* resourceInfo;
    s32 v = -1;
    if (!cfl::isInitialized()) {
        resourceInfo = NULL;
    } else {
        resourceInfo = &cfl::getManager()->mResource;
    }
    if (resourceInfo) v = cfl::readResourcePart(buffer, kind, index, resourceInfo);
    return v;
}

void nn::fnd::ExpHeapAllocator::free(void* memory)
{
    mHeap.free(memory);
}

void nn::fnd::ExpHeap::free(void* memory)
{
    nn::fnd::freeToExpHeap(&mHead, memory);
    mAllocCount--;
}

void cfl::calcDatabaseCrc()
{
    cfl::Database* sCflDatabase2;
    s32 v3;
    s32 v4;
    do {
        sCflDatabase2 = sCflDatabase;
        s32 crcOffset = sCflDatabase2->mCrcOffset;
        s32 v = sCflDatabase2->mCrcSize - crcOffset;
        u8* crcData = sCflDatabase2->mCrcData;
        if ((u32)v > 0x100000) v = 0x100000;
        v3 = (u16)cfl::calcCrc16(sCflDatabase2->mCurrentCrc, &crcData[crcOffset], v);
        v4 = sCflDatabase2->mCrcOffset + v;
        sCflDatabase2->mCrcOffset = v4;
        sCflDatabase2->mCurrentCrc = v3;
    } while ((u32)v4 < (u32)sCflDatabase2->mCrcSize);
    ((void (*)(s32, s32))sCflDatabase2->mCrcCallback)((s32)sCflDatabase2->mCrcFile, rev16(v3));
}

void glUniform4fv(s32 location, s32 count, f32* values)
{
    nngx::setUniformFloats(location, values, 4, count, false, false);
}
