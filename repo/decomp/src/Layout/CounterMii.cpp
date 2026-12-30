#include "Layout/CounterMii.hpp"

#include "Layout/ButtonBack.hpp"
#include "Library/Cfl/MiiTexture.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/CounterMiiNrvWait.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Types.hpp"

CounterMii::CounterMii(al::LayoutInitInfo* info, MysteryBoxData* box, s32 starNum, bool isAssistBlockUnused)
    : al::LayoutActor("\203\176\203\130\203\145\203\212\201\133\203\173\203\142\203\116\203\130\202\154\202\211\202\211\217\356\225\361\225\134\216\246" /* ミステリーボックスＭｉｉ情報表示 */)
{
    mBox = box;
    mStarNum = starNum;
    mIsAssistBlockUnused = isAssistBlockUnused;
    al::initLayoutActor(this, *info, "CounterMii", NULL);
    MiiTextureHolder* textureHolder = NULL;
    if (getMiiSystem()) {
        al::MiiSystem* miiSystem = getMiiSystem();
        if (miiSystem->mTextureHolder) {
            if (getMiiSystem()) {
                al::MiiSystem* miiSystem2 = getMiiSystem();
                textureHolder = miiSystem2->mTextureHolder;
            }
            textureHolder->add(&box->mMii, 64, 64, 2, (s32)(s32)0xFF00FF00);
        }
    }
    initNerve(&sCounterMiiNrvWait, 0);
    al::LayoutActor::appear();
}
