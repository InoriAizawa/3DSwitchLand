#include "Scene/ActorFactoryCreateLong.hpp"

#include "Boss/Bunbun.hpp"
#include "Boss/BunbunAndPunpunTagObj.hpp"
#include "Boss/Koopa.hpp"
#include "Boss/KoopaFireGenerator.hpp"
#include "Boss/Punpun.hpp"
#include "Effect/EffectObjFollowCamera.hpp"
#include "Effect/EffectObjLiftLiner.hpp"
#include "Enemy/BlockDragon.hpp"
#include "Enemy/BombHeiTailGenerator.hpp"
#include "Enemy/Bubble.hpp"
#include "Enemy/Bug.hpp"
#include "Enemy/ChorobonGenerator.hpp"
#include "Enemy/Dossun.hpp"
#include "Enemy/FugumannenGenerator.hpp"
#include "Enemy/Gesso.hpp"
#include "Enemy/Gorori.hpp"
#include "Enemy/Hoppun.hpp"
#include "Enemy/Indy.hpp"
#include "Enemy/Kameck.hpp"
#include "Enemy/Karon.hpp"
#include "Enemy/Killer.hpp"
#include "Enemy/Kuribo.hpp"
#include "Enemy/Poo.hpp"
#include "Enemy/PukupukuGenerator.hpp"
#include "Enemy/Teresa.hpp"
#include "Item/Coin.hpp"
#include "Item/CoinRailGenerator.hpp"
#include "Item/CoinRailMoveGenerator.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "MapObj/AquariumSwimDebrisTypes.hpp"
#include "MapObj/AttackRevolvingPanel.hpp"
#include "MapObj/Bird.hpp"
#include "MapObj/BlockQuestionFlying.hpp"
#include "MapObj/BlockRailHolder.hpp"
#include "MapObj/BlockRailTerminater.hpp"
#include "MapObj/BridgePukupukuBreakBridge.hpp"
#include "MapObj/Burner.hpp"
#include "MapObj/CandlestandObserver.hpp"
#include "MapObj/CollapseBreakMapParts.hpp"
#include "MapObj/Dokan.hpp"
#include "MapObj/EntranceCameraObj.hpp"
#include "MapObj/GeneratorBoxHopChild.hpp"
#include "MapObj/Grass.hpp"
#include "MapObj/GroundRiserAttachment.hpp"
#include "MapObj/KeyMoveAndFallParts.hpp"
#include "MapObj/KoopaCollapseStep.hpp"
#include "MapObj/PatanBoardStarter.hpp"
#include "MapObj/Picket.hpp"
#include "MapObj/Plant.hpp"
#include "MapObj/Pole.hpp"
#include "MapObj/PunpunStageDamageFire.hpp"
#include "MapObj/RollingReflectMapParts.hpp"
#include "MapObj/RollingShakeMapParts.hpp"
#include "MapObj/Rope.hpp"
#include "MapObj/SkyTypes.hpp"
#include "MapObj/SwingNeedleRoller.hpp"
#include "MapObj/SwitchRotateMapParts.hpp"
#include "MapObj/SwitchSlideMapParts.hpp"
#include "MapObj/TreeA.hpp"
#include "MapObj/VisibleSwitchMapParts.hpp"
#include "Npc/Luigi.hpp"
#include "Npc/Peach.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"

al::LiveActor* rp::createChorobonGenerator(const char* name)
{
    return new ChorobonGenerator(name);
}

al::LiveActor* rp::createCoinRailGenerator(const char* name)
{
    return new CoinRailGenerator(name);
}

al::LiveActor* rp::createEntranceCameraObj(const char* name)
{
    return new EntranceCameraObj(name);
}

al::LiveActor* rp::createKoopaCollapseStep(const char* name)
{
    return new KoopaCollapseStep(name);
}

al::LiveActor* rp::createPatanBoardStarter(const char* name)
{
    return new PatanBoardStarter(name);
}

al::LiveActor* rp::createPukupukuGenerator(const char* name)
{
    return new PukupukuGenerator(name);
}

al::LiveActor* rp::createSwingNeedleRoller(const char* name)
{
    return new SwingNeedleRoller(name);
}

al::LiveActor* rp::createAquariumSwimDebris(const char* name)
{
    return new AquariumSwimDebris(name);
}

al::LiveActor* rp::createEffectObjLiftLiner(const char* name)
{
    return new EffectObjLiftLiner(name);
}

al::LiveActor* rp::createKoopaFireGenerator(const char* name)
{
    return new KoopaFireGenerator(name);
}

al::LiveActor* rp::createBlockQuestionFlying(const char* name)
{
    return new BlockQuestionFlying(name);
}

al::LiveActor* rp::createBlockRailTerminater(const char* name)
{
    return (al::LiveActor*)new BlockRailTerminater(name);
}

al::LiveActor* rp::createCandlestandObserver(const char* name)
{
    return new CandlestandObserver(name);
}

al::LiveActor* rp::createFugumannenGenerator(const char* name)
{
    return new FugumannenGenerator(name);
}

