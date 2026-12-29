#include "Library/Nw/GfxResourceSetup.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Execute/ExecutorActorModelDraw.hpp"
#include "Library/Model/IAllocator.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nw/GfxCommandCopy.hpp"
#include "Library/Nw/MaterialShaderParameter.hpp"
#include "Library/Nw/ResGraphicsFile.hpp"
#include "Library/Nw/ResImageTexture.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/ShaderExe.hpp"
#include "Library/Nw/ShaderSymbolType.hpp"
#include "Library/Nw/WaveArchiveInfo.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Sead/GameFrameworkCtr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 data_003B65EC;
extern s32 data_003B65F4;
extern u8 data_003B65FC[];
extern u8 data_003B661C[];
extern u8 data_003B667C[];

// In blocks of at most 128 words, as one command can't carry more.
void nw::gfx::ShaderBinaryInfo::writeRegisterData(nw::gfx::CommandWriter* writer, s32 registerIndex, u32* data, s32 num)
{
    s32 command[2];
    s32 blockNum;
    s32 v10;
    s32 index = 0;
    s32 restNum = num;
    s32 v3 = index;
    do {
        blockNum = (u32)restNum <= 128 ? restNum : 128;
        field<s32>(command, 0x0) = data[index];
        field<s32>(command, 0x4) = 0 | (u8)(blockNum - 1) << 0x14 | (u16)registerIndex | 0xF0000;
        u8* current = writer->mCurrent;
        if (&current[8] > writer->mEnd) {
            writer->mIsOverflow = true;
        } else {
            memcpy(current, command, 8);
            writer->mCurrent = &writer->mCurrent[8];
        }
        u32* p = &data[index + 1];
        s32 restSize = (blockNum << 2) - 4;
        if (restSize > 0) {
            u8* current2 = writer->mCurrent;
            if (&current2[restSize] > writer->mEnd) {
                writer->mIsOverflow = true;
            } else {
                memcpy(current2, p, restSize);
                writer->mCurrent = &writer->mCurrent[restSize];
            }
        }
        if ((blockNum & 1) == 0) {
            u8* current3 = writer->mCurrent;
            if (&current3[4] > writer->mEnd) {
                writer->mIsOverflow = true;
            } else {
                field<s32>(current3, 0x0) = v3;
                writer->mCurrent = &writer->mCurrent[4];
            }
        }
        v10 = restNum;
        restNum -= blockNum;
        index += blockNum;
    } while (v10 != blockNum);
}

s32 nw::gfx::CommandWriter::write(void* data, s32 size)
{
    if (size > 0) {
        u8* current = mCurrent;
        if (&current[size] <= mEnd) {
            memcpy(current, data, size);
            mCurrent = &mCurrent[size];
            return size;
        }
        mIsOverflow = true;
    }
    return -1;
}

void nw::gfx::loadTextureImage(void* texture, nw::gfx::ResPixelBasedImage* image, u32 memoryArea)
{
    s32 dataSize = image->mDataSize;
    s32 area = memoryArea >> 16 << 16;
    if (dataSize == 0) dataSize = (u32)(image->mWidth * image->mHeight * image->mBitsPerPixel) >> 3;
    void* sNngxAllocator2 = sNngxAllocator;
    if (area == 0x2010000) {
        s32 dataOffset = image->mDataOffset;
        flushDataCache(dataOffset != 0 ? (u8*)image + dataOffset + 0xC : NULL, dataSize);
        return;
    }
    if (area > 0x2010000) {
        if (area + (s32)(s32)0xFDFF0000 == 0x10000 || area + (s32)(s32)0xFDFF0000 == 0x20000) {
            s32 v4 = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(area & 0x30000, 0x101, (s32)texture, dataSize);
            s32 dataOffset2 = image->mDataOffset;
            void* vramData = (void*)v4;
            s32 v6 = (s32)(dataOffset2 == 0 ? NULL : (u8*)image + dataOffset2 + 0xC);
            if (v6 != 0) nngxAddVramDmaCommand(dataOffset2 != 0 ? (u8*)image + dataOffset2 + 0xC : NULL, vramData, dataSize);
            image->mAddress = vramData;
            image->mMemoryArea = area & 0x30000;
        }
    } else if (area + (s32)(s32)0xFF000000 == 0x10000) {
        s32 v9 = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, 0x101, (s32)texture, dataSize);
        s32 dataOffset3 = image->mDataOffset;
        void* copiedData = (void*)v9;
        s32 v11 = (s32)(dataOffset3 == 0 ? NULL : (u8*)image + dataOffset3 + 0xC);
        if (v11 != 0) {
            memcpy(copiedData, dataOffset3 != 0 ? (u8*)image + dataOffset3 + 0xC : NULL, dataSize);
            flushDataCache(copiedData, dataSize);
        }
        image->mAddress = copiedData;
        image->mMemoryArea = 0x10000;
    }
}

void nw::gfx::cleanupImageLookupTable(nw::gfx::ResImageLookupTable* table)
{
    s32 i = 0;
    do {
        nw::gfx::ResImageLookupTable** p = &sSentLookupTables[i];
        i++;
        s32 isSame = *p != table ? 0 : 1;
        if (isSame != 0) *p = NULL;
    } while (i < 0x18);
}

