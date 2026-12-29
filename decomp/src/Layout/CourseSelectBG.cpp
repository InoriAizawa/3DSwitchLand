#include "Layout/CourseSelectBGParts.hpp"

#include "Item/ItemAppear.hpp"
#include "Layout/ButtonBack.hpp"
#include "Layout/CounterWorld.hpp"
#include "Layout/CourseList.hpp"
#include "Layout/CourseSelectBG.hpp"
#include "Layout/CourseSelectBGExeWait.hpp"
#include "Library/Cfl/MiiTexture.hpp"
#include "Library/Cfl/StoreData.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/Nerve/CourseSelectBGNrvAppear.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Library/Nerve/WalkerStateWanderNrvWait.hpp"
#include "Library/Nn/GxLowCommand.hpp"
#include "Library/Nn/JpegMpoEncoder.hpp"
#include "Library/Nw/Material.hpp"
#include "Library/Nw/Pane.hpp"
#include "Library/Nw/TexMap.hpp"
#include "Raw.hpp"
#include "Save/CurrentFileMii.hpp"
#include "Save/GameDataFileReset.hpp"
#include "Save/GameDataFileStarNum.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Sequence/ProductStageStartParam.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersItemStateOnGround.hpp"
#include "Types.hpp"

extern s32 data_003B7C4C[];

void CourseSelectBG::kill()
{
    al::LayoutActor::kill();
}

void CourseSelectBG::appear()
{
    s32 checkedCourseId[2];
    s32 courseId[2];
    s32 firstCourseId[2];
    al::LayoutActor::appear();
    al::setNerve((al::LiveActor*)this, &sCourseSelectBGNrvAppear);
    cfl::StoreData* storeData = getCurrentFileMii();
    al::MiiSystem* textureHolder = getMiiSystem();
    if (textureHolder) {
        al::MiiSystem* miiSystem = getMiiSystem();
        textureHolder = (al::MiiSystem*)miiSystem->mTextureHolder;
    }
    void* texture = ((MiiTextureHolder*)textureHolder)->findTexture(storeData, mMiiColor);
    mMiiTexture = (s32)texture;
    if (texture) mMiiTexture = nngxGetPhysicalAddr(texture);
    ProductStageStartParam* startParam = mStartParam;
    s32 world = startParam->getWorldIndex();
    s32 courseNum = mStartParam->getCourseNum(world);
    if (courseNum >= 8) courseNum = 8;
    s32 pointNum = courseNum;
    s32 firstSerialIndex = mStartParam->calcSerialIndex(world, 0);
    field<s32>(firstCourseId, 0x0) = world;
    field<s32>(firstCourseId, 0x4) = 0;
    ((CourseId*)firstCourseId)->isSpecialWorld();
    for (s32 i = 0; i < pointNum; i++) {
        new (courseId) CourseId(i + firstSerialIndex);
        new (checkedCourseId) CourseId(i + firstSerialIndex);
        if (isCourseReachable(i + firstSerialIndex) || ((CourseId*)checkedCourseId)->isKoopaCourse() || ((CourseId*)checkedCourseId)->isKinopioHouse()) {
            sead::FormatFixedSafeString<32> paneName("TxtPoint%d", i + 1);
            setPointText(paneName.cstr(), *(CourseId*)courseId);
        }
    }
    if (world >= 8) world--;
    al::startFreezePaneGroupAnim(this, "Map", "WorldColore", 0, (f32)world);
}

