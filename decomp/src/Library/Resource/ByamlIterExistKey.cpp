#include "Library/Resource/ByamlIterExistKey.hpp"

#include "Library/Camera/AnimCameraInit.hpp"
#include "Library/Nn/CommandListCallback.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Resource/ByamlHashIter.hpp"
#include "Library/Sead/SafeStringCompare.hpp"
#include "Types.hpp"

al::CameraParamVision::CameraParamVision()
{
    mNearClipDistance = -1.0f;
    mFarClipDistance = -1.0f;
    mFovyDegree = 45.0f;
    mStereovisionDistance = 200.0f;
    mStereovisionDepth = 1.0f;
}

bool al::ByamlIter::isExistKey(const char* key)
{
    al::ByamlHashIter byamlHashIter;
    al::ByamlStringTableIter byamlStringTableIter;
    u8* rootNode = mRootNode;
    if (rootNode && *rootNode == 0xC1) {
        al::ByamlHeader* header = mHeader;
        byamlStringTableIter.mTable = (u32*)((u8*)header + header->mKeyTableOffset);
        s32 keyIndex = byamlStringTableIter.findStringIndex(key);
        if (keyIndex >= 0) {
            byamlHashIter.mData = (u32*)mRootNode;
            s32 isExist = (s32)byamlHashIter.findPair(keyIndex);
            if (isExist != 0) isExist = 1;
            return isExist;
        }
    }
    return false;
}
