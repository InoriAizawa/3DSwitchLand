#include "Scene/ActorFactoryCreateMiddle.hpp"

#include "Boss/BunbunMysteryBox.hpp"
#include "Enemy/BombHeiGenerator.hpp"
#include "Enemy/GororiGenerator.hpp"
#include "Enemy/KillerGenerator.hpp"
#include "Enemy/KuriboTailSearch.hpp"
#include "Enemy/PukupukuLoopRail.hpp"
#include "Enemy/TentenGenerator.hpp"
#include "Item/BoomerangFlower.hpp"
#include "Item/CoinGathering.hpp"
#include "Item/CoinGenerator.hpp"
#include "Item/CoinRedStarter.hpp"
#include "Item/KinokoOneUpFast.hpp"
#include "Item/KinokoPoisonFast.hpp"
#include "Item/KinokoSuperFast.hpp"
#include "Item/SuperLeafSpecial.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "MapObj/BeatBlockHolder.hpp"
#include "MapObj/BlockBrickItem.hpp"
#include "MapObj/BlockNoteSuper.hpp"
#include "MapObj/BlockQuestionLong.hpp"
#include "MapObj/BlockRailCurve.hpp"
#include "MapObj/BlockRailStraight.hpp"
#include "MapObj/BlockTransparent.hpp"
#include "MapObj/BoneRollerCoaster.hpp"
#include "MapObj/CandlestandFire.hpp"
#include "MapObj/ClockMapParts.hpp"
#include "MapObj/CollapseMapParts.hpp"
#include "MapObj/CourseSelectObj.hpp"
#include "MapObj/EffectObjReEmit.hpp"
#include "MapObj/EffectObjSensor.hpp"
#include "MapObj/EffectObjStream.hpp"
#include "MapObj/EffectObjSwitch.hpp"
#include "MapObj/FloaterMapParts.hpp"
#include "MapObj/FrameOutChecker.hpp"
#include "MapObj/GeneratorBoxHop.hpp"
#include "MapObj/GeneratorEnemy.hpp"
#include "MapObj/GoAndReturnParts.hpp"
#include "MapObj/JumpFlipBoard.hpp"
#include "MapObj/KeyMoveMapParts.hpp"
#include "MapObj/KickStoneStrong.hpp"
#include "MapObj/KoopaDoorLast.hpp"
#include "MapObj/LiftGeyserStep.hpp"
#include "MapObj/NeedleBarCore.hpp"
#include "MapObj/NoteObjGenerator.hpp"
#include "MapObj/PropellerBlock.hpp"
#include "MapObj/RailDotDrawer.hpp"
#include "MapObj/RailMoveMapParts.hpp"
#include "MapObj/RotateMapParts.hpp"
#include "MapObj/SeesawMapParts.hpp"
#include "MapObj/SlideMapParts.hpp"
#include "MapObj/StreetPassObj.hpp"
#include "MapObj/SwingMapParts.hpp"
#include "MapObj/TelescopeTarget.hpp"
#include "MapObj/TrampleSwitch.hpp"
#include "MapObj/TransparentWallTypes.hpp"
#include "MapObj/TrickHintPanelTypes.hpp"
#include "MapObj/WarpAreaPoint.hpp"
#include "MapObj/WaterFlowCube.hpp"
#include "MapObj/WheelMapParts.hpp"
#include "MapObj/WobbleMapParts.hpp"
#include "Npc/PeachForTitle.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"

al::LiveActor* rp::createClockMapParts(const char* name)
{
    return new ClockMapParts(name);
}

al::LiveActor* rp::createCoinGathering(const char* name)
{
    return (al::LiveActor*)new CoinGathering(name);
}

al::LiveActor* rp::createCoinGenerator(const char* name)
{
    return new CoinGenerator(name);
}

al::LiveActor* rp::createJumpFlipBoard(const char* name)
{
    return new JumpFlipBoard(name);
}

al::LiveActor* rp::createKoopaDoorLast(const char* name)
{
    return new KoopaDoorLast(name);
}

al::LiveActor* rp::createNeedleBarCore(const char* name)
{
    return new NeedleBarCore(name);
}

al::LiveActor* rp::createPeachForTitle(const char* name)
{
    return new PeachForTitle(name);
}

al::LiveActor* rp::createRailDotDrawer(const char* name)
{
    return new RailDotDrawer(name);
}

al::LiveActor* rp::createSlideMapParts(const char* name)
{
    return new SlideMapParts(name);
}

al::LiveActor* rp::createStreetPassObj(const char* name)
{
    return new StreetPassObj(name);
}

al::LiveActor* rp::createSwingMapParts(const char* name)
{
    return new SwingMapParts(name);
}

al::LiveActor* rp::createTrampleSwitch(const char* name)
{
    return new TrampleSwitch(name);
}

al::LiveActor* rp::createWarpAreaPoint(const char* name)
{
    return new WarpAreaPoint(name);
}

al::LiveActor* rp::createWaterFlowCube(const char* name)
{
    return new WaterFlowCube(name);
}

al::LiveActor* rp::createWheelMapParts(const char* name)
{
    return new WheelMapParts(name);
}

al::LiveActor* rp::createBlockBrickItem(const char* name)
{
    return new BlockBrickItem(name);
}