CourseSelectBG::CourseSelectBG(al::LayoutInitInfo* info, ProductStageStartParam* startParam)
    : al::LayoutActor("\203\122\201\133\203\130\221\111\221\360:\224\167\214\151" /* コース選択:背景 */)
{
    cfl::StoreData storeData;
    s32 courseId[2];
    MiiTextureHolder* textureHolder2;
    MiiTextureHolder* textureHolder;
    mCourseIndex = -1;
    mBestTime = 0;
    mRivalTime = 0;
    initNerve(&sCourseSelectBGNrvAppear, 0);
    al::initLayoutActor(this, *info, "CourseSelectBG", NULL);
    al::initLayoutAudioKeeper(this, "CourseSelectBG", 4);
    mStartParam = startParam;
    al::createPaneGroup(this, "Map", 1);
    al::createPaneGroup(this, "BestTime", 1);
    ProductStageStartParam* startParam2 = mStartParam;
    s32 world = startParam2->getWorldIndex();
    s32 courseNum = mStartParam->getCourseNum(world);
    if (courseNum >= 8) courseNum = 8;
    s32 pointNum = courseNum;
    s32 firstSerialIndex = mStartParam->calcSerialIndex(world, 0);
    if (world >= 8) world--;
    mMiiColor = data_003B7C4C[world];
    mDefaultMiiTexture = al::getPaneTexture(this, "PicMii");
    if (getMiiSystem()) {
        al::MiiSystem* miiSystem = getMiiSystem();
        if (miiSystem->mTextureHolder) {
            if (isMiiFilled(getCurrentFileMii())) {
                cfl::StoreData* storeData2 = getCurrentFileMii();
                if (!getMiiSystem()) {
                    textureHolder = NULL;
                } else {
                    al::MiiSystem* miiSystem2 = getMiiSystem();
                    textureHolder = miiSystem2->mTextureHolder;
                }
                textureHolder->add(storeData2, 64, 64, 2, mMiiColor);
            }
            for (s32 i = 0; i < pointNum; i++) {
                s32 serialIndex = i + firstSerialIndex;
                new (courseId) CourseId(serialIndex);
                if (((CourseId*)courseId)->isStage() && rp::tryGetOtherBestTime(serialIndex, NULL, &storeData) && isMiiFilled(&storeData)) {
                    if (!getMiiSystem()) {
                        textureHolder2 = NULL;
                    } else {
                        al::MiiSystem* miiSystem3 = getMiiSystem();
                        textureHolder2 = miiSystem3->mTextureHolder;
                    }
                    textureHolder2->add(&storeData, 64, 64, 2, mMiiColor);
                }
            }
        }
    }
}

s32 CourseId::getIconCharacter()
{
    s32 iconCharacter;
    if (isKoopaCastle()) {
        iconCharacter = 0x3C;
    } else if (isKoopaFortress()) {
        iconCharacter = 0x7D;
    } else if (isKoopaBattleShip()) {
        iconCharacter = 0x7B;
    } else if (isChampionship()) {
        iconCharacter = 0x25;
    } else if (isKinopioHousePresent()) {
        iconCharacter = 0x3E;
    } else if (isKinopioHouseAlbum()) {
        iconCharacter = 0x5B;
    } else if (isMysteryBox()) {
        iconCharacter = 0x7C;
    } else if (isDokan()) {
        iconCharacter = 0x3D;
    } else if (isDokanClosed()) {
        iconCharacter = 0x5D;
    } else {
        iconCharacter = isEmpty();
        if (iconCharacter != 0) iconCharacter = 32;
    }
    return iconCharacter;
}

s32 al::getPaneTexture(al::LayoutActor* layout, const sead::SafeString& paneName)
{
    nw::lyt::Pane* pane = al::getPane(layout, paneName.cstr());
    nw::lyt::Material* material = pane->getMaterial(0);
    if (!material || (material->mMemoryCount & 3) == 0) return 0;
    return material->mTexMaps->mPhysicalAddress;
}

void CourseSelectBG::setPointText(const char* paneName, const CourseId& courseId)
{
    const char16* text;
    if (!((CourseId&)courseId).isNormal()) {
        sead::WFormatFixedSafeString<16> buffer(L"%c", ((CourseId&)courseId).getIconCharacter());
        text = buffer.cstr();
    } else {
        sead::WFormatFixedSafeString<16> buffer2(L"%d", ((CourseId&)courseId).getCourseNumber());
        text = buffer2.cstr();
    }
    al::setPaneString(this, sead::SafeString(paneName), text, 0);
}

void CourseSelectBGNrvAppear::execute(al::NerveKeeper* a1)
{
    al::setNerve((al::LiveActor*)(CourseSelectBG*)a1->mHost, &sCourseSelectBGNrvWait);
}