void nw::gfx::ShaderBinaryInfo::analyzeBinary()
{
    void* binary = mBinary;
    s32 v = field<s32>(binary, 0x4);
    s32 header = (s32)((u8*)binary + 0x8);
    s32 i = 0;
    mExeNum = v;
    if (v != 0) {
        do {
            s32 v3 = (s32)((u8*)this + i * 4);
            i++;
            s32 exe = (s32)((u8*)mBinary + field<s32>(header, 0x0));
            field<s32>(v3, 0x8) = exe;
            header += 4;
            if (field<u8>(exe, 0x6) != 0) mGeometryShaderNum++;
        } while ((u32)mExeNum > (u32)i);
    }
    mProgramCode = (u32*)(field<s32>(header, 0x8) + header);
    mProgramCodeNum = field<s32>(header, 0xC);
    s32 swizzles = header + field<s32>(header, 0x10);
    s32 v6 = field<s32>(header, 0x14);
    mSwizzleNum = v6;
    if (v6 != 0) {
        s32 v7 = swizzles - 8;
        s32* p = &mProgramCodeNum;
        if ((v6 & 1) != 0) {
            s32 v8 = field<s32>(v7, 0x8);
            v7 += 8;
            p[1] = v8;
            p = &p[1];
        }
        s32 swizzleNum = mSwizzleNum;
        s32 v9 = field<s32>(v7, 0x8);
        s32 v10 = (u32)swizzleNum >> 1;
        if (v10 != 0) {
            do {
                s32 v11 = field<s32>(v7, 0x10);
                v7 += 16;
                p[1] = v9;
                v9 = field<s32>(v7, 0x8);
                v10--;
                p[2] = v11;
                p = &p[2];
            } while (v10 != 0);
        }
    }
}

s32 nw::gfx::setupImageLookupTable(nw::gfx::ResImageLookupTable* table)
{
    return 0;
}

s32 nw::gfx::setupLookupTableSet(nw::gfx::ResLookupTableSet** tableSet)
{
    s32 result = 0;
    s32 tableIndex = result;
    s32 tableNum = (*tableSet)->mTableNum;
    if (tableNum > 0) {
        s32 v3 = result;
        do {
            nw::gfx::ResLookupTableSet* tableSet2 = *tableSet;
            s32 tablesOffset = tableSet2->mTablesOffset;
            s32 table = (s32)(tablesOffset == 0 ? (u8*)(void*)v3 : (u8*)tableSet2 + tablesOffset + 0x1C);
            if (table != 0) {
                s32 v5 = table + (tableIndex << 4);
                s32 v6 = field<s32>(v5, 0x28);
                table = v6 == 0 ? v3 : v5 + v6 + 0x28;
            }
            s32 setupResult = v3;
            s32 typeInfo = field<s32>(table, 0x0);
            if (typeInfo == (s32)(s32)0x80000000) {
                setupResult |= ((s32 (*)(s32))sSetupImageLookupTableFunc)(table);
            } else if (typeInfo == 0x40000000) {
                setupResult |= ((s32 (*)(s32))sSetupReferenceLookupTableFunc)(table);
            }
            tableIndex++;
            result |= setupResult;
        } while (tableIndex < tableNum);
    }
    return result;
}

void nw::gfx::cleanupLookupTableSet(nw::gfx::ResLookupTableSet** tableSet)
{
    void* cleanup;
    s32 v11;
    nw::gfx::ResLookupTableSet* tableSet2 = *tableSet;
    s32 tablesOffset = tableSet2->mTablesOffset;
    s32 v = (s32)(tablesOffset == 0 ? NULL : (u8*)tableSet2 + tablesOffset + 0x1C);
    s32 entry = v != 0 ? v + 0x1C : v;
    s32 entriesEnd = entry + ((*tableSet)->mTableNum << 4);
    s32 v4 = entry != entriesEnd ? 0 : 1;
    if ((v4 ^ 1) != 0) {
        do {
            s32 v5 = field<s32>(entry, 0xC);
            s32 table = v5 == 0 ? 0 : entry + v5 + 0xC;
            s32 v7 = table == 0 ? table : 1;
            if (v7 != 0) {
                s32 typeInfo = field<s32>(table, 0x0);
                if (typeInfo == (s32)(s32)0x80000000) {
                    cleanup = sCleanupImageLookupTableFunc;
                } else {
                    if (typeInfo != 0x40000000) goto L24;
                    cleanup = sCleanupReferenceLookupTableFunc;
                }
                ((void (*)(s32))cleanup)(table);
            }
        L24:;
            entry += 16;
            v11 = entry != entriesEnd ? 0 : 1;
        } while ((v11 ^ 1) != 0);
    }
}

