#include "Scene/ActorFactoryCreateArea.hpp"

#include "Area/AudioVolumeSettingArea.hpp"
#include "Area/CameraArea.hpp"
#include "Area/ChangeCoverArea.hpp"
#include "Area/MessageArea.hpp"
#include "Area/PlayerRestrictedPlane.hpp"
#include "Area/SoundEmitArea.hpp"
#include "Area/SpotLightArea.hpp"
#include "Area/SwitchOnArea.hpp"
#include "Camera/RailCamera.hpp"
#include "Enemy/BombHei.hpp"
#include "Enemy/Chorobon.hpp"
#include "Enemy/Choropu.hpp"
#include "Enemy/Garigari.hpp"
#include "Enemy/Kabehei.hpp"
#include "Enemy/Meragon.hpp"
#include "Enemy/Nokonoko.hpp"
#include "Enemy/PackunInk.hpp"
#include "Enemy/Pukupuku.hpp"
#include "Enemy/SamboBody.hpp"
#include "Enemy/SamboHead.hpp"
#include "Enemy/Sokuten.hpp"
#include "Enemy/TogeMetbo.hpp"
#include "Enemy/TogezoTypes.hpp"
#include "Enemy/Utsubo.hpp"
#include "Enemy/Wanwan.hpp"
#include "Enemy/WooGan.hpp"
#include "Item/CoinRing.hpp"
#include "Item/KickKoura.hpp"
#include "Item/SuperLeaf.hpp"
#include "Item/SuperStar.hpp"
#include "Library/Area/AreaObj.hpp"
#include "Library/Camera/AnimCamera.hpp"
#include "Library/Camera/Camera.hpp"
#include "Library/Camera/CameraTower.hpp"
#include "Library/Camera/FixAllCamera.hpp"
#include "Library/Camera/FixPosCamera.hpp"
#include "Library/Effect/EffectObjTypes.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "MapObj/BeatBlock.hpp"
#include "MapObj/BlockHelp.hpp"
#include "MapObj/BlockNote.hpp"
#include "MapObj/CoinBox.hpp"
#include "MapObj/FallStone.hpp"
#include "MapObj/GrassMike.hpp"
#include "MapObj/KickStone.hpp"
#include "MapObj/KoopaDoor.hpp"
#include "MapObj/NeedleBarParts.hpp"
#include "MapObj/NoteObjTypes.hpp"
#include "MapObj/NutLift.hpp"
#include "MapObj/PatanBox.hpp"
#include "MapObj/PeraObj.hpp"
#include "MapObj/Seagull.hpp"
#include "MapObj/ShadowObj.hpp"
#include "MapObj/SwingLift.hpp"
#include "MapObj/Telescope.hpp"
#include "MapObj/Trilift.hpp"
#include "MapObj/WarpCube.hpp"
#include "MapObj/WarpDoor.hpp"
#include "MapObj/WarpLift.hpp"
#include "MapObj/WoodBox.hpp"
#include "Npc/Kinopio.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_003CE6B0[];

al::LiveActor* rp::createTogezo(const char* name)
{
    return new Togezo(name);
}

al::LiveActor* rp::createUtsubo(const char* name)
{
    return new Utsubo(name);
}

al::LiveActor* rp::createWanwan(const char* name)
{
    return new Wanwan(name);
}

al::LiveActor* rp::createWooGan(const char* name)
{
    return new WooGan(name);
}

al::LiveActor* rp::createBombHei(const char* name)
{
    return new BombHei(name);
}

al::LiveActor* rp::createChoropu(const char* name)
{
    return new Choropu(name);
}

al::LiveActor* rp::createCoinBox(const char* name)
{
    return new CoinBox(name);
}

al::LiveActor* rp::createKabehei(const char* name)
{
    return new Kabehei(name);
}

al::LiveActor* rp::createKinopio(const char* name)
{
    return new Kinopio(name);
}

al::LiveActor* rp::createMeragon(const char* name)
{
    return new Meragon(name);
}

al::LiveActor* rp::createNoteObj(const char* name)
{
    return (al::LiveActor*)new NoteObj(name);
}

al::LiveActor* rp::createNutLift(const char* name)
{
    return new NutLift(name);
}

al::LiveActor* rp::createPeraObj(const char* name)
{
    return new PeraObj(name);
}

al::LiveActor* rp::createSeagull(const char* name)
{
    return new Seagull(name);
}

al::LiveActor* rp::createSokuten(const char* name)
{
    return new Sokuten(name);
}

al::LiveActor* rp::createTrilift(const char* name)
{
    return new Trilift(name);
}

al::LiveActor* rp::createWoodBox(const char* name)
{
    return new WoodBox(name);
}

al::LiveActor* rp::createChorobon(const char* name)
{
    return new Chorobon(name);
}

al::LiveActor* rp::createCoinRing(const char* name)
{
    return new CoinRing(name);
}

al::LiveActor* rp::createGarigari(const char* name)
{
    return new Garigari(name);
}

