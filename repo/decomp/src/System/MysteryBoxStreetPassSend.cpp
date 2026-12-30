#include "Library/System/StreetPassSystemCreate.hpp"
#include "Save/MysteryBoxDataWrite.hpp"
#include "Scene/CourseSelectScene.hpp"
#include "Types.hpp"

void MysteryBoxStreetPass::send(s32 stageType)
{
    al::activateStreetPassMessageBox();
    MysteryBoxData mysteryBoxData;
    mysteryBoxData.setStageType((s8)stageType);
    writeMessage(&mysteryBoxData);
}