s32 nw::gfx::setupBinaryShader(nw::os::IAllocator* allocator, nw::gfx::ResShader* shader)
{
    nw::gfx::ResShaderProgram* b28;
    nw::gfx::ShaderBinaryInfo* shaderBinaryInfo;
    nw::os::IAllocator* sDefaultAllocator2 = allocator;
    nw::gfx::ResShader* resShader = shader && (s32)((s32)0x80000002 & ~shader->mTypeInfo) == 0 ? shader : NULL;
    s32 shaderObjectsOffset = resShader->mShaderObjectsOffset;
    s32 shaderObjects = (s32)(shaderObjectsOffset == 0 ? NULL : (u8*)resShader + shaderObjectsOffset + 0x34);
    if (field<s32>(shaderObjects, 0x0) == 0) {
        if (!sDefaultAllocator2) sDefaultAllocator2 = sDefaultAllocator;
        resShader->mAllocator = sDefaultAllocator2;
        for (s32 i = 0; resShader->mShaderKindNum > i; i++) {
            s32 shaderObjectsOffset2 = resShader->mShaderObjectsOffset;
            field<s32>(shaderObjectsOffset2 == 0 ? NULL : (u8*)resShader + shaderObjectsOffset2 + 0x34, i * 4) = (s32)shader;
        }
        s32 v2 = vcall<s32>(sDefaultAllocator2, 0x8, 0x298, 4);
        if (v2 == 0) {
            shaderBinaryInfo = NULL;
        } else {
            s32 dataOffset = resShader->mDataOffset;
            field<s32>(v2, 0x0) = (s32)(dataOffset != 0 ? (u8*)resShader + dataOffset + 0x1C : NULL);
            field<s32>(v2, 0x4) = 0;
            s32 v4 = 0;
            field<s32>(v2, 0x88) = 0;
            field<s32>(v2, 0x8C) = 0;
            field<s32>(v2, 0x290) = 0;
            s32 v5 = v4;
            field<s32>(v2, 0x294) = 0;
            do {
                field<s32>(v2, v4 * 4 + 0x8) = 0;
                s32 v6 = v2 + (v4 + 1) * 4;
                v5 += 2;
                v4 += 2;
                field<s32>(v6, 0x8) = 0;
            } while (v5 < 32);
            shaderBinaryInfo = (nw::gfx::ShaderBinaryInfo*)v2;
        }
        resShader->mBinaryInfo = shaderBinaryInfo;
        shaderBinaryInfo->analyzeBinary();
        s32 commandSize = shaderBinaryInfo->calcCommonCommandSize();
        void* commandCache = (void*)vcall<s32>(sDefaultAllocator2, 0x8, commandSize, 4);
        resShader->mCommandCacheSize = shaderBinaryInfo->makeCommonCommand(commandCache, commandSize);
        resShader->mCommandCache = commandCache;
        for (s32 j = 0; resShader->mProgramNum > j; j++) {
            s32 programsOffset = resShader->mProgramsOffset;
            s32 v13 = (s32)(programsOffset == 0 ? NULL : (u8*)resShader + programsOffset + 0x2C);
            s32 v14 = field<s32>(v13, j * 4);
            s32 v15 = v14 == 0 ? 0 : v13 + (j << 2) + v14;
            b28 = (nw::gfx::ResShaderProgram*)v15;
            s32 shaderObjectsOffset3 = resShader->mShaderObjectsOffset;
            s32 v16 = field<s32>(shaderObjectsOffset3 == 0 ? NULL : (u8*)resShader + shaderObjectsOffset3 + 0x34, field<s32>(v15, 0xC) * 4);
            s32 v17 = (s32)(programsOffset == 0 ? NULL : (u8*)resShader + programsOffset + 0x2C);
            s32 v18 = 0;
            s32 v19 = field<s32>(v17, j * 4);
            s32 v20 = v19 == 0 ? 0 : v17 + (j << 2) + v19;
            b28 = (nw::gfx::ResShaderProgram*)v20;
            s32 v21 = field<s32>(v20, 0x10);
            if (v21 >= 0 && resShader->mShaderObjectNum > v21) v18 = field<s32>(shaderObjectsOffset3 == 0 ? NULL : (u8*)resShader + shaderObjectsOffset3 + 0x34, v21 * 4);
            s32 v22 = (s32)(programsOffset == 0 ? NULL : (u8*)resShader + programsOffset + 0x2C);
            s32 v23 = field<s32>(v22, j * 4);
            s32 v24 = v23 == 0 ? 0 : v22 + (j << 2) + v23;
            b28 = (nw::gfx::ResShaderProgram*)v24;
            field<s32>(v24, 0x4) = v16;
            s32 programsOffset2 = resShader->mProgramsOffset;
            s32 v25 = (s32)(programsOffset2 == 0 ? NULL : (u8*)resShader + programsOffset2 + 0x2C);
            s32 v26 = field<s32>(v25, j * 4);
            s32 v27 = v26 == 0 ? 0 : v25 + (j << 2) + v26;
            b28 = (nw::gfx::ResShaderProgram*)v27;
            field<s32>(v27, 0x8) = v18;
            s32 programsOffset3 = resShader->mProgramsOffset;
            s32 v28 = (s32)(programsOffset3 == 0 ? NULL : (u8*)resShader + programsOffset3 + 0x2C);
            s32 v29 = field<s32>(v28, j * 4);
            b28 = v29 != 0 ? (nw::gfx::ResShaderProgram*)(v28 + (j << 2) + v29) : NULL;
            nw::gfx::setupShaderProgram(&b28, sDefaultAllocator2);
        }
    }
    return 0;
}

