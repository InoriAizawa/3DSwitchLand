#include "Library/Nn/NngxProgram.hpp"

#include "Library/Cfl/CflShape.hpp"
#include "Library/Nn/AttributeBinding.hpp"
#include "Library/Nn/CommandList.hpp"
#include "Library/Nn/CommandRequest.hpp"
#include "Library/Nn/CommandRequestType.hpp"
#include "Library/Nn/NngxCmdlist.hpp"
#include "Library/Nn/NngxShader.hpp"
#include "Library/Nn/NngxTexture.hpp"
#include "Library/Nn/NngxVertexSource.hpp"
#include "Library/Nn/OsHandleObjects.hpp"
#include "Library/Nn/Program.hpp"
#include "Library/Nn/ProgramState.hpp"
#include "Library/Nn/Shader.hpp"
#include "Library/Nn/Uniform.hpp"
#include "Library/Nw/CharStrmReader.hpp"
#include "Library/Nw/CharStrmReaderInitialize.hpp"
#include "Library/Nw/Hermite48Key.hpp"
#include "Library/Nw/ResFloatCurveSegment.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Nw/SoundUtil.hpp"
#include "Library/Nw/TextureImage.hpp"
#include "Library/Nw/UnifiedHermite48Key.hpp"
#include "Library/Nw/UnifiedHermite96Key.hpp"
#include "Library/Nw/WideTagProcessorBase.hpp"
#include "Library/Nw/WideTextWriter.hpp"
#include "Library/Resource/ByamlIter.hpp"
#include "Library/Sead/AudioSystemCtr.hpp"
#include "Library/Sead/TextStreamFormat.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersBubble.hpp"
#include "System/StaticInitializersPoo.hpp"
#include "Types.hpp"

extern s32 data_003A480C[];
extern nngx::Uniform sCurrentUniform;

// Finds the number base from the prefix (0b, 0x, 0 or none) and moves the iterator past it.
bool sead::StringUtil::tryParseBase(s32* base, sead::SafeStringIterator* iterator, const sead::SafeString& string)
{
    s32 isFound;
    s32 numberBase;
    sead::SafeString* iteratorString = iterator->mString;
    s32 index = iterator->mIndex;
    s32 length = iteratorString->calcLength();
    s32 v2 = index;
    s32 v3 = 0;
    if (v2 >= v3) {
        v2 = length;
        v3 = index;
    }
    const char* letterAddress = &cEmptyString[0];
    s32 letter = (s8)*(v2 >= v3 ? &iteratorString->mStringTop[index] : letterAddress);
    if ((u32)(letter - 0x30) >= 0xA) {
        isFound = 0;
    } else {
        if (letter != 0x30) {
            numberBase = 0xA;
        } else {
            s32 nextIndex = iterator->mIndex + 1;
            s32 nextLength = string.calcLength();
            if (nextIndex >= 0 && nextLength >= nextIndex) letterAddress = &string.mStringTop[nextIndex];
            s32 nextLetter = (s8)*letterAddress;
            if (nextLetter == 0x62) {
                *base = 2;
                iterator->mIndex += 2;
                goto L4F;
            }
            if (nextLetter == 0x78) {
                *base = 16;
                iterator->mIndex += 2;
                goto L4F;
            }
            numberBase = 8;
        }
        *base = numberBase;
    L4F:;
        isFound = 1;
    }
    return isFound;
}

void sead::StringUtil::parseSign(s32* sign, sead::SafeStringIterator* iterator)
{
    *sign = 1;
    sead::SafeString* string = iterator->mString;
    s32 index = iterator->mIndex;
    s32 length = string->calcLength();
    s32 letter = (s8)*(index >= 0 && length >= index ? &string->mStringTop[index] : &cEmptyString[0]);
    if (letter != 0x2B) {
        if (letter != 0x2D) return;
        *sign = -1;
    }
    iterator->mIndex++;
}

bool nw::font::WideTextWriter::calcLineRect(nw::ut::Rect* rect, u16** string, s32 length)
{
    nw::ut::Rect tagRect;
    s32 tagWriter[25];
    nw::font::PrintContext tagContext;
    nw::ut::Rect controlRect;
    nw::font::CharStrmReader reader;
    s32 b68[4];
    nw::font::PrintContext context;
    s32 result;
    f32 nextX;
    s32 readFuncAdjust2;
    s32 v18;
    f32 widthLimit = mWidthLimit;
    u16* text = *string;
    context.mWriter = this;
    context.mString = text;
    u16* end = &text[length];
    context.mOriginX = 0.0f;
    f32 cursorX = 0.0f;
    context.mOriginY = 0.0f;
    context.mIsFirstLetter = 0;
    s32 isCharSpaceNeeded = 0;
    s32 isWidthExceeded = 0;
    u16* lastCharStrm = NULL;
    s32 isWidthLimited = widthLimit >= 3.40282347e38f ? 0 : 1;
    reader.initialize(mFont);
    nw::font::Font* font = mFont;
    if (font) font = (nw::font::Font*)vcall<s32>(font, 0x24);
    f32 lineSpace = mLineSpace;
    f32 lineHeight = lineSpace + (f32)(s32)font * mScaleY;
    rect->mLeft = 0.0f;
    rect->mRight = 0.0f;
    f32 x11 = 0.0f;
    f32 x12 = x11;
    if (!(x12 <= lineHeight - lineSpace)) x11 = lineHeight - lineSpace;
    rect->mTop = x11;
    rect->mBottom = !(x12 >= lineHeight - lineSpace) ? lineHeight - lineSpace : 0.0f;
    copy<4>(b68, rect);
    s32 readFuncAdjust = reader.mReadFuncAdjust;
    reader.mCharStrm = text;
    s32 v7 = (s32)((u8*)&reader + (readFuncAdjust >> 1));
    s32 code = ((s32 (*)(s32))((readFuncAdjust & 1) == 0 ? reader.mReadFunc : field<s32>(field<s32>(v7, 0x0), reader.mReadFunc)))(v7);
    if (reader.mCharStrm <= end) {
        for (;;) {
            if ((u32)code >= 32) {
                f32 charX = cursorX;
                bool isWidthFixed = mIsWidthFixed;
                if (isCharSpaceNeeded != 0) charX = mCharSpace + charX;
                if (isWidthFixed) {
                    nextX = mFixedWidth + charX;
                } else {
                    nw::font::Font* font2 = mFont;
                    s32 charWidth = vcall<s32>(font2, 0x38, code);
                    nextX = charX + (f32)charWidth * mScaleX;
                }
                if (isWidthLimited != 0) {
                    u16* p2 = lastCharStrm;
                    if (p2) {
                        if (!(mWidthLimit < nextX - 0.0f)) goto LE5;
                    } else if ((s32)p2 >= 0) {
                        goto LE5;
                    }
                } else if ((u32)isWidthLimited >= 0) {
                    goto LE5;
                }
                isWidthExceeded = 1;
                code = 0xA;
                reader.mCharStrm = lastCharStrm;
                goto LFF;
            LE5:;
                f32 left = rect->mLeft;
                cursorX = nextX;
                isCharSpaceNeeded = 1;
                if (!(left <= nextX)) left = cursorX;
                rect->mLeft = left;
                f32 right = rect->mRight;
                if (!(right >= cursorX)) right = cursorX;
                rect->mRight = right;
            } else {
                controlRect.mLeft = cursorX;
                u16* p3 = (u16*)isWidthLimited;
                s32 v12 = 0;
                if ((u32)(s32)p3 != (u32)v12) {
                    p3 = (u16*)code;
                    v12 = 0xA;
                    if ((u32)(s32)p3 != (u32)v12) {
                        p3 = lastCharStrm;
                        v12 = 0;
                    }
                }
                controlRect.mTop = 0.0f;
                controlRect.mRight = 0.0f;
                controlRect.mBottom = 0.0f;
                context.mString = reader.mCharStrm;
                context.mIsFirstLetter = isCharSpaceNeeded ^ 1;
                mCursorX = cursorX;
                if ((u32)(s32)p3 != (u32)v12) {
                    tagContext = context;
                    memcpy(((nw::font::WideTextWriter*)tagWriter), this, 0x64);
                    tagRect.mLeft = 0.0f;
                    tagRect.mTop = 0.0f;
                    tagRect.mRight = 0.0f;
                    tagRect.mBottom = 0.0f;
                    tagContext.mWriter = ((nw::font::WideTextWriter*)tagWriter);
                    nw::font::WideTagProcessorBase* tagProcessor = mTagProcessor;
                    tagProcessor->calcRect(&tagRect, code, &tagContext);
                    if (tagRect.mRight - tagRect.mLeft > 0.0f && ((nw::font::WideTextWriter*)tagWriter)->mCursorX - context.mOriginX > mWidthLimit) {
                        isWidthExceeded = 1;
                        code = 0xA;
                        reader.mCharStrm = lastCharStrm;
                        goto LFF;
                    }
                }
                nw::font::WideTagProcessorBase* tagProcessor2 = mTagProcessor;
                s32 tagResult = tagProcessor2->calcRect(&controlRect, code, &context);
                reader.mCharStrm = context.mString;
                f32 left2 = rect->mLeft;
                f32 left3 = controlRect.mLeft;
                if (!(left2 <= left3)) left2 = left3;
                rect->mLeft = left2;
                f32 top = rect->mTop;
                f32 top2 = controlRect.mTop;
                if (!(top <= top2)) top = top2;
                rect->mTop = top;
                f32 right2 = rect->mRight;
                f32 right3 = controlRect.mRight;
                if (!(right2 >= right3)) right2 = right3;
                rect->mRight = right2;
                f32 bottom = rect->mBottom;
                f32 bottom2 = controlRect.mBottom;
                if (!(bottom >= bottom2)) bottom = bottom2;
                rect->mBottom = bottom;
                cursorX = mCursorX;
                if (tagResult == 4) break;
                if (tagResult == 1) {
                    isCharSpaceNeeded = 0;
                } else if (tagResult == 2) {
                    isCharSpaceNeeded = 1;
                } else if (tagResult == 3) {
                    goto L102;
                }
            }
            readFuncAdjust2 = reader.mReadFuncAdjust;
            if (isWidthLimited != 0) lastCharStrm = reader.mCharStrm;
            v18 = (s32)((u8*)&reader + (readFuncAdjust2 >> 1));
            code = ((s32 (*)(s32))((readFuncAdjust2 & 1) == 0 ? reader.mReadFunc : field<s32>(field<s32>(v18, 0x0), reader.mReadFunc)))(v18);
        LFF:;
            if (reader.mCharStrm > end) goto L102;
        }
        *string = &(*string)[length];
        result = 0;
        return result;
    }
L102:;
    *string = reader.mCharStrm;
    result = isWidthExceeded;
    return result;
}

f32 nw::anim::interpolateHermite(f32 value0, f32 slope0, f32 value1, f32 slope1, f32 frame, f32 duration)
{
    f32 rate = frame / duration;
    f32 rateFromEnd = rate - 1.0f;
    return value0 + (value0 - value1) * (rate * 2.0f - 3.0f) * (rate * rate) + frame * rateFromEnd * (rateFromEnd * slope0 + rate * slope1);
}

nw::anim::Hermite64Key* nw::anim::Hermite64Segment::findKey(f32 frame)
{
    s32 previousKey;
    s32 nextKey;
    nw::anim::Hermite64Key* key = &mKeys[0];
    s32 keyFrame = toUInt(floorF(frame / mFrameScale + 0.5f));
    if ((mKeys[0].mFrameAndValue & 0xFFF) <= (u32)keyFrame) {
        u16 keyNum = mKeyNum;
        s32 v4 = (s32)((u8*)this + keyNum * 8);
        key = (nw::anim::Hermite64Key*)(v4 + 0xC);
        if ((u32)(field<s32>(v4, 0xC) & 0xFFF) > (u32)keyFrame) {
            s32 v5 = (s32)((u8*)this + toUInt(mInverseDuration * ((f32)(keyNum - 1) * frame)) * 8);
            key = (nw::anim::Hermite64Key*)(v5 + 0x14);
            if ((u32)(field<s32>(v5, 0x14) & 0xFFF) <= (u32)keyFrame) {
                do {
                    nextKey = field<s32>(key, 0x8);
                    key = (nw::anim::Hermite64Key*)((u8*)key + 0x8);
                } while ((u32)(nextKey & 0xFFF) <= (u32)keyFrame);
                return (nw::anim::Hermite64Key*)((u8*)key + -0x8);
            }
            do {
                previousKey = field<s32>(key, -0x8);
                key = (nw::anim::Hermite64Key*)((u8*)key + -0x8);
            } while ((u32)(previousKey & 0xFFF) > (u32)keyFrame);
        }
    }
    return key;
}

nw::anim::Hermite48Key* nw::anim::Hermite48Segment::findKey(f32 frame)
{
    u8 previousFrame;
    u8 nextFrame;
    nw::anim::Hermite48Key* key = &mKeys[0];
    s32 keyFrame = toUInt(floorF(frame / mFrameScale + 0.5f));
    if (mKeys[0].mFrame <= (u32)keyFrame) {
        u16 keyNum = mKeyNum;
        s32 v4 = (s32)((u8*)this + keyNum * 6);
        key = (nw::anim::Hermite48Key*)(v4 + 0xE);
        if (field<u8>(v4, 0xE) > (u32)keyFrame) {
            s32 keyIndex = toUInt(mInverseDuration * ((f32)(keyNum - 1) * frame));
            s32 v6 = (s32)((u8*)this + keyIndex * 6);
            key = (nw::anim::Hermite48Key*)(v6 + 0x14);
            if (field<u8>(v6, 0x14) <= (u32)keyFrame) {
                do {
                    nextFrame = field<u8>(key, 0x6);
                    key = (nw::anim::Hermite48Key*)((u8*)key + 0x6);
                } while (nextFrame <= (u32)keyFrame);
                return (nw::anim::Hermite48Key*)((u8*)key + -0x6);
            }
            do {
                previousFrame = field<u8>(key, -0x6);
                key = (nw::anim::Hermite48Key*)((u8*)key + -0x6);
            } while (previousFrame > (u32)keyFrame);
        }
    }
    return key;
}

nw::anim::UnifiedHermite96Key* nw::anim::UnifiedHermite96Segment::findKey(f32 frame)
{
    nw::anim::UnifiedHermite96Key* key = &mKeys[0];
    if (!(mKeys[0].mFrame > frame)) {
        u16 keyNum = mKeyNum;
        key = (nw::anim::UnifiedHermite96Key*)((u8*)this + keyNum * 12 - 0x4);
        if (!(key->mFrame <= frame)) {
            s32 keyIndex = toUInt(mInverseDuration * ((f32)(keyNum - 1) * frame));
            s32 v2 = (s32)((u8*)this + keyIndex * 12);
            key = (nw::anim::UnifiedHermite96Key*)(v2 + 8);
            if (!(field<f32>(v2, 0x8) > frame)) {
                do {
                    key = (nw::anim::UnifiedHermite96Key*)((u8*)key + 0xC);
                } while (key->mFrame <= frame);
                key = (nw::anim::UnifiedHermite96Key*)((u8*)key + -0xC);
            } else {
                do {
                    key = (nw::anim::UnifiedHermite96Key*)((u8*)key + -0xC);
                } while (key->mFrame > frame);
            }
        }
    }
    return key;
}

nw::anim::UnifiedHermite48Key* nw::anim::UnifiedHermite48Segment::findKey(f32 frame)
{
    u16 previousFrame;
    u16 nextFrame;
    nw::anim::UnifiedHermite48Key* key = &mKeys[0];
    s32 keyFrame = toInt(floorF(frame / mFrameScale * 32.0f + 0.5f));
    if (mKeys[0].mFrame <= (u32)keyFrame) {
        u16 keyNum = mKeyNum;
        s32 v4 = (s32)((u8*)this + keyNum * 6);
        key = (nw::anim::UnifiedHermite48Key*)(v4 + 0xE);
        if (field<u16>(v4, 0xE) > (u32)keyFrame) {
            s32 keyIndex = toUInt(mInverseDuration * ((f32)(keyNum - 1) * frame));
            s32 v6 = (s32)((u8*)this + keyIndex * 6);
            key = (nw::anim::UnifiedHermite48Key*)(v6 + 0x14);
            if (field<u16>(v6, 0x14) <= (u32)keyFrame) {
                do {
                    nextFrame = field<u16>(key, 0x6);
                    key = (nw::anim::UnifiedHermite48Key*)((u8*)key + 0x6);
                } while (nextFrame <= (u32)keyFrame);
                return (nw::anim::UnifiedHermite48Key*)((u8*)key + -0x6);
            }
            do {
                previousFrame = field<u16>(key, -0x6);
                key = (nw::anim::UnifiedHermite48Key*)((u8*)key + -0x6);
            } while (previousFrame > (u32)keyFrame);
        }
    }
    return key;
}

