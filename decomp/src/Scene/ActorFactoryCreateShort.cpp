#include "Scene/ActorFactoryCreateShort.hpp"

#include "Demo/DemoStarter.hpp"
#include "Enemy/BombHeiTail.hpp"
#include "Enemy/BoomerangBros.hpp"
#include "Enemy/DossunTail.hpp"
#include "Enemy/EnemyCounter.hpp"
#include "Enemy/FugumannenTypes.hpp"
#include "Enemy/GamaguchiKun.hpp"
#include "Enemy/GhostPlayerTypes.hpp"
#include "Enemy/HammerBros.hpp"
#include "Enemy/KillerMagnum.hpp"
#include "Enemy/KuriboTail.hpp"
#include "Enemy/KuriboTower.hpp"
#include "Enemy/NeedlePlant.hpp"
#include "Enemy/PackunFire.hpp"
#include "Enemy/PackunFlower.hpp"
#include "Enemy/PataKuribo.hpp"
#include "Enemy/TeresaGroup.hpp"
#include "Enemy/TeresaRail.hpp"
#include "Enemy/WooGanSand.hpp"
#include "Item/CoinCollect.hpp"
#include "Item/FireFlower.hpp"
#include "Item/KinokoOneUp.hpp"
#include "Item/KinokoPoison.hpp"
#include "Item/KinokoSuper.hpp"
#include "Item/PatapataWing.hpp"
#include "Item/TimerClock.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/FallMapPartsTypes.hpp"
#include "MapObj/AppearStepTypes.hpp"
#include "MapObj/BalanceTruck.hpp"
#include "MapObj/BlindCloud.hpp"
#include "MapObj/BlockBrick.hpp"
#include "MapObj/BlockEmpty.hpp"
#include "MapObj/BlockQuestion.hpp"
#include "MapObj/BlockRoulette.hpp"
#include "MapObj/Candlestand.hpp"
#include "MapObj/FireBarCore.hpp"
#include "MapObj/FixMapParts.hpp"
#include "MapObj/GeneratorBox.hpp"
#include "MapObj/GyroLauncher.hpp"
#include "MapObj/KoopaPillar.hpp"
#include "MapObj/KoopaSwitch.hpp"
#include "MapObj/LavaConveyer.hpp"
#include "MapObj/LavaGeyser.hpp"
#include "MapObj/LiftGeyser.hpp"
#include "MapObj/MarinePlant.hpp"
#include "MapObj/NeedleBlock.hpp"
#include "MapObj/NeedleFloor.hpp"
#include "MapObj/NeedleRoller.hpp"
#include "MapObj/NeedleTrap.hpp"
#include "MapObj/PatanBoard.hpp"
#include "MapObj/PhotoAlbum.hpp"
#include "MapObj/PresentBox.hpp"
#include "MapObj/RestartObj.hpp"
#include "MapObj/SoundEmitObj.hpp"
#include "MapObj/SpikeStick.hpp"
#include "MapObj/StickNeedle.hpp"
#include "MapObj/SwingSpike.hpp"
#include "MapObj/Trampoline.hpp"
#include "MapObj/UpperBlock.hpp"
#include "MapObj/WarpPorter.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"

al::LiveActor* rp::createAppearStep(const char* name)
{
    return new AppearStep(name);
}

al::LiveActor* rp::createBlindCloud(const char* name)
{
    return new BlindCloud(name);
}

al::LiveActor* rp::createBlockBrick(const char* name)
{
    return new BlockBrick(name);
}

al::LiveActor* rp::createBlockEmpty(const char* name)
{
    return new BlockEmpty(name);
}

al::LiveActor* rp::createDossunTail(const char* name)
{
    return new DossunTail(name);
}

al::LiveActor* rp::createFireFlower(const char* name)
{
    return new FireFlower(name);
}

al::LiveActor* rp::createFugumannen(const char* name)
{
    return new Fugumannen(name);
}

al::LiveActor* rp::createHammerBros(const char* name)
{
    return new HammerBros(name);
}

al::LiveActor* rp::createKuriboTail(const char* name)
{
    return new KuriboTail(name);
}

al::LiveActor* rp::createLavaGeyser(const char* name)
{
    return new LavaGeyser(name);
}

al::LiveActor* rp::createLiftGeyser(const char* name)
{
    return new LiftGeyser(name);
}

al::LiveActor* rp::createNeedleTrap(const char* name)
{
    return new NeedleTrap(name);
}

al::LiveActor* rp::createPackunFire(const char* name)
{
    return new PackunFire(name);
}

al::LiveActor* rp::createPataKuribo(const char* name)
{
    return new PataKuribo(name);
}

al::LiveActor* rp::createPatanBoard(const char* name)
{
    return new PatanBoard(name);
}

al::LiveActor* rp::createPhotoAlbum(const char* name)
{
    return new PhotoAlbum(name);
}