void nw::gfx::setupImageTexture(nw::gfx::ResImageTexture* texture)
{
    nw::gfx::ResImageTexture* resImageTexture = texture && (s32)(0x20000011 & ~texture->mTypeInfo) == 0 ? texture : NULL;
    if (!resImageTexture->mTextureObject) {
        resImageTexture->mTextureObject = texture;
        s32 imageOffset = resImageTexture->mImageOffset;
        u32 memoryArea = resImageTexture->mMemoryArea;
        nw::gfx::ResPixelBasedImage* resPixelBasedImage = imageOffset == 0 ? NULL : (nw::gfx::ResPixelBasedImage*)((u8*)resImageTexture + imageOffset + 0x38);
        if (!resPixelBasedImage->mAddress) {
            if ((s32)memoryArea == 0) memoryArea = 0x2010000;
            nw::gfx::loadTextureImage(texture, resPixelBasedImage, memoryArea);
            return;
        }
        resPixelBasedImage->mMemoryArea = 0;
    }
}

s32 nw::gfx::setupReferenceLookupTable(nw::gfx::ResReferenceLookupTable* table)
{
    u32 typeInfo = table->mTypeInfo;
    if ((s32)typeInfo != (s32)(s32)0x80000000 && (s32)typeInfo == 0x40000000) {
    }
    return 0;
}

void nw::gfx::cleanupReferenceLookupTable(nw::gfx::ResReferenceLookupTable* table)
{
    table->mTargetOffset = 0;
}

s32 nw::gfx::setupReferenceShader(nw::os::IAllocator* allocator, nw::gfx::ResShader* shader)
{
    if (!shader || (s32)((s32)0x80000001 & ~shader->mTypeInfo) != 0) shader = NULL;
    s32 dataOffset = shader->mDataOffset;
    nw::gfx::ResShader* resShader = dataOffset == 0 ? NULL : (nw::gfx::ResShader*)((u8*)shader + dataOffset + 0x1C);
    if (!resShader || (s32)((s32)0x80000002 & ~resShader->mTypeInfo) != 0) resShader = NULL;
    if (resShader) nw::gfx::setupBinaryShader(allocator, resShader);
    return 0;
}

// Finds out the register of each symbol that has none yet and makes the program's GPU commands.
s32 nw::gfx::setupShaderProgram(nw::gfx::ResShaderProgram** program, nw::os::IAllocator* allocator)
{
    nw::gfx::ShaderSymbolInfo symbolInfo;
    nw::os::IAllocator* iAllocator = allocator;
    s32 v = 0;
    s32 result = v;
    s32 symbolIndex = v;
    if (!iAllocator) iAllocator = sDefaultAllocator;
    s32 symbolNum = (*program)->mSymbolNum;
    if (symbolNum > 0) {
        do {
            nw::gfx::ResShaderProgram* program2 = *program;
            s32 symbolsOffset = program2->mSymbolsOffset;
            s32 v4 = (s32)(symbolsOffset == 0 ? (u8*)(void*)v : (u8*)program2 + symbolsOffset + 0x18);
            s32 v5 = field<s32>(v4, symbolIndex * 4);
            s32 symbol = v5 == 0 ? v : v5 + (v4 + (symbolIndex << 2));
            if (field<s32>(symbol, 0x8) == -1) {
                s32 v7 = field<s32>(symbol, 0x0);
                nw::gfx::ResShaderProgram* program3 = *program;
                s32 ownerShaderOffset = program3->mOwnerShaderOffset;
                nw::gfx::ShaderBinaryInfo::searchSymbol(&symbolInfo, (nw::gfx::ShaderBinaryInfo*)field<s32>(ownerShaderOffset == 0 ? (u8*)(void*)v : (u8*)program3 + ownerShaderOffset + 0x84, 0x40), program3->mVertexExeIndex, v7 != 0 ? (const char*)(v7 + symbol) : (const char*)v7);
                s32 index = symbolInfo.mIndex;
                s32 v10 = v;
                if (index < 0) {
                    s32 v11 = field<s32>(symbol, 0x0);
                    nw::gfx::ResShaderProgram* program4 = *program;
                    s32 ownerShaderOffset2 = program4->mOwnerShaderOffset;
                    if (ownerShaderOffset2 != 0) v10 = (s32)((u8*)program4 + ownerShaderOffset2 + 0x84);
                    nw::gfx::ShaderBinaryInfo::searchSymbol(&symbolInfo, (nw::gfx::ShaderBinaryInfo*)field<s32>(v10, 0x40), program4->mGeometryExeIndex, v11 != 0 ? (const char*)(v11 + symbol) : NULL);
                    index = symbolInfo.mIndex;
                    if (index < 0) {
                        result |= 16;
                        field<s32>(symbol, 0x8) = -1;
                        goto L45;
                    }
                    field<u8>(symbol, 0x5) = 1;
                } else {
                    field<u8>(symbol, 0x5) = v10;
                }
                field<s32>(symbol, 0x8) = index;
            }
        L45:;
            symbolIndex++;
        } while (symbolIndex < symbolNum);
    }
    nw::gfx::ResShaderProgram* program5 = *program;
    if (program5->mCommandCache) return result;
    s32 ownerShaderOffset3 = program5->mOwnerShaderOffset;
    if (ownerShaderOffset3 != 0) v = (s32)((u8*)program5 + ownerShaderOffset3 + 0x84);
    nw::gfx::ResShaderProgram* program6 = *program;
    nw::gfx::ShaderBinaryInfo* shaderBinaryInfo = (nw::gfx::ShaderBinaryInfo*)field<s32>(v, 0x40);
    s32 vertexExeIndex = program6->mVertexExeIndex;
    s32 geometryExeIndex = program6->mGeometryExeIndex;
    s32 commandSize = shaderBinaryInfo->calcProgramCommandSize(vertexExeIndex, geometryExeIndex);
    void* commandCache = (void*)vcall<s32>(iAllocator, 0x8, commandSize, 4);
    s32 writtenSize = shaderBinaryInfo->makeProgramCommand(vertexExeIndex, geometryExeIndex, commandCache, commandSize);
    (*program)->mCommandCache = commandCache;
    (*program)->mCommandCacheSize = writtenSize;
    return result;
}

