#include "Layout/CourseSelectBGExeWait.hpp"

#include "Layout/CounterWorld.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectBG.hpp"
#include "Layout/PaneMiiPicture.hpp"
#include "Layout/StaffRollLayoutHolder.hpp"
#include "Library/Cfl/CflShape.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Message/MessageSystemLayoutMessage.hpp"
#include "Library/Nerve/NerveFirstStep.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nw/Material.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/TexMap.hpp"
#include "Raw.hpp"
#include "Scene/PhotoAlbumScene.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

// The best time and the time to beat take turns every 62 steps.
void CourseSelectBG::exeWait()
{
    u16 bestTime;
    s32 rivalMiiTexture;
    s32 v15;
    u16 rivalTime;
    bool isWait = al::isNerve((al::LiveActor*)this, &sCourseSelectBGNrvWait);
    if (!isWait) {
        s32 isRefresh = 0;
        s32 isExistRivalTime = mRivalTime != 0 ? 1 : 0;
        bool v5 = al::isFirstStep(this);
        if (v5) {
            al::showPane(this, "BestTime");
            isRefresh = 1;
            unk2D = 1;
        }
        s32 step = al::getNerveStep(this);
        s32 v11 = (s32)((join(0, step) + (s64)(s32)(s32)0x84210843 * step) >> 32);
        s32 cycleIndex = (v11 >> 5) - (v11 >> 0x1F);
        s32 v13 = (s32)((join(0, step) + (s64)(s32)(s32)0x84210843 * step) >> 32);
        s32 v14 = (v13 >> 5) - (v13 >> 0x1F);
        v15 = step + (v14 - (v14 << 5) << 1);
        if (isExistRivalTime == 0) {
            if (cycleIndex == 0) goto L41;
        } else {
            if (cycleIndex == 0) goto L41;
            if (v15 < 2) {
                al::hidePane(this, "BestTime");
                return;
            }
        }
        if (v15 == 2) {
            al::showPane(this, "BestTime");
            if (unk2D == 0) {
                if (mBestTime == 0) goto L6F;
                unk2D = 1;
                goto L43;
            }
            if (mRivalTime == 0) goto L46;
            unk2D = 0;
            goto L43;
        }
    L41:;
        if (isRefresh == 0) return;
    L43:;
        if (unk2D != 0) goto L46;
    L6F:;
        bestTime = mBestTime;
        al::startPaneGroupAnim(this, "BestTime", bestTime != 0 && bestTime <= mRivalTime ? "Loser" : "Winner", 0);
        rp::setPaneSystemMessage(this, "TxtTime", al::getLayoutMessage("CourseSelectBG"), "CourseSelectBG_RivalTime");
        rp::setPaneCounterTime(this, "TxtTimeCounter", mRivalTime);
        rivalMiiTexture = mRivalMiiTexture;
        if (rivalMiiTexture == 0) goto L9A;
        goto L8A;
    L46:;
        rivalTime = mRivalTime;
        al::startPaneGroupAnim(this, "BestTime", rivalTime == 0 || mBestTime <= rivalTime ? "Winner" : "Loser", 0);
        rp::setPaneSystemMessage(this, "TxtTime", al::getLayoutMessage("CourseSelectBG"), "CourseSelectBG_BestTime");
        rp::setPaneCounterTime(this, "TxtTimeCounter", mBestTime);
        rivalMiiTexture = mMiiTexture;
        if (rivalMiiTexture != 0) goto L8A;
    L9A:;
        rivalMiiTexture = mDefaultMiiTexture;
    L8A:;
        al::setPaneTexture(this, "PicMii", rivalMiiTexture);
        al::setPaneTexture(this, "ShaMii", rivalMiiTexture);
        return;
    }
    v15 = al::isFirstStep(this);
    if (v15 != 0) {
        al::hidePane(this, "BestTime");
        mBestTime = 0;
        mRivalTime = 0;
    }
}

void al::setPaneTexture(al::LayoutActor* layout, const sead::SafeString& paneName, s32 texture)
{
    if (texture == 0) return;
    nw::lyt::Pane* pane = al::getPane(layout, paneName.cstr());
    nw::lyt::Material* material = pane->getMaterial(0);
    if (material && (material->mMemoryCount & 3) != 0) {
        nw::lyt::Material* material7 = material;
        nw::lyt::TexMap* texMaps = material->mTexMaps;
        f32 x5 = field<f32>(texMaps, 0x8);
        f32 x6 = field<f32>(texMaps, 0xC);
        f32 flags = flt(texMaps->mFlags);
        f32 textureParam = flt(texMaps->mTextureParam);
        f32 textureSize = flt(texMaps->mTextureSize);
        f32 hardwareFormat = flt(texMaps->mHardwareFormat);
        nw::lyt::TexMap* texMaps2 = material7->mTexMaps;
        (f32&)texMaps2->mTextureObject = flt(texMaps->mTextureObject);
        texMaps2->mPhysicalAddress = texture;
        field<f32>(texMaps2, 0x8) = x5;
        field<f32>(texMaps2, 0xC) = x6;
        (f32&)texMaps2->mFlags = flags;
        (f32&)texMaps2->mTextureParam = textureParam;
        (f32&)texMaps2->mTextureSize = textureSize;
        (f32&)texMaps2->mHardwareFormat = hardwareFormat;
        material = (nw::lyt::Material*)(material7->mFlags & 0xFB);
        material7->mFlags = (s32)material;
    }
}

void rp::setPaneCounterTime(al::LayoutActor* layout, const char* paneName, s32 time)
{
    if (time >= 0x3E7) time = 0x3E7;
    sead::WFormatFixedSafeString<5> wFormatFixedSafeString(L"%3d", time);
    al::setPaneString(layout, sead::SafeString(paneName), wFormatFixedSafeString.cstr(), 0);
}

void CourseSelectBGNrvWait::execute(al::NerveKeeper* a1)
{
    ((CourseSelectBG*)a1->mHost)->exeWait();
}