nw::anim::UnifiedHermite32Key* nw::anim::UnifiedHermite32Segment::findKey(f32 frame)
{
    u8 previousFrame;
    u8 nextFrame;
    nw::anim::UnifiedHermite32Key* key = &mKeys[0];
    s32 keyFrame = toUInt(floorF(frame / mFrameScale + 0.5f));
    if (mKeys[0].mFrame <= (u32)keyFrame) {
        u16 keyNum = mKeyNum;
        s32 v4 = (s32)((u8*)this + keyNum * 4);
        key = (nw::anim::UnifiedHermite32Key*)(v4 + 16);
        if (field<u8>(v4, 0x10) > (u32)keyFrame) {
            s32 v5 = (s32)((u8*)this + toUInt(mInverseDuration * ((f32)(keyNum - 1) * frame)) * 4);
            key = (nw::anim::UnifiedHermite32Key*)(v5 + 0x14);
            if (field<u8>(v5, 0x14) <= (u32)keyFrame) {
                do {
                    nextFrame = field<u8>(key, 0x4);
                    key = (nw::anim::UnifiedHermite32Key*)((u8*)key + 0x4);
                } while (nextFrame <= (u32)keyFrame);
                return (nw::anim::UnifiedHermite32Key*)((u8*)key + -0x4);
            }
            do {
                previousFrame = field<u8>(key, -0x4);
                key = (nw::anim::UnifiedHermite32Key*)((u8*)key + -0x4);
            } while (previousFrame > (u32)keyFrame);
        }
    }
    return key;
}

s32 nn::os::LightSemaphore::release_00205E70(s32 num)
{
    s32 v3;
    s32 v4;
    s32 v;
    s32 v2;
    s16 maxCount = mMaxCount;
    do {
        v = ldrex((s32)this);
        v2 = strex(maxCount - num >= v ? v + num : maxCount, (s32)this);
    } while (v2 != 0);
    set_cp15<7, 10, 0, 4>(0);
    if (v <= 0 || mWaitingNum > 0) v3 = ::svc<0x22, 0x3f>(v4, sAddressArbiter, (s32)this, 0, num, v, (s32)this);
    return v;
}

void nngx::addMipmapRequest(u32 srcAddress, u32 dstAddress, s32 width, s32 height, s32 format)
{
    nngx::CommandList* commandList = sBoundCommandList;
    nngx::CommandRequest* request = &commandList->mRequests[commandList->mRequestNum];
    request->mType = cCommandRequestType_DisplayTransfer;
    s32 oldFlags = request->mArgs[4];
    request->mArgs[0] = srcAddress;
    request->mArgs[1] = dstAddress;
    field<u16>(request, 0x10) = width;
    s32 formatFlags = 0x38 & format << 3 | oldFlags & ~0x38;
    field<u16>(request, 0xC) = request->mArgs[3];
    field<u16>(request, 0x12) = height;
    field<u16>(request, 0xE) = (u32)request->mArgs[3] >> 16;
    request->mArgs[4] = (formatFlags & ~7 | (u32)(formatFlags << 0x1A) >> 0x1D) & ~0x7C0 | 0x900;
    nn::gxlow::disableInterrupts();
    commandList->mRequestNum++;
    if (sRunningCommandList == commandList && sIsCommandListRunning && !sIsCommandListBusy) {
        sIsCommandListBusy = true;
        nngx::runNextRequest();
    }
    nn::gxlow::enableInterrupts();
}

bool nngx::allocateTextureImage(s32 memoryFlags, nngx::TextureImage* image)
{
    s32 copiedArea;
    s32 copiedAddress;
    s32 copyAddress;
    s32 vramAddress;
    s32 mainMemoryAddress;
    s32 isAllocated = 1;
    void* sNngxAllocator2 = sNngxAllocator;
    s32 usage = isAllocated | 0x2010000 >> 0x11;
    if (memoryFlags != 0x2010000) {
        if (memoryFlags > 0x2010000) {
            if (memoryFlags + (s32)(s32)0xFDFF0000 == 0x10000 || memoryFlags + (s32)(s32)0xFDFF0000 == 0x20000) {
                s32 vramArea = memoryFlags + (s32)(s32)0xFE000000 != 0x20000 ? 0x30000 : 0x20000;
                image->mArea = vramArea;
                if (!sNngxAllocator2) {
                    vramAddress = 0;
                } else {
                    vramAddress = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(vramArea, usage, image->mId, image->mSize);
                }
                if (vramAddress == 0) isAllocated = 0;
                image->mAddress = vramAddress;
            }
        } else if (memoryFlags + (s32)(s32)0xFF000000 == 0x10000) {
            if (!sNngxAllocator2) {
                mainMemoryAddress = 0;
            } else {
                mainMemoryAddress = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(0x10000, usage, image->mId, image->mSize);
            }
            image->mMainMemoryBuffer = (u8*)mainMemoryAddress;
            if (mainMemoryAddress == 0) isAllocated = 0;
            image->mAddress = mainMemoryAddress;
        } else {
            if (memoryFlags + (s32)(s32)0xFEFF0000 == 0x10000) {
                copiedArea = 0x20000;
            } else {
                if (memoryFlags + (s32)(s32)0xFEFF0000 != 0x20000) return isAllocated;
                copiedArea = 0x30000;
            }
            image->mArea = copiedArea;
            if (!sNngxAllocator2) {
                copiedAddress = 0;
            } else {
                copiedAddress = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator2)(copiedArea, usage, image->mId, image->mSize);
            }
            image->mAddress = copiedAddress;
            void* sNngxAllocator3 = sNngxAllocator;
            if (!sNngxAllocator3) {
                copyAddress = 0;
            } else {
                copyAddress = ((s32 (*)(s32, s32, s32, s32))sNngxAllocator3)(0x10000, usage, image->mId, image->mSize);
            }
            image->mMainMemoryBuffer = (u8*)copyAddress;
            u32 address = image->mAddress;
            if ((s32)address == 0 || copyAddress == 0) {
                isAllocated = 0;
                if ((s32)address != 0) {
                    void* sNngxDeallocator2 = sNngxDeallocator;
                    if (sNngxDeallocator2) ((void (*)(s32, s32, s32, s32))sNngxDeallocator2)(image->mArea, usage, image->mId, address);
                }
                u8* mainMemoryBuffer = image->mMainMemoryBuffer;
                if (mainMemoryBuffer) {
                    void* sNngxDeallocator3 = sNngxDeallocator;
                    if (sNngxDeallocator3) ((void (*)(s32, s32, s32, s32))sNngxDeallocator3)(0x10000, usage, image->mId, (s32)mainMemoryBuffer);
                }
            }
        }
    }
    return isAllocated;
}

// The shader -1 stands for the chip's own fragment shader.
void nngx::detachShader(s32 program, s32 shader)
{
    nngx::ProgramState* sProgramState2 = sProgramState;
    nngx::Program* foundProgram = sProgramState2->mPrograms[(program & 0x1FF)];
    if (foundProgram) {
        while (foundProgram->mId != program) {
            foundProgram = foundProgram->mNext;
            if (!foundProgram) break;
        }
    }
    foundProgram->mIsAttachmentChanged = true;
    if (shader != -1) {
        s32 deletedShader = 0;
        nngx::Shader* foundShader = sProgramState2->mShaders[(shader & 0x1FF)];
        if (foundShader) {
            while (foundShader->mId != shader) {
                foundShader = foundShader->mNext;
                if (!foundShader) break;
            }
        }
        s32 type = foundShader->mType;
        if (type - 0x8B00 != 0x31) {
            if (type - 0x6000 != 1) goto L3E;
            foundShader->mAttachCount--;
            foundProgram->mGeometryShader = NULL;
            if (foundShader->mAttachCount != 0 || !foundShader->mIsDeleteRequested) goto L3E;
        } else {
            foundShader->mAttachCount--;
            foundProgram->mVertexShader = NULL;
            if (foundShader->mAttachCount != 0 || !foundShader->mIsDeleteRequested) goto L3E;
        }
        deletedShader = shader;
    L3E:;
        if (deletedShader != 0) {
            s32 previousShader = 0;
            s32 bucket = (s32)((u8*)sProgramState2 + (deletedShader & 0x1FF) * 4);
            s32 deletedNode = field<s32>(bucket, 0x808);
            s32 firstShader = deletedNode;
            if (deletedNode != 0) {
                while (field<s32>(deletedNode, 0x8) != deletedShader) {
                    previousShader = deletedNode;
                    deletedNode = field<s32>(deletedNode, 0x18);
                    if (deletedNode == 0) break;
                }
                if (previousShader != 0) {
                    field<s32>(previousShader, 0x18) = field<s32>(deletedNode, 0x18);
                    goto L54;
                }
            }
            field<s32>(bucket, 0x808) = field<s32>(firstShader, 0x18);
        L54:;
            if ((u32)sNextShaderId > (u32)deletedShader) sNextShaderId = deletedShader;
            s32 binary = field<s32>(deletedNode, 0x0);
            if (binary != 0) {
                s32 referenceNum = field<s32>(binary, 0x18) - 1;
                field<s32>(binary, 0x18) = referenceNum;
                nngx::ShaderBinary* shaderBinary = (nngx::ShaderBinary*)field<s32>(deletedNode, 0x0);
                if (referenceNum == 0) nngx::deleteShaderBinary(shaderBinary);
            }
            void* sNngxDeallocator2 = sNngxDeallocator;
            if (sNngxDeallocator2) ((void (*)(s32, s32, s32, s32))sNngxDeallocator2)(0x10000, 0x100, 0, deletedNode);
        }
    } else {
        foundProgram->mFragmentShader = 0;
    }
}

void nngx::destroyProgram(s32 program)
{
    nngx::Program* previousProgram = NULL;
    nngx::Program* foundProgram = sProgramState->mPrograms[(program & 0x1FF)];
    if (foundProgram) {
        while (foundProgram->mId != program) {
            previousProgram = foundProgram;
            foundProgram = foundProgram->mNext;
            if (!foundProgram) break;
        }
    }
    nngx::Shader* vertexShader = foundProgram->mVertexShader;
    if (vertexShader) nngx::detachShader(program, vertexShader->mId);
    nngx::Shader* geometryShader = foundProgram->mGeometryShader;
    if (geometryShader) nngx::detachShader(program, geometryShader->mId);
    if (previousProgram) {
        previousProgram->mNext = foundProgram->mNext;
    } else {
        s32 bucket = (s32)((u8*)sProgramState + (program & 0x1FF) * 4);
        field<s32>(bucket, 0x8) = field<s32>(field<s32>(bucket, 0x8), 0x0);
    }
    if ((u32)sNextProgramId > (u32)program) sNextProgramId = program;
    f32* vertexUniformValues = foundProgram->mVertexUniformValues;
    if (vertexUniformValues) {
        void* sNngxDeallocator2 = sNngxDeallocator;
        if (sNngxDeallocator2) ((void (*)(s32, s32, s32, s32))sNngxDeallocator2)(0x10000, 0x100, 0, (s32)vertexUniformValues);
    }
    f32* geometryUniformValues = foundProgram->mGeometryUniformValues;
    if (geometryUniformValues) {
        void* sNngxDeallocator3 = sNngxDeallocator;
        if (sNngxDeallocator3) ((void (*)(s32, s32, s32, s32))sNngxDeallocator3)(0x10000, 0x100, 0, (s32)geometryUniformValues);
    }
    nngx::Uniform* uniforms = foundProgram->mUniforms;
    if (uniforms) {
        void* sNngxDeallocator4 = sNngxDeallocator;
        if (sNngxDeallocator4) ((void (*)(s32, s32, s32, s32))sNngxDeallocator4)(0x10000, 0x100, 0, (s32)uniforms);
    }
    nngx::AttributeBinding* binding = foundProgram->mAttributeBindings;
    if (binding) {
        do {
            void* sNngxDeallocator5 = sNngxDeallocator;
            nngx::AttributeBinding* next = binding->mNext;
            void* p = sNngxDeallocator5;
            s32 v12 = 0;
            if ((u32)(s32)p != (u32)v12) {
                ((void (*)(s32, s32, s32, s32))sNngxDeallocator5)(0x10000, 0x100, 0, (s32)binding->mName);
                void* sNngxDeallocator6 = sNngxDeallocator;
                p = sNngxDeallocator6;
                v12 = 0;
                if ((u32)(s32)p != (u32)v12) ((void (*)(s32, s32, s32, s32))sNngxDeallocator6)(0x10000, 0x100, 0, (s32)binding);
            }
            binding = next;
        } while (binding);
    }
    void* sNngxDeallocator7 = sNngxDeallocator;
    if (!sNngxDeallocator7) return;
    ((void (*)(s32, s32, s32, s32))sNngxDeallocator7)(0x10000, 0x100, 0, (s32)foundProgram);
}