s32 nw::gfx::ShaderBinaryInfo::makeCommonCommand(void* buffer, s32 bufferSize)
{
    s32 b28[2];
    s32 b20[2];
    nw::gfx::CommandWriter commandWriter;
    commandWriter.mStart = (u8*)buffer;
    commandWriter.mCurrent = (u8*)buffer;
    commandWriter.mEnd = (u8*)((u8*)buffer + bufferSize);
    commandWriter.mIsOverflow = false;
    if (mGeometryShaderNum <= 0) {
        field<s32>(b20, 0x0) = 0;
    } else {
        field<s32>(b20, 0x0) = 1;
    }
    field<s32>(b20, 0x4) = 0x10244;
    commandWriter.write(b20, 8);
    field<s32>(b20, 0x0) = 0;
    field<s32>(b20, 0x4) = 0;
    field<s32>(b20, 0x4) = 0xF02D5;
    commandWriter.write(b20, 8);
    writeRegisterData(&commandWriter, 0x2D6, &mSwizzles[0], mSwizzleNum);
    if (mGeometryShaderNum > 0) {
        field<s32>(b28, 0x0) = 0;
        field<s32>(b28, 0x4) = 0;
        field<s32>(b28, 0x4) = 0xF02A5;
        commandWriter.write(b28, 8);
        writeRegisterData(&commandWriter, 0x2A6, &mSwizzles[0], mSwizzleNum);
    }
    writeProgramCode(&commandWriter);
    return (s32)&commandWriter.mCurrent[(s32)commandWriter.mStart * -1];
}

void nw::gfx::ShaderBinaryInfo::searchSymbol(nw::gfx::ShaderSymbolInfo* outInfo, nw::gfx::ShaderBinaryInfo* binaryInfo, s32 exeIndex, const char* name)
{
    s32 symbol;
    s32 v9;
    s32 index = -1;
    nw::gfx::ShaderExe* exes = binaryInfo->mExes[exeIndex];
    s32 symbols = (s32)((u8*)exes + exes->mSymbolsOffset);
    s32 symbolNames = (s32)((u8*)exes + exes->mSymbolNamesOffset);
    s32 type = 0;
    u32 nameLength = strlen(name);
    s32 i = 0;
    if (exes->mSymbolNum > 0) {
        for (;;) {
            symbol = symbols + (i << 3);
            const char* symbolName = (const char*)(field<s32>(symbol, 0x0) + symbolNames);
            if (strncmp(name, symbolName, nameLength) == 0) {
                s32 p2 = (s8)symbolName[nameLength];
                if (p2 == 0 || p2 == 0x2E) break;
            }
            i++;
            if (exes->mSymbolNum <= i) goto L39;
        }
        index = (u16)field<s32>(symbol, 0x4);
        if (index >= 0x88) {
            index = -1;
        } else if (index >= 0x78) {
            index -= 0x78;
            type = 4;
        } else if (index >= 0x70) {
            index -= 0x70;
            type = 3;
        } else {
            if (index < 16) {
                v9 = 1;
            } else {
                v9 = 2;
                index -= 16;
            }
            type = v9;
        }
    }
L39:;
    outInfo->mIndex = index;
    outInfo->mType = (ShaderSymbolType)type;
}

