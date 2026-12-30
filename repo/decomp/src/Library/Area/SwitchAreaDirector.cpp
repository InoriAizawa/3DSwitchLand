#include "Library/Area/SwitchAreaDirectorTypes.hpp"
#include "Library/Area/SwitchKeepOnAreaGroup.hpp"
#include "Library/LiveActor/LiveActor.hpp"
#include "Library/MapObj/MapObjActor.hpp"
#include "MapObj/SwitchOnAreaGroup.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void al::SwitchAreaDirector::movement()
{
    sead::Vector3f playerTrans;
    sead::Vector3f* playerTransRef = &rp::getPlayerPos();
    f32 x = playerTransRef->x;
    f32 y = playerTransRef->y;
    playerTrans.z = playerTransRef->z;
    playerTrans.x = x;
    playerTrans.y = y;
    al::SwitchOnAreaGroup* switchOnAreaGroup = mSwitchOnAreaGroup;
    if (switchOnAreaGroup) switchOnAreaGroup->update(playerTrans);
    al::SwitchKeepOnAreaGroup* switchKeepOnAreaGroup = mSwitchKeepOnAreaGroup;
    if (switchKeepOnAreaGroup) switchKeepOnAreaGroup->update(playerTrans);
}

al::SwitchAreaDirector::SwitchAreaDirector()
    : al::LiveActor("\203\130\203\103\203\142\203\140\203\107\203\212\203\101\203\146\203\102\203\214\203\116\203\136\201\133" /* スイッチエリアディレクター */)
{
    mSwitchOnAreaGroup = NULL;
    mSwitchKeepOnAreaGroup = NULL;
}