// Bit 0x40000 of the location marks a dmp_ uniform of the chip's fragment shader; the other uniforms are the vertex or geometry shader's own.
void nngx::setUniformInts(s32 location, s32* values, s32 componentNum, s32 count)
{
    s32 r12;
    s32 v167;
    s32 v168;
    s32 registerValues34;
    s32 dirtyFlagsToSet;
    s32 v169;
    s32 v170;
    s32 uniformIndex;
    s32 v2;
    s32 v3;
    nngx::Shader** p;
    s32 registerValues35;
    s32 v171;
    s32 values45;
    s32 v172;
    s32 v173;
    s32 registerValues36;
    s32 registerValues37;
    s32 v174;
    s32 values46;
    s32 registerValues38;
    s32 values47;
    s32 registerValues39;
    s32 v175;
    s32 dirtyFlags3;
    s32 values48;
    s32 values49;
    s32 values50;
    s32 values51;
    s32 values52;
    s32 values53;
    s32 values54;
    s32 values55;
    s32 v176;
    s32 v177;
    s32 registerValues40;
    s32 values58;
    s32 v184;
    s32 v185;
    s32 registerValues44;
    s32 v186;
    s32 v187;
    s32 registerValues45;
    s32 values59;
    s32 values60;
    s32 values61;
    s32 values62;
    s32 values65;
    s32 registerValues49;
    s32 v190;
    s32 v191;
    s32 values66;
    s32 v192;
    s32 k;
    u8 isEnabled;
    s32 v193;
    s32 v194;
    s32 v195;
    s32 v196;
    s32 m;
    s32 registerValues51;
    s32 v223;
    s32 v224;
    s32 values71;
    s32 v225;
    s32 v226;
    s32 v227;
    s32 v228;
    s32 v207;
    s32 v209;
    s32 v210;
    s32 v208;
    s32 values68;
    s32 v211;
    s32 v212;
    s32 v214;
    s32 v215;
    s32 values69;
    s32 v216;
    s32 v217;
    s32 v218;
    s32 v219;
    s32 v199;
    s32 v200;
    s32 v201;
    s32 v202;
    s32 v203;
    s32 v204;
    s32 v205;
    s32 values67;
    s32 registerValues52;
    s32 v206;
    s32 v232;
    s32 values73;
    s32 v233;
    s32 dirtyFlags;
    s32 v4;
    s32 v234;
    s32 v235;
    s32 v236;
    s32 v237;
    s32 v238;
    s32 v239;
    s32 v13;
    s32 v241;
    s32 values74;
    s32 registerValues53;
    s32 v240;
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v14;
    s32 v15;
    s32 values3;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;
    s32 v22;
    s32 values4;
    s32 registerValues2;
    s32 v23;
    s32 v24;
    s32 v25;
    s32 v26;
    s32 v27;
    s32 v28;
    s32 v29;
    s32 v30;
    s32 registerValues3;
    s32 v31;
    s32 v32;
    s32 values5;
    s32 values22;
    bool isReflectionLutDisabled;
    s32 v53;
    s32 registerValues19;
    s32 values24;
    s32 registerValues5;
    s32 v34;
    s32 values6;
    s32 registerValues4;
    s32 v33;
    s32 values11;
    s32 registerValues9;
    s32 v41;
    s32 values12;
    bool isAlphaShadowed2;
    bool isPrimaryShadowed;
    s32 v43;
    s32 registerValues11;
    bool isAlphaShadowed;
    s32 values14;
    bool isPrimaryShadowed2;
    s32 v45;
    s32 values16;
    s32 values17;
    s32 registerValues13;
    bool isPrimaryShadowed3;
    s32 v47;
    s32 values7;
    s32 v35;
    s32 v36;
    s32 registerValues6;
    s32 values10;
    s32 v39;
    s32 registerValues8;
    s32 v40;
    s32 v48;
    s32 values18;
    s32 registerValues15;
    s32 v49;
    s32 registerValues7;
    s32 values8;
    s32 v37;
    s32 values9;
    s32 values19;
    s32 registerValues16;
    s32 v50;
    s32 values20;
    s32 registerValues17;
    s32 v51;
    s32 values21;
    s32 registerValues18;
    s32 v52;
    s32 v74;
    s32 values25;
    s32 v75;
    s32 v76;
    s32 v77;
    s32 v78;
    s32 v79;
    s32 v80;
    s32 v82;
    s32 values26;
    s32 v83;
    s32 v85;
    s32 v86;
    s32 v87;
    s32 v88;
    s32 v89;
    s32 v92;
    s32 v93;
    s32 v94;
    s32 v95;
    s32 v96;
    s32 v97;
    s32 v98;
    s32 v99;
    s32 v100;
    s32 v103;
    s32 v104;
    s32 v105;
    s32 v106;
    s32 v107;
    s32 v108;
    s32 v111;
    s32 v112;
    s32 v109;
    s32 v110;
    s32 v113;
    s32 v115;
    s32 v116;
    s32 values34;
    s32 registerValues25;
    s32 v117;
    s32 v118;
    s32 v119;
    s32 v120;
    s32 v121;
    s32 v122;
    s32 v123;
    s32 v126;
    s32 v127;
    s32 v128;
    s32 v129;
    s32 v130;
    s32 v131;
    s32 v132;
    s32 v133;
    s32 v134;
    s32 v137;
    s32 v138;
    s32 v152;
    s32 v139;
    s32 v140;
    s32 v141;
    s32 v142;
    s32 v143;
    s32 v144;
    s32 v145;
    s32 v146;
    s32 v147;
    s32 v148;
    s32 registerValues20;
    s32 v149;
    s32 values31;
    bool v150;
    s32 registerValues23;
    s32 dirtyFlags2;
    s32 values32;
    s32 registerValues24;
    s32 values35;
    s32 v151;
    s32 values33;
    s32 values56;
    s32 registerValues41;
    s32 v178;
    s32 values57;
    s32 registerValues42;
    s32 v180;
    s32 v181;
    s32 v179;
    s32 v182;
    s32 registerValues43;
    s32 v183;
    s32 values36;
    s32 values37;
    s32 values38;
    s32 values39;
    s32 values40;
    s32 values41;
    s32 v154;
    s32 v155;
    s32 v156;
    s32 registerValues27;
    s32 v157;
    s32 v158;
    s32 registerValues28;
    s32 v159;
    s32 registerValues29;
    s32 v160;
    s32 v161;
    s32 registerValues30;
    s32 v162;
    s32 values42;
    s32 registerValues31;
    s32 v163;
    s32 values43;
    s32 v164;
    s32 v165;
    s32 registerValues32;
    s32 values44;
    s32 v166;
    s32 registerValues33;
    if (location == -1 || count == 0) return;
    nngx::ProgramState* sProgramState2 = sProgramState;
    nngx::Program* currentProgram = sProgramState2->mCurrentProgram;
    sCurrentUniform.mLocation = location;
    nngx::ContextState* sContextState2 = sContextState;
    if ((location & 0x40000) == 0) {
        s32 ownUniformIndex = (u32)(location << 0xE) >> 0x15;
        *&sCurrentUniform = currentProgram->mUniforms[ownUniformIndex];
        s32 info = sCurrentUniform.mInfo;
        if ((info & 0x6000) != 0) {
            if (2 != (s32)((u32)(info << 0x11) >> 0x1E)) return;
            for (s32 n = 0; n < count; n++) {
                s32 info2 = sCurrentUniform.mInfo;
                s32 v243 = n * 3;
                s32* value = &values[v243];
                s32 intRegister = ((info2 & 0x400) == 0 ? 0xA : 2) + ((u32)info2 >> 0x18) + (location & 0x7F) + n;
                s32 v245 = (s32)((u8*)currentProgram + intRegister * 4);
                field<s32>(v245, 0x4B4) = (u8)values[v243] | (u8)value[1] << 8 | (u8)value[2] << 16;
                s32 v246 = (s32)((u8*)currentProgram + (intRegister >> 5) * 4);
                field<s32>(v246, 0x7A8) = field<s32>(v246, 0x7A8) | lsl(1, intRegister & 0x1F);
                if (sContextState2->mIsUpdateForced) sProgramState2->mRegisterValues[intRegister] = ~field<s32>(v245, 0x4B4);
            }
        } else {
            s32 boolRegister = (info & 0x400) == 0 ? 9 : 1;
            s32 v248 = 0;
            if (count > 0) {
                s32 v249 = (s32)((u8*)currentProgram + boolRegister * 4);
                do {
                    s32 oldBools = field<s32>(v249, 0x4B4);
                    s32 boolMask = lsl(1, (location & 0x7F) + ((u32)sCurrentUniform.mInfo >> 0x18) + v248);
                    s32 newBools = values[v248] == 0 ? oldBools & ~boolMask : oldBools | boolMask;
                    v248++;
                    field<s32>(v249, 0x4B4) = newBools;
                } while (v248 < count);
            }
            if (sContextState2->mIsUpdateForced) sProgramState2->mRegisterValues[boolRegister] = ~currentProgram->mRegisterValues[boolRegister];
            s32 v253 = (s32)((u8*)currentProgram + (boolRegister >> 5) * 4);
            field<s32>(v253, 0x7A8) = field<s32>(v253, 0x7A8) | lsl(1, boolRegister & 0x1F);
        }
        dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x10000;
        goto L48E;
    }
    uniformIndex = (u32)(location << 0xE) >> 16;
    v2 = uniformIndex;
    v3 = 0xB1;
    p = &sProgramState->mShaders[510];
    if (v2 != v3) {
        if (v2 <= v3) {
            switch (uniformIndex) {
            case 0:
                currentProgram->mRegisterMasks[42] |= 1;
                values34 = *values;
                registerValues25 = currentProgram->mRegisterValues[42];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[42] = (values34 != 0 ? 0 : 1) | registerValues25 & ~1;
                    currentProgram->mRegisterDirtyFlags[1] |= 0x400;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[45] = (nngx::Shader*)~currentProgram->mRegisterValues[42];
                    return;
                }
                v152 = 1 >= (u32)values34 ? 1 - values34 : 0;
                if ((registerValues25 & 1) == v152) return;
                currentProgram->mRegisterValues[42] = (1 >= (u32)values34 ? 1 - values34 : 0) | registerValues25 & ~1;
                currentProgram->mRegisterDirtyFlags[1] |= 0x400;
                sContextState2->mDirtyFlags |= 0x80000;
                return;
            case 3:
                values35 = *values;
                if (values35 != 0x6E01) {
                    if (values35 > 0x6E01) {
                        if (values35 - 0x6E01 != 1 && values35 - 0x8501 != 0x12) return;
                        if (sContextState2->mIsTexture2DEnabled[0]) {
                            sContextState2->mIsTexture2DEnabled[0] = false;
                            sContextState2->mDirtyFlags |= 0x400;
                        }
                        if (sContextState2->mIsTextureCubeEnabled[0] == 1) goto L1EC;
                        sContextState2->mIsTextureCubeEnabled[0] = true;
                        sContextState2->mDirtyFlags |= 0x400;
                        goto L1EC;
                    }
                    if (values35 == 0) {
                        if (sContextState2->mIsTexture2DEnabled[0]) {
                            sContextState2->mIsTexture2DEnabled[0] = false;
                            sContextState2->mDirtyFlags |= 0x400;
                        }
                        if (!sContextState2->mIsTextureCubeEnabled[0]) goto L1EC;
                        goto L1D3;
                    }
                    if (values35 - 0xD00 != 0xE1 && values35 - 0x6DE1 != 0x1F) return;
                }
                if (sContextState2->mIsTexture2DEnabled[0] != 1) {
                    sContextState2->mIsTexture2DEnabled[0] = true;
                    sContextState2->mDirtyFlags |= 0x400;
                }
                if (!sContextState2->mIsTextureCubeEnabled[0]) goto L1EC;
            L1D3:;
                sContextState2->mIsTextureCubeEnabled[0] = false;
                sContextState2->mDirtyFlags |= 0x400;
            L1EC:;
                currentProgram->mTextureSamplerTypes[0] = *values;
                values36 = *values;
                if (sContextState2->mTextureSamplerTypes[0] == values36) return;
                sContextState2->mTextureSamplerTypes[0] = values36;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x400;
                goto L48E;
            case 4:
                values37 = *values;
                if (values37 == 0) {
                    if (sContextState2->mIsTexture2DEnabled[1]) {
                        sContextState2->mIsTexture2DEnabled[1] = false;
                        sContextState2->mDirtyFlags |= 0x800;
                    }
                } else {
                    if (values37 - 0xD00 != 0xE1) return;
                    if (sContextState2->mIsTexture2DEnabled[1] != 1) {
                        sContextState2->mIsTexture2DEnabled[1] = true;
                        sContextState2->mDirtyFlags |= 0x800;
                    }
                }
                currentProgram->mTextureSamplerTypes[1] = *values;
                values38 = *values;
                if (sContextState2->mTextureSamplerTypes[1] == values38) return;
                sContextState2->mTextureSamplerTypes[1] = values38;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x800;
                goto L48E;
            case 5:
                values39 = *values;
                if (values39 == 0) {
                    if (sContextState2->mIsTexture2DEnabled[2]) {
                        sContextState2->mIsTexture2DEnabled[2] = false;
                        sContextState2->mDirtyFlags |= 0x1000;
                    }
                } else {
                    if (values39 - 0xD00 != 0xE1) return;
                    if (sContextState2->mIsTexture2DEnabled[2] != 1) {
                        sContextState2->mIsTexture2DEnabled[2] = true;
                        sContextState2->mDirtyFlags |= 0x1000;
                    }
                }
                currentProgram->mTextureSamplerTypes[2] = *values;
                values40 = *values;
                if (sContextState2->mTextureSamplerTypes[2] == values40) return;
                sContextState2->mTextureSamplerTypes[2] = values40;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x1000;
                goto L48E;
            case 6:
                values41 = *values;
                if (values41 != 0) {
                    if (values41 - 0x6E00 != 3) return;
                    values41 = 0x400;
                }
                currentProgram->mRegisterMasks[41] |= 2;
                if (!sContextState2->mIsUpdateForced) {
                    s32 registerValues26 = currentProgram->mRegisterValues[41];
                    s32 v153 = values41 & 0x400;
                    if ((registerValues26 & 0x400) != v153) {
                        currentProgram->mRegisterValues[41] = v153 | registerValues26 & ~0x400;
                        currentProgram->mRegisterDirtyFlags[1] |= 0x200;
                        sContextState2->mDirtyFlags |= 0x80020;
                    }
                } else {
                    currentProgram->mRegisterValues[41] = values41 & 0x400 | currentProgram->mRegisterValues[41] & ~0x400;
                    currentProgram->mRegisterDirtyFlags[1] |= 0x200;
                    sContextState2->mDirtyFlags |= 0x80020;
                    p[44] = (nngx::Shader*)~currentProgram->mRegisterValues[41];
                }
                currentProgram->mProcTexSamplerType = *values;
                return;
            case 7:
                v154 = *values - 0x84C1;
                if (v154 == 0) {
                    v155 = 0x2000;
                } else {
                    if (v154 != 1) return;
                    v155 = 0;
                }
                v156 = v155 & 0x2000;
                currentProgram->mRegisterMasks[41] |= 2;
                registerValues27 = currentProgram->mRegisterValues[41];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[41] = v156 | registerValues27 & ~0x2000;
                    currentProgram->mRegisterDirtyFlags[1] |= 0x200;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[44] = (nngx::Shader*)~currentProgram->mRegisterValues[41];
                    return;
                }
                if ((registerValues27 & 0x2000) == v156) return;
                currentProgram->mRegisterValues[41] = v156 | registerValues27 & ~0x2000;
                currentProgram->mRegisterDirtyFlags[1] |= 0x200;
                sContextState2->mDirtyFlags |= 0x80000;
                return;
            case 8:
                v157 = *values - 0x84C0;
                if (v157 != 0) {
                    if (v157 == 1) {
                        v157 = 0x100;
                    } else {
                        if (v157 != 2) return;
                        v157 = 0x200;
                    }
                }
                v158 = v157 & 0x300;
                currentProgram->mRegisterMasks[41] |= 2;
                registerValues28 = currentProgram->mRegisterValues[41];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[41] = v158 | registerValues28 & ~0x300;
                    currentProgram->mRegisterDirtyFlags[1] |= 0x200;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[44] = (nngx::Shader*)~currentProgram->mRegisterValues[41];
                    return;
                }
                if ((registerValues28 & 0x300) == v158) return;
                currentProgram->mRegisterValues[41] = v158 | registerValues28 & ~0x300;
                currentProgram->mRegisterDirtyFlags[1] |= 0x200;
                sContextState2->mDirtyFlags |= 0x80000;
                return;
            case 9:
                switch (*values - 0x609A) {
                case 0:
                    v159 = 0;
                    break;
                case 1:
                    v159 = 2;
                    break;
                case 2:
                    v159 = 1;
                    break;
                case 3:
                    v159 = 3;
                    break;
                case 4:
                    v159 = 4;
                    break;
                case 5:
                    v159 = 5;
                    break;
                case 6:
                    return;
                case 7:
                    v159 = 6;
                    break;
                case 8:
                    v159 = 7;
                    break;
                case 9:
                    v159 = 8;
                    break;
                case 10:
                    v159 = 9;
                    break;
                default:
                    return;
                }
                currentProgram->mRegisterMasks[44] |= 3;
                registerValues29 = currentProgram->mRegisterValues[44];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[44] = 0x3C0 & v159 << 6 | registerValues29 & ~0x3C0;
                    currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[47] = (nngx::Shader*)~currentProgram->mRegisterValues[44];
                    return;
                }
                v160 = 0x3C0 & v159 << 6;
                if ((registerValues29 & 0x3C0) == v160) return;
                currentProgram->mRegisterValues[44] = v160 | registerValues29 & ~0x3C0;
                currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                sContextState2->mDirtyFlags |= 0x80000;
                return;
            case 10:
                switch (*values - 0x609A) {
                case 0:
                    v161 = 0;
                    break;
                case 1:
                    v161 = 2;
                    break;
                case 2:
                    v161 = 1;
                    break;
                case 3:
                    v161 = 3;
                    break;
                case 4:
                    v161 = 4;
                    break;
                case 5:
                    v161 = 5;
                    break;
                case 6:
                    return;
                case 7:
                    v161 = 6;
                    break;
                case 8:
                    v161 = 7;
                    break;
                case 9:
                    v161 = 8;
                    break;
                case 10:
                    v161 = 9;
                    break;
                default:
                    return;
                }
                currentProgram->mRegisterMasks[44] |= 2;
                registerValues30 = currentProgram->mRegisterValues[44];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[44] = 0x3C00 & v161 << 0xA | registerValues30 & ~0x3C00;
                    currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[47] = (nngx::Shader*)~currentProgram->mRegisterValues[44];
                    return;
                }
                v162 = 0x3C00 & v161 << 0xA;
                if ((registerValues30 & 0x3C00) == v162) return;
                currentProgram->mRegisterValues[44] = v162 | registerValues30 & ~0x3C00;
                currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                sContextState2->mDirtyFlags |= 0x80000;
                return;
            case 11:
                currentProgram->mRegisterMasks[44] |= 2;
                values42 = *values;
                registerValues31 = currentProgram->mRegisterValues[44];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[44] = (values42 == 0 ? 0 : 0x4000) & 0x4000 | registerValues31 & ~0x4000;
                    currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                    sContextState2->mDirtyFlags |= 0x80020;
                    p[47] = (nngx::Shader*)~currentProgram->mRegisterValues[44];
                    return;
                }
                v163 = values42 == 0 ? values42 : 0x4000;
                if ((registerValues31 & 0x4000) == (v163 & 0x4000)) return;
                currentProgram->mRegisterValues[44] = (values42 == 0 ? values42 : 0x4000) & 0x4000 | registerValues31 & ~0x4000;
                currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                dirtyFlags3 = sContextState2->mDirtyFlags | 0x80000;
                goto L53B;
            case 12:
                values43 = *values;
                if (values43 == 0x60C2) {
                    v164 = 4;
                } else if (values43 > 0x60C2) {
                    if (values43 - 0x80C2 == 0x6D) {
                        v164 = 1;
                    } else {
                        if (values43 - 0x832F != 0x41) return;
                        v164 = 3;
                    }
                } else {
                    v164 = values43 - 0x60C0;
                    if (v164 != 0) {
                        if (v164 != 1) return;
                        v164 = 2;
                    }
                }
                v165 = v164 & 7;
                currentProgram->mRegisterMasks[44] |= 1;
                registerValues32 = currentProgram->mRegisterValues[44];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[44] = v165 | registerValues32 & ~7;
                    currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[47] = (nngx::Shader*)~currentProgram->mRegisterValues[44];
                    return;
                }
                if ((registerValues32 & 7) == v165) return;
                currentProgram->mRegisterValues[44] = v165 | registerValues32 & ~7;
                currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                sContextState2->mDirtyFlags |= 0x80000;
                return;
            case 13:
                values44 = *values;
                if (values44 == 0x60C2) {
                    v166 = 4;
                } else if (values44 > 0x60C2) {
                    if (values44 - 0x80C2 == 0x6D) {
                        v166 = 1;
                    } else {
                        if (values44 - 0x832F != 0x41) return;
                        v166 = 3;
                    }
                } else {
                    v166 = values44 - 0x60C0;
                    if (v166 != 0) {
                        if (v166 != 1) return;
                        v166 = 2;
                    }
                }
                currentProgram->mRegisterMasks[44] |= 1;
                registerValues33 = currentProgram->mRegisterValues[44];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[44] = 0x38 & v166 << 3 | registerValues33 & ~0x38;
                    currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[47] = (nngx::Shader*)~currentProgram->mRegisterValues[44];
                    return;
                }
                v167 = 0x38 & v166 << 3;
                if ((registerValues33 & 0x38) == v167) return;
                currentProgram->mRegisterValues[44] = v167 | registerValues33 & ~0x38;
                currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                sContextState2->mDirtyFlags |= 0x80000;
                return;
            case 14:
                v168 = *values - 0x60D0;
                if (v168 != 0 && v168 != 1 && v168 != 2) return;
                currentProgram->mRegisterMasks[44] |= 4;
                registerValues34 = currentProgram->mRegisterValues[44];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[44] = 0x30000 & v168 << 16 | registerValues34 & ~0x30000;
                    currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[47] = (nngx::Shader*)~currentProgram->mRegisterValues[44];
                    return;
                }
                v169 = 0x30000 & v168 << 16;
                if ((registerValues34 & 0x30000) == v169) return;
                currentProgram->mRegisterValues[44] = v169 | registerValues34 & ~0x30000;
                currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                sContextState2->mDirtyFlags |= 0x80000;
                return;
            case 15:
                v170 = *values - 0x60D0;
                if (v170 != 0 && v170 != 1 && v170 != 2) return;
                currentProgram->mRegisterMasks[44] |= 4;
                registerValues35 = currentProgram->mRegisterValues[44];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[44] = 0xC0000 & v170 << 0x12 | registerValues35 & ~0xC0000;
                    currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[47] = (nngx::Shader*)~currentProgram->mRegisterValues[44];
                    return;
                }
                v171 = 0xC0000 & v170 << 0x12;
                if ((registerValues35 & 0xC0000) == v171) return;
                currentProgram->mRegisterValues[44] = v171 | registerValues35 & ~0xC0000;
                currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                sContextState2->mDirtyFlags |= 0x80000;
                return;
            case 16:
                values45 = *values;
                if (values45 == 0x2701) {
                    v172 = 3;
                } else if (values45 > 0x2701) {
                    if (values45 - 0x2701 == 1) {
                        v172 = 4;
                    } else {
                        if (values45 - 0x2701 != 2) return;
                        v172 = 5;
                    }
                } else if (values45 == 0x2600) {
                    v172 = 0;
                } else if (values45 - 0x2600 == 1) {
                    v172 = 1;
                } else {
                    if (values45 - 0x2601 != 0xFF) return;
                    v172 = 2;
                }
                v173 = v172 & 7;
                currentProgram->mRegisterMasks[48] |= 1;
                registerValues36 = currentProgram->mRegisterValues[48];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[48] = v173 | registerValues36 & ~7;
                    currentProgram->mRegisterDirtyFlags[1] |= 0x10000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[51] = (nngx::Shader*)~currentProgram->mRegisterValues[48];
                    return;
                }
                if ((registerValues36 & 7) == v173) return;
                currentProgram->mRegisterValues[48] = v173 | registerValues36 & ~7;
                currentProgram->mRegisterDirtyFlags[1] |= 0x10000;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
                goto L48E;
            case 17:
                currentProgram->mRegisterMasks[48] |= 6;
                registerValues37 = currentProgram->mRegisterValues[48];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[48] = registerValues37 & ~0x7F800 | (u8)*values << 0xB;
                    currentProgram->mRegisterDirtyFlags[1] |= 0x10000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[51] = (nngx::Shader*)~currentProgram->mRegisterValues[48];
                    return;
                }
                v174 = (u8)*values;
                if ((0x7F800 & registerValues37) == v174 << 0xB) return;
                currentProgram->mRegisterValues[48] = registerValues37 & ~0x7F800 | v174 << 0xB;
                currentProgram->mRegisterDirtyFlags[1] |= 0x10000;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
                goto L48E;
            case 18:
                currentProgram->mRegisterMasks[49] |= 1;
                values46 = *values;
                registerValues38 = currentProgram->mRegisterValues[49];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[49] = registerValues38 & ~0xFF | (u8)values46;
                    currentProgram->mRegisterDirtyFlags[1] |= 0x20000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[52] = (nngx::Shader*)~currentProgram->mRegisterValues[49];
                    return;
                }
                if ((u8)registerValues38 == (u8)values46) return;
                currentProgram->mRegisterValues[49] = registerValues38 & ~0xFF | (u8)values46;
                currentProgram->mRegisterDirtyFlags[1] |= 0x20000;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
                goto L48E;
            case 20:
                currentProgram->mRegisterMasks[44] |= 2;
                values47 = *values;
                registerValues39 = currentProgram->mRegisterValues[44];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[44] = (values47 == 0 ? 0 : 0x8000) & 0x8000 | registerValues39 & ~0x8000;
                    currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                    sContextState2->mDirtyFlags |= 0x80020;
                    p[47] = (nngx::Shader*)~currentProgram->mRegisterValues[44];
                    return;
                }
                v175 = values47 == 0 ? values47 : 0x8000;
                if ((registerValues39 & 0x8000) == (v175 & 0x8000)) return;
                currentProgram->mRegisterValues[44] = (values47 == 0 ? values47 : 0x8000) & 0x8000 | registerValues39 & ~0x8000;
                currentProgram->mRegisterDirtyFlags[1] |= 0x1000;
                dirtyFlags3 = sContextState2->mDirtyFlags | 0x80000;
                goto L53B;
            case 23:
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mProcTexSamplers[0] = *values;
                    sContextState2->mDirtyFlags |= 32;
                    sContextState2->mLoadedLuts[22] = 0;
                    return;
                }
                values48 = *values;
                if (currentProgram->mProcTexSamplers[0] == values48) return;
                currentProgram->mProcTexSamplers[0] = values48;
                break;
            case 24:
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mProcTexSamplers[1] = *values;
                    sContextState2->mDirtyFlags |= 32;
                    sContextState2->mLoadedLuts[23] = 0;
                    return;
                }
                values49 = *values;
                if (currentProgram->mProcTexSamplers[1] == values49) return;
                currentProgram->mProcTexSamplers[1] = values49;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 32;
                goto L48E;
            case 25:
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mProcTexSamplers[2] = *values;
                    sContextState2->mDirtyFlags |= 32;
                    sContextState2->mLoadedLuts[24] = 0;
                    return;
                }
                values50 = *values;
                if (currentProgram->mProcTexSamplers[2] == values50) return;
                currentProgram->mProcTexSamplers[2] = values50;
                break;
            case 26:
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mProcTexSamplers[3] = *values;
                    sContextState2->mDirtyFlags |= 32;
                    sContextState2->mLoadedLuts[25] = 0;
                    return;
                }
                values51 = *values;
                if (currentProgram->mProcTexSamplers[3] == values51) return;
                currentProgram->mProcTexSamplers[3] = values51;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 32;
                goto L48E;
            case 27:
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mProcTexSamplers[4] = *values;
                    sContextState2->mDirtyFlags |= 32;
                    sContextState2->mLoadedLuts[26] = 0;
                    return;
                }
                values52 = *values;
                if (currentProgram->mProcTexSamplers[4] == values52) return;
                currentProgram->mProcTexSamplers[4] = values52;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 32;
                goto L48E;
            case 28:
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mProcTexSamplers[5] = *values;
                    sContextState2->mDirtyFlags |= 32;
                    sContextState2->mLoadedLuts[27] = 0;
                    return;
                }
                values53 = *values;
                if (currentProgram->mProcTexSamplers[5] == values53) return;
                currentProgram->mProcTexSamplers[5] = values53;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 32;
                goto L48E;
            case 29:
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mProcTexSamplers[6] = *values;
                    sContextState2->mDirtyFlags |= 32;
                    sContextState2->mLoadedLuts[28] = 0;
                    return;
                }
                values54 = *values;
                if (currentProgram->mProcTexSamplers[6] == values54) return;
                currentProgram->mProcTexSamplers[6] = values54;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 32;
                goto L48E;
            case 30:
                values55 = *values;
                if (values55 - 0x6000 == 0x30) {
                    v176 = 0xE40000;
                } else if (values55 - 0x6030 == 0x18) {
                    v176 = 0xE40003;
                } else {
                    if (values55 - 0x6030 != 0x21) return;
                    v176 = 0xE40001;
                }
                currentProgram->mFragmentOperationMode = values55;
                v177 = v176 & ~0xFF00;
                currentProgram->mRegisterMasks[89] |= 0xD;
                registerValues40 = currentProgram->mRegisterValues[89];
                if (!sContextState2->mIsUpdateForced) {
                    if ((registerValues40 & ~0xFF00) != v177) {
                        currentProgram->mRegisterValues[89] = v177 | registerValues40 & 0xFF00;
                        currentProgram->mRegisterDirtyFlags[2] |= 0x2000000;
                        sContextState2->mDirtyFlags |= 0x80000;
                    }
                } else {
                    currentProgram->mRegisterValues[89] = v177 | registerValues40 & 0xFF00;
                    currentProgram->mRegisterDirtyFlags[2] |= 0x2000000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[92] = (nngx::Shader*)~currentProgram->mRegisterValues[89];
                }
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x100;
                goto L48E;
            case 34:
                currentProgram->mRegisterMasks[33] |= 1;
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[33] = (*values == 0 ? 0 : 1) | currentProgram->mRegisterValues[33] & ~1;
                    currentProgram->mRegisterDirtyFlags[1] |= 2;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[36] = (nngx::Shader*)~currentProgram->mRegisterValues[33];
                    return;
                }
                values56 = *values;
                registerValues41 = currentProgram->mRegisterValues[33];
                v178 = values56 == 0 ? values56 : 1;
                if ((registerValues41 & 1) == v178) return;
                if (values56 != 0) values56 = 1;
                currentProgram->mRegisterValues[33] = values56 | registerValues41 & ~1;
                currentProgram->mRegisterDirtyFlags[1] |= 2;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
                goto L48E;
            case 36:
                currentProgram->mRegisterMasks[90] |= 1;
                values57 = *values;
                registerValues42 = currentProgram->mRegisterValues[90];
                if (sContextState2->mIsUpdateForced) {
                    v180 = registerValues42 & ~1;
                    v181 = values57 == 0 ? 0 : 1;
                    goto L11BD;
                }
                v179 = values57 == 0 ? values57 : 1;
                if ((registerValues42 & 1) == v179) return;
                currentProgram->mRegisterValues[90] = (values57 == 0 ? values57 : 1) | registerValues42 & ~1;
                currentProgram->mRegisterDirtyFlags[2] |= 0x4000000;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
                goto L48E;
            case 37:
                switch (*values - 0x200) {
                case 0:
                    v182 = 0;
                    break;
                case 1:
                    v182 = 4;
                    break;
                case 2:
                    v182 = 2;
                    break;
                case 3:
                    v182 = 5;
                    break;
                case 4:
                    v182 = 6;
                    break;
                case 5:
                    v182 = 3;
                    break;
                case 6:
                    v182 = 7;
                    break;
                case 7:
                    v182 = 1;
                    break;
                default:
                    return;
                }
                currentProgram->mRegisterMasks[90] |= 1;
                registerValues43 = currentProgram->mRegisterValues[90];
                if (sContextState2->mIsUpdateForced) {
                    v181 = 0x70 & v182 << 4;
                    v180 = registerValues43 & ~0x70;
                    goto L11BD;
                }
                v183 = 0x70 & v182 << 4;
                if ((registerValues43 & 0x70) == v183) return;
                currentProgram->mRegisterValues[90] = v183 | registerValues43 & ~0x70;
                currentProgram->mRegisterDirtyFlags[2] |= 0x4000000;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
                goto L48E;
            case 43:
                values58 = *values;
                if (values58 != 0) values58 = 1;
                currentProgram->mIsGasAutoAcc = values58;
                return;
            case 45:
                v184 = *values - 0x6060;
                if (v184 != 0) {
                    if (v184 != 1) return;
                    v184 = 0x100;
                }
                v185 = v184 & 0x100;
                currentProgram->mRegisterMasks[87] |= 2;
                registerValues44 = currentProgram->mRegisterValues[87];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[87] = v185 | registerValues44 & ~0x100;
                    currentProgram->mRegisterDirtyFlags[2] |= 0x800000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[90] = (nngx::Shader*)~currentProgram->mRegisterValues[87];
                    return;
                }
                if ((registerValues44 & 0x100) == v185) return;
                currentProgram->mRegisterValues[87] = v185 | registerValues44 & ~0x100;
                currentProgram->mRegisterDirtyFlags[2] |= 0x800000;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
                goto L48E;
            case 46:
                v186 = *values - 0x605E;
                if (v186 != 0) {
                    if (v186 != 1) return;
                    v186 = 8;
                }
                v187 = v186 & 8;
                currentProgram->mRegisterMasks[80] |= 1;
                registerValues45 = currentProgram->mRegisterValues[80];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[80] = v187 | registerValues45 & ~8;
                    currentProgram->mRegisterDirtyFlags[2] |= 0x10000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[83] = (nngx::Shader*)~currentProgram->mRegisterValues[80];
                    return;
                }
                if ((registerValues45 & 8) == v187) return;
                currentProgram->mRegisterValues[80] = v187 | registerValues45 & ~8;
                currentProgram->mRegisterDirtyFlags[2] |= 0x10000;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
                goto L48E;
            case 47:
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mGasSamplers[0] = *values;
                    sContextState2->mDirtyFlags |= 0x2000000;
                    sContextState2->mLoadedLuts[30] = 0;
                    return;
                }
                values59 = *values;
                if (currentProgram->mGasSamplers[0] == values59) return;
                currentProgram->mGasSamplers[0] = values59;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x2000000;
                goto L48E;
            case 48:
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mGasSamplers[1] = *values;
                    sContextState2->mDirtyFlags |= 0x2000000;
                    sContextState2->mLoadedLuts[31] = 0;
                    return;
                }
                values60 = *values;
                if (currentProgram->mGasSamplers[1] == values60) return;
                currentProgram->mGasSamplers[1] = values60;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x2000000;
                goto L48E;
            case 49:
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mGasSamplers[2] = *values;
                    sContextState2->mDirtyFlags |= 0x2000000;
                    sContextState2->mLoadedLuts[32] = 0;
                    return;
                }
                values61 = *values;
                if (currentProgram->mGasSamplers[2] == values61) return;
                currentProgram->mGasSamplers[2] = values61;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x2000000;
                goto L48E;
            case 50:
                values62 = *values;
                if ((currentProgram->mRegisterValues[43] & 1) == 0) {
                    if (values62 != 0) {
                        s32 lightEnvConfig = currentProgram->mLightEnvConfig;
                        s32 j = 0;
                        while (data_003A480C[j] != lightEnvConfig) {
                            j++;
                            if (j < 8) continue;
                        L691:;
                            s32 v188 = 0xF0 & r12 << 4;
                            currentProgram->mRegisterMasks[182] |= 1;
                            s32 registerValues46 = currentProgram->mRegisterValues[182];
                            if (sContextState2->mIsUpdateForced) {
                                currentProgram->mRegisterValues[182] = registerValues46 & ~0xF0 | v188;
                                currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                                sContextState2->mDirtyFlags |= 0x80000;
                                p[185] = (nngx::Shader*)~currentProgram->mRegisterValues[182];
                                goto L6B3;
                            }
                            if ((registerValues46 & 0xF0) == v188) goto L6B3;
                            currentProgram->mRegisterValues[182] = registerValues46 & ~0xF0 | v188;
                            currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                            sContextState2->mDirtyFlags |= 0x80000;
                            goto L6B3;
                        }
                        switch (j) {
                        case 0:
                            r12 = 0;
                            goto L691;
                        case 1:
                            r12 = 1;
                            goto L691;
                        case 2:
                            r12 = 2;
                            goto L691;
                        case 3:
                            r12 = 3;
                            goto L691;
                        case 4:
                            r12 = 4;
                            goto L691;
                        case 5:
                            r12 = 5;
                            goto L691;
                        case 6:
                            r12 = 6;
                            goto L691;
                        case 7:
                            r12 = 8;
                            goto L691;
                        default:
                            goto L691;
                        }
                    }
                } else if (values62 == 0) {
                    currentProgram->mRegisterMasks[182] |= 1;
                    s32 registerValues47 = currentProgram->mRegisterValues[182];
                    if (!sContextState2->mIsUpdateForced) {
                        if ((registerValues47 & 0xF0) != 0) {
                            currentProgram->mRegisterValues[182] = registerValues47 & ~0xF0;
                            currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                            sContextState2->mDirtyFlags |= 0x80000;
                        }
                    } else {
                        currentProgram->mRegisterValues[182] = registerValues47 & ~0xF0;
                        currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                        sContextState2->mDirtyFlags |= 0x80000;
                        p[185] = (nngx::Shader*)~currentProgram->mRegisterValues[182];
                    }
                }
            L6B3:;
                currentProgram->mRegisterMasks[184] |= 0xF;
                if (!sContextState2->mIsUpdateForced) {
                    s32 values63 = *values;
                    s32 registerValues48 = currentProgram->mRegisterValues[184];
                    s32 v189 = 1 >= (u32)values63 ? 1 - values63 : 0;
                    if (registerValues48 != v189) {
                        currentProgram->mRegisterValues[184] = 1 >= (u32)values63 ? 1 - values63 : 0;
                        currentProgram->mRegisterDirtyFlags[5] |= 0x1000000;
                        sContextState2->mDirtyFlags |= 0x80000;
                    }
                } else {
                    s32 values64 = *values;
                    currentProgram->mRegisterValues[184] = 1 >= (u32)values64 ? 1 - values64 : 0;
                    currentProgram->mRegisterDirtyFlags[5] |= 0x1000000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[187] = (nngx::Shader*)~currentProgram->mRegisterValues[184];
                }
                currentProgram->mRegisterMasks[43] |= 1;
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[43] = (*values == 0 ? 0 : 1) | currentProgram->mRegisterValues[43] & ~1;
                    currentProgram->mRegisterDirtyFlags[1] |= 0x800;
                    sContextState2->mDirtyFlags |= 0x80008;
                    p[46] = (nngx::Shader*)~currentProgram->mRegisterValues[43];
                    return;
                }
                values65 = *values;
                registerValues49 = currentProgram->mRegisterValues[43];
                v190 = values65 == 0 ? values65 : 1;
                if ((registerValues49 & 1) == v190) return;
                if (values65 != 0) values65 = 1;
                currentProgram->mRegisterValues[43] = values65 | registerValues49 & ~1;
                currentProgram->mRegisterDirtyFlags[1] |= 0x800;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80008;
                goto L48E;
            case 57: case 58: case 59: case 60: case 61: case 62: case 63: case 64:
                v191 = (s32)((u32)(location << 0xE) >> 16) - 0x39;
                values66 = *values;
                v192 = (s32)((u8*)currentProgram + v191 * 112);
                if (field<u8>(v192, 0x9A0) == values66) return;
                if (values66 != 0) values66 = 1;
                field<u8>(v192, 0x9A0) = values66;
                k = 0;
                isEnabled = currentProgram->mLights[0].mIsEnabled;
                v193 = k;
                v194 = k;
                v195 = (s32)((u8*)currentProgram + 0x930);
                v196 = k;
                m = 4;
                do {
                    u8 v197 = field<u8>(v195, 0xE0);
                    v195 += 0xE0;
                    if (isEnabled != 0) {
                        v193 = v193 | lsl(v194 + v196, k << 2);
                        k++;
                    }
                    isEnabled = field<u8>(v195, 0x70);
                    if (v197 != 0) {
                        v193 = v193 | lsl(v194 + v196 + 1, k << 2);
                        k++;
                    }
                    m--;
                    v196 += 2;
                } while (m != 0);
                currentProgram->mRegisterMasks[181] |= 0xF;
                if (!sContextState2->mIsUpdateForced) {
                    s32 registerValues50 = currentProgram->mRegisterValues[181];
                    s32 v198 = k != 0 ? k - 1 : k;
                    if (registerValues50 != v198) {
                        if (k != 0) k--;
                        currentProgram->mRegisterValues[181] = k;
                        currentProgram->mRegisterDirtyFlags[5] |= 0x200000;
                        sContextState2->mDirtyFlags |= 0x80000;
                    }
                } else {
                    if (k != 0) k--;
                    currentProgram->mRegisterValues[181] = k;
                    currentProgram->mRegisterDirtyFlags[5] |= 0x200000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[184] = (nngx::Shader*)~currentProgram->mRegisterValues[181];
                }
                currentProgram->mRegisterMasks[188] |= 0xF;
                if (!sContextState2->mIsUpdateForced) {
                    if (currentProgram->mRegisterValues[188] != v193) {
                        currentProgram->mRegisterValues[188] = v193;
                        currentProgram->mRegisterDirtyFlags[5] |= 0x10000000;
                        sContextState2->mDirtyFlags |= 0x80000;
                    }
                } else {
                    currentProgram->mRegisterValues[188] = v193;
                    currentProgram->mRegisterDirtyFlags[5] |= 0x10000000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[191] = (nngx::Shader*)~currentProgram->mRegisterValues[188];
                }
                if (*values == 0) return;
                registerValues51 = currentProgram->mRegisterValues[183];
                if ((registerValues51 & lsl(1, v191 + 8)) != 0 && (registerValues51 & lsl(1, v191 + 0x18)) != 0) return;
                goto L994;
            case 113: case 114: case 115: case 116: case 117: case 118: case 119: case 120:
                v199 = lsl(1, (s32)((u32)(location << 0xE) >> 16) - 0x71);
                v200 = (u8)v199;
                if (v200 != 0) v200 = 1;
                v201 = v199 & 0xFF00;
                if (v201 != 0) v201 = 2;
                v202 = v201 | v200;
                v203 = v199 & 0xFF0000;
                if (v203 != 0) v203 = 4;
                v204 = v202 | v203;
                v205 = v199 & (s32)0xFF000000;
                if (v205 != 0) v205 = 8;
                currentProgram->mRegisterMasks[183] = v205 | v204 | currentProgram->mRegisterMasks[183];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[183] = v199 & (*values == 0 ? v199 : 0) | currentProgram->mRegisterValues[183] & ~v199;
                    currentProgram->mRegisterDirtyFlags[5] |= 0x800000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[186] = (nngx::Shader*)~currentProgram->mRegisterValues[183];
                    return;
                }
                values67 = *values;
                registerValues52 = currentProgram->mRegisterValues[183];
                v206 = values67 == 0 ? v199 : 0;
                if ((registerValues52 & v199) == (v206 & v199)) return;
                currentProgram->mRegisterValues[183] = v199 & (values67 == 0 ? v199 : 0) | registerValues52 & ~v199;
                currentProgram->mRegisterDirtyFlags[5] |= 0x800000;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
                goto L48E;
            case 121: case 122: case 123: case 124: case 125: case 126: case 127: case 128:
                v207 = (s32)((u32)(location << 0xE) >> 16) - 0x79;
                v208 = v207 * 0xB;
                currentProgram->mRegisterMasks[v208 + 100] |= 1;
                values68 = *values;
                v209 = (s32)((u8*)currentProgram + v208 * 4);
                v210 = field<s32>(v209, 0x644);
                if (sContextState2->mIsUpdateForced) {
                    if (values68 != 0) values68 = 4;
                    field<s32>(v209, 0x644) = values68 & 4 | v210 & ~4;
                    s32 v213 = (s32)((u8*)currentProgram + (v208 + 0x64 >> 5) * 4);
                    field<s32>(v213, 0x7A8) = field<s32>(v213, 0x7A8) | lsl(1, v208 + 0x64 & 0x1F);
                    sContextState2->mDirtyFlags |= 0x80000;
                    sProgramState2->mRegisterValues[v208 + 100] = ~field<s32>(v209, 0x644);
                    return;
                }
                v211 = values68 == 0 ? values68 : 4;
                if ((v210 & 4) == (v211 & 4)) return;
                if (values68 != 0) values68 = 4;
                field<s32>(v209, 0x644) = values68 & 4 | v210 & ~4;
                v212 = (s32)((u8*)currentProgram + (v208 + 0x64 >> 5) * 4);
                field<s32>(v212, 0x7A8) = field<s32>(v212, 0x7A8) | lsl(1, v208 + 0x64 & 0x1F);
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
                goto L48E;
            case 129: case 130: case 131: case 132: case 133: case 134: case 135: case 136:
                v214 = (s32)((u32)(location << 0xE) >> 16) - 0x81;
                v215 = v214 * 0xB;
                currentProgram->mRegisterMasks[v215 + 100] |= 1;
                if (sContextState2->mIsUpdateForced) {
                    s32 values70 = *values;
                    s32 v220 = (s32)((u8*)currentProgram + v215 * 4);
                    s32 v221 = field<s32>(v220, 0x644);
                    if (values70 != 0) values70 = 8;
                    field<s32>(v220, 0x644) = values70 & 8 | v221 & ~8;
                    s32 v222 = (s32)((u8*)currentProgram + (v215 + 0x64 >> 5) * 4);
                    field<s32>(v222, 0x7A8) = field<s32>(v222, 0x7A8) | lsl(1, v215 + 0x64 & 0x1F);
                    sContextState2->mDirtyFlags |= 0x80000;
                    sProgramState2->mRegisterValues[v215 + 100] = ~field<s32>(v220, 0x644);
                    return;
                }
                values69 = *values;
                v216 = (s32)((u8*)currentProgram + v215 * 4);
                v217 = field<s32>(v216, 0x644);
                v218 = values69 == 0 ? values69 : 8;
                if ((v217 & 8) == (v218 & 8)) return;
                if (values69 != 0) values69 = 8;
                field<s32>(v216, 0x644) = values69 & 8 | v217 & ~8;
                v219 = (s32)((u8*)currentProgram + (v215 + 0x64 >> 5) * 4);
                field<s32>(v219, 0x7A8) = field<s32>(v219, 0x7A8) | lsl(1, v215 + 0x64 & 0x1F);
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
                goto L48E;
            case 137: case 138: case 139: case 140: case 141: case 142: case 143: case 144:
                v223 = (s32)((u32)(location << 0xE) >> 16) - 0x89;
                v224 = v223 * 0xB;
                currentProgram->mRegisterMasks[v224 + 100] |= 1;
                if (sContextState2->mIsUpdateForced) {
                    s32 values72 = *values;
                    s32 v229 = (s32)((u8*)currentProgram + v224 * 4);
                    s32 v230 = field<s32>(v229, 0x644);
                    if (values72 != 0) values72 = 2;
                    field<s32>(v229, 0x644) = values72 & 2 | v230 & ~2;
                    s32 v231 = (s32)((u8*)currentProgram + (v224 + 0x64 >> 5) * 4);
                    field<s32>(v231, 0x7A8) = field<s32>(v231, 0x7A8) | lsl(1, v224 + 0x64 & 0x1F);
                    sContextState2->mDirtyFlags |= 0x80000;
                    sProgramState2->mRegisterValues[v224 + 100] = ~field<s32>(v229, 0x644);
                    return;
                }
                values71 = *values;
                v225 = (s32)((u8*)currentProgram + v224 * 4);
                v226 = field<s32>(v225, 0x644);
                v227 = values71 == 0 ? values71 : 2;
                if ((v226 & 2) == (v227 & 2)) return;
                if (values71 != 0) values71 = 2;
                field<s32>(v225, 0x644) = values71 & 2 | v226 & ~2;
                v228 = (s32)((u8*)currentProgram + (v224 + 0x64 >> 5) * 4);
                field<s32>(v228, 0x7A8) = field<s32>(v228, 0x7A8) | lsl(1, v224 + 0x64 & 0x1F);
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
                goto L48E;
            case 145: case 146: case 147: case 148: case 149: case 150: case 151: case 152:
                v232 = (s32)((u32)(location << 0xE) >> 16) - 0x91;
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mLights[v232].mSpotLut = *values;
                    sContextState2->mDirtyFlags |= 8;
                    sContextState2->mLoadedLuts[v232 + 6] = 0;
                    return;
                }
                values73 = *values;
                v233 = (s32)((u8*)currentProgram + v232 * 112);
                if (field<s32>(v233, 0xA00) == values73) return;
                field<s32>(v233, 0xA00) = values73;
                dirtyFlags = sContextState2->mDirtyFlags;
                goto LDD5;
            case 153: case 154: case 155: case 156: case 157: case 158: case 159: case 160:
                v4 = lsl(1, (s32)((u32)(location << 0xE) >> 16) - 0x91);
                v234 = (u8)v4;
                if (v234 != 0) v234 = 1;
                v235 = v4 & 0xFF00;
                if (v235 != 0) v235 = 2;
                v236 = v235 | v234;
                v237 = v4 & 0xFF0000;
                if (v237 != 0) v237 = 4;
                v238 = v236 | v237;
                v239 = v4 & (s32)0xFF000000;
                if (v239 != 0) v239 = 8;
                currentProgram->mRegisterMasks[183] = v239 | v238 | currentProgram->mRegisterMasks[183];
                if (sContextState2->mIsUpdateForced) {
                    v13 = currentProgram->mRegisterValues[183] & ~v4;
                    if (*values == 0) goto L89B;
                    goto L899;
                }
                values74 = *values;
                registerValues53 = currentProgram->mRegisterValues[183];
                v240 = values74 == 0 ? v4 : 0;
                if ((registerValues53 & v4) == (v240 & v4)) return;
                currentProgram->mRegisterValues[183] = v4 & (values74 == 0 ? v4 : 0) | registerValues53 & ~v4;
                currentProgram->mRegisterDirtyFlags[5] |= 0x800000;
                dirtyFlags = sContextState2->mDirtyFlags | 0x80000;
                goto LDD5;
            case 1: case 2: case 19: case 21: case 22: case 31: case 32: case 33: case 35: case 38: case 39: case 40: case 41: case 42: case 44: case 51: case 52: case 53: case 54: case 55: case 56: case 65: case 66: case 67: case 68: case 69: case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77: case 78: case 79: case 80: case 81: case 82: case 83: case 84: case 85: case 86: case 87: case 88: case 89: case 90: case 91: case 92: case 93: case 94: case 95: case 96: case 97: case 98: case 99: case 100: case 101: case 102: case 103: case 104: case 105: case 106: case 107: case 108: case 109: case 110: case 111: case 112: default:
                return;
            }
            dirtyFlags3 = sContextState2->mDirtyFlags;
        L53B:;
            dirtyFlagsToSet = dirtyFlags3 | 32;
            goto L48E;
        L11BD:;
            currentProgram->mRegisterValues[90] = v181 | v180;
            currentProgram->mRegisterDirtyFlags[2] |= 0x4000000;
            sContextState2->mDirtyFlags |= 0x80000;
            p[93] = (nngx::Shader*)~currentProgram->mRegisterValues[90];
            return;
        }
        v2 = uniformIndex - 0xB2;
        v3 = 0x77;
        switch (uniformIndex - 0xB2) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6:
            goto L8C0;
        case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14:
            v14 = (s32)((u32)(location << 0xE) >> 16) - 0xB9;
            if (sContextState2->mIsUpdateForced) {
                currentProgram->mLights[v14].mDistanceAttenuationLut = *values;
                sContextState2->mDirtyFlags |= 8;
                sContextState2->mLoadedLuts[v14 + 14] = 0;
                return;
            }
            v15 = (s32)((u8*)currentProgram + v14 * 112);
            values3 = *values;
            if (field<s32>(v15, 0xA0C) == values3) return;
            field<s32>(v15, 0xA0C) = values3;
            goto L994;
        case 15: case 16: case 17: case 18: case 19: case 20: case 21:
            v16 = lsl(1, (location & 0xFC) + 0xFD);
            v17 = (u8)v16;
            if (v17 != 0) v17 = 1;
            v18 = v16 & 0xFF00;
            if (v18 != 0) v18 = 2;
            v19 = v18 | v17;
            v20 = v16 & 0xFF0000;
            if (v20 != 0) v20 = 4;
            v21 = v19 | v20;
            v22 = v16 & (s32)0xFF000000;
            if (v22 != 0) v22 = 8;
            currentProgram->mRegisterMasks[185] = v22 | v21 | currentProgram->mRegisterMasks[185];
            values4 = *values;
            registerValues2 = currentProgram->mRegisterValues[185];
            if (sContextState2->mIsUpdateForced) {
                currentProgram->mRegisterValues[185] = v16 & (values4 == 0 ? v16 : 0) | registerValues2 & ~v16;
                currentProgram->mRegisterDirtyFlags[5] |= 0x2000000;
                sContextState2->mDirtyFlags |= 0x80000;
                p[188] = (nngx::Shader*)~currentProgram->mRegisterValues[185];
                return;
            }
            v23 = values4 == 0 ? v16 : 0;
            if ((registerValues2 & v16) == (v23 & v16)) return;
            currentProgram->mRegisterValues[185] = v16 & (values4 == 0 ? v16 : 0) | registerValues2 & ~v16;
            currentProgram->mRegisterDirtyFlags[5] |= 0x2000000;
            dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
            goto L48E;
        case 22: case 23: case 24: case 25: case 26: case 27: case 28:
            v24 = (uniformIndex << 2) - 0x320;
            v25 = (u8)lsl(7, v24);
            if (v25 != 0) v25 = 1;
            v26 = lsl(7, v24) & 0xFF00;
            if (v26 != 0) v26 = 2;
            v27 = v26 | v25;
            v28 = lsl(7, v24) & 0xFF0000;
            if (v28 != 0) v28 = 4;
            v29 = v27 | v28;
            v30 = lsl(7, v24) & (s32)0xFF000000;
            if (v30 != 0) v30 = 8;
            currentProgram->mRegisterMasks[186] = v30 | v29 | currentProgram->mRegisterMasks[186];
            if (sContextState2->mIsUpdateForced) {
                currentProgram->mRegisterValues[186] = currentProgram->mRegisterValues[186] & ~lsl(7, v24) | lsl(*values & 7, v24);
                currentProgram->mRegisterDirtyFlags[5] |= 0x4000000;
                sContextState2->mDirtyFlags |= 0x80000;
                p[189] = (nngx::Shader*)~currentProgram->mRegisterValues[186];
                return;
            }
            registerValues3 = currentProgram->mRegisterValues[186];
            v31 = lsl(*values & 7, v24);
            if ((registerValues3 & lsl(7, v24)) == v31) return;
            currentProgram->mRegisterValues[186] = registerValues3 & ~lsl(7, v24) | v31;
            currentProgram->mRegisterDirtyFlags[5] |= 0x4000000;
            dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
            goto L48E;
        case 36: case 37: case 38: case 39: case 40: case 41:
            if (sContextState2->mIsUpdateForced) {
                field<s32>(currentProgram, (location & 0x3FFFC) + 0x61C) = *values;
                sContextState2->mDirtyFlags |= 8;
                field<s32>(sContextState2, (sCurrentUniform.mLocation & 0x3FFFC) - 0x24C) = 0;
                return;
            }
            v32 = (s32)((u8*)currentProgram + (location & 0x3FFFC));
            values5 = *values;
            if (field<s32>(v32, 0x61C) == values5) return;
            field<s32>(v32, 0x61C) = values5;
            goto L994;
        case 42:
            currentProgram->mRegisterMasks[182] |= 8;
            values6 = *values;
            registerValues4 = currentProgram->mRegisterValues[182];
            if (sContextState2->mIsUpdateForced) {
                currentProgram->mRegisterValues[182] = registerValues4 & ~0x3000000 | 0x3000000 & (values6 + 64) * 0x1000000;
                currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                sContextState2->mDirtyFlags |= 0x80000;
                p[185] = (nngx::Shader*)~currentProgram->mRegisterValues[182];
                return;
            }
            v33 = 0x3000000 & (values6 + 64) * 0x1000000;
            if ((registerValues4 & 0x3000000) == v33) return;
            currentProgram->mRegisterValues[182] = registerValues4 & ~0x3000000 | v33;
            currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
            dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
            goto L48E;
        case 43:
            currentProgram->mRegisterMasks[182] |= 4;
            registerValues5 = currentProgram->mRegisterValues[182];
            v34 = (*values << 0x16) + (s32)(s32)0xD0000000 & 0xC00000;
            if (sContextState2->mIsUpdateForced) {
                currentProgram->mRegisterValues[182] = v34 | registerValues5 & ~0xC00000;
                currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                sContextState2->mDirtyFlags |= 0x80000;
                p[185] = (nngx::Shader*)~currentProgram->mRegisterValues[182];
                return;
            }
            if (v34 == (registerValues5 & 0xC00000)) return;
            currentProgram->mRegisterValues[182] = v34 | registerValues5 & ~0xC00000;
            currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
            dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
            goto L48E;
        case 44:
            currentProgram->mRegisterMasks[182] |= 8;
            values7 = *values;
            if (sContextState2->mIsUpdateForced) {
                currentProgram->mRegisterValues[182] = ((values7 << 0x1C) + (s32)(s32)0x80000000 | (values7 - 0x6000 != 0x2C8 && !currentProgram->mIsBumpRenormalized ? 0x40000000 : 0)) & 0x70000000 | currentProgram->mRegisterValues[182] & ~0x70000000;
                currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                sContextState2->mDirtyFlags |= 0x80000;
                p[185] = (nngx::Shader*)~currentProgram->mRegisterValues[182];
                return;
            }
            v35 = values7 != 0x62C8 && !currentProgram->mIsBumpRenormalized ? 0x40000000 : 0;
            v36 = (values7 << 0x1C) + (s32)(s32)0x80000000;
            registerValues6 = currentProgram->mRegisterValues[182];
            if (((v35 | v36) & 0x70000000) == (registerValues6 & 0x70000000)) return;
            currentProgram->mRegisterValues[182] = ((values7 != 0x62C8 && !currentProgram->mIsBumpRenormalized ? 0x40000000 : 0) | v36) & 0x70000000 | registerValues6 & ~0x70000000;
            currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
            dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
            goto L48E;
        case 45:
            registerValues7 = currentProgram->mRegisterValues[182];
            currentProgram->mRegisterMasks[182] |= 8;
            values8 = *values;
            v37 = (u32)(registerValues7 << 2) >> 0x1E;
            if (!sContextState2->mIsUpdateForced) {
                s32 v38 = values8 == 0 && v37 != 0 ? 0x40000000 : 0;
                if ((v38 & 0x40000000) != (registerValues7 & 0x40000000)) {
                    currentProgram->mRegisterValues[182] = (values8 == 0 && v37 != 0 ? 0x40000000 : 0) & 0x40000000 | registerValues7 & ~0x40000000;
                    currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                    sContextState2->mDirtyFlags |= 0x80000;
                }
            } else {
                currentProgram->mRegisterValues[182] = (values8 == 0 && v37 != 0 ? 0x40000000 : 0) & 0x40000000 | registerValues7 & ~0x40000000;
                currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                sContextState2->mDirtyFlags |= 0x80000;
                p[185] = (nngx::Shader*)~currentProgram->mRegisterValues[182];
            }
            values9 = *values;
            if (values9 != 0) values9 = 1;
            currentProgram->mIsBumpRenormalized = values9;
            return;
        case 46:
            values10 = *values;
            switch (values10 - 0x62B0) {
            case 0:
                v39 = 0;
                break;
            case 1:
                v39 = 1;
                break;
            case 2:
                v39 = 2;
                break;
            case 3:
                v39 = 3;
                break;
            case 4:
                v39 = 4;
                break;
            case 5:
                v39 = 5;
                break;
            case 6:
                v39 = 6;
                break;
            case 7:
                v39 = 8;
                break;
            default:
                return;
            }
            currentProgram->mLightEnvConfig = *(s32*)((values10 << 2) + 0x38BD4C);
            if ((currentProgram->mRegisterValues[43] & 1) == 0) return;
            currentProgram->mRegisterMasks[182] |= 1;
            registerValues8 = currentProgram->mRegisterValues[182];
            if (sContextState2->mIsUpdateForced) {
                currentProgram->mRegisterValues[182] = 0xF0 & v39 << 4 | registerValues8 & ~0xF0;
                currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                sContextState2->mDirtyFlags |= 0x80000;
                p[185] = (nngx::Shader*)~currentProgram->mRegisterValues[182];
                return;
            }
            v40 = 0xF0 & v39 << 4;
            if ((registerValues8 & 0xF0) == v40) return;
            currentProgram->mRegisterValues[182] = v40 | registerValues8 & ~0xF0;
            currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
            dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
            goto L48E;
        case 47:
            currentProgram->mRegisterMasks[182] |= 4;
            if (sContextState2->mIsUpdateForced) {
                currentProgram->mRegisterValues[182] = (*values == 0 ? 0 : 0x40000) & 0x40000 | currentProgram->mRegisterValues[182] & ~0x40000;
                currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                sContextState2->mDirtyFlags |= 0x80000;
                p[185] = (nngx::Shader*)~currentProgram->mRegisterValues[182];
                return;
            }
            values11 = *values;
            registerValues9 = currentProgram->mRegisterValues[182];
            v41 = values11 == 0 ? values11 : 0x40000;
            if ((registerValues9 & 0x40000) == (v41 & 0x40000)) return;
            if (values11 != 0) values11 = 0x40000;
            currentProgram->mRegisterValues[182] = values11 & 0x40000 | registerValues9 & ~0x40000;
            currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
            dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
            goto L48E;
        case 48:
            values12 = *values;
            if (values12 != 0) values12 = 1;
            currentProgram->mIsPrimaryShadowed = values12;
            currentProgram->mRegisterMasks[182] |= 4;
            if (!sContextState2->mIsUpdateForced) {
                s32 values13 = *values;
                s32 registerValues10 = currentProgram->mRegisterValues[182];
                s32 v42 = values13 == 0 ? values13 : 0x10000;
                if ((registerValues10 & 0x10000) != (v42 & 0x10000)) {
                    if (values13 != 0) values13 = 0x10000;
                    currentProgram->mRegisterValues[182] = values13 & 0x10000 | registerValues10 & ~0x10000;
                    currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                    sContextState2->mDirtyFlags |= 0x80000;
                }
            } else {
                currentProgram->mRegisterValues[182] = (*values == 0 ? 0 : 0x10000) & 0x10000 | currentProgram->mRegisterValues[182] & ~0x10000;
                currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                sContextState2->mDirtyFlags |= 0x80000;
                p[185] = (nngx::Shader*)~currentProgram->mRegisterValues[182];
            }
            currentProgram->mRegisterMasks[182] |= 1;
            if (sContextState2->mIsUpdateForced) {
                if (currentProgram->mIsPrimaryShadowed || currentProgram->mIsSecondaryShadowed) goto LB8C;
                isAlphaShadowed2 = currentProgram->mIsAlphaShadowed;
                if (!isAlphaShadowed2) goto LC32;
                goto LB8C;
            }
            isPrimaryShadowed = currentProgram->mIsPrimaryShadowed;
            v43 = !isPrimaryShadowed && !currentProgram->mIsSecondaryShadowed && !currentProgram->mIsAlphaShadowed ? 0 : 1;
            registerValues11 = currentProgram->mRegisterValues[182];
            if (v43 == (registerValues11 & 1)) return;
            if (!isPrimaryShadowed && !currentProgram->mIsSecondaryShadowed) {
                isAlphaShadowed = currentProgram->mIsAlphaShadowed;
                if (!isAlphaShadowed) goto LC53;
            }
            break;
        case 49:
            values14 = *values;
            if (values14 != 0) values14 = 1;
            currentProgram->mIsSecondaryShadowed = values14;
            currentProgram->mRegisterMasks[182] |= 4;
            if (!sContextState2->mIsUpdateForced) {
                s32 values15 = *values;
                s32 registerValues12 = currentProgram->mRegisterValues[182];
                s32 v44 = values15 == 0 ? values15 : 0x20000;
                if ((registerValues12 & 0x20000) != (v44 & 0x20000)) {
                    if (values15 != 0) values15 = 0x20000;
                    currentProgram->mRegisterValues[182] = values15 & 0x20000 | registerValues12 & ~0x20000;
                    currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                    sContextState2->mDirtyFlags |= 0x80000;
                }
            } else {
                currentProgram->mRegisterValues[182] = (*values == 0 ? 0 : 0x20000) & 0x20000 | currentProgram->mRegisterValues[182] & ~0x20000;
                currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                sContextState2->mDirtyFlags |= 0x80000;
                p[185] = (nngx::Shader*)~currentProgram->mRegisterValues[182];
            }
            currentProgram->mRegisterMasks[182] |= 1;
            if (sContextState2->mIsUpdateForced) {
                if (currentProgram->mIsPrimaryShadowed || currentProgram->mIsSecondaryShadowed) goto LB8C;
                isAlphaShadowed2 = currentProgram->mIsAlphaShadowed;
                if (isAlphaShadowed2) goto LB8C;
                goto LC32;
            }
            isPrimaryShadowed2 = currentProgram->mIsPrimaryShadowed;
            v45 = !isPrimaryShadowed2 && !currentProgram->mIsSecondaryShadowed && !currentProgram->mIsAlphaShadowed ? 0 : 1;
            registerValues11 = currentProgram->mRegisterValues[182];
            if (v45 == (registerValues11 & 1)) return;
            if (!isPrimaryShadowed2 && !currentProgram->mIsSecondaryShadowed) {
                isAlphaShadowed = currentProgram->mIsAlphaShadowed;
                if (!isAlphaShadowed) goto LC53;
            }
            break;
        case 50:
            values16 = *values;
            if (values16 != 0) values16 = 1;
            currentProgram->mIsAlphaShadowed = values16;
            currentProgram->mRegisterMasks[182] |= 4;
            values17 = *values;
            registerValues13 = currentProgram->mRegisterValues[182];
            if (!sContextState2->mIsUpdateForced) {
                s32 v46 = values17 == 0 ? values17 : 0x80000;
                if ((registerValues13 & 0x80000) != (v46 & 0x80000)) {
                    currentProgram->mRegisterValues[182] = (values17 == 0 ? values17 : 0x80000) & 0x80000 | registerValues13 & ~0x80000;
                    currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                    sContextState2->mDirtyFlags |= 0x80000;
                }
            } else {
                currentProgram->mRegisterValues[182] = (values17 == 0 ? 0 : 0x80000) & 0x80000 | registerValues13 & ~0x80000;
                currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                sContextState2->mDirtyFlags |= 0x80000;
                p[185] = (nngx::Shader*)~currentProgram->mRegisterValues[182];
            }
            currentProgram->mRegisterMasks[182] |= 1;
            if (sContextState2->mIsUpdateForced) {
                if (currentProgram->mIsPrimaryShadowed || currentProgram->mIsSecondaryShadowed) goto LB8C;
                isAlphaShadowed2 = currentProgram->mIsAlphaShadowed;
                if (isAlphaShadowed2) goto LB8C;
                goto LC32;
            }
            isPrimaryShadowed3 = currentProgram->mIsPrimaryShadowed;
            v47 = !isPrimaryShadowed3 && !currentProgram->mIsSecondaryShadowed && !currentProgram->mIsAlphaShadowed ? 0 : 1;
            registerValues11 = currentProgram->mRegisterValues[182];
            if (v47 == (registerValues11 & 1)) return;
            if (!isPrimaryShadowed3 && !currentProgram->mIsSecondaryShadowed) {
                isAlphaShadowed = currentProgram->mIsAlphaShadowed;
                if (!isAlphaShadowed) goto LC53;
            }
            break;
        case 51:
            currentProgram->mRegisterMasks[182] |= 1;
            v48 = *values << 2;
            if (!sContextState2->mIsUpdateForced) {
                s32 registerValues14 = currentProgram->mRegisterValues[182];
                if ((v48 & 0xC) != (registerValues14 & 0xC)) {
                    currentProgram->mRegisterValues[182] = registerValues14 & ~0xC | v48 & 0xC;
                    currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                    sContextState2->mDirtyFlags |= 0x80000;
                }
            } else {
                currentProgram->mRegisterValues[182] = v48 & 0xC | currentProgram->mRegisterValues[182] & ~0xC;
                currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                sContextState2->mDirtyFlags |= 0x80000;
                p[185] = (nngx::Shader*)~currentProgram->mRegisterValues[182];
            }
            currentProgram->mRegisterMasks[183] |= 4;
            values18 = *values;
            registerValues15 = currentProgram->mRegisterValues[183];
            if (sContextState2->mIsUpdateForced) {
                currentProgram->mRegisterValues[183] = (values18 == 0x62C0 ? 0x80000 : 0) & 0x80000 | registerValues15 & ~0x80000;
                currentProgram->mRegisterDirtyFlags[5] |= 0x800000;
                sContextState2->mDirtyFlags |= 0x80008;
                p[186] = (nngx::Shader*)~currentProgram->mRegisterValues[183];
                return;
            }
            v49 = values18 == 0x62C0 ? 0x80000 : 0;
            if ((registerValues15 & 0x80000) == (v49 & 0x80000)) return;
            currentProgram->mRegisterValues[183] = (values18 == 0x62C0 ? 0x80000 : 0) & 0x80000 | registerValues15 & ~0x80000;
            currentProgram->mRegisterDirtyFlags[5] |= 0x800000;
            dirtyFlags = sContextState2->mDirtyFlags | 0x80000;
            goto LDD5;
        case 52:
            currentProgram->mRegisterMasks[182] |= 8;
            if (sContextState2->mIsUpdateForced) {
                currentProgram->mRegisterValues[182] = (*values == 0 ? 0 : 0x8000000) & 0x8000000 | currentProgram->mRegisterValues[182] & ~0x8000000;
                currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
                sContextState2->mDirtyFlags |= 0x80000;
                p[185] = (nngx::Shader*)~currentProgram->mRegisterValues[182];
                return;
            }
            values19 = *values;
            registerValues16 = currentProgram->mRegisterValues[182];
            v50 = values19 == 0 ? values19 : 0x8000000;
            if ((registerValues16 & 0x8000000) == (v50 & 0x8000000)) return;
            if (values19 != 0) values19 = 0x8000000;
            currentProgram->mRegisterValues[182] = values19 & 0x8000000 | registerValues16 & ~0x8000000;
            currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
            dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
            goto L48E;
        case 53:
            currentProgram->mRegisterMasks[183] |= 4;
            if (sContextState2->mIsUpdateForced) {
                currentProgram->mRegisterValues[183] = (*values == 0 ? 0x10000 : 0) & 0x10000 | currentProgram->mRegisterValues[183] & ~0x10000;
                currentProgram->mRegisterDirtyFlags[5] |= 0x800000;
                sContextState2->mDirtyFlags |= 0x80008;
                p[186] = (nngx::Shader*)~currentProgram->mRegisterValues[183];
                return;
            }
            values20 = *values;
            registerValues17 = currentProgram->mRegisterValues[183];
            v51 = values20 == 0 ? 0x10000 : 0;
            if ((registerValues17 & 0x10000) == (v51 & 0x10000)) return;
            currentProgram->mRegisterValues[183] = (values20 == 0 ? 0x10000 : 0) & 0x10000 | registerValues17 & ~0x10000;
            currentProgram->mRegisterDirtyFlags[5] |= 0x800000;
            dirtyFlags = sContextState2->mDirtyFlags | 0x80000;
            goto LDD5;
        case 54:
            currentProgram->mRegisterMasks[183] |= 4;
            if (sContextState2->mIsUpdateForced) {
                currentProgram->mRegisterValues[183] = (*values == 0 ? 0x20000 : 0) & 0x20000 | currentProgram->mRegisterValues[183] & ~0x20000;
                currentProgram->mRegisterDirtyFlags[5] |= 0x800000;
                sContextState2->mDirtyFlags |= 0x80008;
                p[186] = (nngx::Shader*)~currentProgram->mRegisterValues[183];
                return;
            }
            values21 = *values;
            registerValues18 = currentProgram->mRegisterValues[183];
            v52 = values21 == 0 ? 0x20000 : 0;
            if ((registerValues18 & 0x20000) == (v52 & 0x20000)) return;
            currentProgram->mRegisterValues[183] = (values21 == 0 ? 0x20000 : 0) & 0x20000 | registerValues18 & ~0x20000;
            currentProgram->mRegisterDirtyFlags[5] |= 0x800000;
            dirtyFlags = sContextState2->mDirtyFlags | 0x80000;
            goto LDD5;
        case 55:
            values22 = *values;
            isReflectionLutDisabled = currentProgram->mIsReflectionLutDisabled;
            v53 = 1 >= (u32)values22 ? 1 - values22 : 0;
            if (isReflectionLutDisabled == v53) return;
            currentProgram->mRegisterMasks[183] |= 4;
            registerValues19 = currentProgram->mRegisterValues[183];
            if (!sContextState2->mIsUpdateForced) {
                s32 values23 = *values;
                s32 v54 = values23 == 0 ? 0x700000 : 0;
                if ((registerValues19 & 0x700000) != (v54 & 0x700000)) {
                    currentProgram->mRegisterValues[183] = (values23 == 0 ? 0x700000 : 0) & 0x700000 | registerValues19 & ~0x700000;
                    currentProgram->mRegisterDirtyFlags[5] |= 0x800000;
                    sContextState2->mDirtyFlags |= 0x80008;
                }
            } else {
                currentProgram->mRegisterValues[183] = (*values == 0 ? 0x700000 : 0) & 0x700000 | registerValues19 & ~0x700000;
                currentProgram->mRegisterDirtyFlags[5] |= 0x800000;
                sContextState2->mDirtyFlags |= 0x80008;
                p[186] = (nngx::Shader*)~currentProgram->mRegisterValues[183];
            }
            values24 = *values;
            currentProgram->mIsReflectionLutDisabled = 1 >= (u32)values24 ? 1 - values24 : 0;
            for (s32 i = 0; i < 8; i++) {
                s32 v55 = *values;
                s32 v56 = i * 0xB;
                currentProgram->mRegisterMasks[v56 + 93] |= 0xF;
                bool isUpdateForced = sContextState2->mIsUpdateForced;
                if (v55 != 0) {
                    s32 v57 = (s32)((u8*)currentProgram + i * 112 + 0x800);
                    if (!isUpdateForced) {
                        f32 x = field<f32>(v57, 0x1DC);
                        f32 x2 = field<f32>(v57, 0x1D8);
                        f32 x3 = field<f32>(v57, 0x1D4);
                        s32 v58 = (s32)((u8*)currentProgram + v56 * 4);
                        s32 v59 = toUInt(0.5f + (x <= 1.0f ? x : 1.0f) * 255.0f) | toUInt(0.5f + (x2 <= 1.0f ? x2 : 1.0f) * 255.0f) << 0xA;
                        f32 x4 = x3 <= 1.0f ? x3 : 1.0f;
                        if ((v59 | toUInt(0.5f + x4 * 255.0f) << 0x14) != field<s32>(v58, 0x628)) {
                            if (x > 1.0f) x = 1.0f;
                            if (x2 > 1.0f) x2 = 1.0f;
                            s32 v60 = toUInt(0.5f + x * 255.0f) | toUInt(0.5f + x2 * 255.0f) << 0xA;
                            if (x3 > 1.0f) x3 = 1.0f;
                            field<s32>(v58, 0x628) = v60 | toUInt(0.5f + x3 * 255.0f) << 0x14;
                            s32 v61 = (s32)((u8*)currentProgram + (v56 + 0x5D >> 5) * 4);
                            field<s32>(v61, 0x7A8) = field<s32>(v61, 0x7A8) | lsl(1, v56 + 0x5D & 0x1F);
                            sContextState2->mDirtyFlags |= 0x80000;
                        }
                    } else {
                        f32 x5 = field<f32>(v57, 0x1DC);
                        if (x5 > 1.0f) x5 = 1.0f;
                        f32 x6 = 0.5f + x5 * 255.0f;
                        f32 x7 = field<f32>(v57, 0x1D8);
                        if (x7 > 1.0f) x7 = 1.0f;
                        f32 x8 = field<f32>(v57, 0x1D4);
                        s32 v62 = (s32)((u8*)currentProgram + v56 * 4);
                        s32 v63 = toUInt(x6) | toUInt(0.5f + x7 * 255.0f) << 0xA;
                        if (x8 > 1.0f) x8 = 1.0f;
                        field<s32>(v62, 0x628) = v63 | toUInt(0.5f + x8 * 255.0f) << 0x14;
                        s32 v64 = (s32)((u8*)currentProgram + (v56 + 0x5D >> 5) * 4);
                        field<s32>(v64, 0x7A8) = field<s32>(v64, 0x7A8) | lsl(1, v56 + 0x5D & 0x1F);
                        sContextState2->mDirtyFlags |= 0x80000;
                        sProgramState2->mRegisterValues[v56 + 93] = ~field<s32>(v62, 0x628);
                    }
                } else {
                    s32 v65 = (s32)((u8*)currentProgram + i * 112 + 0x800);
                    f32 x9 = field<f32>(v65, 0x1DC) * currentProgram->mMaterialSpecular1[2];
                    f32 x10 = x9;
                    if (!isUpdateForced) {
                        f32 x11 = field<f32>(v65, 0x1D8) * currentProgram->mMaterialSpecular1[1];
                        s32 v66 = (s32)((u8*)currentProgram + v56 * 4);
                        f32 x12 = field<f32>(v65, 0x1D4) * currentProgram->mMaterialSpecular1[0];
                        s32 v67 = toUInt(0.5f + (x10 <= 1.0f ? x9 : 1.0f) * 255.0f) | toUInt(0.5f + (x11 <= 1.0f ? x11 : 1.0f) * 255.0f) << 0xA;
                        f32 x13 = x12 <= 1.0f ? x12 : 1.0f;
                        if ((v67 | toUInt(0.5f + x13 * 255.0f) << 0x14) != field<s32>(v66, 0x628)) {
                            if (x9 > 1.0f) x9 = 1.0f;
                            if (x11 > 1.0f) x11 = 1.0f;
                            s32 v68 = toUInt(0.5f + x9 * 255.0f) | toUInt(0.5f + x11 * 255.0f) << 0xA;
                            if (x12 > 1.0f) x12 = 1.0f;
                            field<s32>(v66, 0x628) = v68 | toUInt(0.5f + x12 * 255.0f) << 0x14;
                            s32 v69 = (s32)((u8*)currentProgram + (v56 + 0x5D >> 5) * 4);
                            field<s32>(v69, 0x7A8) = field<s32>(v69, 0x7A8) | lsl(1, v56 + 0x5D & 0x1F);
                            sContextState2->mDirtyFlags |= 0x80000;
                        }
                    } else {
                        if (x10 > 1.0f) x9 = 1.0f;
                        f32 x14 = field<f32>(v65, 0x1D8) * currentProgram->mMaterialSpecular1[1];
                        s32 v70 = toUInt(0.5f + x9 * 255.0f);
                        if (x14 > 1.0f) x14 = 1.0f;
                        f32 x15 = field<f32>(v65, 0x1D4) * currentProgram->mMaterialSpecular1[0];
                        s32 v71 = v70 | toUInt(0.5f + x14 * 255.0f) << 0xA;
                        if (x15 > 1.0f) x15 = 1.0f;
                        s32 v72 = (s32)((u8*)currentProgram + v56 * 4);
                        field<s32>(v72, 0x628) = v71 | toUInt(0.5f + x15 * 255.0f) << 0x14;
                        s32 v73 = (s32)((u8*)currentProgram + (v56 + 0x5D >> 5) * 4);
                        field<s32>(v73, 0x7A8) = field<s32>(v73, 0x7A8) | lsl(1, v56 + 0x5D & 0x1F);
                        sContextState2->mDirtyFlags |= 0x80000;
                        sProgramState2->mRegisterValues[v56 + 93] = ~field<s32>(v72, 0x628);
                    }
                }
            }
            return;
        case 56: case 57: case 58: case 59: case 60: case 61:
            v74 = (s32)((u32)(location << 0xE) >> 16) - 0xEA;
            values25 = *values;
            if (values25 == 0x84E7) {
                v75 = 5;
            } else if (values25 > 0x84E7) {
                if (values25 - 0x84E7 == 0x8D) {
                    v75 = 3;
                } else if (values25 - 0x84E7 == 0x8E) {
                    v75 = 4;
                } else if (values25 - 0x85E7 == 0xC7) {
                    v75 = 6;
                } else {
                    if (values25 - 0x86AE != 1) return;
                    v75 = 7;
                }
            } else if (values25 == 0x2100) {
                v75 = 1;
            } else if (values25 > 0x2100) {
                if (values25 - 0x6400 == 1) {
                    v75 = 8;
                } else {
                    if (values25 - 0x6401 != 1) return;
                    v75 = 9;
                }
            } else if (values25 == 0x104) {
                v75 = 2;
            } else {
                v75 = values25 - 0x1E01;
                if (v75 != 0) return;
            }
            v76 = v74 * 5;
            v77 = v75 & 0xF;
            currentProgram->mRegisterMasks[v76 + 52] |= 1;
            v78 = (s32)((u8*)currentProgram + v76 * 4);
            v79 = field<s32>(v78, 0x584);
            if (sContextState2->mIsUpdateForced) {
                field<s32>(v78, 0x584) = v77 | v79 & ~0xF;
                s32 v81 = (s32)((u8*)currentProgram + (v76 + 0x34 >> 5) * 4);
                field<s32>(v81, 0x7A8) = field<s32>(v81, 0x7A8) | lsl(1, v76 + 0x34 & 0x1F);
                sContextState2->mDirtyFlags |= 0x80000;
                sProgramState2->mRegisterValues[v76 + 52] = ~field<s32>(v78, 0x584);
                return;
            }
            if ((v79 & 0xF) == v77) return;
            field<s32>(v78, 0x584) = v77 | v79 & ~0xF;
            v80 = (s32)((u8*)currentProgram + (v76 + 0x34 >> 5) * 4);
            field<s32>(v80, 0x7A8) = field<s32>(v80, 0x7A8) | lsl(1, v76 + 0x34 & 0x1F);
            dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
            goto L48E;
        case 62: case 63: case 64: case 65: case 66: case 67:
            v82 = (s32)((u32)(location << 0xE) >> 16) - 0xF0;
            values26 = *values;
            if (values26 == 0x6402) {
                v83 = 9;
            } else if (values26 > 0x6402) {
                if (values26 - 0x8402 == 0xE5) {
                    v83 = 5;
                } else if (values26 - 0x84E7 == 0x8D) {
                    v83 = 3;
                } else if (values26 - 0x84E7 == 0x8E) {
                    v83 = 4;
                } else {
                    if (values26 - 0x84E7 != 0x1C8) return;
                    v83 = 7;
                }
            } else if (values26 == 0x104) {
                v83 = 2;
            } else {
                v83 = values26 - 0x1E01;
                if (v83 != 0) {
                    s32 v84 = v83 - 0x2FF;
                    if (v84 == 0) {
                        v83 = 1;
                    } else {
                        if (v84 - 0x4300 != 1) return;
                        v83 = 8;
                    }
                }
            }
            v85 = v82 * 5;
            currentProgram->mRegisterMasks[v85 + 52] |= 4;
            if (sContextState2->mIsUpdateForced) {
                s32 v90 = (s32)((u8*)currentProgram + v85 * 4);
                field<s32>(v90, 0x584) = 0xF0000 & v83 << 16 | field<s32>(v90, 0x584) & ~0xF0000;
                s32 v91 = (s32)((u8*)currentProgram + (v85 + 0x34 >> 5) * 4);
                field<s32>(v91, 0x7A8) = field<s32>(v91, 0x7A8) | lsl(1, v85 + 0x34 & 0x1F);
                sContextState2->mDirtyFlags |= 0x80000;
                sProgramState2->mRegisterValues[v85 + 52] = ~field<s32>(v90, 0x584);
                return;
            }
            v86 = (s32)((u8*)currentProgram + v85 * 4);
            v87 = field<s32>(v86, 0x584);
            v88 = 0xF0000 & v83 << 16;
            if ((v87 & 0xF0000) == v88) return;
            field<s32>(v86, 0x584) = v88 | v87 & ~0xF0000;
            v89 = (s32)((u8*)currentProgram + (v85 + 0x34 >> 5) * 4);
            field<s32>(v89, 0x7A8) = field<s32>(v89, 0x7A8) | lsl(1, v85 + 0x34 & 0x1F);
            dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
            goto L48E;
        case 68: case 69: case 70: case 71: case 72: case 73:
            v92 = 0;
            v93 = v92;
            do {
                s32 values27 = values[v93];
                if (values27 == 0x84C3) {
                    v94 = lsl(6, v93 << 2);
                } else {
                    if (values27 > 0x84C3) {
                        if (values27 - 0x84C3 == 0xB3) {
                            v92 = v92 | lsl(0xE, v93 << 2);
                            goto LEFA;
                        }
                        if (values27 - 0x84C3 == 0xB4) goto LEFA;
                        if (values27 - 0x84C3 == 0xB5) {
                            v92 = v92 | lsl(0xF, v93 << 2);
                            goto LEFA;
                        }
                        if (values27 - 0x84C3 != 0xB6) return;
                        v92 = v92 | lsl(0xD, v93 << 2);
                        goto LEFA;
                    }
                    if (values27 == 0x84C0) {
                        v94 = lsl(3, v93 << 2);
                    } else if (values27 > 0x84C0) {
                        if (values27 - 0x84C0 == 1) {
                            v94 = lsl(4, v93 << 2);
                        } else {
                            if (values27 - 0x84C0 != 2) return;
                            v94 = lsl(5, v93 << 2);
                        }
                    } else if (values27 - 0x6000 == 0x210) {
                        v94 = lsl(1, v93 << 2);
                    } else {
                        if (values27 - 0x6210 != 1) return;
                        v94 = lsl(2, v93 << 2);
                    }
                }
                v92 |= v94;
            LEFA:;
                v93++;
            } while (v93 < 3);
            v95 = (s32)((u32)(location << 0xE) >> 16) - 0xF6;
            v96 = v95 * 5;
            currentProgram->mRegisterMasks[v96 + 50] |= 3;
            if (sContextState2->mIsUpdateForced) {
                s32 v101 = (s32)((u8*)currentProgram + v96 * 4);
                field<s32>(v101, 0x57C) = v92 & 0xFFF | (u32)field<s32>(v101, 0x57C) >> 0xC << 0xC;
                s32 v102 = (s32)((u8*)currentProgram + (v96 + 0x32 >> 5) * 4);
                field<s32>(v102, 0x7A8) = field<s32>(v102, 0x7A8) | lsl(1, v96 + 0x32 & 0x1F);
                sContextState2->mDirtyFlags |= 0x80000;
                sProgramState2->mRegisterValues[v96 + 50] = ~field<s32>(v101, 0x57C);
                return;
            }
            v97 = (s32)((u8*)currentProgram + v96 * 4);
            v98 = field<s32>(v97, 0x57C);
            v99 = v92 & 0xFFF;
            if ((v98 & 0xFFF) == v99) return;
            field<s32>(v97, 0x57C) = v99 | (u32)v98 >> 0xC << 0xC;
            v100 = (s32)((u8*)currentProgram + (v96 + 0x32 >> 5) * 4);
            field<s32>(v100, 0x7A8) = field<s32>(v100, 0x7A8) | lsl(1, v96 + 0x32 & 0x1F);
            dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
            goto L48E;
        case 74: case 75: case 76: case 77: case 78: case 79:
            v103 = 0;
            v104 = v103;
            do {
                s32 values28 = values[v104];
                if (values28 == 0x84C3) {
                    v105 = lsl(6, (v104 << 2) + 16);
                } else {
                    if (values28 > 0x84C3) {
                        if (values28 - 0x84C3 == 0xB3) {
                            v103 = v103 | lsl(0xE, (v104 << 2) + 16);
                            goto LF75;
                        }
                        if (values28 - 0x84C3 == 0xB4) goto LF75;
                        if (values28 - 0x84C3 == 0xB5) {
                            v103 = v103 | lsl(0xF, (v104 << 2) + 16);
                            goto LF75;
                        }
                        if (values28 - 0x84C3 != 0xB6) return;
                        v103 = v103 | lsl(0xD, (v104 << 2) + 16);
                        goto LF75;
                    }
                    if (values28 == 0x84C0) {
                        v105 = lsl(3, (v104 << 2) + 16);
                    } else if (values28 > 0x84C0) {
                        if (values28 - 0x84C0 == 1) {
                            v106 = (v104 << 2) + 16;
                            v107 = 4;
                        } else {
                            if (values28 - 0x84C0 != 2) return;
                            v106 = (v104 << 2) + 16;
                            v107 = 5;
                        }
                        v105 = lsl(v107, v106);
                    } else if (values28 - 0x6000 == 0x210) {
                        v105 = lsl(1, (v104 << 2) + 16);
                    } else {
                        if (values28 - 0x6210 != 1) return;
                        v105 = lsl(2, (v104 << 2) + 16);
                    }
                }
                v103 |= v105;
            LF75:;
                v104++;
            } while (v104 < 3);
            v108 = (s32)((u32)(location << 0xE) >> 16) - 0xFC;
            v109 = v108 * 5;
            v110 = v103 & 0xFFF0000;
            currentProgram->mRegisterMasks[v109 + 50] |= 0xC;
            v111 = (s32)((u8*)currentProgram + v109 * 4);
            v112 = field<s32>(v111, 0x57C);
            if (sContextState2->mIsUpdateForced) {
                field<s32>(v111, 0x57C) = v110 | v112 & (s32)0xF000FFFF;
                s32 v114 = (s32)((u8*)currentProgram + (v109 + 0x32 >> 5) * 4);
                field<s32>(v114, 0x7A8) = field<s32>(v114, 0x7A8) | lsl(1, v109 + 0x32 & 0x1F);
                sContextState2->mDirtyFlags |= 0x80000;
                sProgramState2->mRegisterValues[v109 + 50] = ~field<s32>(v111, 0x57C);
                return;
            }
            if ((0xFFF0000 & v112) == v110) return;
            field<s32>(v111, 0x57C) = v110 | v112 & (s32)0xF000FFFF;
            v113 = (s32)((u8*)currentProgram + (v109 + 0x32 >> 5) * 4);
            field<s32>(v113, 0x7A8) = field<s32>(v113, 0x7A8) | lsl(1, v109 + 0x32 & 0x1F);
            dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
            goto L48E;
        case 80: case 81: case 82: case 83: case 84: case 85:
            v115 = 0;
            v116 = v115;
            do {
                s32 values29 = values[v116];
                if (values29 == 0x8581) {
                    v117 = lsl(8, v116 << 2);
                } else if (values29 > 0x8581) {
                    if (values29 - 0x8581 == 1) {
                        v115 = v115 | lsl(0xC, v116 << 2);
                        goto LFE0;
                    }
                    if (values29 - 0x8581 != 2) {
                        if (values29 - 0x8581 == 3) {
                            v115 = v115 | lsl(9, v116 << 2);
                            goto LFE0;
                        }
                        if (values29 - 0x8581 != 4) return;
                        v115 = v115 | lsl(0xD, v116 << 2);
                        goto LFE0;
                    }
                    v117 = lsl(5, v116 << 2);
                } else if (values29 == 0x302) {
                    v117 = lsl(2, v116 << 2);
                } else if (values29 > 0x302) {
                    if (values29 - 0x302 == 1) {
                        v117 = lsl(3, v116 << 2);
                    } else {
                        if (values29 - 0x8502 != 0x7E) return;
                        v117 = lsl(4, v116 << 2);
                    }
                } else {
                    if (values29 == 0x300) goto LFE0;
                    if (values29 - 0x300 != 1) return;
                    v117 = lsl(1, v116 << 2);
                }
                v115 |= v117;
            LFE0:;
                v116++;
            } while (v116 < 3);
            v118 = (s32)((u32)(location << 0xE) >> 16) - 0x102;
            v119 = v118 * 5;
            currentProgram->mRegisterMasks[v119 + 51] |= 3;
            if (sContextState2->mIsUpdateForced) {
                s32 v124 = (s32)((u8*)currentProgram + v119 * 4);
                field<s32>(v124, 0x580) = v115 & 0xFFF | (u32)field<s32>(v124, 0x580) >> 0xC << 0xC;
                s32 v125 = (s32)((u8*)currentProgram + (v119 + 0x33 >> 5) * 4);
                field<s32>(v125, 0x7A8) = field<s32>(v125, 0x7A8) | lsl(1, v119 + 0x33 & 0x1F);
                sContextState2->mDirtyFlags |= 0x80000;
                sProgramState2->mRegisterValues[v119 + 51] = ~field<s32>(v124, 0x580);
                return;
            }
            v120 = (s32)((u8*)currentProgram + v119 * 4);
            v121 = field<s32>(v120, 0x580);
            v122 = v115 & 0xFFF;
            if ((v121 & 0xFFF) == v122) return;
            field<s32>(v120, 0x580) = v122 | (u32)v121 >> 0xC << 0xC;
            v123 = (s32)((u8*)currentProgram + (v119 + 0x33 >> 5) * 4);
            field<s32>(v123, 0x7A8) = field<s32>(v123, 0x7A8) | lsl(1, v119 + 0x33 & 0x1F);
            dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
            goto L48E;
        case 86: case 87: case 88: case 89: case 90: case 91:
            v126 = 0;
            v127 = v126;
            do {
                s32 values30 = values[v127];
                if (values30 == 0x8582) {
                    v128 = lsl(6, (v127 << 2) + 0xC);
                } else {
                    if (values30 > 0x8582) {
                        if (values30 - 0x8582 == 1) {
                            v126 = v126 | lsl(3, (v127 << 2) + 0xC);
                            goto L1060;
                        }
                        if (values30 - 0x8582 == 2) {
                            v126 = v126 | lsl(5, (v127 << 2) + 0xC);
                            goto L1060;
                        }
                        if (values30 - 0x8582 != 3) return;
                        v126 = v126 | lsl(7, (v127 << 2) + 0xC);
                        goto L1060;
                    }
                    if (values30 - 0x300 == 2) goto L1060;
                    if (values30 - 0x302 == 1) {
                        v128 = lsl(1, (v127 << 2) + 0xC);
                    } else if (values30 - 0x8502 == 0x7E) {
                        v128 = lsl(2, (v127 << 2) + 0xC);
                    } else {
                        if (values30 - 0x8580 != 1) return;
                        v128 = lsl(4, (v127 << 2) + 0xC);
                    }
                }
                v126 |= v128;
            L1060:;
                v127++;
            } while (v127 < 3);
            v129 = (s32)((u32)(location << 0xE) >> 16) - 0x108;
            v130 = v129 * 5;
            currentProgram->mRegisterMasks[v130 + 51] |= 6;
            if (sContextState2->mIsUpdateForced) {
                s32 v135 = (s32)((u8*)currentProgram + v130 * 4);
                field<s32>(v135, 0x580) = v126 & 0x777000 | field<s32>(v135, 0x580) & (s32)0xFF888FFF;
                s32 v136 = (s32)((u8*)currentProgram + (v130 + 0x33 >> 5) * 4);
                field<s32>(v136, 0x7A8) = field<s32>(v136, 0x7A8) | lsl(1, v130 + 0x33 & 0x1F);
                sContextState2->mDirtyFlags |= 0x80000;
                sProgramState2->mRegisterValues[v130 + 51] = ~field<s32>(v135, 0x580);
                return;
            }
            v131 = (s32)((u8*)currentProgram + v130 * 4);
            v132 = field<s32>(v131, 0x580);
            v133 = v126 & 0x777000;
            if ((0x777000 & v132) == v133) return;
            field<s32>(v131, 0x580) = v133 | v132 & (s32)0xFF888FFF;
            v134 = (s32)((u8*)currentProgram + (v130 + 0x33 >> 5) * 4);
            field<s32>(v134, 0x7A8) = field<s32>(v134, 0x7A8) | lsl(1, v130 + 0x33 & 0x1F);
            dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
            goto L48E;
        case 111: case 112: case 113: case 114:
            v137 = (s32)((u32)(location << 0xE) >> 16) - 0x121;
            v138 = *values - 0x8578;
            if (v138 == 0) {
                v139 = lsl(1, v137 + 8);
            } else {
                if (v138 != 1) return;
                v139 = 0;
            }
            v140 = values[1] - 0x8578;
            v141 = v140 + 0x178;
            v142 = 0x178;
            if (v141 == v142) {
                v139 = v139 | lsl(1, v137 + 0xC);
            } else {
                v141 = v140;
                v142 = 1;
                if (v141 != v142) return;
            }
            v143 = (u8)lsl(0x1100, v137);
            if (v143 != 0) v143 = 1;
            v144 = lsl(0x1100, v137) & 0xFF00;
            if (v144 != 0) v144 = 2;
            v145 = v144 | v143;
            v146 = lsl(0x1100, v137) & 0xFF0000;
            if (v146 != 0) v146 = 4;
            v147 = v145 | v146;
            v148 = lsl(0x1100, v137) & (s32)0xFF000000;
            if (v148 != 0) v148 = 8;
            currentProgram->mRegisterMasks[80] = v148 | v147 | currentProgram->mRegisterMasks[80];
            if (sContextState2->mIsUpdateForced) {
                currentProgram->mRegisterValues[80] = lsl(0x1100, v137) & v139 | currentProgram->mRegisterValues[80] & ~lsl(0x1100, v137);
                currentProgram->mRegisterDirtyFlags[2] |= 0x10000;
                sContextState2->mDirtyFlags |= 0x80000;
                p[83] = (nngx::Shader*)~currentProgram->mRegisterValues[80];
                return;
            }
            registerValues20 = currentProgram->mRegisterValues[80];
            v149 = lsl(0x1100, v137) & v139;
            if ((registerValues20 & lsl(0x1100, v137)) == v149) return;
            currentProgram->mRegisterValues[80] = registerValues20 & ~lsl(0x1100, v137) | v149;
            currentProgram->mRegisterDirtyFlags[2] |= 0x10000;
            dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
            goto L48E;
        case 115:
            values31 = *values;
            if (values31 == 0) {
                currentProgram->mRegisterMasks[80] |= 1;
                s32 registerValues21 = currentProgram->mRegisterValues[80];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[80] = registerValues21 & ~7;
                    currentProgram->mRegisterDirtyFlags[2] |= 0x10000;
                    sContextState2->mDirtyFlags |= 0x80000;
                    p[83] = (nngx::Shader*)~currentProgram->mRegisterValues[80];
                    return;
                }
                if ((registerValues21 & 7) == 0) return;
                currentProgram->mRegisterValues[80] = registerValues21 & ~7;
                currentProgram->mRegisterDirtyFlags[2] |= 0x10000;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
                goto L48E;
            }
            if (values31 == 0xB60) {
                currentProgram->mRegisterMasks[80] |= 1;
                s32 registerValues22 = currentProgram->mRegisterValues[80];
                if (sContextState2->mIsUpdateForced) {
                    currentProgram->mRegisterValues[80] = registerValues22 & ~7 | 5;
                    currentProgram->mRegisterDirtyFlags[2] |= 0x10000;
                    sContextState2->mDirtyFlags |= 0x80010;
                    p[83] = (nngx::Shader*)~currentProgram->mRegisterValues[80];
                    return;
                }
                if ((registerValues22 & 7) == 5) return;
                currentProgram->mRegisterValues[80] = registerValues22 & ~7 | 5;
                currentProgram->mRegisterDirtyFlags[2] |= 0x10000;
                dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80010;
                goto L48E;
            }
            if (values31 - 0x6000 != 0x50) return;
            currentProgram->mRegisterMasks[80] |= 1;
            v150 = sContextState2->mIsUpdateForced;
            registerValues23 = currentProgram->mRegisterValues[80];
            if (v150) {
                currentProgram->mRegisterValues[80] = registerValues23 | 7;
                currentProgram->mRegisterDirtyFlags[2] |= 0x10000;
                sContextState2->mDirtyFlags |= 0x2080010;
                p[83] = (nngx::Shader*)~currentProgram->mRegisterValues[80];
                return;
            }
            if ((7 & ~registerValues23) == 0) return;
            currentProgram->mRegisterValues[80] = registerValues23 | 7;
            currentProgram->mRegisterDirtyFlags[2] |= 0x10000;
            dirtyFlags2 = sContextState2->mDirtyFlags | 0x2080000;
            goto L1185;
        case 117:
            currentProgram->mRegisterMasks[80] |= 4;
            values32 = *values;
            registerValues24 = currentProgram->mRegisterValues[80];
            if (sContextState2->mIsUpdateForced) {
                currentProgram->mRegisterValues[80] = (values32 == 0 ? 0 : 0x10000) & 0x10000 | registerValues24 & ~0x10000;
                currentProgram->mRegisterDirtyFlags[2] |= 0x10000;
                sContextState2->mDirtyFlags |= 0x80000;
                p[83] = (nngx::Shader*)~currentProgram->mRegisterValues[80];
                return;
            }
            v151 = values32 == 0 ? values32 : 0x10000;
            if ((registerValues24 & 0x10000) == (v151 & 0x10000)) return;
            currentProgram->mRegisterValues[80] = (values32 == 0 ? values32 : 0x10000) & 0x10000 | registerValues24 & ~0x10000;
            currentProgram->mRegisterDirtyFlags[2] |= 0x10000;
            dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
            goto L48E;
        case 118:
            if (sContextState2->mIsUpdateForced) {
                currentProgram->mFogLut = *values;
                sContextState2->mDirtyFlags |= 16;
                sContextState2->mLoadedLuts[29] = 0;
                return;
            }
            values33 = *values;
            if (currentProgram->mFogLut == values33) return;
            currentProgram->mFogLut = values33;
            dirtyFlags2 = sContextState2->mDirtyFlags;
            goto L1185;
        case 29: case 30: case 31: case 32: case 33: case 34: case 35: case 92: case 93: case 94: case 95: case 96: case 97: case 98: case 99: case 100: case 101: case 102: case 103: case 104: case 105: case 106: case 107: case 108: case 109: case 110: case 116: default:
            return;
        }
        isAlphaShadowed = true;
    LC53:;
        currentProgram->mRegisterValues[182] = registerValues11 & ~1 | isAlphaShadowed;
        currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
        dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80000;
        goto L48E;
    LB8C:;
        isAlphaShadowed2 = true;
    LC32:;
        currentProgram->mRegisterValues[182] = isAlphaShadowed2 | currentProgram->mRegisterValues[182] & ~1;
        currentProgram->mRegisterDirtyFlags[5] |= 0x400000;
        sContextState2->mDirtyFlags |= 0x80000;
        p[185] = (nngx::Shader*)~currentProgram->mRegisterValues[182];
        return;
    L1185:;
        dirtyFlagsToSet = dirtyFlags2 | 16;
        goto L48E;
    L994:;
        dirtyFlags = sContextState2->mDirtyFlags;
    LDD5:;
        dirtyFlagsToSet = dirtyFlags | 8;
        goto L48E;
    }