void nw::gfx::ShaderBinaryInfo::writeOutAttributes(nw::gfx::CommandWriter* writer, s32 vertexExeIndex, s32 geometryExeIndex)
{
    s32 geometryCommands[6];
    s32 vertexCommands[24];
    s32 commonCommands[10];
    s32 b6c[14];
    s32 vertexOutNum = 0;
    b6c[11] = (geometryExeIndex >> 0x1F) + 1;
    s32 v = (s32)((u8*)this + vertexExeIndex * 4);
    b6c[13] = v;
    s32 j = 16;
    u16 vertexOutMask = field<u16>(field<s32>(v, 0x8), 0x12);
    s32 v3 = vertexOutNum;
    do {
        if ((vertexOutMask & lsl(1, v3)) != 0) vertexOutNum++;
        j--;
        v3++;
    } while (j != 0);
    s32 v4 = (s32)((u8*)this + geometryExeIndex * 4);
    b6c[12] = v4;
    if (geometryExeIndex < 0) v4 = b6c[13];
    b6c[10] = vertexOutMask;
    b6c[9] = vertexOutNum;
    s32 lastOutNum = 0;
    s32 m = 16;
    u16 lastOutMask = field<u16>(field<s32>(v4, 0x8), 0x12);
    s32 v6 = lastOutNum;
    do {
        if ((lastOutMask & lsl(1, v6)) != 0) lastOutNum++;
        m--;
        v6++;
    } while (m != 0);
    b6c[7] = lastOutNum;
    b6c[8] = lastOutMask;
    s32 lastExe = field<s32>(geometryExeIndex < 0 ? b6c[13] : b6c[12], 0x8);
    s32 outAttributes = lastExe + field<s32>(lastExe, 0x28);
    for (s32 registerIndex = 0; registerIndex < 7; registerIndex++) {
        b6c[registerIndex] = 0x1F1F1F1F;
        for (s32 attributeIndex = 0; field<s32>(lastExe, 0x2C) > attributeIndex; attributeIndex++) {
            s32 elementIndex = 0;
            s32 attribute = outAttributes + (attributeIndex << 3);
            s32 component = elementIndex;
            while (field<u16>(attribute, 0x2) == registerIndex && component < 4) {
                if ((field<u16>(attribute, 0x4) & lsl(1, component)) != 0) {
                    s32 semantic = 0x1F;
                    switch (field<u16>(attribute, 0x0)) {
                    case 0:
                        semantic = elementIndex;
                        elementIndex++;
                        goto L60;
                    case 1:
                        semantic = elementIndex + 4;
                        break;
                    case 2:
                        semantic = elementIndex + 8;
                        break;
                    case 3:
                        if ((u32)elementIndex >= 2) goto L60;
                        semantic = elementIndex + 0xC;
                        break;
                    case 4:
                        semantic = 16;
                        goto L60;
                    case 5:
                        if ((u32)elementIndex >= 2) goto L60;
                        semantic = elementIndex + 0xE;
                        break;
                    case 6:
                        if ((u32)elementIndex >= 2) goto L60;
                        semantic = elementIndex + 0x16;
                        break;
                    case 8:
                        if ((u32)elementIndex >= 3) goto L60;
                        semantic = elementIndex + 0x12;
                        break;
                    case 7: default:
                        goto L60;
                    }
                    elementIndex++;
                L60:;
                    b6c[registerIndex] = b6c[registerIndex] & ~lsl(0xFF, component << 3) | lsl(semantic, component << 3);
                }
                component++;
            }
        }
    }
    s32 vertexMainAddress = field<s32>(field<s32>(b6c[13], 0x8), 0x8);
    copy<8>(commonCommands, (void*)data_003B65FC);
    if (b6c[11] != 0) {
        s32 v15 = b6c[9];
        s32 v16 = b6c[12];
        field<s32>(commonCommands, 0x24) = v15;
        s32 geometryExe = field<s32>(v16, 0x8);
        field<s32>(commonCommands, 0x20) = field<s32>(geometryExe, 0x8);
        u8 geometryMode = field<u8>(geometryExe, 0x14);
        field<s32>(commonCommands, 0x0) = field<s32>(commonCommands, 0x0) | geometryMode & 3;
        if (geometryMode != 0) {
            if (geometryMode == 1) {
                s32 v19 = field<s32>(commonCommands, 0x8);
                field<s32>(commonCommands, 0x10) |= (s32)0x80000000;
                field<s32>(commonCommands, 0x18) |= 0x100;
                field<s32>(commonCommands, 0x8) = field<u8>(field<s32>(b6c[12], 0x8), 0x16) | v19;
            } else if (geometryMode == 2) {
                s32 v20 = field<s32>(commonCommands, 0x0);
                field<s32>(commonCommands, 0x18) |= 0x100;
                s32 v21 = field<s32>(b6c[12], 0x8);
                field<s32>(commonCommands, 0x0) = (v15 << 0xC) - 0x1000 | ((field<u8>(v21, 0x17) << 8) - 0x100 | v20) | field<u8>(v21, 0x15) << 16 | 0x1000000;
            }
        }
    }
    memcpy(vertexCommands, (void*)data_003B661C, 0x60);
    field<s32>(vertexCommands, 0x0) = b6c[10];
    s32 v23 = b6c[9] - 1;
    field<s32>(vertexCommands, 0x8) = v23;
    field<s32>(vertexCommands, 0x10) = v23;
    s32 v24 = b6c[7];
    field<s32>(vertexCommands, 0x20) = v24;
    s32 v25 = b6c[0];
    field<s32>(vertexCommands, 0x18) = v24 - 1;
    field<s32>(vertexCommands, 0x28) = v25;
    field<s32>(vertexCommands, 0x30) = b6c[1];
    field<s32>(vertexCommands, 0x34) = b6c[2];
    field<s32>(vertexCommands, 0x38) = b6c[3];
    field<s32>(vertexCommands, 0x3C) = b6c[4];
    field<s32>(vertexCommands, 0x40) = b6c[5];
    field<s32>(vertexCommands, 0x44) = b6c[6];
    field<s32>(vertexCommands, 0x50) = 0x1030703;
    field<s32>(vertexCommands, 0x58) = vertexMainAddress | 0x7FFF0000;
    writer->write(commonCommands, (-(b6c[11] == 0 ? 2 : 0) << 2) + 32);
    writer->write(vertexCommands, 0x60);
    if (b6c[11] != 0) {
        copy<6>(geometryCommands, (void*)data_003B667C);
        field<s32>(geometryCommands, 0x0) = b6c[8];
        field<s32>(geometryCommands, 0x8) = field<s32>(commonCommands, 0x24) - 1 | 0x8000000;
        field<s32>(geometryCommands, 0x10) = field<s32>(commonCommands, 0x20) | 0x7FFF0000;
        writer->write(geometryCommands, 0x18);
    }
}