al::LiveActor* rp::createKeyMoveAndFallParts(const char* name)
{
    return new KeyMoveAndFallParts(name);
}

al::LiveActor* rp::createSwitchSlideMapParts(const char* name)
{
    return new SwitchSlideMapParts(name);
}

al::LiveActor* rp::createAttackRevolvingPanel(const char* name)
{
    return new AttackRevolvingPanel(name);
}

al::LiveActor* rp::createBlockDragon(const char* name)
{
    return new BlockDragon(name);
}

al::LiveActor* rp::createBombHeiTailGenerator(const char* name)
{
    return new BombHeiTailGenerator(name);
}

al::LiveActor* rp::createGeneratorBoxHopChild(const char* name)
{
    return new GeneratorBoxHopChild(name);
}

al::LiveActor* rp::createRollingShakeMapParts(const char* name)
{
    return new RollingShakeMapParts(name);
}

al::LiveActor* rp::createSwitchRotateMapParts(const char* name)
{
    return new SwitchRotateMapParts(name);
}

al::LiveActor* rp::createBunbunAndPunpunTagObj(const char* name)
{
    return new BunbunAndPunpunTagObj(name);
}

al::LiveActor* rp::createCoinRailMoveGenerator(const char* name)
{
    return new CoinRailMoveGenerator(name);
}

al::LiveActor* rp::createCollapseBreakMapParts(const char* name)
{
    return new CollapseBreakMapParts(name);
}

al::LiveActor* rp::createEffectObjFollowCamera(const char* name)
{
    return new EffectObjFollowCamera(name);
}

al::LiveActor* rp::createGroundRiserAttachment(const char* name)
{
    return new GroundRiserAttachment(name);
}

al::LiveActor* rp::createPunpunStageDamageFire(const char* name)
{
    return new PunpunStageDamageFire(name);
}

al::LiveActor* rp::createVisibleSwitchMapParts(const char* name)
{
    return new VisibleSwitchMapParts(name);
}

al::LiveActor* rp::createRollingReflectMapParts(const char* name)
{
    return new RollingReflectMapParts(name);
}

al::LiveActor* rp::createBridgePukupukuBreakBridge(const char* name)
{
    return new BridgePukupukuBreakBridge(name);
}

al::LiveActor* rp::createBug(const char* name)
{
    return new Bug(name);
}

al::LiveActor* rp::createPoo(const char* name)
{
    return new Poo(name);
}

al::LiveActor* al::createSky(const char* name)
{
    return (al::LiveActor*)new al::Sky(name);
}

al::LiveActor* rp::createBird(const char* name)
{
    return new Bird(name);
}

al::LiveActor* rp::createCoin(const char* name)
{
    return (al::LiveActor*)new Coin(name);
}

al::LiveActor* rp::createIndy(const char* name)
{
    return new Indy(name);
}

al::LiveActor* rp::createPole(const char* name)
{
    return new Pole(name);
}

al::LiveActor* rp::createRope(const char* name)
{
    return new Rope(name);
}

al::LiveActor* rp::createDokan(const char* name)
{
    return new Dokan(name);
}

al::LiveActor* rp::createGesso(const char* name)
{
    return new Gesso(name);
}

al::LiveActor* rp::createGrass(const char* name)
{
    return new Grass(name);
}

al::LiveActor* rp::createKaron(const char* name)
{
    return new Karon(name);
}

al::LiveActor* rp::createKoopa(const char* name)
{
    return new Koopa(name);
}

al::LiveActor* rp::createLuigi(const char* name)
{
    return new Luigi(name);
}

al::LiveActor* rp::createPeach(const char* name)
{
    return new Peach(name);
}

al::LiveActor* rp::createPlant(const char* name)
{
    return new Plant(name);
}

al::LiveActor* rp::createTreeA(const char* name)
{
    return new TreeA(name);
}

al::LiveActor* rp::createBubble(const char* name)
{
    return new Bubble(name);
}

al::LiveActor* rp::createBunbun(const char* name)
{
    return new Bunbun(name);
}

al::LiveActor* rp::createBurner(const char* name)
{
    return new Burner(name);
}

al::LiveActor* rp::createDossun(const char* name)
{
    return new Dossun(name);
}

al::LiveActor* rp::createGorori(const char* name)
{
    return new Gorori(name);
}

al::LiveActor* rp::createHoppun(const char* name)
{
    return new Hoppun(name);
}

al::LiveActor* rp::createKameck(const char* name)
{
    return new Kameck(name);
}

al::LiveActor* rp::createKiller(const char* name)
{
    return new Killer(name);
}

al::LiveActor* rp::createKuribo(const char* name)
{
    return new Kuribo(name);
}

al::LiveActor* rp::createPicket(const char* name)
{
    return new Picket(name);
}

al::LiveActor* rp::createPunpun(const char* name)
{
    return new Punpun(name);
}

al::LiveActor* rp::createTeresa(const char* name)
{
    return new Teresa(name);
}