L8C0:;
    v4 = lsl(1, (s32)((u32)(location << 0xE) >> 16) - 0x99);
    v5 = (u8)v4;
    if (v5 != 0) v5 = 1;
    v6 = v4 & 0xFF00;
    if (v6 != 0) v6 = 2;
    v7 = v6 | v5;
    v8 = v4 & 0xFF0000;
    if (v8 != 0) v8 = 4;
    v9 = v7 | v8;
    v10 = v4 & (s32)0xFF000000;
    if (v10 != 0) v10 = 8;
    currentProgram->mRegisterMasks[183] = v10 | v9 | currentProgram->mRegisterMasks[183];
    if (!sContextState2->mIsUpdateForced) {
        s32 values2 = *values;
        s32 registerValues = currentProgram->mRegisterValues[183];
        s32 v11 = values2 == 0 ? v4 : 0;
        if ((registerValues & v4) == (v11 & v4)) return;
        currentProgram->mRegisterValues[183] = v4 & (values2 == 0 ? v4 : 0) | registerValues & ~v4;
        currentProgram->mRegisterDirtyFlags[5] |= 0x800000;
        dirtyFlagsToSet = sContextState2->mDirtyFlags | 0x80008;
        goto L48E;
    }
    v13 = currentProgram->mRegisterValues[183] & ~v4;
    if (*values != 0) goto L899;
L89B:;
    v241 = v4;
    goto L89C;
L899:;
    v241 = 0;
L89C:;
    currentProgram->mRegisterValues[183] = v4 & v241 | v13;
    currentProgram->mRegisterDirtyFlags[5] |= 0x800000;
    sContextState2->mDirtyFlags |= 0x80008;
    p[186] = (nngx::Shader*)~currentProgram->mRegisterValues[183];
    return;
L48E:;
    sContextState2->mDirtyFlags = dirtyFlagsToSet;
}