void nw::gfx::ShaderBinaryInfo::writeProgramCode(nw::gfx::CommandWriter* writer)
{
    s32 b30[2];
    s32 b28[2];
    s32 b20[2];
    s32 b18[2];
    field<s32>(b18, 0x0) = 0;
    field<s32>(b18, 0x4) = 0;
    s32 programCodeNum = mProgramCodeNum;
    field<s32>(b18, 0x4) = 0xF02CB;
    if ((u32)programCodeNum > 0x200) programCodeNum = 0x200;
    writer->write(b18, 8);
    writeRegisterData(writer, 0x2CC, mProgramCode, programCodeNum);
    field<s32>(b20, 0x0) = data_003B65EC;
    field<s32>(b20, 0x4) = 0xF02BF;
    writer->write(b20, 8);
    if (mGeometryShaderNum > 0) {
        field<s32>(b28, 0x0) = 0;
        field<s32>(b28, 0x4) = 0;
        field<s32>(b28, 0x4) = 0xF029B;
        writer->write(b28, 8);
        writeRegisterData(writer, 0x29C, mProgramCode, mProgramCodeNum);
        field<s32>(b30, 0x0) = data_003B65F4;
        field<s32>(b30, 0x4) = 0xF028F;
        writer->write(b30, 8);
    }
}

void nw::gfx::ShaderBinaryInfo::writeConstants(nw::gfx::CommandWriter* writer, s32 exeIndex)
{
    s32 b3c[6];
    u8* newCurrent;
    s32 i = 0;
    nw::gfx::ShaderExe* exes = mExes[exeIndex];
    bool isGeometryShader = exes->mIsGeometryShader;
    s32 isGeometry = !isGeometryShader ? isGeometryShader : 1;
    s32 floatRegister = 0x2C0;
    s32 intRegister = floatRegister - 0xF;
    s32 constants = (s32)((u8*)exes + exes->mConstantsOffset);
    s32 constantNum = exes->mConstantNum;
    if (isGeometry != 0) {
        floatRegister = 0x290;
        intRegister = floatRegister - 0xF;
    }
    if (constantNum != 0) {
        s32 v5 = (s32)b3c;
        s32 v6 = (u16)floatRegister | (s32)0x80300000;
        do {
            s32 constant = constants + i * 0x14;
            u16 constantType = field<u16>(constant, 0x0);
            if (constantType != 0) {
                if (constantType == 1) {
                    field<s32>(b3c, 0x10) = field<s32>(constant, 0x4);
                    field<s32>(b3c, 0x14) = (u16)(field<u16>(constant, 0x2) + intRegister) | 0xF0000;
                    u8* current = writer->mCurrent;
                    if (&current[8] <= writer->mEnd) {
                        memcpy(current, (void*)((s32)b3c + 16), 8);
                        newCurrent = &writer->mCurrent[8];
                        goto L47;
                    }
                } else {
                    if (constantType != 2) goto L5C;
                    field<s32>(v5, 0x0) = 0;
                    field<s32>(v5, 0x4) = 0;
                    field<s32>(v5, 0x8) = 0;
                    field<s32>(v5, 0xC) = 0;
                    field<s32>(v5, 0x10) = 0;
                    field<s32>(v5, 0x14) = 0;
                    field<s32>(b3c, 0x0) = field<u16>(constant, 0x2);
                    field<s32>(b3c, 0x4) = v6 | 0xF0000;
                    field<s32>(b3c, 0x8) = (u32)(field<s32>(constant, 0xC) << 8) >> 0x18 | field<s32>(constant, 0x10) << 8;
                    field<s32>(b3c, 0xC) = (u16)((u32)field<s32>(constant, 0x8) >> 8) | field<s32>(constant, 0xC) << 16 & (-0x10000);
                    field<s32>(b3c, 0x10) = field<s32>(constant, 0x4) & 0xFFFFFF | field<s32>(constant, 0x8) << 0x18;
                    u8* current2 = writer->mCurrent;
                    if (&current2[24] <= writer->mEnd) {
                        memcpy(current2, b3c, 0x18);
                        newCurrent = &writer->mCurrent[24];
                        goto L47;
                    }
                }
                writer->mIsOverflow = true;
                goto L5C;
            L47:;
                writer->mCurrent = newCurrent;
            }
        L5C:;
            i++;
        } while ((u32)exes->mConstantNum > (u32)i);
    }
}

