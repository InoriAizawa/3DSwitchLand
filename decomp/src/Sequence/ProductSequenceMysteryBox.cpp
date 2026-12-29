#include "Sequence/ProductSequenceMysteryBox.hpp"

#include "Boss/PunpunStateBattleDamage.hpp"
#include "Item/ItemAppear.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/ProductSequenceNrvCourseSelect.hpp"
#include "Library/Nerve/ProductSequenceNrvGameOverRoom.hpp"
#include "Library/Nerve/ProductSequenceNrvSave.hpp"
#include "Library/Nerve/ProductSequenceNrvTitle.hpp"
#include "Player/PlayerDecorationCreate.hpp"
#include "Sequence/CourseSelectReturnType.hpp"
#include "Sequence/ProductSequence.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "Sequence/ProductStateCourseSelect.hpp"
#include "Sequence/ProductStateMysteryBox.hpp"
#include "Types.hpp"

void ProductSequence::exeMysteryBox()
{
    ProductSequenceNrvGameOverRoom* nextNerve;
    if (al::updateNerveState((al::IUseNerve*)this)) {
        s32 courseSerialIndex = mStartParam->calcSerialIndex();
        if (!mStateMysteryBox->isEndByGameOver() && !mStateMysteryBox->isEndByGameOverEnd()) {
            if (mStateMysteryBox->isEndByGameOverEnd()) {
                openNextRoad(courseSerialIndex);
                al::setNerve((al::LiveActor*)this, &sProductSequenceNrvSave);
                mNextNerve = &sProductSequenceNrvTitle;
                return;
            }
            bool v7 = mStateMysteryBox->isEndByMiss();
            ProductStateCourseSelect* stateCourseSelect = mStateCourseSelect;
            if (!v7) {
                stateCourseSelect->mReturnType = cCourseSelectReturnType_MysteryBoxClear;
                al::setNerve((al::LiveActor*)this, &sProductSequenceNrvCourseSelect);
                return;
            }
            stateCourseSelect->mReturnType = cCourseSelectReturnType_MysteryBoxMiss;
            al::setNerve((al::LiveActor*)this, &sProductSequenceNrvCourseSelect);
            return;
        }
        ProductStageStartParam* startParam = mStartParam;
        setMysteryBoxEmpty(courseSerialIndex, startParam->getWorldIndex());
        openNextRoad(courseSerialIndex);
        al::setNerve((al::LiveActor*)this, &sProductSequenceNrvSave);
        if (!mStateMysteryBox->isEndByGameOver()) {
            mNextNerve = &sProductSequenceNrvTitle;
        } else {
            ProductStageStartParam* startParam2 = mStartParam;
            if (startParam2->getWorldIndex() < 7) {
                nextNerve = &sProductSequenceNrvGameOverRoom;
            } else {
                nextNerve = (ProductSequenceNrvGameOverRoom*)&sProductSequenceNrvCourseSelect;
            }
            mNextNerve = nextNerve;
        }
    }
}