al::LiveActor* rp::createBlockNoteSuper(const char* name)
{
    return new BlockNoteSuper(name);
}

al::LiveActor* rp::createBlockRailCurve(const char* name)
{
    return (al::LiveActor*)new BlockRailCurve(name);
}

al::LiveActor* rp::createCoinRedStarter(const char* name)
{
    return new CoinRedStarter(name);
}

al::LiveActor* rp::createGeneratorEnemy(const char* name)
{
    return new GeneratorEnemy(name);
}

al::LiveActor* rp::createLiftGeyserStep(const char* name)
{
    return new LiftGeyserStep(name);
}

al::LiveActor* rp::createPropellerBlock(const char* name)
{
    return new PropellerBlock(name);
}

al::LiveActor* rp::createRotateMapParts(const char* name)
{
    return new RotateMapParts(name);
}

al::LiveActor* rp::createSeesawMapParts(const char* name)
{
    return new SeesawMapParts(name);
}

al::LiveActor* rp::createTrickHintPanel(const char* name)
{
    return new TrickHintPanel(name);
}

al::LiveActor* rp::createWobbleMapParts(const char* name)
{
    return new WobbleMapParts(name);
}

al::LiveActor* rp::createBeatBlockHolder(const char* name)
{
    return new BeatBlockHolder(name);
}

al::LiveActor* rp::createBoomerangFlower(const char* name)
{
    return new BoomerangFlower(name);
}

al::LiveActor* rp::createCandlestandFire(const char* name)
{
    return new CandlestandFire(name);
}

al::LiveActor* rp::createCourseSelectObj(const char* name)
{
    return new CourseSelectObj(name);
}

al::LiveActor* rp::createEffectObjReEmit(const char* name)
{
    return new EffectObjReEmit(name);
}

al::LiveActor* rp::createEffectObjSensor(const char* name)
{
    return new EffectObjSensor(name);
}

al::LiveActor* rp::createEffectObjStream(const char* name)
{
    return new EffectObjStream(name);
}

al::LiveActor* rp::createEffectObjSwitch(const char* name)
{
    return new EffectObjSwitch(name);
}

al::LiveActor* rp::createFloaterMapParts(const char* name)
{
    return new FloaterMapParts(name);
}

al::LiveActor* rp::createFrameOutChecker(const char* name)
{
    return new FrameOutChecker(name);
}

al::LiveActor* rp::createGeneratorBoxHop(const char* name)
{
    return new GeneratorBoxHop(name);
}

al::LiveActor* rp::createGororiGenerator(const char* name)
{
    return new GororiGenerator(name);
}

al::LiveActor* rp::createKeyMoveMapParts(const char* name)
{
    return new KeyMoveMapParts(name);
}

al::LiveActor* rp::createKickStoneStrong(const char* name)
{
    return (al::LiveActor*)new KickStoneStrong(name);
}

al::LiveActor* rp::createKillerGenerator(const char* name)
{
    return new KillerGenerator(name);
}

al::LiveActor* rp::createKinokoOneUpFast(const char* name)
{
    return new KinokoOneUpFast(name);
}

al::LiveActor* rp::createKinokoSuperFast(const char* name)
{
    return new KinokoSuperFast(name);
}

al::LiveActor* rp::createTelescopeTarget(const char* name)
{
    return new TelescopeTarget(name);
}

al::LiveActor* rp::createTentenGenerator(const char* name)
{
    return new TentenGenerator(name);
}

al::LiveActor* rp::createTransparentWall(const char* name)
{
    return new TransparentWall(name);
}

al::LiveActor* rp::createBlockTransparent(const char* name)
{
    return new BlockTransparent(name);
}

al::LiveActor* rp::createBombHeiGenerator(const char* name)
{
    return new BombHeiGenerator(name);
}

al::LiveActor* rp::createBunbunMysteryBox(const char* name)
{
    return new BunbunMysteryBox(name);
}

al::LiveActor* rp::createCollapseMapParts(const char* name)
{
    return new CollapseMapParts(name);
}

al::LiveActor* rp::createGoAndReturnParts(const char* name)
{
    return new GoAndReturnParts(name);
}

al::LiveActor* rp::createKinokoPoisonFast(const char* name)
{
    return new KinokoPoisonFast(name);
}

al::LiveActor* rp::createKuriboTailSearch(const char* name)
{
    return new KuriboTailSearch(name);
}

al::LiveActor* rp::createNoteObjGenerator(const char* name)
{
    return new NoteObjGenerator(name);
}

al::LiveActor* rp::createPukupukuLoopRail(const char* name)
{
    return new PukupukuLoopRail(name);
}

al::LiveActor* rp::createRailMoveMapParts(const char* name)
{
    return new RailMoveMapParts(name);
}

al::LiveActor* rp::createSuperLeafSpecial(const char* name)
{
    return new SuperLeafSpecial(name);
}

al::LiveActor* rp::createBlockQuestionLong(const char* name)
{
    return new BlockQuestionLong(name);
}

al::LiveActor* rp::createBlockRailStraight(const char* name)
{
    return (al::LiveActor*)new BlockRailStraight(name);
}

al::LiveActor* rp::createBoneRollerCoaster(const char* name)
{
    return new BoneRollerCoaster(name);
}