al::LiveActor* rp::createPresentBox(const char* name)
{
    return new PresentBox(name);
}

al::LiveActor* rp::createRestartObj(const char* name)
{
    return new RestartObj(name);
}

al::LiveActor* rp::createSpikeStick(const char* name)
{
    return new SpikeStick(name);
}

al::LiveActor* rp::createSwingSpike(const char* name)
{
    return new SwingSpike(name);
}

al::LiveActor* rp::createTeresaRail(const char* name)
{
    return new TeresaRail(name);
}

al::LiveActor* rp::createTimerClock(const char* name)
{
    return new TimerClock(name);
}

al::LiveActor* rp::createTrampoline(const char* name)
{
    return new Trampoline(name);
}

al::LiveActor* rp::createUpperBlock(const char* name)
{
    return new UpperBlock(name);
}

al::LiveActor* rp::createWarpPorter(const char* name)
{
    return new WarpPorter(name);
}

al::LiveActor* rp::createWooGanSand(const char* name)
{
    return new WooGanSand(name);
}

al::LiveActor* rp::createBombHeiTail(const char* name)
{
    return new BombHeiTail(name);
}

al::LiveActor* rp::createCandlestand(const char* name)
{
    return new Candlestand(name);
}

al::LiveActor* rp::createCoinCollect(const char* name)
{
    return new CoinCollect(name);
}

al::LiveActor* rp::createDemoStarter(const char* name)
{
    return new DemoStarter(name);
}

al::LiveActor* rp::createFireBarCore(const char* name)
{
    return new FireBarCore(name);
}

al::LiveActor* rp::createFixMapParts(const char* name)
{
    return new FixMapParts(name);
}

al::LiveActor* rp::createGhostPlayer(const char* name)
{
    return new GhostPlayer(name);
}

al::LiveActor* rp::createKinokoOneUp(const char* name)
{
    return new KinokoOneUp(name);
}

al::LiveActor* rp::createKinokoSuper(const char* name)
{
    return new KinokoSuper(name);
}

al::LiveActor* rp::createKoopaPillar(const char* name)
{
    return new KoopaPillar(name);
}

al::LiveActor* rp::createKoopaSwitch(const char* name)
{
    return new KoopaSwitch(name);
}

al::LiveActor* rp::createKuriboTower(const char* name)
{
    return new KuriboTower(name);
}

al::LiveActor* rp::createMarinePlant(const char* name)
{
    return new MarinePlant(name);
}

al::LiveActor* rp::createNeedleBlock(const char* name)
{
    return new NeedleBlock(name);
}

al::LiveActor* rp::createNeedleFloor(const char* name)
{
    return new NeedleFloor(name);
}

al::LiveActor* rp::createNeedlePlant(const char* name)
{
    return new NeedlePlant(name);
}

al::LiveActor* rp::createStickNeedle(const char* name)
{
    return new StickNeedle(name);
}

al::LiveActor* rp::createTeresaGroup(const char* name)
{
    return new TeresaGroup(name);
}

al::LiveActor* rp::createBalanceTruck(const char* name)
{
    return new BalanceTruck(name);
}

al::LiveActor* rp::createEnemyCounter(const char* name)
{
    return new EnemyCounter(name);
}

al::LiveActor* al::createFallMapParts(const char* name)
{
    return new al::FallMapParts(name);
}

al::LiveActor* rp::createGamaguchiKun(const char* name)
{
    return new GamaguchiKun(name);
}

al::LiveActor* rp::createGeneratorBox(const char* name)
{
    return new GeneratorBox(name);
}

al::LiveActor* rp::createGyroLauncher(const char* name)
{
    return new GyroLauncher(name);
}

al::LiveActor* rp::createKillerMagnum(const char* name)
{
    return new KillerMagnum(name);
}

al::LiveActor* rp::createKinokoPoison(const char* name)
{
    return new KinokoPoison(name);
}

al::LiveActor* rp::createLavaConveyer(const char* name)
{
    return new LavaConveyer(name);
}

al::LiveActor* rp::createNeedleRoller(const char* name)
{
    return new NeedleRoller(name);
}

al::LiveActor* rp::createPackunFlower(const char* name)
{
    return new PackunFlower(name);
}

al::LiveActor* rp::createPatapataWing(const char* name)
{
    return new PatapataWing(name);
}

al::LiveActor* rp::createSoundEmitObj(const char* name)
{
    return new SoundEmitObj(name);
}

al::LiveActor* rp::createBlockQuestion(const char* name)
{
    return new BlockQuestion(name);
}

al::LiveActor* rp::createBlockRoulette(const char* name)
{
    return new BlockRoulette(name);
}

al::LiveActor* rp::createBoomerangBros(const char* name)
{
    return new BoomerangBros(name);
}
