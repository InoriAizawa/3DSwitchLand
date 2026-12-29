#include "Scene/KinopioHousePresentMessage.hpp"

#include "Item/ItemDirectorGet.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CounterCollectCoin.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Nerve/KinopioHousePresentMessageNrvEnd.hpp"
#include "Library/Nerve/KinopioHousePresentMessageNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Message/MessageTagReplacer.hpp"
#include "Raw.hpp"
#include "Save/KinopioHousePresentDataWrite.hpp"
#include "Save/PlaySessionBonus.hpp"
#include "Types.hpp"

KinopioHousePresentMessage::KinopioHousePresentMessage(const al::LayoutInitInfo& info)
{
    mPuppet = NULL;
    mText = NULL;
    KinopioHousePresentData* kinopioHousePresentData = rp::getKinopioHousePresent();
    if (!kinopioHousePresentData->hasPresent()) {
        initNerve(&sKinopioHousePresentMessageNrvEnd, 0);
        return;
    }
    if (kinopioHousePresentData->mMetCount <= 9) {
        mText = (const char16*)operator new[](0x200);
        u8 v6 = kinopioHousePresentData->mMetCount;
        const char16* p = rp::getSystemMessageText("KinopioHouse", "KinopioHouse_PresentCount");
        rp::replaceMessageNumber(mText, 0x100, p, v6);
    }
    initNerve(&sKinopioHousePresentMessageNrvWait, 0);
}

void rp::replaceMessageNumber(const char16* buffer, s32 size, const char16* message, s32 number)
{
    MessageTagReplacer messageTagReplacer;
    field<s32>(&messageTagReplacer, 0x0) = (s32)data_003D1184;
    replaceMessageTags(&messageTagReplacer, buffer, size, message, number);
}
