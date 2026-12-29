#include "Layout/GameCountUp.hpp"

#include "Layout/ButtonBack.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Nerve/GameCountUpNrvAppear.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

GameCountUp::GameCountUp(const al::LayoutInitInfo& info)
    : al::LayoutActor("\203\112\203\105\203\223\203\147\203\101\203\142\203\166\225\134\216\246" /* カウントアップ表示 */)
{
    mPosition = *&sead::Vector3f::zero;
    mIsFixed = false;
    al::initLayoutActor(this, info, "GameCountUp", NULL);
    initNerve(&sGameCountUpNrvAppear, 0);
}