// How many bytes makeCommonCommand needs.
s32 nw::gfx::ShaderBinaryInfo::calcCommonCommandSize()
{
    s32 restNum;
    s32 blockNum2;
    s32 restNum2;
    s32 blockNum3;
    s32 restNum3;
    s32 blockNum4;
    s32 restNum4;
    s32 blockNum;
    s32 swizzleNum = mSwizzleNum;
    s32 swizzleSize = 0;
    s32 geometrySwizzleNum = swizzleNum;
    do {
        blockNum = (u32)swizzleNum <= 128 ? swizzleNum : 128;
        swizzleSize = swizzleSize + (blockNum << 2) + 4;
        if ((blockNum & 1) == 0) swizzleSize += 4;
        restNum = swizzleNum;
        swizzleNum -= blockNum;
    } while (restNum != blockNum);
    s32 geometryShaderNum = mGeometryShaderNum;
    s32 allSwizzleSize = swizzleSize + 8;
    if (geometryShaderNum > 0) {
        s32 v6 = allSwizzleSize + 8;
        s32 geometrySwizzleSize = 0;
        do {
            blockNum2 = (u32)geometrySwizzleNum <= 128 ? geometrySwizzleNum : 128;
            geometrySwizzleSize = geometrySwizzleSize + (blockNum2 << 2) + 4;
            if ((blockNum2 & 1) == 0) geometrySwizzleSize += 4;
            restNum2 = geometrySwizzleNum;
            geometrySwizzleNum -= blockNum2;
        } while (restNum2 != blockNum2);
        allSwizzleSize = geometrySwizzleSize + v6;
    }
    s32 v10 = allSwizzleSize + 8;
    s32 programCodeNum = mProgramCodeNum;
    s32 codeSize = 0;
    s32 vertexCodeNum = (u32)programCodeNum <= 0x200 ? programCodeNum : 0x200;
    do {
        blockNum3 = (u32)vertexCodeNum <= 128 ? vertexCodeNum : 128;
        codeSize = codeSize + (blockNum3 << 2) + 4;
        if ((blockNum3 & 1) == 0) codeSize += 4;
        restNum3 = vertexCodeNum;
        vertexCodeNum -= blockNum3;
    } while (restNum3 != blockNum3);
    s32 allCodeSize = codeSize + 16;
    if (geometryShaderNum > 0) {
        s32 v16 = allCodeSize + 8;
        s32 geometryCodeSize = 0;
        do {
            blockNum4 = (u32)programCodeNum <= 128 ? programCodeNum : 128;
            geometryCodeSize = geometryCodeSize + (blockNum4 << 2) + 4;
            if ((blockNum4 & 1) == 0) geometryCodeSize += 4;
            restNum4 = programCodeNum;
            programCodeNum -= blockNum4;
        } while (restNum4 != blockNum4);
        allCodeSize = geometryCodeSize + v16 + 8;
    }
    return allCodeSize + v10;
}

s32 nw::gfx::ShaderBinaryInfo::makeProgramCommand(s32 vertexExeIndex, s32 geometryExeIndex, void* buffer, s32 bufferSize)
{
    s32 b28[2];
    nw::gfx::CommandWriter commandWriter;
    commandWriter.mEnd = (u8*)((u8*)buffer + bufferSize);
    commandWriter.mIsOverflow = false;
    if (geometryExeIndex >= 0) {
        field<s32>(b28, 0x0) = 1;
    } else {
        field<s32>(b28, 0x0) = 0;
    }
    field<s32>(b28, 0x4) = 0x10244;
    commandWriter.mStart = (u8*)buffer;
    commandWriter.mCurrent = (u8*)buffer;
    commandWriter.write(b28, 8);
    writeConstants(&commandWriter, vertexExeIndex);
    if (geometryExeIndex >= 0) writeConstants(&commandWriter, geometryExeIndex);
    writeOutAttributes(&commandWriter, vertexExeIndex, geometryExeIndex);
    return (s32)&commandWriter.mCurrent[(s32)commandWriter.mStart * -1];
}

// How many bytes makeProgramCommand needs.
s32 nw::gfx::ShaderBinaryInfo::calcProgramCommandSize(s32 vertexExeIndex, s32 geometryExeIndex)
{
    s32 size = 0;
    nw::gfx::ShaderExe* exes = mExes[vertexExeIndex];
    s32 constantNum = exes->mConstantNum;
    s32 constants = (s32)((u8*)exes + exes->mConstantsOffset);
    s32 constantIndex = size;
    if (constantNum != 0) {
        do {
            u16 constantType = field<u16>(constants, constantIndex * 20);
            if (constantType != 0) {
                if (constantType == 1) {
                    size += 8;
                } else if (constantType == 2) {
                    size += 0x18;
                }
            }
            constantIndex++;
        } while ((u32)constantNum > (u32)constantIndex);
    }
    s32 v5 = size + 8;
    if (geometryExeIndex >= 0) {
        s32 geometrySize = 0;
        nw::gfx::ShaderExe* exes2 = mExes[geometryExeIndex];
        s32 constantNum2 = exes2->mConstantNum;
        s32 geometryConstants = (s32)((u8*)exes2 + exes2->mConstantsOffset);
        s32 geometryConstantIndex = geometrySize;
        if (constantNum2 != 0) {
            do {
                u16 geometryConstantType = field<u16>(geometryConstants, geometryConstantIndex * 20);
                if (geometryConstantType != 0) {
                    if (geometryConstantType == 1) {
                        geometrySize += 8;
                    } else if (geometryConstantType == 2) {
                        geometrySize += 0x18;
                    }
                }
                geometryConstantIndex++;
            } while ((u32)constantNum2 > (u32)geometryConstantIndex);
        }
        v5 += geometrySize;
    }
    s32 isGeometryShader = (geometryExeIndex >> 0x1F) + 1;
    s32 outSize = (8 - (isGeometryShader == 0 ? 2 : 0)) * 4 + 0x60;
    if (isGeometryShader != 0) outSize += 0x18;
    return outSize + v5;
}
