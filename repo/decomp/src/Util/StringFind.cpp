#include "Util/StringFind.hpp"

#include "Item/CoinCharger.hpp"
#include "Item/ItemStockDirector.hpp"
#include "Item/ItemStockDirectorStock.hpp"
#include "Item/StockItem.hpp"
#include "Layout/PaneCollectCoin.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Placement/PlacementArg7ToArg5.hpp"
#include "Library/Scene/Scene.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Math/Vector.hpp"
#include "Player/PlayerBoomerangCheck.hpp"
#include "Player/PlayerFigureRaccoonDog.hpp"
#include "Player/PlayerFigureSuper.hpp"
#include "Player/PlayerFireCheck.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

const char* rp::findString(const char* string, const char* token, s32 tokenLength)
{
    char nextLetter;
    if (*string != 0) {
        do {
            s32 matchLength = 0;
            s32 index = matchLength;
            if (tokenLength > 0) {
                do {
                    s32 letter = (s8)string[index];
                    if (letter == 0 || letter != (s8)token[index]) break;
                    index++;
                    matchLength++;
                } while (index < tokenLength);
            }
            if (matchLength == tokenLength) return string;
            nextLetter = string[1];
            string = &string[1];
        } while (nextLetter != 0);
    }
    string = NULL;
    return string;
}

bool ItemStockDirector::tryStockItem(s32 item, const sead::Vector3f& trans)
{
    s32 seNameBuffer[2];
    s32 figurePriority;
    s32 isStocked;
    sead::SafeString* seName;
    al::IUseAudioKeeper* audioUser;
    s32 figureItem;
    bool isSuper = rp::isPlayerFigureSuper();
    if (isSuper) {
        figureItem = 1;
    } else {
        bool v3 = rp::isPlayerFire();
        if (v3) {
            figureItem = 2;
        } else {
            bool v4 = rp::isPlayerFigureRaccoonDog();
            if (v4) {
                figureItem = 3;
            } else {
                bool v5 = rp::isPlayerFigureRaccoonDogSpecial();
                if (v5) {
                    figureItem = 4;
                } else {
                    bool v6 = rp::isPlayerBoomerang();
                    if (v6) {
                        figureItem = 5;
                    } else {
                        bool isWhiteRaccoonDog = rp::isPlayerFigureRaccoonDogWhite();
                        if (isWhiteRaccoonDog) {
                            figureItem = 7;
                            figurePriority = 0x64;
                            goto LB;
                        }
                        figureItem = 0;
                    }
                }
            }
        }
    }
    figurePriority = data_003EFAB4[figureItem];
LB:;
    s32 itemPriority = item != 7 ? data_003EFAB4[item] : 0x64;
    if (itemPriority <= figurePriority) {
        StockItem stockItem = rp::getStockItem();
        if (item != figureItem || figureItem != stockItem) {
            if (figurePriority == itemPriority && figureItem != item) {
                startStock(figureItem, trans, false);
                isStocked = 1;
                return isStocked;
            }
            s32 stockPriority = stockItem != (StockItem)7 ? data_003EFAB4[stockItem] : 0x64;
            if (stockPriority <= itemPriority && stockItem != item) {
                startStock(item, trans, false);
                return true;
            }
            seName = ((sead::SafeString*)seNameBuffer);
            new (((sead::SafeString*)seNameBuffer)) sead::SafeString("SeSyItemStockGotCoin");
            audioUser = (al::IUseAudioKeeper*)(void*)mButton;
            if (!audioUser) goto L59;
        } else {
            seName = ((sead::SafeString*)seNameBuffer);
            new (((sead::SafeString*)seNameBuffer)) sead::SafeString("SeSyItemStockGotCoin");
            audioUser = (al::IUseAudioKeeper*)(void*)mButton;
            if (!audioUser) goto L59;
        }
        audioUser = (al::IUseAudioKeeper*)((u8*)audioUser + 0x4);
    L59:;
        al::startSeByName(audioUser, *seName);
        mCoinCharger->start(trans, 0xA, false);
        return false;
    }
    isStocked = 0;
    return isStocked;
}
