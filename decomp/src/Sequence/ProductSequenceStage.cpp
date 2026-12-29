#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductSequenceNrvCourseSelect.hpp"
#include "Library/Nerve/ProductSequenceNrvEnding.hpp"
#include "Library/Nerve/ProductSequenceNrvLoadPlayer.hpp"
#include "Library/Nerve/ProductSequenceNrvSave.hpp"
#include "Library/Nerve/ProductSequenceNrvTitle.hpp"
#include "Player/PlayerDecorationCreate.hpp"
#include "Sequence/CourseSelectReturnType.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductSequenceMysteryBox.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateCourseSelect.hpp"
#include "Sequence/ProductStateStage.hpp"
#include "Types.hpp"

void ProductSequence::exeStage()
{
    ProductSequenceNrvTitle* productSequenceNrvTitle;
    if (!al::updateNerveState((al::IUseNerve*)this)) return;
    mNextNerve = NULL;
    if (!mStateStage->isEndByClear()) {
        if (!mStateStage->isEndByWorldWarp()) {
            if (!mStateStage->isEndByGameOver()) {
                if (!mStateStage->isEndByGameOverEnd()) {
                    if (mStateStage->isEndByGoBackCourseSelect()) goto L56;
                    if (!mStateStage->isEndByGoBackTitle()) {
                        if (!mStateStage->isEndByLastClear()) goto L56;
                        al::setNerve((al::LiveActor*)this, &sProductSequenceNrvEnding);
                        return;
                    }
                    if (!rp::isPlayerCharacterLuigi()) {
                        al::setNerve((al::LiveActor*)this, &sProductSequenceNrvTitle);
                        return;
                    }
                    al::setNerve((al::LiveActor*)this, &sProductSequenceNrvLoadPlayer);
                    return;
                }
                productSequenceNrvTitle = &sProductSequenceNrvTitle;
            } else {
                ProductStageStartParam* startParam = mStartParam;
                if (startParam->getWorldIndex() < 7) {
                    productSequenceNrvTitle = (ProductSequenceNrvTitle*)&sProductSequenceNrvGameOverRoom;
                } else {
                    productSequenceNrvTitle = (ProductSequenceNrvTitle*)&sProductSequenceNrvCourseSelect;
                }
            }
            mNextNerve = productSequenceNrvTitle;
            al::setNerve((al::LiveActor*)this, &sProductSequenceNrvSave);
            return;
        }
        mStateCourseSelect->mReturnType = cCourseSelectReturnType_DokanAppear;
    } else {
        mStateCourseSelect->mReturnType = cCourseSelectReturnType_StageClear;
        mStateCourseSelect->addPlayerLeft(mStateStage->mTimeLeft);
        ProductStateStage* stateStage = mStateStage;
        mStateCourseSelect->setClearTime(stateStage->mClearTime, stateStage->mIsBestTime);
    }
L56:;
    al::setNerve((al::LiveActor*)this, &sProductSequenceNrvCourseSelect);
}
