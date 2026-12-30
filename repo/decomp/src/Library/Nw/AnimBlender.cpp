#include "Library/Nw/AnimBlender.hpp"

#include "Library/Nw/AnimGroup.hpp"
#include "Library/Nw/RuntimeTypeInfo.hpp"
#include "Library/Nw/TransformAnimInterpolator.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::gfx::AnimBlender::updateCache()
{
    for (s32 i = 0; i < (s32)((u8*)mAnimObjectsEnd + -(s32)mAnimObjectsBegin) >> 2; i++) {
        void* animObject = mAnimObjectsBegin[i];
        if (animObject) vcall<void>(animObject, 0x20);
    }
}

void nw::gfx::AnimBlender::updateFrame()
{
    for (s32 i = 0; i < (s32)((u8*)mAnimObjectsEnd + -(s32)mAnimObjectsBegin) >> 2; i++) {
        void* animObject = mAnimObjectsBegin[i];
        if (animObject) vcall<void>(animObject, 0x14);
    }
}

s32 nw::gfx::AnimBlender::tryBind(nw::gfx::AnimGroup* animGroup)
{
    mAnimGroup = animGroup;
    return 0;
}

nw::gfx::TransformAnimInterpolator::~TransformAnimInterpolator()
{

}

bool nw::gfx::AnimBlender::hasMemberAnim(s32 memberIndex)
{
    void** animObjectsBegin = mAnimObjectsBegin;
    s32 i = 0;
    if (i < (s32)((u8*)mAnimObjectsEnd + -(s32)animObjectsBegin) >> 2) {
        for (;;) {
            void* animObject = animObjectsBegin[i];
            if (animObject && vcall<s32>(animObject, 0x1C, memberIndex) != 0) break;
            animObjectsBegin = mAnimObjectsBegin;
            i++;
            if (i >= (s32)((u8*)mAnimObjectsEnd + -(s32)animObjectsBegin) >> 2) return false;
        }
        return true;
    }
    return false;
}

nw::ut::internal::RuntimeTypeInfo* nw::gfx::AnimBlender::getRuntimeTypeInfo()
{
    return &sAnimBlenderTypeInfo;
}
