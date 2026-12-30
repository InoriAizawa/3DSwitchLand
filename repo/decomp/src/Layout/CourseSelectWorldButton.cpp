#include "Layout/CourseSelectWorldButtonParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/ButtonGroup.hpp"
#include "Layout/ButtonGroupCreate.hpp"
#include "Layout/ButtonGroupUtil.hpp"
#include "Layout/CourseSelectWorldButton.hpp"
#include "Layout/DualWipe.hpp"
#include "Layout/FileInfo.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/LayoutPaneGroupAnimEnd.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "Library/Nerve/CourseSelectWorldButtonNrvAppear.hpp"
#include "Library/Nerve/CourseSelectWorldButtonNrvWait.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "MapObj/IUseAudioKeeper.hpp"
#include "Raw.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Scene/SceneUtil.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersStaffRollLayoutHolder.hpp"
#include "Types.hpp"

extern const char* data_003F18CC;

void CourseSelectWorldButton::kill()
{
    mButtonGroup->reset();
    al::LayoutActor::kill();
}

void CourseSelectWorldButton::appear()
{
    mButtonGroup->startFromFirst();
    mDecidedWorld = -1;
    al::LayoutActor::appear();
    al::startPaneGroupAnim(this, "InOut", "Appear", 0);
    al::setNerve((al::LiveActor*)this, &sCourseSelectWorldButtonNrvAppear);
}

CourseSelectWorldButton::CourseSelectWorldButton(const al::LayoutInitInfo& info, bool isSpecial)
    : al::LayoutActor("\203\122\201\133\203\130\221\111\221\360:\203\217\201\133\203\213\203\150\221\111\221\360\203\173\203\136\203\223" /* コース選択:ワールド選択ボタン */)
{
    mDecidedWorld = -1;
    unk3C = 0;
    initNerve(&sCourseSelectWorldButtonNrvAppear, 0);
    al::findOrCreateResource("LayoutData/CourseSelectWorldSP");
    al::findOrCreateResource("LayoutData/CourseSelectWorld");
    if (!isSpecial) {
        al::initLayoutActor(this, info, "CourseSelectWorld", NULL);
    } else {
        al::initLayoutActor(this, info, "CourseSelectWorldSP", NULL);
    }
    al::createPaneGroup(this, "InOut", 1);
    mButtonGroup = rp::createButtonGroup((al::LayoutInitInfo*)&info);
    for (s32 i = 0; i < 8; i++) {
        const char* paneName = (const char*)((s32*)&data_003F18CC)[i];
        rp::addButton(mButtonGroup, this, paneName, paneName, i, "CourseSelectWorldButton");
        sead::FormatFixedSafeString<32> medalPaneName("PicMedalW%d", i + 1);
        al::hidePane(this, medalPaneName.cstr());
    }
}

void CourseSelectWorldButtonNrvWait::execute(al::NerveKeeper* a1)
{
    s32 courseId[2];
    CourseSelectWorldButton* host = (CourseSelectWorldButton*)a1->mHost;
    rp::updateButtonGroup(host->mButtonGroup);
    al::isFirstStep(host);
    for (s32 i = 0; i < 8; i++) {
        bool isDecided = rp::isButtonDecided(host->mButtonGroup, i);
        if (isDecided) {
            field<s32>(courseId, 0x0) = host->mWorldIndex;
            field<s32>(courseId, 0x4) = 0;
            s32 isSpecialWorld = ((CourseId*)courseId)->isSpecialWorld();
            al::startSeByName(&((al::IUseAudioKeeper&)*host), "SeSyCourseWorldJumpButton");
            rp::stopBgm(0x14);
            host->mDecidedWorld = (isSpecialWorld != 0 ? 9 : 0) + i;
            sead::FormatFixedSafeString<16> string("W%d", ((CourseId*)courseId)->getWorldNumber());
            al::startPaneGroupAnim(host, string.cstr(), "Wait", 0);
        }
    }
}

void CourseSelectWorldButtonNrvAppear::execute(al::NerveKeeper* a1)
{
    CourseSelectWorldButton* host = (CourseSelectWorldButton*)a1->mHost;
    if (!al::isPaneGroupAnimEnd(host, "InOut", 0)) return;
    al::setNerve((al::LiveActor*)host, &sCourseSelectWorldButtonNrvWait);
}
