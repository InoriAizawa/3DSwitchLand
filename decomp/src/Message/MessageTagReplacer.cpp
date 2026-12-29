#include "Message/MessageTag.hpp"

#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Cfl/CflCharInfo.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Message/MessageHolderFile.hpp"
#include "Library/Message/MessageSetTextSize.hpp"
#include "Library/Message/MessageTagProcessor.hpp"
#include "Library/Message/MessageTagReplacer.hpp"
#include "Library/Message/MessageTagReplacerNoIcon.hpp"
#include "Library/Nw/ResourceAccessorParts.hpp"
#include "Library/Rail/RailRiderNearest.hpp"
#include "Library/Sead/StrTreeMap.hpp"
#include "MapObj/RestartObj.hpp"
#include "Message/MessageTagReplacer.hpp"
#include "Raw.hpp"
#include "Types.hpp"

s32 al::MessageTag::getParamS32(s32 index)
{
    return field<s32>(mData, index * 4 + 0x6);
}

s32 MessageTagReplacer::replacePlayerIcon(const char16* out, al::MessageTag* tag, s32* args)
{
    s32 iconTag[3];
    s32 iconCode;
    field<u16>(iconTag, 0x0) = 1;
    field<u16>(iconTag, 0x2) = 0;
    field<u16>(iconTag, 0x4) = tag->mData->mParamSize;
    field<u16>(iconTag, 0x6) = tag->getParamU16(0);
    if (rp::isPlayerLuigi()) {
        iconCode = 0x54;
    } else {
        iconCode = 0x53;
    }
    field<u16>(iconTag, 0x6) = iconCode;
    *((char16*)out) = 0xE;
    memcpy((void*)&out[1], iconTag, tag->getSize() << 1);
    return tag->getSize() + 1;
}

s32 al::MessageTagReplacerNoIcon::replaceTagLabel(const char16* out, al::MessageTag* tag)
{
    al::MessageTagData* data = tag->mData;
    const char* label = al::getMessageTagName(data->mGroup, data->mTag);
    const char16* labelText = rp::getSystemMessageText("ReplaceMessage", label);
    s32 textSize = rp::getSystemMessage("ReplaceMessage")->getTextSize(label);
    memcpy((void*)out, (void*)labelText, textSize);
    return (u32)textSize >> 1;
}

// Replaces the tags for numbers and strings of one page by the arguments that follow the message.
s32 MessageTagReplacer::replaceArgs(const char16* out, const char16* text, s32* args)
{
    s32 tag[1];
    const char16* outPos = out;
    const char16* textPos = text;
    char16 character = *text;
    if (character != 0) {
        while (!al::isPageBreakTag((u16*)textPos)) {
            if (!al::isMessageTagMark(*textPos)) {
                char16 p22 = *textPos;
                textPos = &textPos[1];
                *((char16*)outPos) = p22;
                outPos = &outPos[1];
            } else {
                field<s32>(tag, 0x0) = (s32)&textPos[1];
                const char* groupName = al::getMessageTagGroupName(field<u16>(field<s32>(tag, 0x0), 0x0));
                if (!al::isEqualString(groupName, "Number")) {
                    if (!al::isEqualString(groupName, "String")) {
                        memcpy((void*)outPos, (void*)textPos, (((al::MessageTag*)tag)->getSize() + 1) * 2);
                        outPos = &outPos[((al::MessageTag*)tag)->getSize() + 1];
                    } else {
                        outPos = &outPos[replaceString(outPos, (al::MessageTag*)tag, args)];
                    }
                } else {
                    s32 v8 = field<s32>(tag, 0x0);
                    const char* tagName = al::getMessageTagName(field<u16>(v8, 0x0), field<u16>(v8, 0x2));
                    if (al::isEqualString(tagName, "FigLeft") || al::isEqualString(tagName, "Fig02") || al::isEqualString(tagName, "Fig03") || al::isEqualString(tagName, "Fig04") || al::isEqualString(tagName, "Fig05") || al::isEqualString(tagName, "Fig_2") || al::isEqualString(tagName, "Fig_3") || al::isEqualString(tagName, "Fig_4") || al::isEqualString(tagName, "Fig_5")) outPos = &outPos[replaceNumber(outPos, (al::MessageTag*)tag, args)];
                }
                textPos = &textPos[((al::MessageTag*)tag)->getSize() + 1];
            }
            character = *textPos;
            if (character == 0) goto L8C;
        }
        *((char16*)outPos) = 0;
        return (s32)((u8*)outPos + -(s32)out) >> 1;
    }
L8C:;
    *((char16*)outPos) = character;
    return (s32)((u8*)outPos + -(s32)out) >> 1;
}

s32 al::MessageTagReplacerNoIcon::replaceNumber(const char16* out, al::MessageTag* tag, s32* args)
{
    s32 r4 = 0;
    s32* p = args;
    s32 v = tag->getParamS32(r4) + 1;
    for (s32 i = 0; v > i; i++) {
        r4 = *p;
        p = &p[1];
    }
    switch (tag->mData->mTag) {
    case 1:
        return swprintf(out, 0x100, L"%02d", r4);
    case 2:
        return swprintf(out, 0x100, L"%03d", r4);
    case 3:
        return swprintf(out, 0x100, L"%04d", r4);
    case 4:
        return swprintf(out, 0x100, L"%05d", r4);
    case 5:
        return swprintf(out, 0x100, L"%2d", r4);
    case 6:
        return swprintf(out, 0x100, L"%3d", r4);
    case 7:
        return swprintf(out, 0x100, L"%4d", r4);
    case 8:
        return swprintf(out, 0x100, L"%5d", r4);
    case 0: default:
        return swprintf(out, 0x100, L"%d", r4);
    }
}

s32 al::MessageTagReplacerNoIcon::replaceString(const char16* out, al::MessageTag* tag, s32* args)
{
    s32 r4 = 0;
    s32* p = args;
    s32 v = tag->getParamS32(r4) + 1;
    for (s32 i = 0; v > i; i++) {
        r4 = *p;
        p = &p[1];
    }
    return swprintf(out, 0x100, L"%ls", r4);
}

s32 al::MessageHolder::getTextSize(const char* label)
{
    return mMessageSet->getTextSize(LMS_GetTextIndexByLabel(mMessageSet->mBinary, label));
}
