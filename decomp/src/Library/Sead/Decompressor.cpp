#include "Library/Sead/ResourceMgr.hpp"

#include "Library/Sead/Decompressor.hpp"
#include "Library/Sead/ResourceLoadArg.hpp"
#include "Library/Sead/SZSDecompressor.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void sead::ResourceMgr::unregisterDecompressor(sead::Decompressor* decompressor)
{
    sead::ListNode* node = decompressor ? &decompressor->mListNode : NULL;
    if (field<s32>(node, 0xC) != 0) {
        field<s32>(node, 0xC) = 0;
        node->erase();
        mDecompressors.mCount--;
    }
}

sead::Decompressor::~Decompressor()
{
    sead::ResourceMgr* sResourceMgr2 = sResourceMgr;
    if (sResourceMgr2) sResourceMgr2->unregisterDecompressor(this);
}

sead::SZSDecompressor::~SZSDecompressor()
{

}
