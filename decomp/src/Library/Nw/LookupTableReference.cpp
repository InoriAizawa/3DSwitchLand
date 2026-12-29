#include "Library/Nw/LookupTableReference.hpp"

#include "Library/Collision/SphereInterpolator.hpp"
#include "Library/Nn/AppletSession.hpp"
#include "Library/Nw/ResAnim.hpp"
#include "Library/Nw/ResLookupTable.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::gfx::ResolveReferenceResult nw::gfx::resolveLookupTableReference(nw::gfx::ResReferenceLookupTable* reference, nw::gfx::ResGraphicsFileData* file)
{
    nw::gfx::ResolveReferenceResult result;
    nw::ut::ResDictionary* tableDictionaryHandle;
    nw::ut::ResDictionary* setDictionaryHandle;
    const char* setName;
    const char* tableName;
    s32 tableSet;
    s32 table;
    s32 v = 0;
    s32 setNameOffset = reference->mSetNameOffset;
    s32 isResolved = v;
    if (setNameOffset != 0) setName = (const char*)((u8*)reference + setNameOffset + 0x4);
    s32 tableNameOffset = reference->mTableNameOffset;
    if (setNameOffset == 0) setName = (const char*)v;
    if (tableNameOffset != 0) tableName = (const char*)((u8*)reference + tableNameOffset + 0x8);
    s32 lookupTableSetsOffset = file->mLookupTableSetsOffset;
    if (tableNameOffset == 0) tableName = (const char*)v;
    s32 setDictionary = (s32)(lookupTableSetsOffset == 0 ? (u8*)(void*)v : (u8*)file + lookupTableSetsOffset + 0x30);
    const char* searchedSetName = (const char*)setDictionary;
    s32 v4 = 0;
    if ((u32)(s32)searchedSetName != (u32)v4) {
        searchedSetName = setName;
        v4 = 0;
    }
    setDictionaryHandle = (nw::ut::ResDictionary*)setDictionary;
    if ((u32)(s32)searchedSetName != (u32)v4) {
        nw::ut::ResDictionaryNode* setNode = nw::ut::findDictionaryNode(&setDictionaryHandle, setName, strlen(setName));
        if (setNode) {
            s32 setOffset = field<s32>(setNode, 0xC);
            tableSet = (s32)(setOffset == 0 ? (u8*)(void*)v : (u8*)setNode + setOffset + 0xC);
            goto L27;
        }
    }
    tableSet = 0;
L27:;
    if (tableSet != 0) {
        s32 tablesOffset = field<s32>(tableSet, 0x1C);
        s32 tableDictionary = tablesOffset == 0 ? v : tableSet + tablesOffset + 0x1C;
        const char* searchedTableName = (const char*)tableDictionary;
        s32 v11 = 0;
        if ((u32)(s32)searchedTableName != (u32)v11) {
            searchedTableName = tableName;
            v11 = 0;
        }
        tableDictionaryHandle = (nw::ut::ResDictionary*)tableDictionary;
        if ((u32)(s32)searchedTableName != (u32)v11) {
            nw::ut::ResDictionaryNode* tableNode = nw::ut::findDictionaryNode(&tableDictionaryHandle, tableName, strlen(tableName));
            if (tableNode) {
                s32 tableOffset = field<s32>(tableNode, 0xC);
                table = (s32)(tableOffset == 0 ? (u8*)(void*)v : (u8*)tableNode + tableOffset + 0xC);
                goto L40;
            }
        }
        table = 0;
    L40:;
        if (table == 0 || (field<s32>(table, 0x0) & (s32)0x80000000) == 0) table = v;
        if (table != 0) {
            isResolved = 1;
            reference->mTargetOffset = table - (s32)&reference->mTargetOffset;
        }
    }
    s32 targetOffset = reference->mTargetOffset;
    if (targetOffset != 0) v = (s32)((u8*)reference + targetOffset + 0xC);
    result.mTarget = (void*)v;
    result.mIsResolved = 0 & ~0xFF | isResolved;
    return result;
}
