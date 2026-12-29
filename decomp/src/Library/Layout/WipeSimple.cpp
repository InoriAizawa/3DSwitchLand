#include "Library/Layout/WipeSimple.hpp"

#include "Layout/ButtonBack.hpp"
#include "Layout/DualWipeTryStartClose.hpp"
#include "Library/Layout/LayoutActor.hpp"
#include "Library/Layout/WipeSimpleNrvCloseTypes.hpp"
#include "Library/Nerve/NerveTypes.hpp"
#include "Raw.hpp"

al::WipeSimple::WipeSimple(const char* name, const char* archiveName, const al::LayoutInitInfo& info, const char* suffix)
    : al::LayoutActor(name)
{
    mFrameNum = -1;
    al::initLayoutActor(this, info, archiveName, suffix);
    initNerve(&sWipeSimpleNrvClose, 0);
}

void al::WipeSimple::appear()
{
    al::LayoutActor::appear();
}