al::LiveActor* rp::createNokonoko(const char* name)
{
    return new Nokonoko(name);
}

al::LiveActor* rp::createPatanBox(const char* name)
{
    return new PatanBox(name);
}

al::LiveActor* rp::createPukupuku(const char* name)
{
    return new Pukupuku(name);
}

al::LiveActor* rp::createWarpCube(const char* name)
{
    return new WarpCube(name);
}

al::LiveActor* rp::createWarpDoor(const char* name)
{
    return new WarpDoor(name);
}

al::LiveActor* rp::createWarpLift(const char* name)
{
    return new WarpLift(name);
}

al::LiveActor* rp::createBeatBlock(const char* name)
{
    return new BeatBlock(name);
}

al::LiveActor* rp::createBlockHelp(const char* name)
{
    return new BlockHelp(name);
}

al::LiveActor* rp::createBlockNote(const char* name)
{
    return new BlockNote(name);
}

al::LiveActor* al::createEffectObj(const char* name)
{
    return new al::EffectObj(name);
}

al::LiveActor* rp::createFallStone(const char* name)
{
    return new FallStone(name);
}

al::LiveActor* rp::createGrassMike(const char* name)
{
    return new GrassMike(name);
}

al::LiveActor* rp::createKickKoura(const char* name)
{
    return new KickKoura(name);
}

al::LiveActor* rp::createKickStone(const char* name)
{
    return (al::LiveActor*)new KickStone(name);
}

al::LiveActor* rp::createKoopaDoor(const char* name)
{
    return new KoopaDoor(name);
}

al::LiveActor* rp::createNeedleBarParts(const char* name)
{
    return new NeedleBarParts(name);
}

al::LiveActor* rp::createPackunInk(const char* name)
{
    return new PackunInk(name);
}

al::LiveActor* rp::createSamboBody(const char* name)
{
    return new SamboBody(name);
}

al::LiveActor* rp::createSamboHead(const char* name)
{
    return new SamboHead(name);
}

al::LiveActor* rp::createSuperLeaf(const char* name)
{
    return new SuperLeaf(name);
}

al::LiveActor* rp::createSuperStar(const char* name)
{
    return new SuperStar(name);
}

al::LiveActor* rp::createSwingLift(const char* name)
{
    return new SwingLift(name);
}

al::LiveActor* rp::createTelescope(const char* name)
{
    return new Telescope(name);
}

al::LiveActor* rp::createTogeMetbo(const char* name)
{
    return new TogeMetbo(name);
}

al::LiveActor* rp::createShadowObj(const char* name)
{
    return (al::LiveActor*)new ShadowObj(name);
}

al::AreaObj* rp::createCameraArea(const char* name)
{
    return (al::AreaObj*)new CameraArea(name);
}

al::AreaObj* rp::createMessageArea(const char* name)
{
    return (al::AreaObj*)new MessageArea(name);
}

al::AreaObj* rp::createSoundEmitArea(const char* name)
{
    return (al::AreaObj*)new SoundEmitArea(name);
}

al::AreaObj* rp::createSpotLightArea(const char* name)
{
    return (al::AreaObj*)new SpotLightArea(name);
}

al::AreaObj* rp::createChangeCoverArea(const char* name)
{
    return (al::AreaObj*)new ChangeCoverArea(name);
}

al::AreaObj* rp::createSwitchOnArea(const char* name)
{
    return (al::AreaObj*)new SwitchOnArea(name);
}

// Its class has a table of its own but nothing else that differs from al::AreaObj.
al::AreaObj* rp::createObjectChildArea(const char* name)
{
    void* area = operator new(0x4C);
    if (area) {
        new (area) al::AreaObj(name);
        field<s32>(area, 0x0) = (s32)data_003CE6B0;
    }
    return (al::AreaObj*)area;
}

al::AreaObj* rp::createPlayerRestrictedPlane(const char* name)
{
    return (al::AreaObj*)new PlayerRestrictedPlane(name);
}

al::AreaObj* rp::createAudioVolumeSettingArea(const char* name)
{
    return (al::AreaObj*)new AudioVolumeSettingArea(name);
}

al::AreaObj* al::createAreaObj(const char* name)
{
    return (al::AreaObj*)new al::AreaObj(name);
}

al::Camera* al::createAnimCamera(const char* name)
{
    return (al::Camera*)new al::AnimCamera(name);
}

// The camera that the data call "Rail".
al::Camera* rp::createRailCamera(const char* name)
{
    return (al::Camera*)new RailCamera(name);
}

al::Camera* al::createCameraTower(const char* name)
{
    return (al::Camera*)new al::CameraTower(name);
}

al::Camera* al::createFixAllCamera(const char* name)
{
    return (al::Camera*)new al::FixAllCamera(name);
}

al::Camera* al::createFixPosCamera(const char* name)
{
    return (al::Camera*)new al::FixPosCamera(name);
}
